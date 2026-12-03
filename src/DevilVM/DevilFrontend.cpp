#include "DevilFrontend.h"
#include "DevilNumber.h"
#include "DevilSemantics.h"

#include <hgl/type/Str.Number.h>

#include <cstdint>
#include <cstring>
#include <unordered_map>
#include <unordered_set>

// flex 生成的扫描器接口（prefix="devil_" 宏重命名）
#define YY_NO_UNISTD_H      // Windows 无 unistd.h；生成头文件以此宏守卫
#include "generated/DevilLexer.h"

extern hgl::devil::DevilParser::symbol_type devil_lex(void *yyscanner,hgl::devil::DevilParseDriver *drv);

namespace hgl::devil
{
    // bison 声明了 error() 但不生成定义；语法错误统一转给驱动报告。
    // 词法已报错时（has_error）不再重复输出。
    void DevilParser::error(const location_type &loc,const std::string &msg)
    {
        if(drv && !drv->has_error)
            drv->Error(loc,msg);
    }

    // ── 词法辅助 ──────────────────────────────────────────────────────

    void DevilParseDriver::LexAdvance(const char *text,int len)
    {
        tok_line=lex_line;
        tok_col=lex_col;
        for(int i=0;i<len;i++)
        {
            if(text[i]=='\n')
            {
                ++lex_line;
                lex_col=1;
            }
            else
                ++lex_col;
        }
    }

    DevilParseDriver::location_type DevilParseDriver::TokLoc() const
    {
        return location_type(position(nullptr,tok_line,tok_col),
                             position(nullptr,lex_line,lex_col));
    }

    std::string DevilParseDriver::TakeHeredoc()
    {
        std::string result=std::move(heredoc_buf);
        heredoc_buf.clear();
        return result;
    }

    bool DevilParseDriver::DecodeEscapes(const char *body,int len,std::string &out,const location_type &loc)
    {
        for(int i=0;i<len;i++)
        {
            char c=body[i];
            if(c!='\\')
            {
                out.push_back(c);
                continue;
            }

            ++i;
            if(i>=len)
            {
                Error(loc,"unterminated escape sequence");
                return false;
            }

            switch(body[i])
            {
                case 'n': out.push_back('\n'); break;
                case 'r': out.push_back('\r'); break;
                case 't': out.push_back('\t'); break;
                case '0': out.push_back('\0'); break;
                case '\\': out.push_back('\\'); break;
                case '\'': out.push_back('\''); break;
                case '"': out.push_back('"'); break;
                case 'x':
                {
                    int value=0;
                    int digits=0;
                    while(i+1<len && digits<2)
                    {
                        char h=body[i+1];
                        int d;
                        if(h>='0' && h<='9') d=h-'0';
                        else if(h>='a' && h<='f') d=h-'a'+10;
                        else if(h>='A' && h<='F') d=h-'A'+10;
                        else break;
                        ++i;
                        value=value*16+d;
                        ++digits;
                    }
                    if(digits==0)
                    {
                        Error(loc,"invalid \\x escape");
                        return false;
                    }
                    out.push_back((char)(unsigned char)value);
                    break;
                }
                default:
                    Error(loc,std::string("unknown escape sequence: \\")+body[i]);
                    return false;
            }
        }
        return true;
    }

    // ── 诊断 ──────────────────────────────────────────────────────────

    SourceLocation DevilParseDriver::MakeLoc(const location_type &loc)
    {
        SourceLocation sl;
        sl.line=loc.begin.line;
        sl.column=loc.begin.column;

        if(source && sl.line>=1)
        {
            const char *end=source+source_length;
            const char *line_start=source;
            int line=1;
            for(const char *p=source;p<end && line<sl.line;++p)
            {
                if(*p=='\n')
                {
                    ++line;
                    line_start=p+1;
                }
            }
            if(line==sl.line)
            {
                const char *line_end=line_start;
                while(line_end<end && *line_end!='\n' && *line_end!='\r')
                    ++line_end;
                sl.line_text.assign(line_start,(size_t)(line_end-line_start));
                sl.caret_line.assign((size_t)(sl.column>1?sl.column-1:0),' ');
                sl.caret_line.push_back('^');
            }
        }
        return sl;
    }

    void DevilParseDriver::Error(const location_type &loc,const std::string &msg)
    {
        has_error=true;
        if(prescan)
            return;
        if(first_error.empty())
            first_error=msg;
        SourceLocation sl=MakeLoc(loc);
        LogError("%s",(msg+" at "+NumberToString(sl.line)+":"+NumberToString(sl.column)
            +"\n"+sl.line_text+"\n"+sl.caret_line).c_str());
    }

    void DevilParseDriver::Warning(const location_type &loc,const std::string &msg)
    {
        if(prescan)
            return;
        SourceLocation sl=MakeLoc(loc);
        LogWarning("%s",(msg+" at "+NumberToString(sl.line)+":"+NumberToString(sl.column)
            +"\n"+sl.line_text+"\n"+sl.caret_line).c_str());
    }

    void DevilParseDriver::WarnCast(const location_type &loc)
    {
        Warning(loc,"explicit cast used");
    }

    // ── 类型 ──────────────────────────────────────────────────────────

    TypeSpec DevilParseDriver::MakeType(TokenType raw,std::string name)
    {
        return TypeSpec{raw,std::move(name)};
    }

    // C3：map 键 / set 元素须为标量或字符串（首版不支持 struct/容器句柄作键）。
    static bool IsPrimitiveKeyType(const TypeRef &t)
    {
        switch(t.kind)
        {
            case TokenType::Bool:   case TokenType::String:
            case TokenType::Int:    case TokenType::UInt:
            case TokenType::Int8:   case TokenType::UInt8:
            case TokenType::Int16:  case TokenType::UInt16:
            case TokenType::Int64:  case TokenType::UInt64:
            case TokenType::Float:  case TokenType::Double:
                return true;
            default:
                return false;
        }
    }

    TypeRef DevilParseDriver::ResolveType(const TypeSpec &spec,const location_type &loc)
    {
        if(spec.raw==TokenType::Struct)
        {
            const int32_t id=module->GetScriptStructId(spec.name);
            if(id<0)
            {
                Error(loc,"unknown type: "+spec.name);
                return TokenType::Int;
            }
            return TypeRef(TokenType::Struct,id);
        }
        if(spec.raw==TokenType::Array||spec.raw==TokenType::Map||spec.raw==TokenType::Set)
        {
            const size_t need=(spec.raw==TokenType::Map)?2:1;
            if(spec.args.size()!=need)
            {
                Error(loc,"wrong number of type arguments for "+spec.name);
                return TokenType::Int;
            }
            const bool err_before=has_error;
            TypeRef a0=ResolveType(spec.args[0],loc);
            TypeRef a1;
            if(need==2)
                a1=ResolveType(spec.args[1],loc);
            if(has_error&&!err_before)
                return TokenType::Int;

            if(spec.raw==TokenType::Map)
            {
                if(!IsPrimitiveKeyType(a0))
                {
                    Error(loc,"map key must be a primitive or string type");
                    return TokenType::Int;
                }
                return TypeRef::MakeMap(module->InternContainer(ContainerKind::Map,TypeRef(),a0,a1));
            }
            if(spec.raw==TokenType::Set)
            {
                if(!IsPrimitiveKeyType(a0))
                {
                    Error(loc,"set element must be a primitive or string type");
                    return TokenType::Int;
                }
                return TypeRef::MakeSet(module->InternContainer(ContainerKind::Set,a0));
            }
            return TypeRef::MakeArray(module->InternContainer(ContainerKind::Array,a0));
        }
        if(spec.raw!=TokenType::Identifier)
            return spec.raw;
        if(const ScriptEnum *e=module->GetScriptEnum(spec.name))
            return e->underlying;
        Error(loc,"unknown type: "+spec.name);
        return TokenType::Int;
    }

