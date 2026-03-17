# 模块2 DLL
add_library(module2 SHARED
    module2.cpp
)

target_include_directories(module2 PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(module2
    kiway_core
    ${ALL_LIBRARIES}
)

# Windows下导出符号
if(WIN32)
    set_target_properties(module2 PROPERTIES
        WINDOWS_EXPORT_ALL_SYMBOLS ON
    )
endif()