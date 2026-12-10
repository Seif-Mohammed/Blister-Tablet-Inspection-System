param(
    [string]$OpenCVDir = "C:/opencv/build",
    [string]$BuildDir = "build"
)

$ErrorActionPreference = "Stop"
cmake -S . -B $BuildDir -A x64 "-DOpenCV_DIR=$OpenCVDir"
cmake --build $BuildDir --config Release
ctest --test-dir $BuildDir -C Release --output-on-failure
