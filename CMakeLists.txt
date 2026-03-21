cmake_minimum_required(VERSION 3.16)

project(WxDockUIDemo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(wxWidgets REQUIRED core base)
include(${wxWidgets_USE_FILE})

add_subdirectory(Lib EXCLUDE_FROM_ALL)
add_subdirectory(Tests)




# Add the demo executable:
add_executable(WxDockUIDemo WIN32
	Src/main.cpp
)

target_link_libraries(WxDockUIDemo WxDockUI-static)
