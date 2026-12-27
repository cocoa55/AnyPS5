set(XML_SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/..)
add_test_executable(xml_dom_fuzzer ${CMAKE_CURRENT_SOURCE_DIR}/DomFuzzer.cpp
    ${XML_SOURCE_DIR}/src/DomParser.cpp ${XML_SOURCE_DIR}/src/DomReader.cpp)
target_include_directories(xml_dom_fuzzer PRIVATE ${CMAKE_SOURCE_DIR}/core/libs)
target_link_options(xml_dom_fuzzer PRIVATE -fsanitize=fuzzer)
if(BUILD_TESTING)
    add_test(NAME xml_dom_fuzzer COMMAND xml_dom_fuzzer -runs=20000 -seed=1)
    set_tests_properties(xml_dom_fuzzer PROPERTIES TIMEOUT 60)
endif()
