cmake_minimum_required(VERSION 3.21)
project(QuirewiseUnicode VERSION 0.1.0 LANGUAGES C)

# Quirewise Unicode: dependency-free C11 Unicode property subset and ligature
# classification. No dependency on Charset, Core, Types, PDF or any codec.

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)
include(CTest)

option(QUIREWISE_UNICODE_BUILD_SHARED "Build quirewise_unicode as a shared library" OFF)
option(QUIREWISE_UNICODE_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)
option(QUIREWISE_UNICODE_BUILD_EXAMPLES "Build example programs" OFF)

if(QUIREWISE_UNICODE_BUILD_SHARED)
    set(QWU_LIBRARY_TYPE SHARED)
else()
    set(QWU_LIBRARY_TYPE STATIC)
endif()

add_library(quirewise_unicode ${QWU_LIBRARY_TYPE} src/unicode.c)
add_library(Quirewise::Unicode ALIAS quirewise_unicode)
set_target_properties(quirewise_unicode PROPERTIES
    EXPORT_NAME Unicode
    OUTPUT_NAME quirewise_unicode
    POSITION_INDEPENDENT_CODE ON
    C_STANDARD 11
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF)
target_compile_features(quirewise_unicode PUBLIC c_std_11)
target_include_directories(quirewise_unicode
    PUBLIC
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
        "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>")

if(QUIREWISE_UNICODE_BUILD_SHARED)
    target_compile_definitions(quirewise_unicode
        PRIVATE QUIREWISE_UNICODE_EXPORTS
        PUBLIC QUIREWISE_UNICODE_SHARED)
    if(NOT WIN32)
        set_target_properties(quirewise_unicode PROPERTIES
            C_VISIBILITY_PRESET hidden
            VISIBILITY_INLINES_HIDDEN ON)
    endif()
endif()

function(qwu_apply_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4)
        if(QUIREWISE_UNICODE_WARNINGS_AS_ERRORS)
            target_compile_options(${target} PRIVATE /WX)
        endif()
    else()
        target_compile_options(${target} PRIVATE
            -Wall -Wextra -Wpedantic -Wshadow
            -Wstrict-prototypes -Wmissing-prototypes)
        if(QUIREWISE_UNICODE_WARNINGS_AS_ERRORS)
            target_compile_options(${target} PRIVATE -Werror)
        endif()
    endif()
endfunction()

qwu_apply_warnings(quirewise_unicode)

install(TARGETS quirewise_unicode EXPORT QuirewiseUnicodeTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(FILES include/quirewise/unicode/unicode.h
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/quirewise/unicode)
install(EXPORT QuirewiseUnicodeTargets
    NAMESPACE Quirewise::
    FILE QuirewiseUnicodeTargets.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/QuirewiseUnicode)

configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/QuirewiseUnicodeConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/QuirewiseUnicodeConfig.cmake"
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/QuirewiseUnicode)
write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/QuirewiseUnicodeConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion)
install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/QuirewiseUnicodeConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/QuirewiseUnicodeConfigVersion.cmake"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/QuirewiseUnicode)

install(FILES README.md CHANGELOG.md VERSION LICENSE THIRD_PARTY_NOTICES.md
    DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/doc/quirewise-unicode)
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/docs")
    install(DIRECTORY docs/ DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/doc/quirewise-unicode)
endif()

