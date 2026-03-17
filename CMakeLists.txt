cmake_minimum_required(VERSION 3.10)
project(MiniKiWay)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 直接指定wxWidgets库路径和包含目录
set(wxWidgets_INCLUDE_DIRS 
    "C:/workspace/wxwidgets/include"
    "C:/workspace/wxwidgets/lib/vc_x64_dll/mswud"
)

# wxWidgets DLL 目录（如使用DLL构建）
set(wxWidgets_DLL_DIR "C:/workspace/wxwidgets/lib/vc_x64_dll")

# 手动指定所有必要的库
set(ALL_LIBRARIES 
    "C:/workspace/wxwidgets/lib/vc_x64_dll/wxmsw33ud_core.lib"
    "C:/workspace/wxwidgets/lib/vc_x64_dll/wxbase33ud.lib"
    # Windows系统库
    comctl32.lib
    winmm.lib
    oleacc.lib
    uxtheme.lib
    shlwapi.lib
    version.lib
    wsock32.lib
    rpcrt4.lib
    ws2_32.lib
    kernel32.lib
    user32.lib
    gdi32.lib
    winspool.lib
    comdlg32.lib
    advapi32.lib
    shell32.lib
    ole32.lib
    oleaut32.lib
    uuid.lib
    odbc32.lib
    odbccp32.lib
)

# 添加包含目录
include_directories(${wxWidgets_INCLUDE_DIRS})

# 确保使用正确的运行时库和编译选项
if(MSVC)
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} /MDd")
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} /MD")
    # wxWidgets 特定编译选项
    add_definitions(-DWXUSINGDLL -DwxMSW -D_UNICODE)
endif()

# 设置输出目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# 包含目录
include_directories(${CMAKE_SOURCE_DIR}/include)

# 添加子目录
add_subdirectory(src)
add_subdirectory(modules/module1)
add_subdirectory(modules/module2)
add_subdirectory(app)
