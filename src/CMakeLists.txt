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
