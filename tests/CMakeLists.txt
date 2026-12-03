cmake_minimum_required(VERSION 3.28)

# DevilDSTests —— .ds 脚本套件驱动（DevilTestKit）。脚本目录经 DEVIL_DS_DIR 编译期定位。
if(TARGET CMScript)
    cm_example_project_base(
        PROJECT_NAME DevilDSTests
        FOLDER_PATH "Examples/CMScript"
        SOURCES DevilDSTests.cpp
        PRIVATE_LIBRARIES   CMScript
                            CMCore
                            CMPlatform
                            CMUtil
    )
    set_property(TARGET DevilDSTests PROPERTY CXX_STANDARD 20)
    target_compile_definitions(DevilDSTests PRIVATE DEVIL_DS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/ds")
endif()