if(BUILD_TESTING)
    function(qwu_test name source)
        add_executable(${name} ${source})
        target_compile_features(${name} PRIVATE c_std_11)
        target_link_libraries(${name} PRIVATE Quirewise::Unicode)
        qwu_apply_warnings(${name})
        add_test(NAME ${name} COMMAND ${name})
    endfunction()

    qwu_test(quirewise_unicode_test tests/unicode_test.c)
    qwu_test(quirewise_unicode_linebreak_test tests/line_break_test.c)
    target_compile_definitions(quirewise_unicode_linebreak_test PRIVATE
        QWU_LINE_BREAK_TEST_FILE="${CMAKE_CURRENT_SOURCE_DIR}/tests/data/LineBreakTest-18.txt")
    set_tests_properties(quirewise_unicode_linebreak_test PROPERTIES TIMEOUT 30)
    qwu_test(quirewise_unicode_normalization_conformance_test
        tests/normalization_conformance_test.c)
    target_compile_definitions(quirewise_unicode_normalization_conformance_test PRIVATE
        QWU_NORMALIZATION_TEST_FILE="${CMAKE_CURRENT_SOURCE_DIR}/tests/data/NormalizationTest-18.txt")
    qwu_test(quirewise_unicode_uax29_conformance_test
        tests/uax29_conformance_test.c)
    target_compile_definitions(quirewise_unicode_uax29_conformance_test PRIVATE
        QWU_UAX29_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/tests/data")
    qwu_test(quirewise_unicode_casefold_conformance_test
        tests/casefold_conformance_test.c)
    target_compile_definitions(quirewise_unicode_casefold_conformance_test PRIVATE
        QWU_CASEFOLDING_TEST_FILE="${CMAKE_CURRENT_SOURCE_DIR}/tests/data/CaseFolding.txt")
    qwu_test(quirewise_unicode_nfkc_cf_conformance_test
        tests/nfkc_cf_conformance_test.c)
    target_compile_definitions(quirewise_unicode_nfkc_cf_conformance_test PRIVATE
        QWU_NFKC_CF_TEST_FILE="${CMAKE_CURRENT_SOURCE_DIR}/tests/data/DerivedNormalizationProps-18.txt")

    include(CheckLanguage)
    check_language(CXX)
    if(CMAKE_CXX_COMPILER)
        enable_language(CXX)
        add_executable(quirewise_unicode_cpp_test tests/cpp_test.cpp)
        target_compile_features(quirewise_unicode_cpp_test PRIVATE cxx_std_11)
        target_link_libraries(quirewise_unicode_cpp_test PRIVATE Quirewise::Unicode)
        add_test(NAME quirewise_unicode_cpp_test COMMAND quirewise_unicode_cpp_test)

        if(CMAKE_BUILD_TYPE)
            set(QWU_CTEST_BUILD_TYPE "${CMAKE_BUILD_TYPE}")
        else()
            set(QWU_CTEST_BUILD_TYPE "Debug")
        endif()
        add_test(NAME quirewise_unicode_install_consumer
            COMMAND ${CMAKE_COMMAND}
                "-DQUIREWISE_UNICODE_SOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}"
                "-DQUIREWISE_UNICODE_BINARY_DIR=${CMAKE_CURRENT_BINARY_DIR}"
                "-DQUIREWISE_UNICODE_BUILD_TYPE=${QWU_CTEST_BUILD_TYPE}"
                "-DQUIREWISE_UNICODE_GENERATOR=${CMAKE_GENERATOR}"
                "-DQUIREWISE_UNICODE_C_COMPILER=${CMAKE_C_COMPILER}"
                "-DQUIREWISE_UNICODE_CXX_COMPILER=${CMAKE_CXX_COMPILER}"
                "-DQUIREWISE_UNICODE_EXPECT_SHARED=${QUIREWISE_UNICODE_BUILD_SHARED}"
                -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/install_consumer.cmake")
        set_tests_properties(quirewise_unicode_install_consumer PROPERTIES RUN_SERIAL TRUE)
    endif()
endif()

if(QUIREWISE_UNICODE_BUILD_EXAMPLES)
    add_executable(quirewise_unicode_quickstart examples/quickstart.c)
    target_compile_features(quirewise_unicode_quickstart PRIVATE c_std_11)
    target_link_libraries(quirewise_unicode_quickstart PRIVATE Quirewise::Unicode)
    qwu_apply_warnings(quirewise_unicode_quickstart)
    if(BUILD_TESTING)
        # Run the example as a test and require its UTF-8 pipeline summary line.
        add_test(NAME quirewise_unicode_quickstart
            COMMAND quirewise_unicode_quickstart)
        set_tests_properties(quirewise_unicode_quickstart PROPERTIES
            PASS_REGULAR_EXPRESSION
                "UTF-8 25 bytes: scalars=21 graphemes=21 words=7 sentences=2 NFC=yes")
    endif()
endif()
