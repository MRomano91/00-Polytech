# CMake generated Testfile for 
# Source directory: C:/Users/Roman/Documents/polytech/info/C++/APP4-POO/TP4-Copy-et-deplacement/lab04-copy-and-move
# Build directory: C:/Users/Roman/Documents/polytech/info/C++/APP4-POO/TP4-Copy-et-deplacement/lab04-copy-and-move/build-asan
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
if(CTEST_CONFIGURATION_TYPE MATCHES "^([Dd][Ee][Bb][Uu][Gg])$")
  add_test("drawing" "C:/Users/Roman/Documents/polytech/info/C++/APP4-POO/TP4-Copy-et-deplacement/lab04-copy-and-move/build-asan/Debug/tests.exe")
  set_tests_properties("drawing" PROPERTIES  _CMAKE_TEST_BUILD_DEPENDS "C:/Users/Roman/Documents/polytech/info/C++/APP4-POO/TP4-Copy-et-deplacement/lab04-copy-and-move/build-asan/Debug/tests.exe" _BACKTRACE_TRIPLES "C:/Users/Roman/Documents/polytech/info/C++/APP4-POO/TP4-Copy-et-deplacement/lab04-copy-and-move/CMakeLists.txt;42;add_test;C:/Users/Roman/Documents/polytech/info/C++/APP4-POO/TP4-Copy-et-deplacement/lab04-copy-and-move/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Rr][Ee][Ll][Ee][Aa][Ss][Ee])$")
  add_test("drawing" "C:/Users/Roman/Documents/polytech/info/C++/APP4-POO/TP4-Copy-et-deplacement/lab04-copy-and-move/build-asan/Release/tests.exe")
  set_tests_properties("drawing" PROPERTIES  _CMAKE_TEST_BUILD_DEPENDS "C:/Users/Roman/Documents/polytech/info/C++/APP4-POO/TP4-Copy-et-deplacement/lab04-copy-and-move/build-asan/Release/tests.exe" _BACKTRACE_TRIPLES "C:/Users/Roman/Documents/polytech/info/C++/APP4-POO/TP4-Copy-et-deplacement/lab04-copy-and-move/CMakeLists.txt;42;add_test;C:/Users/Roman/Documents/polytech/info/C++/APP4-POO/TP4-Copy-et-deplacement/lab04-copy-and-move/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Mm][Ii][Nn][Ss][Ii][Zz][Ee][Rr][Ee][Ll])$")
  add_test("drawing" "C:/Users/Roman/Documents/polytech/info/C++/APP4-POO/TP4-Copy-et-deplacement/lab04-copy-and-move/build-asan/MinSizeRel/tests.exe")
  set_tests_properties("drawing" PROPERTIES  _CMAKE_TEST_BUILD_DEPENDS "C:/Users/Roman/Documents/polytech/info/C++/APP4-POO/TP4-Copy-et-deplacement/lab04-copy-and-move/build-asan/MinSizeRel/tests.exe" _BACKTRACE_TRIPLES "C:/Users/Roman/Documents/polytech/info/C++/APP4-POO/TP4-Copy-et-deplacement/lab04-copy-and-move/CMakeLists.txt;42;add_test;C:/Users/Roman/Documents/polytech/info/C++/APP4-POO/TP4-Copy-et-deplacement/lab04-copy-and-move/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Rr][Ee][Ll][Ww][Ii][Tt][Hh][Dd][Ee][Bb][Ii][Nn][Ff][Oo])$")
  add_test("drawing" "C:/Users/Roman/Documents/polytech/info/C++/APP4-POO/TP4-Copy-et-deplacement/lab04-copy-and-move/build-asan/RelWithDebInfo/tests.exe")
  set_tests_properties("drawing" PROPERTIES  _CMAKE_TEST_BUILD_DEPENDS "C:/Users/Roman/Documents/polytech/info/C++/APP4-POO/TP4-Copy-et-deplacement/lab04-copy-and-move/build-asan/RelWithDebInfo/tests.exe" _BACKTRACE_TRIPLES "C:/Users/Roman/Documents/polytech/info/C++/APP4-POO/TP4-Copy-et-deplacement/lab04-copy-and-move/CMakeLists.txt;42;add_test;C:/Users/Roman/Documents/polytech/info/C++/APP4-POO/TP4-Copy-et-deplacement/lab04-copy-and-move/CMakeLists.txt;0;")
else()
  add_test("drawing" NOT_AVAILABLE)
endif()