    // ── 包 / 导入 / 可见性 / native ───────────────────────────────────

    bool DevilParseDriver::SetPackage(const location_type &loc,const std::string &name)
    {
        if(package_set)
        {
            Error(loc,"duplicate package declaration");
            return false;
        }
        if(name.empty())
        {
            Error(loc,"empty package name");
            return false;
        }
        package_name=name;
        package_set=true;
        module->SetPackageName(name);
        return true;
    }

    bool DevilParseDriver::AddImport(const location_type &loc,const std::string &name)
    {
        if(!package_set)
        {
            Error(loc,"import must appear after package declaration");
            return false;
        }
        if(name==package_name)
        {
            Error(loc,"redundant self-import: "+name);
            return false;
        }
        module->AddImportName(name);
        return true;
    }

    bool DevilParseDriver::CheckPackagePrefix(const location_type &loc,const std::string &pkg)
    {
        // 阶段 3：解析期接受任意合法包前缀；存在性/public/import 门禁延迟到 BuildProgram 链接期，
        // 以支持多包前向引用与循环 import，并把跨包诊断聚合到编译器。
        (void)loc;
        return !pkg.empty();
    }

    bool DevilParseDriver::DeclareNative(const location_type &loc,const TypeSpec &ret,const std::string &name,ParamList params)
    {
        if(module->GetScriptFunc(name) || module->FindNativeDecl(name))
        {
            Error(loc,"duplicate native/function name: "+name);
            return false;
        }

        Module::NativeDecl decl;
        decl.name=name;
        decl.return_type=ResolveType(ret,loc);
        decl.is_public=(cur_visibility==DevilVisibility::Public);
        decl.loc=MakeLoc(loc);
        cur_visibility=DevilVisibility::Package;

        for(size_t i=0;i<params.names.size();i++)
        {
            for(const auto &p:decl.params)
            {
                if(p.second==params.names[i])
                {
                    Error(loc,"duplicate parameter: "+params.names[i]);
                    return false;
                }
            }
            decl.params.emplace_back(ResolveType(params.types[i],loc),params.names[i]);
        }
        if(has_error)
            return false;

        module->AddNativeDecl(std::move(decl));
        return true;
    }

    namespace
    {
        // 按声明类型强转常量值（与 VM CastToType 语义一致）。
        AstValue ConstCastValue(const AstValue &v,TypeRef t)
        {
            switch(t.kind)
            {
                case TokenType::Bool:return AstValue::MakeBool(v.ToBool());
                case TokenType::Int:return AstValue::MakeInt(v.ToInt());
                //M1：窄类型按宽度截断（与 VM CastToType 一致）
                case TokenType::Int8:return AstValue::MakeInt(static_cast<int8_t>(v.ToInt()));
                case TokenType::Int16:return AstValue::MakeInt(static_cast<int16_t>(v.ToInt()));
                case TokenType::UInt:return AstValue::MakeUInt(v.ToUInt());
                case TokenType::UInt8:return AstValue::MakeUInt(static_cast<uint8_t>(v.ToUInt()));
                case TokenType::UInt16:return AstValue::MakeUInt(static_cast<uint16_t>(v.ToUInt()));
                case TokenType::Int64:return AstValue::MakeInt64(v.ToInt64());
                case TokenType::UInt64:return AstValue::MakeUInt64(v.ToUInt64());
                case TokenType::Float:return AstValue::MakeFloat(v.ToFloat());
                case TokenType::Double:return AstValue::MakeDouble(v.ToDouble());
                case TokenType::String:return AstValue::MakeString(v.ToString());
                default:return v;
            }
        }

        // 常量折叠的除零/模零：构建期 fail-fast（与运行时返回 0 为有意分歧，见 docs/DevilScript.md）。
        bool IsZeroConst(const AstValue &v)
        {
            if(v.type==TokenType::Float)return v.ToFloat()==0.0f;
            if(v.type==TokenType::Double)return v.ToDouble()==0.0;
            if(v.type==TokenType::UInt || v.type==TokenType::UInt64)return v.ToUInt64()==0;
            return v.ToInt64()==0;
        }

        // X1：常量折叠与运行时共用 DevilSemantics.h 的数值/比较语义，消除第三份实现。
        // 仅除零/模零保留构建期错误；string↔数值混合 '+' 复用运行时受控错误文案。
        bool EvalConstBinary(TokenType op,const AstValue &l,const AstValue &r,AstValue &out,std::string &err)
        {
            // C7：与构建期短路值语义一致——And 左侧假取 bool(false) 否则取 rhs 原值；
            //     Or 左侧真取 bool(true) 否则取 rhs 原值（不再折叠为纯布尔）。
            if(op==TokenType::And){out=l.ToBool()?r:AstValue::MakeBool(false);return true;}
            if(op==TokenType::Or){out=l.ToBool()?AstValue::MakeBool(true):r;return true;}

            OpCode bop;
            switch(op)
            {
                case TokenType::Plus:bop=OpCode::Add;break;
                case TokenType::Minus:bop=OpCode::Sub;break;
                case TokenType::Star:bop=OpCode::Mul;break;
                case TokenType::Slash:bop=OpCode::Div;break;
                case TokenType::Percent:bop=OpCode::Mod;break;
                case TokenType::Amp:bop=OpCode::BitAnd;break;
                case TokenType::BitOr:bop=OpCode::BitOr;break;
                case TokenType::BitXor:bop=OpCode::BitXor;break;
                case TokenType::BitShiftLeft:bop=OpCode::Shl;break;
                case TokenType::BitShiftRight:
                case TokenType::BitShiftRightArith:bop=OpCode::Shr;break;
                case TokenType::Equal:bop=OpCode::Eq;break;
                case TokenType::NotEqual:bop=OpCode::Ne;break;
                case TokenType::LessThan:bop=OpCode::Lt;break;
                case TokenType::LessThanOrEqual:bop=OpCode::Le;break;
                case TokenType::GreaterThan:bop=OpCode::Gt;break;
                case TokenType::GreaterThanOrEqual:bop=OpCode::Ge;break;
                default:err="unsupported operator in global initializer";return false;
            }

            if(bop==OpCode::Add)
                return StrictAdd(l,r,out,err);

            if((bop==OpCode::Div || bop==OpCode::Mod) && IsZeroConst(r))
            {
                err="division by zero in global initializer";
                return false;
            }

            if(bop==OpCode::Eq || bop==OpCode::Ne || bop==OpCode::Lt
                || bop==OpCode::Le || bop==OpCode::Gt || bop==OpCode::Ge)
            {
                out=CompareValues(l,r,bop,err);
                return err.empty();
            }

            out=BinaryNumeric(l,r,bop);
            return true;
        }

