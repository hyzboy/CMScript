set(DEVIL_VM_PUBLIC_HEADERS
	${CMSCRIPT_ROOT_INCLUDE_PATH}/hgl/devil/DevilVM.h
	${CMSCRIPT_ROOT_INCLUDE_PATH}/hgl/devil/DevilModule.h
	${CMSCRIPT_ROOT_INCLUDE_PATH}/hgl/devil/DevilContext.h
	${CMSCRIPT_ROOT_INCLUDE_PATH}/hgl/devil/DevilBytecode.h
	${CMSCRIPT_ROOT_INCLUDE_PATH}/hgl/devil/DevilStruct.h
	${CMSCRIPT_ROOT_INCLUDE_PATH}/hgl/devil/DevilSourceLocation.h
	${CMSCRIPT_ROOT_INCLUDE_PATH}/hgl/devil/DevilCompiler.h
	${CMSCRIPT_ROOT_INCLUDE_PATH}/hgl/devil/DevilRuntime.h
)

set(DEVIL_VM_TOKEN_FILES
	${CMAKE_CURRENT_SOURCE_DIR}/DevilToken.cpp
)

set(DEVIL_VM_COMMAND_FILES
	${CMAKE_CURRENT_SOURCE_DIR}/DevilCommand.h
	${CMAKE_CURRENT_SOURCE_DIR}/DevilCommand.cpp
)

set(DEVIL_VM_AST_FILES
	${CMAKE_CURRENT_SOURCE_DIR}/DevilAst.h
	${CMAKE_CURRENT_SOURCE_DIR}/DevilAst.cpp
)

set(DEVIL_VM_MODULE_FILES
	${CMAKE_CURRENT_SOURCE_DIR}/DevilModule.cpp
)

# Module 的编译器侧成员（AddScript/BuildBytecode，依赖前端与 BytecodeBuilder）
set(DEVIL_VM_MODULE_COMPILE_FILES
	${CMAKE_CURRENT_SOURCE_DIR}/DevilModuleCompile.cpp
)

set(DEVIL_VM_CONTEXT_FILES
	${CMAKE_CURRENT_SOURCE_DIR}/DevilContext.cpp
)

set(DEVIL_VM_ENUM_FILES
	${CMAKE_CURRENT_SOURCE_DIR}/DevilEnum.h
)

set(DEVIL_VM_FUNC_FILES
	${CMAKE_CURRENT_SOURCE_DIR}/DevilFunc.h
	${CMAKE_CURRENT_SOURCE_DIR}/DevilFunc.cpp
)

set(DEVIL_VM_VARIABLE_FILES
	${CMAKE_CURRENT_SOURCE_DIR}/DevilVariable.h
)

set(DEVIL_VM_COMPILER_FILES
	${CMAKE_CURRENT_SOURCE_DIR}/DevilCompiler.cpp
)

set(DEVIL_VM_RUNTIME_FILES
	${CMAKE_CURRENT_SOURCE_DIR}/DevilRuntime.cpp
)

set(DEVIL_VM_CORE_FILES
)

# ── flex/bison 前端 ─────────────────────────────────────────────────────
# generated/ 内为 bison 3.8 / flex 2.6.4 预生成并已提交的产物，
# Linux/BSD（GCC/Clang）无需安装 flex/bison 即可直接编译。
# 修改 DevilParser.y / DevilLexer.l 后需重新生成：配置时加 -DDEVIL_REGEN_PARSER=ON。
# Windows 使用 winflexbison 子模块中的工具（需先构建），其它平台使用系统 bison(>=3.8)/flex。
option(DEVIL_REGEN_PARSER "Regenerate DevilParser/DevilLexer from .y/.l (requires bison>=3.8 and flex)" OFF)

