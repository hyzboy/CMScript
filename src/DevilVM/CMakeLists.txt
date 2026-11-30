set(DEVIL_VM_PUBLIC_HEADERS
	${CMSCRIPT_ROOT_INCLUDE_PATH}/hgl/devil/DevilVM.h
	${CMSCRIPT_ROOT_INCLUDE_PATH}/hgl/devil/DevilModule.h
	${CMSCRIPT_ROOT_INCLUDE_PATH}/hgl/devil/DevilContext.h
	${CMSCRIPT_ROOT_INCLUDE_PATH}/hgl/devil/DevilBytecode.h
)

set(DEVIL_VM_TOKEN_FILES
	${CMAKE_CURRENT_SOURCE_DIR}/as_tokendef.h
	${CMAKE_CURRENT_SOURCE_DIR}/as_tokenizer.h
	${CMAKE_CURRENT_SOURCE_DIR}/as_tokenizer.cpp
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

set(DEVIL_VM_PARSE_FILES
	${CMAKE_CURRENT_SOURCE_DIR}/DevilParse.h
	${CMAKE_CURRENT_SOURCE_DIR}/DevilParse.cpp
)

set(DEVIL_VM_VARIABLE_FILES
	${CMAKE_CURRENT_SOURCE_DIR}/DevilVariable.h
)

set(DEVIL_VM_CORE_FILES
)

set(DEVIL_VM_BYTECODE_FILES
	${CMAKE_CURRENT_SOURCE_DIR}/DevilBytecode.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/DevilBytecodeBuilder.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/DevilBytecodeSerialize.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/DevilBytecodeNative.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/DevilBytecodeDisasm.cpp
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
endif()

set(DEVILSCRIPT_SOURCE
	${DEVIL_VM_PUBLIC_HEADERS}
	${DEVIL_VM_TOKEN_FILES}
	${DEVIL_VM_COMMAND_FILES}
	${DEVIL_VM_AST_FILES}
	${DEVIL_VM_MODULE_FILES}
	${DEVIL_VM_CONTEXT_FILES}
	${DEVIL_VM_ENUM_FILES}
	${DEVIL_VM_FUNC_FILES}
	${DEVIL_VM_PARSE_FILES}
	${DEVIL_VM_VARIABLE_FILES}
	${DEVIL_VM_BYTECODE_FILES}
	${DEVIL_VM_CORE_FILES}
)
source_group("DevilVM\\Public" FILES ${DEVIL_VM_PUBLIC_HEADERS})
source_group("DevilVM\\Token" FILES ${DEVIL_VM_TOKEN_FILES})
source_group("DevilVM\\Command" FILES ${DEVIL_VM_COMMAND_FILES})
source_group("DevilVM\\Ast" FILES ${DEVIL_VM_AST_FILES})
source_group("DevilVM\\Module" FILES ${DEVIL_VM_MODULE_FILES})
source_group("DevilVM\\Context" FILES ${DEVIL_VM_CONTEXT_FILES})
source_group("DevilVM\\Enum" FILES ${DEVIL_VM_ENUM_FILES})
source_group("DevilVM\\Func" FILES ${DEVIL_VM_FUNC_FILES})
source_group("DevilVM\\Parse" FILES ${DEVIL_VM_PARSE_FILES})
source_group("DevilVM\\Variable" FILES ${DEVIL_VM_VARIABLE_FILES})
source_group("DevilVM\\Bytecode" FILES ${DEVIL_VM_BYTECODE_FILES})
source_group("DevilVM\\Core" FILES ${DEVIL_VM_CORE_FILES})

set(DEVIL_SCRIPT_SOURCES ${DEVILSCRIPT_SOURCE})
set(DEVIL_SCRIPT_INCLUDE_DIRS ${CMSCRIPT_ROOT_INCLUDE_PATH})

set(DEVIL_SCRIPT_SOURCES ${DEVIL_SCRIPT_SOURCES} PARENT_SCOPE)
set(DEVIL_SCRIPT_INCLUDE_DIRS ${DEVIL_SCRIPT_INCLUDE_DIRS} PARENT_SCOPE)