        // 常量初始化求值（解析期）：字面量/枚举值/一元/二元/转换；
        // 标识符/调用/赋值等非常量表达式返回 false（受控诊断）。
        bool EvalConstExpr(const Expr *e,AstValue &out,std::string &err)
        {
            if(!e){err="missing global initializer";return false;}
            if(const auto *lit=dynamic_cast<const LiteralExpr*>(e)){out=lit->GetValue();return true;}
            if(const auto *ev=dynamic_cast<const EnumValueExpr*>(e))
            {
                const AstValue &v=ev->GetValue();
                if(v.type==TokenType::Void){err="global initializer must be a constant expression";return false;}
                out=v;return true;
            }
            if(const auto *u=dynamic_cast<const UnaryExpr*>(e))
            {
                AstValue v;
                if(!EvalConstExpr(u->GetExpr(),v,err))return false;
                switch(u->GetOp())
                {
                    case TokenType::Plus:out=v;return true;
                    case TokenType::Minus:out=NegValue(v);return true;
                    case TokenType::Not:out=AstValue::MakeBool(!v.ToBool());return true;
                    case TokenType::BitNot:out=BitNotValue(v);return true;
                    default:err="unsupported unary operator in global initializer";return false;
                }
            }
            if(const auto *b=dynamic_cast<const BinaryExpr*>(e))
            {
                AstValue l,r;
                if(!EvalConstExpr(b->GetLeft(),l,err))return false;
                if(!EvalConstExpr(b->GetRight(),r,err))return false;
                return EvalConstBinary(b->GetOp(),l,r,out,err);
            }
            if(const auto *c=dynamic_cast<const CastExpr*>(e))
            {
                AstValue v;
                if(!EvalConstExpr(c->GetValue(),v,err))return false;
                out=ConstCastValue(v,c->GetTargetType());
                return true;
            }
            err="global initializer must be a constant expression";
            return false;
        }
    }//anonymous namespace

    bool DevilParseDriver::DeclareGlobal(const location_type &loc,const TypeSpec &type,const std::string &name,std::unique_ptr<Expr> init)
    {
        const TypeRef resolved=ResolveType(type,loc);
        if(resolved.kind==TokenType::Void)
        {
            Error(loc,"global variable cannot have void type: "+name);
            return false;
        }
        if(module->FindGlobalDecl(name) || module->GetScriptFunc(name) ||
           module->FindNativeDecl(name) || module->GetScriptEnum(name))
        {
            Error(loc,"duplicate global name: "+name);
            return false;
        }

        if(init&&dynamic_cast<BraceInitExpr*>(init.get()))
        {
            // F1：裸花括号批量初始化只支持局部变量声明。容器全局由 EnsureGlobals 自动
            // 初始化为空容器（结构体全局同理只允许 null 句柄），无法在解析期构造实例。
            Error(loc,"brace initializer is not supported for global variables: "+name);
            return false;
        }

        Module::GlobalDecl decl;
        decl.name=name;
        decl.type=resolved;
        decl.is_public=(cur_visibility==DevilVisibility::Public);
        decl.loc=MakeLoc(loc);
        cur_visibility=DevilVisibility::Package;

        if(resolved.IsStruct())
        {
            // 结构体全局：实例是运行期产物，解析期仅允许 null 句柄（不接受初始化器）。
            if(init)
            {
                Error(loc,"struct global cannot have an initializer: "+name);
                return false;
            }
            decl.init_value=AstValue::MakeStruct(0);
        }
        else if(init)
        {
            std::string err;
            AstValue v;
            if(!EvalConstExpr(init.get(),v,err))
            {
                Error(loc,err+": "+name);
                return false;
            }
            // C3：全局初始化器标量族校验——数值/bool 族互转保持原行为，string↔非string 报错。
            if(!resolved.IsContainer()&&!resolved.IsStruct())
            {
                const bool want_str=(resolved.kind==TokenType::String);
                const bool got_str=(v.type==TokenType::String);
                if(want_str!=got_str)
                {
                    Error(loc,"global initializer type mismatch: "+name);
                    return false;
                }
            }
            decl.init_value=ConstCastValue(v,resolved);
        }

        if(has_error)
            return false;

        module->AddGlobalDecl(std::move(decl));
        return true;
    }

    // ── 函数 ──────────────────────────────────────────────────────────

    bool DevilParseDriver::BeginFunc(const location_type &loc,const TypeSpec &ret,const std::string &name,ParamList params)
    {
        if(module->GetScriptFunc(name))
        {
            Error(loc,"脚本函数名称重复: "+name);
            return false;
        }

        cur_func=new Func(module,name);
        cur_func->is_public=(cur_visibility==DevilVisibility::Public);
        cur_func->loc=MakeLoc(loc);
        cur_visibility=DevilVisibility::Package;
        cur_func->SetReturnType(ResolveType(ret,loc));
        if(has_error)
        {
            delete cur_func;
            cur_func=nullptr;
            return false;
        }

        std::vector<Func::Param> ps;
        ps.reserve(params.names.size());
        for(size_t i=0;i<params.names.size();i++)
        {
            for(const auto &p:ps)
            {
                if(p.name==params.names[i])
                {
                    Error(loc,"duplicate parameter: "+params.names[i]);
                    delete cur_func;
                    cur_func=nullptr;
                    return false;
                }
            }
            Func::Param p;
            p.type=ResolveType(params.types[i],loc);
            p.name=params.names[i];
            ps.push_back(std::move(p));
            if(has_error)
            {
                delete cur_func;
                cur_func=nullptr;
                return false;
            }
        }
        cur_func->SetParams(std::move(ps));

        LogInfo("%s",("function "+name+"()\n{").c_str());
        return true;
    }

    // C10：函数作用域内 label 唯一性递归收集（嵌套块中的 label 同样会进入
    // builder 的跳转表并被同名静默覆盖，必须一并查重）。发现重名返回 false，
    // dup_name 输出重名标签。
    static bool ScanStmtsForLabels(const Stmt *s,std::unordered_set<std::string> &seen,std::string &dup_name)
    {
        if(!s)return true;
        if(const auto *lb=dynamic_cast<const LabelStmt*>(s))
        {
            if(!seen.insert(lb->GetLabel()).second){dup_name=lb->GetLabel();return false;}
            return true;
        }
        if(const auto *b=dynamic_cast<const BlockStmt*>(s))
        {
            for(const auto &c:b->GetStatements())
                if(!ScanStmtsForLabels(c.get(),seen,dup_name))return false;
            return true;
        }
        if(const auto *i=dynamic_cast<const IfStmt*>(s))
            return ScanStmtsForLabels(i->GetThen(),seen,dup_name)&&ScanStmtsForLabels(i->GetElse(),seen,dup_name);
        if(const auto *w=dynamic_cast<const WhileStmt*>(s))
            return ScanStmtsForLabels(w->GetBody(),seen,dup_name);
        if(const auto *d=dynamic_cast<const DoWhileStmt*>(s))
            return ScanStmtsForLabels(d->GetBody(),seen,dup_name);
        if(const auto *f=dynamic_cast<const ForStmt*>(s))
            return ScanStmtsForLabels(f->GetInit(),seen,dup_name)&&ScanStmtsForLabels(f->GetBody(),seen,dup_name);
        if(const auto *fr=dynamic_cast<const ForRangeStmt*>(s))
            return ScanStmtsForLabels(fr->GetBody(),seen,dup_name);
        if(const auto *sw=dynamic_cast<const SwitchStmt*>(s))
        {
            for(const auto &c:sw->GetCases())
                if(!ScanStmtsForLabels(c.block.get(),seen,dup_name))return false;
            return ScanStmtsForLabels(sw->GetDefault(),seen,dup_name);
        }
        return true;
    }

