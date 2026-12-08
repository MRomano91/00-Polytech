rm -rf /build

echo ""
echo ""
echo "================"
echo "  Exec normale  "
echo "================"
echo ""
echo ""

cmake -S . -B build
cmake --build build
./build/Debug/output.exe

# echo ""
# echo ""
# echo "================"
# echo "  Verif tests   "
# echo "================"
# echo ""
# echo ""

# ctest --test-dir build -C Debug --output-on-failure
# ./build/Debug/tests.exe
# echo ""
# echo ""
# echo "================"
# echo " Verif adresses"
# echo "================"
# echo ""
# echo ""

# cmake -S . -B build-asan -DCMAKE_CXX_FLAGS="-fsanitize=address -g"
# cmake --build build-asan

echo ""
echo ""
echo "================"
echo "   Fin d'exec   "
echo "================"
echo ""
echo ""
