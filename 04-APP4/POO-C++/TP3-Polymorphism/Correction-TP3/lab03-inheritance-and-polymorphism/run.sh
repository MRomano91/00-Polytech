cmake -S . -B build
cmake --build build
test --test-dir build -C Debug --output-on-failure
./build/Debug/tests.exe
./build/Debug/output.exe