set(DEVIL_VM_FRONTEND_FILES
	${CMAKE_CURRENT_SOURCE_DIR}/DevilSemantics.h
	${CMAKE_CURRENT_SOURCE_DIR}/DevilFrontend.h
	${CMAKE_CURRENT_SOURCE_DIR}/DevilFrontend.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/DevilParser.y
	${CMAKE_CURRENT_SOURCE_DIR}/DevilLexer.l
	${CMAKE_CURRENT_SOURCE_DIR}/generated/DevilParser.hpp
	${CMAKE_CURRENT_SOURCE_DIR}/generated/DevilParser.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/generated/DevilLexer.h
	${CMAKE_CURRENT_SOURCE_DIR}/generated/DevilLexer.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/generated/location.hh
)

if(DEVIL_REGEN_PARSER)
	if(WIN32)
		set(DEVIL_BISON_EXECUTABLE ${CMAKE_CURRENT_SOURCE_DIR}/winflexbison/bin/Release/win_bison.exe)
		set(DEVIL_FLEX_EXECUTABLE ${CMAKE_CURRENT_SOURCE_DIR}/winflexbison/bin/Release/win_flex.exe)
		if(NOT EXISTS ${DEVIL_BISON_EXECUTABLE} OR NOT EXISTS ${DEVIL_FLEX_EXECUTABLE})
			message(FATAL_ERROR "DEVIL_REGEN_PARSER=ON 需要 winflexbison 子模块工具，请先构建 winflexbison（bin/Release/win_bison.exe、win_flex.exe）")
		endif()
	else()
		find_package(BISON 3.8 REQUIRED)
		find_package(FLEX REQUIRED)
		set(DEVIL_BISON_EXECUTABLE ${BISON_EXECUTABLE})
		set(DEVIL_FLEX_EXECUTABLE ${FLEX_EXECUTABLE})
	endif()

	add_custom_command(
		OUTPUT
			${CMAKE_CURRENT_SOURCE_DIR}/generated/DevilParser.cpp
			${CMAKE_CURRENT_SOURCE_DIR}/generated/DevilParser.hpp
			${CMAKE_CURRENT_SOURCE_DIR}/generated/location.hh
		COMMAND ${DEVIL_BISON_EXECUTABLE} --defines=generated/DevilParser.hpp -o generated/DevilParser.cpp DevilParser.y
		WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
		DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/DevilParser.y
		COMMENT "Generating DevilParser with bison"
		VERBATIM
	)
	add_custom_command(
		OUTPUT
			${CMAKE_CURRENT_SOURCE_DIR}/generated/DevilLexer.cpp
			${CMAKE_CURRENT_SOURCE_DIR}/generated/DevilLexer.h
		COMMAND ${DEVIL_FLEX_EXECUTABLE} --header-file=generated/DevilLexer.h -o generated/DevilLexer.cpp DevilLexer.l
		WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
		DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/DevilLexer.l
		COMMENT "Generating DevilLexer with flex"
		VERBATIM
	)
endif()

# 字节码文件拆两组：VM 侧（执行/序列化/native ABI/反汇编）与编译器侧（AST→字节码发射）
set(DEVIL_VM_BYTECODE_VM_FILES
	${CMAKE_CURRENT_SOURCE_DIR}/DevilSemantics.h
	${CMAKE_CURRENT_SOURCE_DIR}/DevilFastPath.h
	${CMAKE_CURRENT_SOURCE_DIR}/DevilStruct.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/DevilBytecode.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/DevilBytecodeSerialize.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/DevilBytecodeNative.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/DevilBytecodeDisasm.cpp
)

set(DEVIL_VM_BYTECODE_BUILDER_FILES
	${CMAKE_CURRENT_SOURCE_DIR}/DevilBytecodeBuilder.cpp
)

set(DEVIL_VM_BYTECODE_FILES
	${DEVIL_VM_BYTECODE_VM_FILES}
	${DEVIL_VM_BYTECODE_BUILDER_FILES}
)

