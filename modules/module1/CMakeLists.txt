# 模块1 DLL
add_library(module1 SHARED
    module1.cpp
)

target_include_directories(module1 PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(module1
    kiway_core
    ${ALL_LIBRARIES}
)

# Windows下导出符号
if(WIN32)
    set_target_properties(module1 PROPERTIES
        WINDOWS_EXPORT_ALL_SYMBOLS ON
    )
endif()