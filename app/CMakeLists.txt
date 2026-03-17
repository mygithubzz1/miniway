# 主应用程序
add_executable(mini_app WIN32
    main.cpp
)

target_include_directories(mini_app PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(mini_app
    kiway_core
    ${ALL_LIBRARIES}
)

# Windows下复制DLL到可执行文件目录
if(WIN32)
    add_custom_command(TARGET mini_app POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:module1>
        $<TARGET_FILE:module2>
        $<TARGET_FILE_DIR:mini_app>
    )

    if(DEFINED wxWidgets_DLL_DIR AND EXISTS "${wxWidgets_DLL_DIR}")
        file(GLOB WX_DLL_FILES "${wxWidgets_DLL_DIR}/wx*.dll")
        foreach(DLL_PATH IN LISTS WX_DLL_FILES)
            add_custom_command(TARGET mini_app POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${DLL_PATH}"
                $<TARGET_FILE_DIR:mini_app>
            )
        endforeach()
    endif()
endif()
