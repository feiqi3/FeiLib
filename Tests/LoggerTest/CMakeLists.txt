add_executable(FeiLibLoggerTests test.cpp)
target_link_libraries(FeiLibLoggerTests PRIVATE FeiLib::FeiLib)
if(WIN32)
    add_custom_command(TARGET FeiLibLoggerTests POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "$<TARGET_FILE_DIR:FeiLib>" "$<TARGET_FILE_DIR:FeiLibLoggerTests>")
endif()
add_test(NAME FeiLib.LoggerLifecycle COMMAND FeiLibLoggerTests)
set_tests_properties(FeiLib.LoggerLifecycle PROPERTIES TIMEOUT 15)
