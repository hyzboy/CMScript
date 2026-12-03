cmake_minimum_required(VERSION 3.28)

macro(cm_example_project sub_folder project_name)
    cm_example_project_base(
        PROJECT_NAME ${project_name}
        FOLDER_PATH "Examples/CMScript/${sub_folder}"
        SOURCES ${ARGN}
        PRIVATE_LIBRARIES   CMScript
                            CMCore
                            CMPlatform
                            CMUtil
    )
    # Set C++20 standard for all CMScript examples
    set_property(TARGET ${project_name} PROPERTY CXX_STANDARD 20)
endmacro()

cm_example_project("" DevilVM_Hello hello_devilvm.cpp)
cm_example_project("" DevilVM_Goto goto_devilvm.cpp)
cm_example_project("" DevilVM_Struct struct_devilvm.cpp)
cm_example_project("" DevilVM_Array array_devilvm.cpp)
cm_example_project("" DevilVM_Map map_devilvm.cpp)
cm_example_project("" DevilVM_Set set_devilvm.cpp)
cm_example_project("" DevilVM_Foreach foreach_devilvm.cpp)
cm_example_project("" DevilSyntaxTests DevilSyntaxTests.cpp)
cm_example_project("" DevilBytecodeTests DevilBytecodeTests.cpp)
cm_example_project("" DevilBlobTests DevilBlobTests.cpp)
cm_example_project("" DevilParserTests DevilParserTests.cpp)
cm_example_project("" DevilCompilerTests DevilCompilerTests.cpp)

# 测试/样例脚本已迁出至 ../tests/ds/（t02/t03 起），exe 经 DEVIL_DS_DIR 编译期定位、复用 DevilTestKit 加载。
foreach(t DevilSyntaxTests DevilParserTests DevilBytecodeTests DevilBlobTests DevilCompilerTests
        DevilVM_Hello DevilVM_Goto DevilVM_Struct DevilVM_Array DevilVM_Map DevilVM_Set DevilVM_Foreach)
    target_compile_definitions(${t} PRIVATE DEVIL_DS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/../tests/ds")
    target_include_directories(${t} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../tests")
endforeach()

# 阶段11：devil_vm 独立链接证明 —— 只链接运行时库 devil_vm（不链接 CMScript/devil_compiler）。
if(TARGET devil_vm)
    cm_example_project_base(
        PROJECT_NAME DevilVMOnlyLoad
        FOLDER_PATH "Examples/CMScript"
        SOURCES DevilVMOnlyLoad.cpp
        PRIVATE_LIBRARIES   devil_vm
                            CMCore
                            CMPlatform
                            CMUtil
    )
    set_property(TARGET DevilVMOnlyLoad PROPERTY CXX_STANDARD 20)
endif()

add_subdirectory(WasmCScript)