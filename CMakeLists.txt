cmake_minimum_required(VERSION 3.20)

project(multi_agent_llm_scheduler VERSION 0.1.0 LANGUAGES C)

include(CTest)

add_library(scheduler_core
    src/engine_llama.c
    src/scheduler.c
)
target_include_directories(scheduler_core PUBLIC include)
target_compile_features(scheduler_core PUBLIC c_std_11)
target_compile_options(scheduler_core PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Werror
)

add_executable(llm-scheduler src/main.c)
target_link_libraries(llm-scheduler PRIVATE scheduler_core)
target_compile_options(llm-scheduler PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Werror
)

if(BUILD_TESTING)
    add_executable(scheduler_tests tests/test_scheduler.c)
    target_link_libraries(scheduler_tests PRIVATE scheduler_core)
    target_compile_options(scheduler_tests PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -Werror
    )
    add_test(NAME scheduler_tests COMMAND scheduler_tests)
endif()