    bool DevilParseDriver::EndFunc(const location_type &loc,std::unique_ptr<BlockStmt> body)
    {
        if(!cur_func)
            return false;
        if(has_error || !body)
        {
            delete cur_func;
            cur_func=nullptr;
            return false;
        }

        // C10：重复检查按整个函数递归（嵌套块同样查重）；
        // 标签索引只收集函数体直接子级（VM 的 goto 跳转表仅索引顶层标签）
        std::unordered_set<std::string> all_labels;
        std::string dup_name;
        for(const auto &sp:body->GetStatements())
            if(!ScanStmtsForLabels(sp.get(),all_labels,dup_name))
            {
                Error(loc,"duplicate label: "+dup_name);
                delete cur_func;
                cur_func=nullptr;
                return false;
            }
        ankerl::unordered_dense::map<std::string,size_t> labels;
        const auto &stmts=body->GetStatements();
        for(size_t i=0;i<stmts.size();i++)
        {
            if(auto label=dynamic_cast<LabelStmt*>(stmts[i].get()))
                labels.emplace(label->GetLabel(),i);   // 函数级唯一性已由上一步保证
        }

        cur_func->SetBody(std::move(body),std::move(labels));
        Func *func=cur_func;
        cur_func=nullptr;
        if(!module->RegisterScriptFunc(func))
            return false;

        LogInfo("%s","}\n");
        return true;
    }

    // ── 枚举 ──────────────────────────────────────────────────────────

    bool DevilParseDriver::BeginEnum(const location_type &loc,const std::string &name,TokenType underlying)
    {
        if(module->GetScriptEnum(name))
        {
            Error(loc,"脚本枚举名称重复: "+name);
            return false;
        }
        in_enum=true;
        enum_name=name;
        enum_builder=ScriptEnum();
        enum_builder.underlying=underlying;
        enum_builder.is_public=(cur_visibility==DevilVisibility::Public);
        enum_builder.loc=MakeLoc(loc);
        cur_visibility=DevilVisibility::Package;
        enum_next=0;
        return true;
    }

    bool DevilParseDriver::AddEnumItem(const location_type &loc,const std::string &name,EnumValueSpec spec)
    {
        if(!in_enum)
            return false;
        if(enum_builder.values.find(name)!=enum_builder.values.end())
        {
            Error(loc,"duplicate enum value: "+enum_name+"::"+name);
            return false;
        }

        const bool is_uint=enum_builder.underlying==TokenType::UInt;
        AstValue value=AstValue::MakeVoid();

        if(spec.kind==0)
        {
            if(is_uint ? (enum_next<0 || enum_next>0xFFFFFFFFll)
                       : (enum_next<INT32_MIN || enum_next>INT32_MAX))
            {
                Error(loc,"enum value out of range: "+name);
                return false;
            }
            value=is_uint?AstValue::MakeUInt((uint32_t)enum_next)
                         :AstValue::MakeInt((int32_t)enum_next);
        }
        else if(spec.kind==1 || spec.kind==2)
        {
            int64_t v=0;
            bool ok=false;
            if(spec.kind==1)
            {
                if(spec.text.size()<=19)
                    ok=hgl::stoi(spec.text.c_str(),v);
            }
            else
            {
                const char *p=spec.text.c_str();
                if(p[0]=='0' && (p[1]=='x'||p[1]=='X'))
                    p+=2;
                uint64_t uv=0;
                if(strlen(p)<=16)
                    ok=hgl::xtou(p,uv);
                if(ok && uv<=0x7FFFFFFFFFFFFFFFull)
                    v=(int64_t)uv;
                else
                    ok=false;
            }
            if(!ok)
            {
                Error(loc,"invalid enum value: "+spec.text);
                return false;
            }
            if(spec.negative)
                v=-v;

            if(is_uint)
            {
                if(v<0 || v>0xFFFFFFFFll)
                {
                    Error(loc,"enum value out of range for uint: "+name);
                    return false;
                }
                value=AstValue::MakeUInt((uint32_t)v);
            }
            else
            {
                if(v<INT32_MIN || v>INT32_MAX)
                {
                    Error(loc,"enum value out of range for int: "+name);
                    return false;
                }
                value=AstValue::MakeInt((int32_t)v);
            }
        }
        else
        {
            const ScriptEnum *ref=nullptr;
            if(spec.ref_enum==enum_name)
                ref=&enum_builder;      // 允许引用正在定义的枚举中已出现的项
            else
                ref=module->GetScriptEnum(spec.ref_enum);
            if(!ref)
            {
                Error(loc,"unknown enum: "+spec.ref_enum);
                return false;
            }
            auto it=ref->values.find(spec.ref_value);
            if(it==ref->values.end())
            {
                Error(loc,"unknown enum value: "+spec.ref_enum+"::"+spec.ref_value);
                return false;
            }
            value=is_uint?AstValue::MakeUInt(it->second.ToUInt())
                         :AstValue::MakeInt(it->second.ToInt());
        }

        enum_builder.values.emplace(name,value);
        enum_next=(is_uint?(int64_t)value.ToUInt():(int64_t)value.ToInt())+1;
        return true;
    }

    bool DevilParseDriver::EndEnum(const location_type &)
    {
        if(!in_enum)
            return false;
        in_enum=false;
        if(has_error)
            return false;
        if(!module->AddScriptEnum(enum_name,std::move(enum_builder)))
        {
            has_error=true;     // AddScriptEnum 已记录重名错误
            return false;
        }
        return true;
    }

    std::unique_ptr<Stmt> DevilParseDriver::MakeEnumDeclStmt()
    {
        return std::make_unique<EnumDeclStmt>();
    }

    // ── 语句 ──────────────────────────────────────────────────────────

    std::unique_ptr<BlockStmt> DevilParseDriver::MakeBlock(StmtSeq seq)
    {
        return std::make_unique<BlockStmt>(std::move(seq.stmts),std::move(seq.locs));
    }

    std::unique_ptr<BlockStmt> DevilParseDriver::WrapInBlock(std::unique_ptr<Stmt> stmt,const location_type &loc)
    {
        if(auto block=dynamic_cast<BlockStmt*>(stmt.get()))
        {
            stmt.release();
            return std::unique_ptr<BlockStmt>(block);
        }
        StmtSeq seq;
        seq.Push(std::move(stmt),MakeLoc(loc));
        return MakeBlock(std::move(seq));
    }

