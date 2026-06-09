@echo off
setlocal

echo ======== WebSocket Demo Build Script ========
echo.

:: Clean old build
if exist build (
    echo [1/3] Cleaning old build directory...
    rmdir /s /q build
)
mkdir build

:: Conan install
echo.
echo [2/3] Installing dependencies (Conan)...
call conan install . --output-folder build --build=missing
if %errorlevel% neq 0 (
    echo ERROR: Conan install failed!
    exit /b %errorlevel%
)

:: CMake configure + build
echo.
echo [3/3] Configuring and building (Release)...
cmake -S . -B build -G "Visual Studio 17 2022" -DCMAKE_TOOLCHAIN_FILE=build/conan_toolchain.cmake -DCMAKE_POLICY_DEFAULT_CMP0091=NEW
if %errorlevel% neq 0 (
    echo ERROR: CMake configure failed!
    exit /b %errorlevel%
)

cmake --build build --config Release
if %errorlevel% neq 0 (
    echo ERROR: Build failed!
    exit /b %errorlevel%
)

echo.
echo ======== Build succeeded! ========
echo   Server: build\server\Release\server.exe
echo   Client: build\client\Release\client.exe
echo.

endlocal