if(MSVC AND CMAKE_SIZEOF_VOID_P EQUAL 8)
	# 自动汇编 Win64 原生调用 thunk（MicrosoftCallX64.asm），无需再手动运行 callx64.cmd。
	# enable_language(ASM_MASM) 让 CMake 从 MSVC 工具链自动定位 ml64.exe（CMAKE_ASM_MASM_COMPILER），
	# 解决“找不到 ml64”的问题；随后用 add_custom_command 直接调用 ml64 生成 .obj 并随 CMScript 链接。
	# 这里不把 .asm 直接当作源文件交给 VS 生成器的 MASM 任务：VS2026 的 masm.targets 生成的临时
	# 命令带 UTF-8 BOM，会使 'ml64.exe' 无法识别；直接调用 ml64 可绕开该缺陷，且 Ninja 等生成器同样适用。
	enable_language(ASM_MASM)
	set(DEVIL_VM_CALLX64_ASM ${CMAKE_CURRENT_SOURCE_DIR}/MicrosoftCallX64.asm)
	set(DEVIL_VM_CALLX64_OBJ ${CMAKE_CURRENT_BINARY_DIR}/MicrosoftCallX64.obj)
	# MASM 只接受反斜杠原生路径，需把 CMake 的正斜杠路径转换过来。
	file(TO_NATIVE_PATH "${DEVIL_VM_CALLX64_ASM}" DEVIL_VM_CALLX64_ASM_NATIVE)
	file(TO_NATIVE_PATH "${DEVIL_VM_CALLX64_OBJ}" DEVIL_VM_CALLX64_OBJ_NATIVE)
	add_custom_command(
		OUTPUT ${DEVIL_VM_CALLX64_OBJ}
		COMMAND ${CMAKE_ASM_MASM_COMPILER} /c /nologo /Zi
			/Fo${DEVIL_VM_CALLX64_OBJ_NATIVE} /Ta${DEVIL_VM_CALLX64_ASM_NATIVE}
		DEPENDS ${DEVIL_VM_CALLX64_ASM}
		COMMENT "Assembling MicrosoftCallX64.asm with ml64"
		VERBATIM
	)
	# 自定义命令是目录级作用域，而 CMScript 目标在父目录创建，
	# 故用一个自定义目标承载该 .obj，再由父目录 add_dependencies 保证链接前已生成。
	add_custom_target(DevilCallX64 DEPENDS ${DEVIL_VM_CALLX64_OBJ})
	set(DEVIL_VM_CALLX64_TARGET DevilCallX64 PARENT_SCOPE)
	list(APPEND DEVIL_VM_CORE_FILES ${DEVIL_VM_CALLX64_OBJ})
