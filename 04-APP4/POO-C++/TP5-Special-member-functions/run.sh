cmake -S . -B build
cmake --build build
./build/Debug/output
ctest --test-dir build