    std::unique_ptr<Stmt> DevilParseDriver::MakeVarDecl(const location_type &loc,const TypeSpec &type,const std::string &name,std::unique_ptr<Expr> init)
    {
        TypeRef resolved=ResolveType(type,loc);
        // F1：裸花括号批量初始化依声明类型转成容器构造表达式。转换失败时 ConvertBraceInit
        // 已记录错误（has_error 会中止编译），此处退化为无初始化以保证 AST 结构完整。
        if(auto *bi=dynamic_cast<BraceInitExpr*>(init.get()))
            init=ConvertBraceInit(loc,type,*bi);
        return std::make_unique<VarDeclStmt>(resolved,name,std::move(init));
    }

    std::unique_ptr<Stmt> DevilParseDriver::MakeForVarDecl(const location_type &loc,const TypeSpec &type,const std::string &name,std::unique_ptr<Expr> init)
    {
        return MakeVarDecl(loc,type,name,std::move(init));
    }

    std::unique_ptr<Stmt> DevilParseDriver::MakeStmtFromExpr(const location_type &,std::unique_ptr<Expr> expr)
    {
        // 顶层赋值表达式转为 AssignStmt（与 VM 的局部变量赋值语义一致）
        if(auto assign=dynamic_cast<AssignExpr*>(expr.get()))
        {
            std::string name=assign->GetName();
            auto value=assign->ReleaseValue();
            expr.reset();
            return std::make_unique<AssignStmt>(std::move(name),std::move(value));
        }
        return std::make_unique<ExprStmt>(std::move(expr));
    }

    std::unique_ptr<Stmt> DevilParseDriver::MakeExprStmt(std::unique_ptr<Expr> expr)
    {
        return std::make_unique<ExprStmt>(std::move(expr));
    }

    std::unique_ptr<Stmt> DevilParseDriver::MakeReturnStmt(std::unique_ptr<Expr> expr)
    {
        return std::make_unique<ReturnStmt>(std::move(expr));
    }

    std::unique_ptr<Stmt> DevilParseDriver::MakeGotoStmt(const std::string &label)
    {
        return std::make_unique<GotoStmt>(label);
    }

    std::unique_ptr<Stmt> DevilParseDriver::MakeLabelStmt(const std::string &label)
    {
        return std::make_unique<LabelStmt>(label);
    }

    std::unique_ptr<Stmt> DevilParseDriver::MakeBreakStmt()
    {
        return std::make_unique<BreakStmt>();
    }

    std::unique_ptr<Stmt> DevilParseDriver::MakeContinueStmt()
    {
        return std::make_unique<ContinueStmt>();
    }

    std::unique_ptr<Stmt> DevilParseDriver::MakeIfStmt(const location_type &,std::unique_ptr<Expr> cond,std::unique_ptr<BlockStmt> then_block,std::unique_ptr<BlockStmt> else_block)
    {
        return std::make_unique<IfStmt>(std::move(cond),std::move(then_block),std::move(else_block));
    }

    std::unique_ptr<Stmt> DevilParseDriver::MakeWhileStmt(const location_type &,std::unique_ptr<Expr> cond,std::unique_ptr<BlockStmt> body)
    {
        return std::make_unique<WhileStmt>(std::move(cond),std::move(body));
    }

    std::unique_ptr<Stmt> DevilParseDriver::MakeDoWhileStmt(const location_type &,std::unique_ptr<BlockStmt> body,std::unique_ptr<Expr> cond)
    {
        return std::make_unique<DoWhileStmt>(std::move(body),std::move(cond));
    }

    std::unique_ptr<Stmt> DevilParseDriver::MakeForStmt(const location_type &,std::unique_ptr<Stmt> init,std::unique_ptr<Expr> cond,std::unique_ptr<Expr> post,std::unique_ptr<BlockStmt> body)
    {
        return std::make_unique<ForStmt>(std::move(init),std::move(cond),std::move(post),std::move(body));
    }

    std::unique_ptr<Stmt> DevilParseDriver::MakeForRangeStmt(const location_type &,std::string v1,std::string v2,std::unique_ptr<Expr> iterable,std::unique_ptr<BlockStmt> body)
    {
        return std::make_unique<ForRangeStmt>(std::move(v1),std::move(v2),std::move(iterable),std::move(body));
    }

    std::unique_ptr<Stmt> DevilParseDriver::MakeSwitchStmt(const location_type &loc,std::unique_ptr<Expr> expr,std::unique_ptr<SwitchData> data)
    {
        // 对枚举值 switch 时，警告未覆盖的枚举项
        if(auto ref=dynamic_cast<EnumValueExpr*>(expr.get()))
        {
            if(const ScriptEnum *e=module->GetScriptEnum(ref->GetEnumName()))
            {
                std::unordered_set<std::string> covered;
                for(const auto &c:data->cases)
                {
                    if(auto cr=dynamic_cast<EnumValueExpr*>(c.expr.get()))
                    {
                        if(cr->GetEnumName()==ref->GetEnumName())
                            covered.insert(cr->GetValueName());
                    }
                }
                std::string missing;
                for(const auto &kv:e->values)
                {
                    if(!covered.count(kv.first))
                    {
                        if(!missing.empty())
                            missing+=", ";
                        missing+=kv.first;
                    }
                }
                if(!missing.empty())
                    Warning(loc,"switch missing enum cases for "+ref->GetEnumName()+": "+missing);
            }
        }
        return std::make_unique<SwitchStmt>(std::move(expr),std::move(data->cases),std::move(data->default_block));
    }

    // ── 表达式 ────────────────────────────────────────────────────────

    std::unique_ptr<Expr> DevilParseDriver::MakeBinary(const location_type &,TokenType op,std::unique_ptr<Expr> left,std::unique_ptr<Expr> right)
    {
        return std::make_unique<BinaryExpr>(op,std::move(left),std::move(right));
    }

    std::unique_ptr<Expr> DevilParseDriver::MakeUnary(const location_type &,TokenType op,std::unique_ptr<Expr> expr)
    {
        return std::make_unique<UnaryExpr>(op,std::move(expr));
    }

    std::unique_ptr<Expr> DevilParseDriver::MakeAssignExpr(const location_type &,const std::string &name,std::unique_ptr<Expr> value)
    {
        return std::make_unique<AssignExpr>(name,std::move(value));
    }

    std::unique_ptr<Expr> DevilParseDriver::MakeCastExpr(const location_type &loc,const TypeSpec &type,std::unique_ptr<Expr> value)
    {
        TypeRef resolved=ResolveType(type,loc);
        if(resolved.IsStruct())
        {
            Error(loc,"cannot cast to struct type: "+type.name);
            return nullptr;
        }
        return std::make_unique<CastExpr>(resolved,std::move(value));
    }

    std::unique_ptr<Expr> DevilParseDriver::MakeCallExpr(const location_type &loc,const std::string &name,std::vector<std::unique_ptr<Expr>> args)
    {
        // C3：允许单点 `base.method`（容器方法调用，发射期脱糖为容器 opcode）。
        // 多点（a.b.c）或空 base/method 仍非法；普通函数名不含点。
        const auto dot=name.find('.');
        if(dot!=std::string::npos)
        {
            if(dot==0 || dot+1>=name.size() || name.find('.',dot+1)!=std::string::npos)
            {
                Error(loc,"invalid function name: "+name);
                return nullptr;
            }
        }
        return std::make_unique<CallExpr>(name,std::move(args));
    }