elseif(NOT WIN32 AND CMAKE_SIZEOF_VOID_P EQUAL 8 AND (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang"))
	# Linux/Unix x64（SysV AMD64 ABI）原生调用 thunk：GccCallX64.cpp 内联汇编，
	# 与 Windows 的 MicrosoftCallX64.asm 平台互斥，严禁跨平台混用（见文件头平台边界注释）。
	# 内联汇编随 .cpp 编译，无需 enable_language(ASM)。待 Linux/CI 验证。
	list(APPEND DEVIL_VM_CORE_FILES ${CMAKE_CURRENT_SOURCE_DIR}/GccCallX64.cpp)
endif()

set(DEVILSCRIPT_SOURCE
	${DEVIL_VM_PUBLIC_HEADERS}
	${DEVIL_VM_TOKEN_FILES}
	${DEVIL_VM_COMMAND_FILES}
	${DEVIL_VM_AST_FILES}
	${DEVIL_VM_MODULE_FILES}
	${DEVIL_VM_MODULE_COMPILE_FILES}
	${DEVIL_VM_CONTEXT_FILES}
	${DEVIL_VM_ENUM_FILES}
	${DEVIL_VM_FUNC_FILES}
	${DEVIL_VM_FRONTEND_FILES}
	${DEVIL_VM_VARIABLE_FILES}
	${DEVIL_VM_BYTECODE_FILES}
	${DEVIL_VM_COMPILER_FILES}
	${DEVIL_VM_RUNTIME_FILES}
	${DEVIL_VM_CORE_FILES}
)
source_group("DevilVM\\Public" FILES ${DEVIL_VM_PUBLIC_HEADERS})
source_group("DevilVM\\Token" FILES ${DEVIL_VM_TOKEN_FILES})
source_group("DevilVM\\Command" FILES ${DEVIL_VM_COMMAND_FILES})
source_group("DevilVM\\Ast" FILES ${DEVIL_VM_AST_FILES})
source_group("DevilVM\\Module" FILES ${DEVIL_VM_MODULE_FILES} ${DEVIL_VM_MODULE_COMPILE_FILES})
source_group("DevilVM\\Context" FILES ${DEVIL_VM_CONTEXT_FILES})
source_group("DevilVM\\Enum" FILES ${DEVIL_VM_ENUM_FILES})
source_group("DevilVM\\Func" FILES ${DEVIL_VM_FUNC_FILES})
source_group("DevilVM\\Frontend" FILES ${DEVIL_VM_FRONTEND_FILES})
source_group("DevilVM\\Variable" FILES ${DEVIL_VM_VARIABLE_FILES})
source_group("DevilVM\\Bytecode" FILES ${DEVIL_VM_BYTECODE_FILES})
source_group("DevilVM\\Compiler" FILES ${DEVIL_VM_COMPILER_FILES})
source_group("DevilVM\\Runtime" FILES ${DEVIL_VM_RUNTIME_FILES})
source_group("DevilVM\\Core" FILES ${DEVIL_VM_CORE_FILES})

set(DEVIL_SCRIPT_SOURCES ${DEVILSCRIPT_SOURCE})
set(DEVIL_SCRIPT_INCLUDE_DIRS ${CMSCRIPT_ROOT_INCLUDE_PATH} ${CMAKE_CURRENT_SOURCE_DIR})

# ── 阶段11 拆库源分区（附加目标 devil_vm / devil_compiler 在 src/CMakeLists.txt 定义）──
# devil_vm：运行时 + 字节码格式 + native ABI + 值类型；不含前端/编译器/发射器。
set(DEVIL_VM_LIB_SOURCES
	${DEVIL_VM_TOKEN_FILES}
	${DEVIL_VM_COMMAND_FILES}
	${DEVIL_VM_AST_FILES}
	${DEVIL_VM_MODULE_FILES}
	${DEVIL_VM_CONTEXT_FILES}
	${DEVIL_VM_FUNC_FILES}
	${DEVIL_VM_BYTECODE_VM_FILES}
	${DEVIL_VM_RUNTIME_FILES}
	${DEVIL_VM_CORE_FILES}
)

# devil_compiler：flex/bison 前端 + 两段式编译器 + AST→字节码发射 + Module 编译侧成员。
set(DEVIL_COMPILER_LIB_SOURCES
	${DEVIL_VM_FRONTEND_FILES}
	${DEVIL_VM_COMPILER_FILES}
	${DEVIL_VM_MODULE_COMPILE_FILES}
	${DEVIL_VM_BYTECODE_BUILDER_FILES}
)

set(DEVIL_SCRIPT_SOURCES ${DEVIL_SCRIPT_SOURCES} PARENT_SCOPE)
set(DEVIL_SCRIPT_INCLUDE_DIRS ${DEVIL_SCRIPT_INCLUDE_DIRS} PARENT_SCOPE)
set(DEVIL_VM_LIB_SOURCES ${DEVIL_VM_LIB_SOURCES} PARENT_SCOPE)
set(DEVIL_COMPILER_LIB_SOURCES ${DEVIL_COMPILER_LIB_SOURCES} PARENT_SCOPE)
