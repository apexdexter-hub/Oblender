# 🚀 Blender Android Mono-Repo: Ultimate Build Guide

This repository is a professional, consolidated workspace designed to build **Blender 3.6.22** for Android (arm64) with high stability and performance on all mobile GPUs (Mali, Adreno, Dimensity).

## 📂 Repository Architecture
All components are centralized to avoid path errors and ensure consistency:
- `/Blender-android_arm64`: Core Blender source code.
- `/lib-android_arm64`: All pre-compiled dependencies (Boost, Epoxy, Python, etc.).
- `/Utilities-android_arm64`: Essential build tools for SRNA and SDNA generation.
- `/APP-android_arm64`: The Android Studio project for the final APK.
- `/render-mobile-glues`: The GLSL translation layer (The "Secret Sauce").
- `/dna`: Critical DNA files (`dna.c`, `dna_verify.c`, `dna_type_offsets.h`) for memory layout validation.

---

## 🛠️ Critical Implementation Details (Read Carefully!)

### 1. Shader Strategy (The "Mali Fix")
We have completely discarded the modified shaders from previous unofficial ports ("epai") because they used bit-hacks (`fast_sqrt`) that caused crashes and low FPS (24fps) on Mali GPUs.
- **Current State**: We are using **ORIGINAL Blender 3.6.22 shaders**.
- **The Fix**: We have replaced the `fast_sqrt` implementation in `common_math_lib.glsl` with the native `sqrt()` function.
- **Translation**: We use **MobileGlues**. It acts as a **Proxy/Wrapper**. It does NOT require manual changes in `gl_shader.cc`. Instead, it intercepts `glCompileShader` calls at the driver level and translates Desktop GLSL $ightarrow$ GLSL ES in real-time.
- **Outcome**: This ensures `highp` precision and native hardware acceleration across all mobile GPUs, eliminating "black blocks" (NaNs).

### 2. Rendering & API
- **Backend**: OpenGL ES 3.2 via `MobileGlues`.
- **Features**: Compute Shaders, Direct State Access (DSA), and Multi-Draw (Compute mode) are all supported and enabled via the translation layer.
- **Cycles**: **ENABLED** (`-DWITH_CYCLES=ON`). We prioritize stability and feature completeness over a smaller binary.
- **Bindless Textures**: **DISABLED**. Not supported on Android; the project uses standard texture binding.

### 3. Path Management
All hardcoded Windows paths (`D:/...`) have been purged and replaced with Linux-compatible relative paths or mapped to the mono-repo root.

---

## 🚀 Compilation Workflow (For CodeSpace/Remote AI)

**DO NOT invent paths. Follow these steps strictly:**

### Step 1: DNA & SRNA Generation
Before compiling the main library, you MUST generate the DNA/SRNA files:
1. Use the tools in `/Utilities-android_arm64`.
2. Ensure the generated files are placed in the correct Blender source directories.
3. Use the files in the `/dna` folder for verification.

### Step 2: Building `libblender.so`
1. **NDK**: Use a compatible Android NDK (Check `lib-android_arm64` requirements).
2. **CMake Configuration**:
   - Set `GPU_BACKEND=OPENGLES`.
   - Set `DWITH_CYCLES=ON`.
   - Set `DWITH_OPENCOLORIO=OFF` and `DWITH_OPENIMAGEIO=OFF` (to avoid dependency hell).
   - Map all library paths to the `/lib-android_arm64` folder inside this mono-repo.

### Step 3: Documentation of the `.so`
Once the `libblender.so` is successfully compiled:
- **Document the exact NDK version used**.
- **Document the exact CMake flags applied**.
- **Verify the binary size and architecture (arm64-v8a)**.

### Step 4: APK Integration
1. Move the resulting `libblender.so` into the `/APP-android_arm64` project.
2. Ensure `libMobileGlues.so` is bundled in the APK as a primary dependency to enable the shader translation.

---

## 🐞 Debugging
If the app crashes or shows visual artifacts:
1. Use the provided `extract_mg_logs.sh` script.
2. Analyze `/sdcard/MG/latest.log` to see if any GLSL translation failed.
