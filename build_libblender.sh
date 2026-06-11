#!/bin/bash
# build_libblender.sh - Script para automatizar la compilación de libblender.so para Android

set -e

# Configuración de Rutas
export ROOT_DIR=$(pwd)
export BUILD_DIR="${ROOT_DIR}/build_blender_android"
export NDK_PATH="/home/codespace/android-sdk/ndk/26.3.11579264"
export TOOLCHAIN_FILE="${NDK_PATH}/build/cmake/android.toolchain.cmake"
export HOST_TOOLS_DIR="${ROOT_DIR}/host_tools"

echo "=== Iniciando compilación de libblender.so ==="

# 1. Preparar directorio de build
mkdir -p "${BUILD_DIR}"

# 2. Configurar con CMake
echo "Configurando CMake..."
cmake -S "${ROOT_DIR}/Blender-android_arm64" -B "${BUILD_DIR}" \
  -DCMAKE_TOOLCHAIN_FILE="${TOOLCHAIN_FILE}" \
  -DANDROID_ABI=arm64-v8a \
  -DANDROID_PLATFORM=android-30 \
  -DGPU_BACKEND=OPENGLES \
  -DWITH_CYCLES=ON \
  -DWITH_OPENCOLORIO=OFF \
  -DWITH_OPENIMAGEIO=OFF \
  -DWITH_OPENCOLLADA=OFF \
  -DWITH_PYTHON_MODULE=ON \
  -DWITH_PYTHON_INSTALL=OFF \
  -DWITH_INTERNATIONAL=OFF \
  -DCMAKE_BUILD_TYPE=Release

# 3. Compilar
echo "Compilando..."
cd "${BUILD_DIR}"
gmake -j4

# 4. Post-procesamiento (Strip)
echo "Aplicando strip al binario..."
STRIP_TOOL="${NDK_PATH}/toolchains/llvm/prebuilt/linux-x86_64/bin/aarch64-linux-android-strip"
$STRIP_TOOL "${BUILD_DIR}/bin/bpy/__init__.so" -o "${ROOT_DIR}/libblender.so"

echo "=== Compilación finalizada ==="
echo "Binario disponible en: ${ROOT_DIR}/libblender.so"
ls -lh "${ROOT_DIR}/libblender.so"
