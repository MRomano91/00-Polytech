#cmake -S . -B build
cmake --build build
#ctest --test-dir build -C Debug --output-on-failure
#./build/Debug/tests.exe
./build/Debug/output.exe