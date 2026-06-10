add_library( # Sets the name of the library.
             tiff

             # Sets the library as a shared library.
             STATIC

             # Provides a relative path to your source file(s).
        ../../Source/LibTIFF4/./tif_aux.c
        ../../Source/LibTIFF4/./tif_close.c
        ../../Source/LibTIFF4/./tif_codec.c
        ../../Source/LibTIFF4/./tif_color.c
        ../../Source/LibTIFF4/./tif_compress.c
        ../../Source/LibTIFF4/./tif_dir.c
        ../../Source/LibTIFF4/./tif_dirinfo.c
        ../../Source/LibTIFF4/./tif_dirread.c
        ../../Source/LibTIFF4/./tif_dirwrite.c
        ../../Source/LibTIFF4/./tif_dumpmode.c
        ../../Source/LibTIFF4/./tif_error.c
        ../../Source/LibTIFF4/./tif_extension.c
        ../../Source/LibTIFF4/./tif_fax3.c
        ../../Source/LibTIFF4/./tif_fax3sm.c
        ../../Source/LibTIFF4/./tif_flush.c
        ../../Source/LibTIFF4/./tif_getimage.c
        ../../Source/LibTIFF4/./tif_jpeg.c
        ../../Source/LibTIFF4/./tif_luv.c
        ../../Source/LibTIFF4/./tif_lzma.c
        ../../Source/LibTIFF4/./tif_lzw.c
        ../../Source/LibTIFF4/./tif_next.c
        ../../Source/LibTIFF4/./tif_ojpeg.c
        ../../Source/LibTIFF4/./tif_open.c
        ../../Source/LibTIFF4/./tif_packbits.c
        ../../Source/LibTIFF4/./tif_pixarlog.c
        ../../Source/LibTIFF4/./tif_predict.c
        ../../Source/LibTIFF4/./tif_print.c
        ../../Source/LibTIFF4/./tif_read.c
        ../../Source/LibTIFF4/./tif_strip.c
        ../../Source/LibTIFF4/./tif_swab.c
        ../../Source/LibTIFF4/./tif_thunder.c
        ../../Source/LibTIFF4/./tif_tile.c
        ../../Source/LibTIFF4/./tif_version.c
        ../../Source/LibTIFF4/./tif_warning.c
        ../../Source/LibTIFF4/./tif_write.c
        ../../Source/LibTIFF4/./tif_zip.c
        ../../Source/LibTIFF4/./tif_vms.c )

# Searches for a specified prebuilt library and stores the path as a
# variable. Because CMake includes system libraries in the search path by
# default, you only need to specify the name of the public NDK library
# you want to add. CMake verifies that the library exists before
# completing its build.

find_library( # Sets the name of the path variable.
              log-lib

              # Specifies the name of the NDK library that
              # you want CMake to locate.
              log )

# Specifies libraries CMake should link to your target library. You
# can link multiple libraries, such as libraries you define in this
# build script, prebuilt third-party libraries, or system libraries.

target_link_libraries( # Specifies the target library.
                       tiff

                       # Links the target library to the log library
                       # included in the NDK.
                       ${log-lib} )