    std::unique_ptr<Expr> DevilParseDriver::MakeEnumRefExpr(const location_type &loc,const std::string &enum_name,const std::string &value_name)
    {
        const ScriptEnum *e=module->GetScriptEnum(enum_name);
        if(e)
        {
            auto it=e->values.find(value_name);
            if(it==e->values.end())
            {
                Error(loc,"unknown enum value: "+enum_name+"."+value_name);
                return nullptr;
            }
            return std::make_unique<EnumValueExpr>(enum_name,value_name,it->second);   // 本地命中：解析期定值
        }
        //X5：本文件未见该枚举 → 待解析占位（包前缀留空=本包），链接期对合并后的包枚举表定值。
        //由此支持同包跨文件裸 E.A；真未知枚举/成员在链接期受控诊断（unresolved enum / unknown enum member）。
        return std::make_unique<EnumValueExpr>(enum_name,value_name,AstValue::MakeVoid());
    }

    std::unique_ptr<Expr> DevilParseDriver::MakePathExpr(const location_type &loc,const std::string &path)
    {
        auto pos=path.find('.');
        if(pos==std::string::npos)
        {
            if(module->GetScriptEnum(path))
            {
                Error(loc,"enum name must be used as Enum.member: "+path);
                return nullptr;
            }
            return MakeIdentifierExpr(path);
        }
        if(path.find('.',pos+1)!=std::string::npos)
        {
            Error(loc,"invalid name path: "+path);
            return nullptr;
        }
        const std::string base=path.substr(0,pos);
        const std::string member=path.substr(pos+1);
        if(module->GetScriptEnum(base))
            return MakeEnumRefExpr(loc,base,member);   // 解析期已知枚举：定值
        // 非枚举基名：结构体字段或跨文件枚举占位，链接/构建期解析。
        return MakeMemberExpr(loc,base,member);
    }

    std::unique_ptr<Expr> DevilParseDriver::MakeMemberExpr(const location_type &,const std::string &base,const std::string &member)
    {
        return std::make_unique<MemberExpr>(base,member);
    }

    std::unique_ptr<Expr> DevilParseDriver::MakeFieldAssignExpr(const location_type &loc,const std::string &path,std::unique_ptr<Expr> value)
    {
        const auto pos=path.rfind('.');
        if(pos==std::string::npos)
        {
            Error(loc,"invalid field assignment: "+path);
            return nullptr;
        }
        const std::string base=path.substr(0,pos);
        const std::string member=path.substr(pos+1);
        if(base.find('.')!=std::string::npos)
        {
            Error(loc,"nested field assignment not supported: "+path);
            return nullptr;
        }
        return std::make_unique<FieldAssignExpr>(base,member,std::move(value));
    }

    std::unique_ptr<Expr> DevilParseDriver::MakeStructInitExpr(const location_type &loc,const std::string &name,bool aggregate,std::vector<std::unique_ptr<Expr>> args)
    {
        const int32_t id=module->GetScriptStructId(name);
        if(id<0)
        {
            Error(loc,"unknown struct type: "+name);
            return nullptr;
        }
        const ScriptStruct *s=module->GetScriptStruct(name);
        if(args.size()>s->fields.size())
        {
            Error(loc,"too many initializers for struct "+name);
            return nullptr;
        }
        return std::make_unique<StructInitExpr>(name,id,aggregate,std::move(args));
    }

    std::unique_ptr<Expr> DevilParseDriver::MakeContainerInitExpr(const location_type &loc,const TypeSpec &spec,bool aggregate,std::vector<std::unique_ptr<Expr>> args)
    {
        const TypeRef ct=ResolveType(spec,loc);
        if(!ct.IsContainer())
            return nullptr;
        if(!aggregate)
        {
            // 圆括号 sized 形式仍是 array<T>(n) 专属：map/set 的圆括号易与
            // map(k,v) 之类的误写混淆，统一要求花括号。
            if(spec.raw!=TokenType::Array)
            {
                Error(loc,"only array<T>(n) takes a size constructor; use braces for map/set initializers");
                return nullptr;
            }
            if(args.size()!=1)
            {
                Error(loc,"array<T>(n) expects exactly one size argument");
                return nullptr;
            }
        }
        else if(spec.raw==TokenType::Map&&(args.size()%2)!=0)
        {
            // 语法 map_pairs 已保证成对，此处仅防御内部误用。
            Error(loc,"map<K,V>{...} expects {key,value} pairs");
            return nullptr;
        }
        return std::make_unique<ContainerInitExpr>(ct,aggregate,std::move(args));
    }

    std::unique_ptr<Expr> DevilParseDriver::MakeBraceInit(const location_type &,std::vector<BracePair> elems)
    {
        return std::make_unique<BraceInitExpr>(std::move(elems));
    }

    std::unique_ptr<Expr> DevilParseDriver::ConvertBraceInit(const location_type &loc,const TypeSpec &spec,BraceInitExpr &bi)
    {
        const TypeRef ct=ResolveType(spec,loc);
        if(!ct.IsContainer())
        {
            Error(loc,"brace initializer is only supported for array<T>/map<K,V>/set<T> declarations");
            return nullptr;
        }
        const ContainerTypeDef *def=module?module->GetScriptContainer(ct.container_id):nullptr;
        if(!def)
        {
            Error(loc,"unknown container type for brace initializer");
            return nullptr;
        }
        std::vector<BracePair> elems=bi.TakeElems();
        std::vector<std::unique_ptr<Expr>> args;
        args.reserve(elems.size()*(def->kind==ContainerKind::Map?2:1));
        for(auto &e:elems)
        {
            if(def->kind==ContainerKind::Map)
            {
                if(!e.a||!e.b)
                {
                    Error(loc,"map<K,V> initializer requires {key,value} pairs");
                    return nullptr;
                }
                args.push_back(std::move(e.a));
                args.push_back(std::move(e.b));
            }
            else
            {
                if(e.b)
                {
                    Error(loc,std::string(def->kind==ContainerKind::Set?"set<T>":"array<T>")+
                              " initializer takes single values, not {key,value} pairs");
                    return nullptr;
                }
                args.push_back(std::move(e.a));
            }
        }
        return std::make_unique<ContainerInitExpr>(ct,true,std::move(args));
    }

    std::unique_ptr<Expr> DevilParseDriver::MakeIndexExpr(const location_type &,std::unique_ptr<Expr> base,std::unique_ptr<Expr> index)
    {
        if(!base||!index)
            return nullptr;
        return std::make_unique<IndexExpr>(std::move(base),std::move(index));
    }

    std::unique_ptr<Expr> DevilParseDriver::MakeIndexAssignExpr(const location_type &,std::unique_ptr<Expr> base,std::unique_ptr<Expr> index,std::unique_ptr<Expr> value)
    {
        if(!base||!index||!value)
            return nullptr;
        return std::make_unique<IndexAssignExpr>(std::move(base),std::move(index),std::move(value));
    }

