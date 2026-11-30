option(CMSCRIPT_ENABLE_DEVIL "Build DevilScript backend" ON)
option(CMSCRIPT_ENABLE_WAMR "Build WAMR" OFF)

set(CMSCRIPT_SOURCES
	ScriptEmpty.cpp
)

set(CMSCRIPT_INCLUDE_DIRS
	${CMSCRIPT_ROOT_INCLUDE_PATH}
)

set(CMSCRIPT_LIBRARIES
)

if(CMSCRIPT_ENABLE_DEVIL)
	add_subdirectory(DevilVM)
	list(APPEND CMSCRIPT_SOURCES ${DEVIL_SCRIPT_SOURCES})
	list(APPEND CMSCRIPT_INCLUDE_DIRS ${DEVIL_SCRIPT_INCLUDE_DIRS})
endif()

if(CMSCRIPT_ENABLE_WAMR)
	add_subdirectory(WasmVM)
	list(APPEND CMSCRIPT_SOURCES ${WASM_VM_SOURCES})
	list(APPEND CMSCRIPT_INCLUDE_DIRS ${WASM_VM_INCLUDE_DIRS})
	list(APPEND CMSCRIPT_LIBRARIES ${WASM_VM_LIBRARIES})
endif()

add_cm_library(CMScript "CM" ${CMSCRIPT_ROOT_INCLUDE_PATH} ${CMSCRIPT_SOURCES})

# Win64 下 DevilVM 的 ml64 汇编目标（仅 MSVC x64 启用 Devil 时定义），
# 确保 MicrosoftCallX64.obj 在 CMScript 归档/链接前已生成。
if(TARGET ${DEVIL_VM_CALLX64_TARGET})
	add_dependencies(CMScript ${DEVIL_VM_CALLX64_TARGET})
endif()

if(CMSCRIPT_ENABLE_DEVIL)
	target_include_directories(CMScript PRIVATE ${DEVIL_SCRIPT_INCLUDE_DIRS})
endif()

if(CMSCRIPT_ENABLE_DEVIL AND MSVC)
	# bison 生成头文件以 __cplusplus 判定 C++11 移动语义；MSVC 默认谎报 199711L，
	# 需 /Zc:__cplusplus 报告真实标准版本，否则 variant 走拷贝路径，move-only 语义值无法编译。
	target_compile_options(CMScript PRIVATE /Zc:__cplusplus)
endif()

if(CMSCRIPT_ENABLE_WAMR)
	target_include_directories(CMScript PRIVATE ${WASM_VM_INCLUDE_DIRS})
	target_link_libraries(CMScript PRIVATE ${CMSCRIPT_LIBRARIES})
endif()

# ── 阶段11：编译器/运行时拆库（附加目标，不影响 CMScript 聚合库与 ULRE 集成）──────
# devil_vm      —— 运行时 + 字节码格式 + native ABI + 值类型；服务器仅链接它即可加载运行 .dbc。
# devil_compiler —— flex/bison 前端 + 两段式编译器 + AST→字节码发射；PUBLIC 链接 devil_vm。
# devilc        —— 命令行编译器（.ds → .dbc），只依赖 devil_compiler。
# 用原生 add_library/add_executable（不走 add_cm_library），避免安装/导出副作用。
if(CMSCRIPT_ENABLE_DEVIL)
	add_library(devil_vm STATIC ${DEVIL_VM_LIB_SOURCES})
	add_library(devil_compiler STATIC ${DEVIL_COMPILER_LIB_SOURCES})
	target_link_libraries(devil_compiler PUBLIC devil_vm)

	add_executable(devilc DevilVM/devilc.cpp)
	target_link_libraries(devilc PRIVATE devil_compiler CMCore CMPlatform CMUtil)

	foreach(devil_target devil_vm devil_compiler devilc)
		set_property(TARGET ${devil_target} PROPERTY FOLDER "CM")
		set_property(TARGET ${devil_target} PROPERTY CXX_STANDARD 20)
		target_include_directories(${devil_target} PRIVATE
			${CMSCRIPT_ROOT_INCLUDE_PATH} ${CMAKE_CURRENT_SOURCE_DIR}/DevilVM)
		if(MSVC)
			# 与 CMScript 相同：bison 生成头按 __cplusplus 判定 C++11 移动语义。
			target_compile_options(${devil_target} PRIVATE /Zc:__cplusplus)
		endif()
	endforeach()

	target_include_directories(devil_vm PUBLIC $<BUILD_INTERFACE:${CMSCRIPT_ROOT_INCLUDE_PATH}>)
	target_include_directories(devil_compiler PUBLIC $<BUILD_INTERFACE:${CMSCRIPT_ROOT_INCLUDE_PATH}>)

	# ml64 thunk 目标在 DevilVM 子目录定义，保证 MicrosoftCallX64.obj 先于 devil_vm 归档生成。
	if(TARGET ${DEVIL_VM_CALLX64_TARGET})
		add_dependencies(devil_vm ${DEVIL_VM_CALLX64_TARGET})
	endif()
endif()
