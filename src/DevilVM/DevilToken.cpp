#include <hgl/devil/DevilToken.h>
#include <string>
#include <unordered_map>

namespace hgl::devil
{
    const char *GetTokenName(TokenType type)
    {
        switch(type)
        {
            case TokenType::Plus:               return "+";
            case TokenType::Minus:              return "-";
            case TokenType::Star:               return "*";
            case TokenType::Slash:              return "/";
            case TokenType::Percent:            return "%";
            case TokenType::Assignment:         return "=";
            case TokenType::Dot:                return ".";
            case TokenType::AddAssign:          return "+=";
            case TokenType::SubAssign:          return "-=";
            case TokenType::MulAssign:          return "*=";
            case TokenType::DivAssign:          return "/=";
            case TokenType::ModAssign:          return "%=";
            case TokenType::OrAssign:           return "|=";
            case TokenType::AndAssign:          return "&=";
            case TokenType::XorAssign:          return "^=";
            case TokenType::ShiftLeftAssign:    return "<<=";
            case TokenType::ShiftRightLAssign:  return ">>=";
            case TokenType::ShiftRightAAssign:  return ">>>=";
            case TokenType::BitOr:              return "|";
            case TokenType::BitNot:             return "~";
            case TokenType::BitXor:             return "^";
            case TokenType::BitShiftLeft:       return "<<";
            case TokenType::BitShiftRight:      return ">>";
            case TokenType::BitShiftRightArith: return ">>>";
            case TokenType::EndStatement:       return ";";
            case TokenType::ListSeparator:      return ",";
            case TokenType::StartStatementBlock:return "{";
            case TokenType::EndStatementBlock:  return "}";
            case TokenType::OpenParanthesis:    return "(";
            case TokenType::CloseParanthesis:   return ")";
            case TokenType::OpenBracket:        return "[";
            case TokenType::CloseBracket:       return "]";
            case TokenType::Question:           return "?";
            case TokenType::Scope:              return "::";
            case TokenType::Colon:              return ":";
            case TokenType::Equal:              return "==";
            case TokenType::NotEqual:           return "!=";
            case TokenType::LessThan:           return "<";
            case TokenType::GreaterThan:        return ">";
            case TokenType::LessThanOrEqual:    return "<=";
            case TokenType::GreaterThanOrEqual: return ">=";
            case TokenType::Inc:                return "++";
            case TokenType::Dec:                return "--";
            case TokenType::Amp:                return "&";
            case TokenType::Not:                return "!";
            case TokenType::Or:                 return "||";
            case TokenType::And:                return "&&";
            case TokenType::Xor:                return "^^";
            case TokenType::Handle:             return "@";
            case TokenType::Bool:               return "bool";
            case TokenType::Break:              return "break";
            case TokenType::Cast:               return "cast";
            case TokenType::Const:              return "const";
            case TokenType::Continue:           return "continue";
            case TokenType::Do:                 return "do";
            case TokenType::Double:             return "double";
            case TokenType::Else:               return "else";
            case TokenType::False:              return "false";
            case TokenType::Float:              return "float";
            case TokenType::For:                return "for";
            case TokenType::Goto:               return "goto";
            case TokenType::If:                 return "if";
            case TokenType::Enum:               return "enum";
            case TokenType::Func:               return "func";
            case TokenType::String:             return "string";
            case TokenType::Int:                return "int";
            case TokenType::Int8:               return "int8";
            case TokenType::Int16:              return "int16";
            case TokenType::Int64:              return "int64";
            case TokenType::UInt:               return "uint";
            case TokenType::UInt8:              return "uint8";
            case TokenType::UInt16:             return "uint16";
            case TokenType::UInt64:             return "uint64";
            case TokenType::Return:             return "return";
            case TokenType::True:               return "true";
            case TokenType::Void:               return "void";
            case TokenType::While:              return "while";
            case TokenType::Switch:             return "switch";
            case TokenType::Case:               return "case";
            case TokenType::Default:            return "default";
            case TokenType::Class:              return "class";
            case TokenType::Struct:             return "struct";
            case TokenType::Array:              return "array";
            case TokenType::Map:                return "map";
            case TokenType::Set:                return "set";
            default:                            return nullptr;
        }//switch
    }

    bool ParseTypeAndName(const char *intro,TokenType &type,std::string &name)
    {
        type=TokenType::UnrecognizedToken;
        name.clear();
        if(!intro)
            return false;

        auto skip_ws=[](const char *p){
            while(*p==' '||*p=='\t'||*p=='\r'||*p=='\n')
                ++p;
            return p;
        };
        auto read_word=[](const char *p,std::string &out){
            const char *start=p;
            while(*p && *p!=' ' && *p!='\t' && *p!='\r' && *p!='\n')
                ++p;
            out.assign(start,(size_t)(p-start));
            return p;
        };

        std::string first;
        const char *p=skip_ws(intro);
        p=read_word(p,first);
        p=skip_ws(p);
        read_word(p,name);
        if(first.empty() || name.empty())
            return false;

        static const std::unordered_map<std::string,TokenType> types=
        {
            {"bool",    TokenType::Bool},
            {"string",  TokenType::String},
            {"int",     TokenType::Int},
            {"uint",    TokenType::UInt},
            {"int8",    TokenType::Int8},
            {"uint8",   TokenType::UInt8},
            {"int16",   TokenType::Int16},
            {"uint16",  TokenType::UInt16},
            {"int32",   TokenType::Int},
            {"uint32",  TokenType::UInt},
            {"int64",   TokenType::Int64},
            {"uint64",  TokenType::UInt64},
            {"float",   TokenType::Float},
            {"double",  TokenType::Double},
            {"void",    TokenType::Void},
        };
        auto it=types.find(first);
        if(it==types.end())
            return false;
        type=it->second;
        return true;
    }
}//namespace hgl::devil