    bool DevilParseDriver::BeginStruct(const location_type &loc,const std::string &name)
    {
        if(in_struct)
        {
            Error(loc,"nested struct declaration not allowed");
            return false;
        }
        if(module->GetScriptStruct(name) || module->GetScriptEnum(name) || module->GetScriptFunc(name))
        {
            Error(loc,"duplicate struct name: "+name);
            return false;
        }
        in_struct=true;
        struct_name=name;
        struct_builder=ScriptStruct{};
        struct_builder.is_public=(cur_visibility==DevilVisibility::Public);
        struct_builder.loc=MakeLoc(loc);
        cur_visibility=DevilVisibility::Package;
        return true;
    }

    bool DevilParseDriver::AddStructField(const location_type &loc,const TypeSpec &type,const std::string &name)
    {
        if(!in_struct)
        {
            Error(loc,"struct field outside struct declaration");
            return false;
        }
        const TypeRef t=ResolveType(type,loc);
        if(t.kind==TokenType::Void)
        {
            Error(loc,"struct field cannot have void type: "+name);
            return false;
        }
        for(const auto &f:struct_builder.fields)
        {
            if(f.name==name)
            {
                Error(loc,"duplicate struct field: "+name);
                return false;
            }
        }
        FieldDef fd;
        fd.name=name;
        fd.type=t;
        struct_builder.fields.push_back(std::move(fd));
        return !has_error;
    }

    bool DevilParseDriver::EndStruct(const location_type &loc)
    {
        if(!in_struct)
        {
            Error(loc,"struct end without begin");
            return false;
        }
        in_struct=false;
        if(struct_builder.fields.empty())
        {
            Error(loc,"struct must have at least one field: "+struct_name);
            return false;
        }
        if(module->AddScriptStruct(struct_name,std::move(struct_builder))<0)
        {
            Error(loc,"duplicate struct name: "+struct_name);
            return false;
        }
        return true;
    }

    std::unique_ptr<Stmt> DevilParseDriver::MakeStructDeclStmt()
    {
        return std::make_unique<StructDeclStmt>();
    }

    std::unique_ptr<Expr> DevilParseDriver::MakeQualifiedCallExpr(const location_type &loc,const std::string &pkg,const std::string &name,std::vector<std::unique_ptr<Expr>> args)
    {
        if(!CheckPackagePrefix(loc,pkg))
            return nullptr;
        auto e=MakeCallExpr(loc,name,std::move(args));
        if(e) static_cast<CallExpr *>(e.get())->SetPackage(pkg);
        return e;
    }

    std::unique_ptr<Expr> DevilParseDriver::MakeQualifiedEnumRefExpr(const location_type &loc,const std::string &pkg,const std::string &enum_name,const std::string &value_name)
    {
        if(!CheckPackagePrefix(loc,pkg))
            return nullptr;
        if(pkg==package_name)
            return MakeEnumRefExpr(loc,enum_name,value_name);   // 本包：解析期定值
        // 跨包枚举成员：解析期占位，链接期从目标包枚举符号解析成员值。
        auto e=std::make_unique<EnumValueExpr>(enum_name,value_name,AstValue::MakeVoid());
        e->SetPackage(pkg);
        return e;
    }

    std::unique_ptr<Expr> DevilParseDriver::MakeQualifiedIdentExpr(const location_type &loc,const std::string &pkg,const std::string &name)
    {
        if(!CheckPackagePrefix(loc,pkg))
            return nullptr;
        auto e=MakeIdentifierExpr(name);
        static_cast<IdentifierExpr *>(e.get())->SetPackage(pkg);
        return e;
    }

    std::unique_ptr<Expr> DevilParseDriver::MakeIdentifierExpr(std::string name)
    {
        return std::make_unique<IdentifierExpr>(std::move(name));
    }

    std::unique_ptr<Expr> DevilParseDriver::MakeIntLiteral(const location_type &loc,const std::string &text)
    {
        int64_t v=0;
        if(text.size()>19 || !hgl::stoi(text.c_str(),v) || v<INT32_MIN || v>INT32_MAX)
        {
            Error(loc,"integer literal out of range: "+text);
            return nullptr;
        }
        return std::make_unique<LiteralExpr>(AstValue::MakeInt((int32_t)v));
    }

    std::unique_ptr<Expr> DevilParseDriver::MakeHexLiteral(const location_type &loc,const std::string &text)
    {
        const char *p=text.c_str();
        if(p[0]=='0' && (p[1]=='x'||p[1]=='X'))
            p+=2;
        // C8：位数检查前剥离前导零（0x000000001 与 1 等值，不应按 9 位拒绝）
        while(*p=='0' && p[1]!='\0')
            ++p;
        uint64_t uv=0;
        if(strlen(p)>8 || !hgl::xtou(p,uv))
        {
            Error(loc,"hex literal out of range: "+text);
            return nullptr;
        }
        // 0xFFFFFFFF 等按 C 风格存入 int32 位模式
        return std::make_unique<LiteralExpr>(AstValue::MakeInt((int32_t)(uint32_t)uv));
    }

    std::unique_ptr<Expr> DevilParseDriver::MakeInt64Literal(const location_type &loc,const std::string &text)
    {
        std::string t=text;
        if(!t.empty() && (t.back()=='l'||t.back()=='L'))
            t.pop_back();

        // 十六进制 int64：按 C 风格存入 64 位位模式（允许 0xFFFFFFFFFFFFFFFFL → -1）
        if(t.size()>2 && t[0]=='0' && (t[1]=='x'||t[1]=='X'))
        {
            std::string h=t.substr(2);
            const size_t nz=h.find_first_not_of('0');
            h = (nz==std::string::npos) ? std::string("0") : h.substr(nz);
            uint64_t uv=0;
            if(h.size()>16 || !hgl::xtou(h.c_str(),uv))
            {
                Error(loc,"int64 hex literal out of range: "+text);
                return nullptr;
            }
            return std::make_unique<LiteralExpr>(AstValue::MakeInt64((int64_t)uv));
        }

        // 十进制 int64：去前导零后按位数与量级判定溢出（hgl::stoi 不做溢出检测）
        const size_t nz=t.find_first_not_of('0');
        const std::string d = (nz==std::string::npos) ? std::string("0") : t.substr(nz);
        int64_t v=0;
        if(d.size()>19 || (d.size()==19 && d>std::string("9223372036854775807"))
           || !hgl::stoi(d.c_str(),v) || v<0)
        {
            Error(loc,"int64 literal out of range: "+text);
            return nullptr;
        }
        return std::make_unique<LiteralExpr>(AstValue::MakeInt64(v));
    }

    std::unique_ptr<Expr> DevilParseDriver::MakeUInt64Literal(const location_type &loc,const std::string &text)
    {
        std::string t=text;
        // 后缀恒为两字符（UL/ul/LU/lu）
        if(t.size()>=2)
            t.erase(t.size()-2);

        if(t.size()>2 && t[0]=='0' && (t[1]=='x'||t[1]=='X'))
        {
            std::string h=t.substr(2);
            const size_t nz=h.find_first_not_of('0');
            h = (nz==std::string::npos) ? std::string("0") : h.substr(nz);
            uint64_t uv=0;
            if(h.size()>16 || !hgl::xtou(h.c_str(),uv))
            {
                Error(loc,"uint64 hex literal out of range: "+text);
                return nullptr;
            }
            return std::make_unique<LiteralExpr>(AstValue::MakeUInt64(uv));
        }

        const size_t nz=t.find_first_not_of('0');
        const std::string d = (nz==std::string::npos) ? std::string("0") : t.substr(nz);
        uint64_t uv=0;
        if(d.size()>20 || (d.size()==20 && d>std::string("18446744073709551615"))
           || !hgl::stou(d.c_str(),uv))
        {
            Error(loc,"uint64 literal out of range: "+text);
            return nullptr;
        }
        return std::make_unique<LiteralExpr>(AstValue::MakeUInt64(uv));
    }

