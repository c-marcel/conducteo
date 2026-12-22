rm -rf ./build

QT_DIR=$(ls -d ~/Qt/6.*/macos | head -n 1)
echo "Qt found here: $QT_DIR"

cmake -B ./build -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$QT_DIR"
