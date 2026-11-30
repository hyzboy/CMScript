cmake_minimum_required(VERSION 3.20)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# WASM VM Public Headers
set(WASM_VM_PUBLIC_HEADERS
    ${CMSCRIPT_ROOT_INCLUDE_PATH}/hgl/wasm/VM.h
    ${CMSCRIPT_ROOT_INCLUDE_PATH}/hgl/wasm/WasmVM.h
    ${CMSCRIPT_ROOT_INCLUDE_PATH}/hgl/wasm/WasmModule.h
    ${CMSCRIPT_ROOT_INCLUDE_PATH}/hgl/wasm/WasmContext.h
)

# WASM VM Core Files
set(WASM_VM_CORE_FILES
    ${CMAKE_CURRENT_SOURCE_DIR}/WasmVM.cpp
)

set(WASM_VM_SOURCES ${WASM_VM_PUBLIC_HEADERS} ${WASM_VM_CORE_FILES})
set(WASM_VM_INCLUDE_DIRS ${CMSCRIPT_ROOT_INCLUDE_PATH})
set(WASM_VM_LIBRARIES "")

# WAMR Backend
message(STATUS "Building with WAMR backend")

# 核心配置
set(WAMR_BUILD_INTERP 1)           # 解释器模式（必须）
set(WAMR_BUILD_FAST_INTERP 1)      # 快速解释器（性能优化）
set(WAMR_BUILD_AOT 0)              # 关闭 AOT（游戏脚本不需要）
set(WAMR_BUILD_JIT 0)              # 关闭 JIT
set(WAMR_BUILD_LIBC_BUILTIN 1)     # 内置 libc（基本函数：malloc、memcpy等）
set(WAMR_BUILD_LIBC_WASI 0)        # 关闭 WASI（不需要文件/网络系统调用）

# 可选特性
set(WAMR_BUILD_SIMD 1)             # 启用 SIMD（向量运算，适合游戏计算）
set(WAMR_BUILD_REF_TYPES 1)        # 引用类型
set(WAMR_BUILD_MULTI_MODULE 0)     # 单模块模式（游戏脚本通常单文件）
set(WAMR_BUILD_LIB_PTHREAD 0)
set(WAMR_BUILD_MINI_LOADER 0)

# Add WAMR as subdirectory
set(WAMR_ROOT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/wasm-micro-runtime)

# Set WAMR platform based on system
if(WIN32)
    set(WAMR_BUILD_PLATFORM "windows")
elseif(APPLE)
    set(WAMR_BUILD_PLATFORM "darwin")
else()
    set(WAMR_BUILD_PLATFORM "linux")
endif()

set(WAMR_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/WAMRModule.h
    ${CMAKE_CURRENT_SOURCE_DIR}/WAMRModule.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/WAMRContext.h
    ${CMAKE_CURRENT_SOURCE_DIR}/WAMRContext.cpp
)

list(APPEND WASM_VM_SOURCES ${WAMR_SOURCES})
list(APPEND WASM_VM_LIBRARIES vmlib)

# Source groups for IDE
source_group("WasmVM\\Public" FILES ${WASM_VM_PUBLIC_HEADERS})
source_group("WasmVM\\Core" FILES ${WASM_VM_CORE_FILES})
source_group("WasmVM\\WAMR" FILES ${WAMR_SOURCES})

# 让 wasm-micro-runtime 子目录中创建的 vmlib 目标能看到本目录设置的 GENERATED 源属性
set(CMAKE_POLICY_DEFAULT_CMP0118 NEW)
add_subdirectory(wasm-micro-runtime)

# x64 MSVC 下 vmlib 会把 invokeNative_em64*.asm 作为 ASM_MASM 源文件交给生成器，
# 而 VS2026 的 masm.targets 生成的临时命令带 UTF-8 BOM，导致 'ml64.exe' 无法识别。
# 与 DevilVM 相同：把 .asm 从 vmlib 源列表摘除，改为自定义命令直接调用 ml64 汇编成 .obj
# （ml64 路径由 enable_language(ASM_MASM) 从 MSVC 工具链自动定位）。
if(MSVC AND CMAKE_SIZEOF_VOID_P EQUAL 8 AND TARGET vmlib)
	enable_language(ASM_MASM)
	get_target_property(_vmlib_sources vmlib SOURCES)
	set(_vmlib_asm_files "")
	foreach(_src IN LISTS _vmlib_sources)
		if(_src MATCHES "\\.asm$")
			list(APPEND _vmlib_asm_files "${_src}")
		endif()
	endforeach()
	if(_vmlib_asm_files)
		list(FILTER _vmlib_sources EXCLUDE REGEX "\\.asm$")
		set_target_properties(vmlib PROPERTIES SOURCES "${_vmlib_sources}")
		set(_vmlib_asm_objs "")
		foreach(_asm IN LISTS _vmlib_asm_files)
			get_filename_component(_asm_name "${_asm}" NAME_WE)
			set(_asm_obj "${CMAKE_CURRENT_BINARY_DIR}/vmlib_asm/${_asm_name}.obj")
			# MASM 只接受反斜杠原生路径
			file(TO_NATIVE_PATH "${_asm}" _asm_native)
			file(TO_NATIVE_PATH "${_asm_obj}" _asm_obj_native)
			add_custom_command(
				OUTPUT ${_asm_obj}
				COMMAND ${CMAKE_COMMAND} -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/vmlib_asm"
				COMMAND ${CMAKE_ASM_MASM_COMPILER} /c /nologo /Zi /Fo${_asm_obj_native} /Ta${_asm_native}
				DEPENDS ${_asm}
				COMMENT "Assembling ${_asm_name}.asm with ml64"
				VERBATIM
			)
			list(APPEND _vmlib_asm_objs ${_asm_obj})
		endforeach()
		# 跨目录使用生成器：显式标记为已生成，并用自定义目标保证构建顺序
		# （CMP0118 默认值已在 add_subdirectory 前设为 NEW）
		set_source_files_properties(${_vmlib_asm_objs} PROPERTIES GENERATED TRUE)
		add_custom_target(WAMRVmlibAsm DEPENDS ${_vmlib_asm_objs})
		add_dependencies(vmlib WAMRVmlibAsm)
		target_sources(vmlib PRIVATE ${_vmlib_asm_objs})
	endif()
endif()

# Build a standalone static library target for the WASM VM implementation
add_library(wasmvm STATIC ${WASM_VM_SOURCES})
target_include_directories(wasmvm PUBLIC ${WASM_VM_INCLUDE_DIRS})
target_link_libraries(wasmvm PUBLIC ${WASM_VM_LIBRARIES})
set_target_properties(wasmvm PROPERTIES
    OUTPUT_NAME "WasmVM"
    ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib
)
# Namespaced alias for downstream use
add_library(CMScript::WasmVM ALIAS wasmvm)

# Export variables
set(WASM_VM_SOURCES ${WASM_VM_SOURCES} PARENT_SCOPE)
set(WASM_VM_INCLUDE_DIRS ${WASM_VM_INCLUDE_DIRS} PARENT_SCOPE)
set(WASM_VM_LIBRARIES ${WASM_VM_LIBRARIES} PARENT_SCOPE)