    std::unique_ptr<Expr> DevilParseDriver::MakeFloatLiteral(const location_type &loc,const std::string &text)
    {
        std::string t=text;
        if(!t.empty() && (t.back()=='f'||t.back()=='F'))
            t.pop_back();
        float v=0;
        if(!hgl::etof(t.c_str(),v))
        {
            Error(loc,"invalid float literal: "+text);
            return nullptr;
        }
        return std::make_unique<LiteralExpr>(AstValue::MakeFloat(v));
    }

    std::unique_ptr<Expr> DevilParseDriver::MakeDoubleLiteral(const location_type &loc,const std::string &text)
    {
        double v=0;
        if(!hgl::etof(text.c_str(),v))
        {
            Error(loc,"invalid double literal: "+text);
            return nullptr;
        }
        return std::make_unique<LiteralExpr>(AstValue::MakeDouble(v));
    }

    std::unique_ptr<Expr> DevilParseDriver::MakeStringLiteral(std::string text)
    {
        return std::make_unique<LiteralExpr>(AstValue::MakeString(std::move(text)));
    }

    std::unique_ptr<Expr> DevilParseDriver::MakeCharLiteral(int code)
    {
        return std::make_unique<LiteralExpr>(AstValue::MakeInt(code));
    }

    std::unique_ptr<Expr> DevilParseDriver::MakeBoolLiteral(bool value)
    {
        return std::make_unique<LiteralExpr>(AstValue::MakeBool(value));
    }

    // ── 入口 ──────────────────────────────────────────────────────────

    namespace {
        using SK=DevilParser::symbol_kind::symbol_kind_type;

        // C9：类型起始 token：标量类型关键字、结构体/枚举类型名、容器关键字（嵌套泛型）
        bool DevilIsTypeStart(SK k)
        {
            switch(k)
            {
                case SK::S_KW_BOOL: case SK::S_KW_STRING:
                case SK::S_KW_INT: case SK::S_KW_UINT:
                case SK::S_KW_INT8: case SK::S_KW_UINT8:
                case SK::S_KW_INT16: case SK::S_KW_UINT16:
                case SK::S_KW_INT64: case SK::S_KW_UINT64:
                case SK::S_KW_FLOAT: case SK::S_KW_DOUBLE:
                case SK::S_KW_VOID: case SK::S_STRUCTTYPE:
                case SK::S_ENUMTYPE: case SK::S_KW_ARRAY:
                case SK::S_KW_MAP: case SK::S_KW_SET:
                    return true;
                default:
                    return false;
            }
        }

        // symbol_type 不可拷贝赋值，统一经函数返回按值移动传递
        DevilParser::symbol_type DevilNextRaw(void *yyscanner,DevilParseDriver *drv)
        {
            if(drv->pending_gt>0)
            {
                drv->pending_gt--;
                return DevilParser::make_GT(drv->TokLoc());
            }
            return devil_lex(yyscanner,drv);
        }
    }

    // C3：词法包装器。泛型闭合 `>>`/`>>>` 被 devil_lex 拆成首个 GT + pending_gt 个
    // 待补发 GT；本包装器在后续调用优先补发，使嵌套泛型 array<array<int>> 正确闭合。
    // C9：KW_ARRAY/KW_MAP/KW_SET（前瞻 `<` 触发）再预读 `<` 及其后 1 个 token 判型：
    // `<` 后紧跟类型起始 token 则保留关键字（泛型），否则降级为 IDENT，修复
    // `if (set < 3)` 类表达式误判。预读的 token 经 lex_queue 按序补发。
    DevilParser::symbol_type DevilLexWrapped(void *yyscanner,DevilParseDriver *drv)
    {
        if(!drv->lex_queue.empty())
        {
            DevilParser::symbol_type sym=std::move(drv->lex_queue.back());
            drv->lex_queue.pop_back();
            return sym;
        }
        DevilParser::symbol_type sym=DevilNextRaw(yyscanner,drv);
        SK k=sym.kind();
        if(k==SK::S_KW_ARRAY||k==SK::S_KW_MAP||k==SK::S_KW_SET)
        {
            DevilParser::symbol_type t2=DevilNextRaw(yyscanner,drv);
            bool is_type=false;
            if(t2.kind()==SK::S_LT)
            {
                DevilParser::symbol_type t3=DevilNextRaw(yyscanner,drv);
                is_type=DevilIsTypeStart(t3.kind());
                drv->lex_queue.push_back(std::move(t3));
            }
            // `<` 后非 LT（<=/<< 等）只可能是表达式位置，保持 is_type=false
            // symbol_type 不支持赋值（含移动赋值），统一按值构造后入队补发
            const char *word=(k==SK::S_KW_ARRAY)?"array":
                             (k==SK::S_KW_MAP)?"map":"set";
            DevilParser::symbol_type head=is_type
                ?std::move(sym)
                :DevilParser::make_IDENT(std::string(word),drv->TokLoc());
            drv->lex_queue.push_back(std::move(t2));
            drv->lex_queue.push_back(std::move(head));
            DevilParser::symbol_type ret=std::move(drv->lex_queue.back());
            drv->lex_queue.pop_back();
            return ret;
        }
        return sym;
    }

    bool ParseScript(Module *module,const char *source,int source_length,std::string *error_out)
    {
        if(error_out)
            error_out->clear();
        if(!module || !source)
            return false;
        if(source_length<0)
            source_length=(int)strlen(source);
        if(source_length<1)
            return false;

        DevilParseDriver drv(module);
        drv.source=source;
        drv.source_length=source_length;

        // 阶段 1：预扫描枚举名，使类型位置能识别本脚本内声明的枚举
        void *scanner=nullptr;
        if(devil_lex_init(&scanner)!=0)
            return false;
        devil__scan_bytes(source,source_length,scanner);
        drv.prescan=true;
        for(;;)
        {
            DevilParser::symbol_type sym=devil_lex(scanner,&drv);
            if(sym.kind()==DevilParser::symbol_kind::S_YYEOF)
                break;
        }
        devil_lex_destroy(scanner);

        // 阶段 2：正式解析
        drv.prescan=false;
        drv.prescan_expect_name=false;
        drv.prescan_expect_struct=false;
        drv.has_error=false;
        drv.lex_line=1;
        drv.lex_col=1;
        drv.generic_depth=0;
        drv.pending_gt=0;
        drv.lex_queue.clear();
        drv.heredoc_buf.clear();

        if(devil_lex_init(&scanner)!=0)
            return false;
        devil__scan_bytes(source,source_length,scanner);

        module->GetBytecodeModule()->SetHostModule(module);

        DevilParser parser(scanner,&drv);
        int rc=parser.parse();
        devil_lex_destroy(scanner);
        if(error_out)
            *error_out=drv.first_error;
        return rc==0 && !drv.has_error;
    }

}