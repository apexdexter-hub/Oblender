# Guía de Compilación Optimizada: libblender.so para Android (ARM64)

Esta guía documenta el proceso técnico para compilar Blender 3.6.22 como una librería compartida (`libblender.so`) optimizada para Android en un entorno Linux (Codespace).

## 1. Objetivo
Generar un binario `libblender.so` funcional, optimizado y menor a 100MB, evitando la inclusión de dependencias no esenciales.

## 2. Configuración del Entorno
La compilación requiere:
*   **Android NDK:** Ruta configurada en `ANDROID_NDK_HOME`.
*   **Host Herramientas:** Es crítico recompilar herramientas auxiliares como `datatoc` y `smaa_areatex` nativamente para Linux (x86_64) ya que los binarios `.exe` de Windows no son ejecutables en el host.
*   **Espacio en Disco:** El proceso de compilación genera archivos intermedios masivos (~6GB). Se recomienda utilizar un directorio de build en una partición con al menos 20GB de espacio libre (ej. `/tmp` en sistemas tipo Unix).

## 3. Estrategia de Compilación

### A. Flags Críticos de CMake
La configuración utiliza los siguientes parámetros para reducir el tamaño y asegurar la compilación:
```bash
-DGPU_BACKEND=OPENGLES
-DWITH_CYCLES=ON
-DWITH_OPENCOLORIO=OFF
-DWITH_OPENIMAGEIO=OFF
-DWITH_OPENCOLLADA=OFF
-DWITH_PYTHON_MODULE=ON
-DWITH_PYTHON_INSTALL=OFF
-DWITH_INTERNATIONAL=OFF
-DCMAKE_BUILD_TYPE=Release
```

### B. Solución de Problemas (Gotchas)
1.  **Exec format error en Herramientas Auxiliares:**
    *   **Causa:** El sistema intentaba ejecutar binarios `.exe` o ARM64 en un host x86_64.
    *   **Solución:** Recompilar `datatoc` y `smaa_areatex` desde sus fuentes `.cpp` usando `g++` del host y configurarlos como `IMPORTED` en CMake.
2.  **Fallo de RNA (Desincronización):**
    *   **Causa:** Mismatch entre archivos RNA pre-generados y la configuración de build actual.
    *   **Solución:** Descomentar la regla de generación automática en `source/blender/makesrna/intern/CMakeLists.txt` y asegurarse de que el binario `makesrna` sea el nativo del host.
3.  **Error de Memoria (OOM):**
    *   **Causa:** Paralelismo excesivo (`-j16` o similar).
    *   **Solución:** Limitar a `-j4` durante la compilación.

## 4. Post-Procesamiento (Stripping)
Para reducir el tamaño final por debajo de 100MB, es obligatorio aplicar `strip` al binario resultante para eliminar los símbolos de depuración:

```bash
aarch64-linux-android-strip libblender.so
```

## 5. Validación
El binario resultante (`libblender.so`) debe verificarse con:
*   `file libblender.so` (debe indicar `ELF 64-bit LSB shared object, ARM aarch64`).
*   `du -sh libblender.so` (debe ser < 100MB).
