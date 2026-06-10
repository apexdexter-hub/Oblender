# EEVEE Android Porting Guide (via MobileGlues)

This guide provides the necessary modifications to make Blender's EEVEE engine compatible with MobileGlues and Android (OpenGL ES 3.2).

## 1. Removing Bindless Textures
MobileGlues and Android GPUs do not support `ARB_bindless_texture`. EEVEE uses this for high-performance material rendering.

### Files to Modify
- `source/blender/draw/engines/eevee/eevee_materials.cc`
- `source/blender/draw/engines/eevee/eevee_shader.cc`
- `source/blender/gpu/GPU_texture.cc`

### Steps
1. **Disable Bindless Logic**: Search for `GPU_texture_bindless_handle` and replace it with standard `glBindTexture` calls.
2. **Modify Material Buffer**: Change the material data structure to store texture IDs instead of 64-bit handles.
3. **Force Texture Binding**: In the main EEVEE render loop, ensure that textures are bound to active units before the draw call.

## 2. Handling Geometry Shaders
MobileGlues provides silent stubs for Geometry Shaders to prevent crashes. However, actual geometry shader logic will not be executed.

- **Patch**: If EEVEE relies on Geometry Shaders for specific effects (like wireframe or certain hair shaders), these must be rewritten as **Vertex + Fragment** shader combinations or implemented via **Compute Shaders**.

## 3. Compilation Flags
To ensure the best compatibility, use the following flags during the CMake configuration of Blender:

```bash
-DWITH_CYCLES=OFF
-DWITH_OPENCOLORIO=OFF
-DWITH_OPENIMAGEIO=OFF
-Dgpu_backend=OPENGLES
-DENABLE_BINDLESS_TEXTURES=OFF
```

## 4. Verification
Run the following check to ensure no bindless handles are being leaked:
- Search the codebase for `glHandleResidentARB` and ensure it is not called in the Android build target.
