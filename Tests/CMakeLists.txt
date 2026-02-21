
add_executable(LayoutOpsTest
	LayoutOpsTest.cpp
)
target_link_libraries(LayoutOpsTest PUBLIC WxDockUI-static)
add_test(NAME testLayoutOps COMMAND LayoutOpsTest)


add_executable(LayoutFuzzer
	LayoutFuzzer.cpp
)
target_link_libraries(LayoutFuzzer PUBLIC WxDockUI-static)
add_test(NAME testLayoutFuzzer COMMAND LayoutFuzzer)
