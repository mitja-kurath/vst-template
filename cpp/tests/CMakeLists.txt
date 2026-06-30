# Tests link only against plugin_dsp — zero VST3 SDK dependency.
add_executable(plugin_tests
    placeholder_test.cpp
)

target_link_libraries(plugin_tests PRIVATE plugin_dsp)
target_compile_features(plugin_tests PRIVATE cxx_std_17)

add_test(NAME placeholder COMMAND plugin_tests)
