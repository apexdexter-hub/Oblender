# For more information about using CMake with Android Studio, read the
# documentation: https://d.android.com/studio/projects/add-native-code.html

# Sets the minimum version of CMake required to build the native library.

cmake_minimum_required(VERSION 3.10.2)

# Declares and names the project.

project("cpython")
add_definitions(-DPy_BUILD_CORE)
add_definitions(-DPLATLIBDIR=\"lib\")
add_definitions(-DSOABI=\"cpython-311android-arm64-android-bionic\")
add_definitions(-DVERSION=\"3.11\")
add_definitions(-DVPATH=\"\")
add_definitions(-DPREFIX=\"\")
add_definitions(-DEXEC_PREFIX=\"\")
add_definitions(-DPLATLIBDIR=\"lib\")
add_definitions(-DPYTHONPATH=\"\")
add_definitions(-DDATE=\"Dec311969\")
add_definitions(-DTIME=\"23:59:59\")

# Creates and names a library, sets it as either STATIC
# or SHARED, and provides the relative paths to its source code.
# You can define multiple libraries, and CMake builds them for you.
# Gradle automatically packages shared libraries with your APK.

add_library( # Sets the name of the library.
             cpython

             # Sets the library as a shared library.
             SHARED

             # Provides a relative path to your source file(s).
#        // Corresponds to PARSER_OBJS, OBJECT_OBJS, and PYTHON_OBJS in Makefile.pre.in

#        // Makefile.pre.in POBJS
        "Parser/token.c"

#        // Makefile.pre.in PEGEN_OBJS
        "Parser/pegen.c"
        "Parser/pegen_errors.c"
        "Parser/action_helpers.c"
        "Parser/parser.c"
        "Parser/string_parser.c"
        "Parser/peg_api.c"

#        // Makefile.pre.in PARSER_OBJS
        "Parser/myreadline.c"
        "Parser/tokenizer.c"

#        // Makefile.pre.in OBJECT_OBJS
        "Objects/abstract.c"
        "Objects/accu.c"
        "Objects/boolobject.c"
        "Objects/bytes_methods.c"
        "Objects/bytearrayobject.c"
        "Objects/bytesobject.c"
        "Objects/call.c"
        "Objects/capsule.c"
        "Objects/cellobject.c"
        "Objects/classobject.c"
        "Objects/codeobject.c"
        "Objects/complexobject.c"
        "Objects/descrobject.c"
        "Objects/enumobject.c"
        "Objects/exceptions.c"
        "Objects/genericaliasobject.c"
        "Objects/genobject.c"
        "Objects/fileobject.c"
        "Objects/floatobject.c"
        "Objects/frameobject.c"
        "Objects/funcobject.c"
        "Objects/interpreteridobject.c"
        "Objects/iterobject.c"
        "Objects/listobject.c"
        "Objects/longobject.c"
        "Objects/dictobject.c"
        "Objects/odictobject.c"
        "Objects/memoryobject.c"
        "Objects/methodobject.c"
        "Objects/moduleobject.c"
        "Objects/namespaceobject.c"
        "Objects/object.c"
        "Objects/obmalloc.c"
        "Objects/picklebufobject.c"
        "Objects/rangeobject.c"
        "Objects/setobject.c"
        "Objects/sliceobject.c"
        "Objects/structseq.c"
        "Objects/tupleobject.c"
        "Objects/typeobject.c"
        "Objects/unicodeobject.c"
        "Objects/unicodectype.c"
        "Objects/unionobject.c"
        "Objects/weakrefobject.c"

#        // Makefile.pre.in PYTHON_OBJS
        "Python/_warnings.c"
        "Python/Python-ast.c"
        "Python/Python-tokenize.c"
        "Python/asdl.c"
        "Python/ast.c"
        "Python/ast_opt.c"
        "Python/ast_unparse.c"
        "Python/bltinmodule.c"
        "Python/ceval.c"
        "Python/codecs.c"
        "Python/compile.c"
        "Python/context.c"
        "Python/dynamic_annotations.c"
        "Python/errors.c"
        "Python/frame.c"
        "Python/frozenmain.c"
        "Python/future.c"
        "Python/getargs.c"
        "Python/getcompiler.c"
        "Python/getcopyright.c"
        "Python/getplatform.c"
        "Python/getversion.c"
        "Python/hamt.c"
        "Python/hashtable.c"
        "Python/import.c"
        "Python/importdl.c"
        "Python/initconfig.c"
        "Python/marshal.c"
        "Python/modsupport.c"
        "Python/mysnprintf.c"
        "Python/mystrtoul.c"
        "Python/pathconfig.c"
        "Python/preconfig.c"
        "Python/pyarena.c"
        "Python/pyctype.c"
        "Python/pyfpe.c"
        "Python/pyhash.c"
        "Python/pylifecycle.c"
        "Python/pymath.c"
        "Python/pystate.c"
        "Python/pythonrun.c"
        "Python/pytime.c"
        "Python/bootstrap_hash.c"
        "Python/specialize.c"
        "Python/structmember.c"
        "Python/symtable.c"
        "Python/sysmodule.c"
        "Python/thread.c"
        "Python/traceback.c"
        "Python/getopt.c"
        "Python/pystrcmp.c"
        "Python/pystrtod.c"
        "Python/pystrhex.c"
        "Python/dtoa.c"
        "Python/formatter_unicode.c"
        "Python/fileutils.c"
        "Python/suggestions.c"
        "Python/dynload_shlib.c"

        "Modules/main.c"
        "Modules/gcmodule.c"

#        // Makefile.pre.in LIBRARY_OBJS_OMIT_FROZEN
        "Modules/getbuildinfo.c"

        "Modules/_abc.c"
        "Modules/arraymodule.c"
        "Modules/_asynciomodule.c"
        "Modules/atexitmodule.c"
        "Modules/binascii.c"
        "Modules/_bisectmodule.c"
        "Modules/_blake2/blake2b_impl.c"
        "Modules/_blake2/blake2module.c"
        "Modules/_blake2/blake2s_impl.c"
        "Modules/_bz2module.c"
        "Modules/cjkcodecs/_codecs_cn.c"
        "Modules/cjkcodecs/_codecs_hk.c"
        "Modules/cjkcodecs/_codecs_iso2022.c"
        "Modules/cjkcodecs/_codecs_jp.c"
        "Modules/cjkcodecs/_codecs_kr.c"
        "Modules/cjkcodecs/_codecs_tw.c"
        "Modules/cjkcodecs/multibytecodec.c"
        "Modules/cmathmodule.c"
        "Modules/_codecsmodule.c"
        "Modules/_collectionsmodule.c"
        "Modules/_contextvarsmodule.c"
        "Modules/_csv.c"
        "Modules/_ctypes/callbacks.c"
        "Modules/_ctypes/callproc.c"
        "Modules/_ctypes/cfield.c"
        "Modules/_ctypes/_ctypes.c"
        "Modules/_ctypes/stgdict.c"
        "Modules/_datetimemodule.c"
        "Modules/_elementtree.c"
        "Modules/errnomodule.c"
        "Modules/faulthandler.c"
        "Modules/fcntlmodule.c"
        "Modules/_functoolsmodule.c"
        "Modules/grpmodule.c"
        "Modules/_hashopenssl.c"
        "Modules/_heapqmodule.c"
        "Modules/_io/bufferedio.c"
        "Modules/_io/bytesio.c"
        "Modules/_io/fileio.c"
        "Modules/_io/iobase.c"
        "Modules/_io/_iomodule.c"
        "Modules/_io/stringio.c"
        "Modules/_io/textio.c"
        "Modules/itertoolsmodule.c"
        "Modules/_json.c"
        "Modules/_localemodule.c"
        "Modules/_lsprof.c"
        "Modules/mathmodule.c"
        "Modules/md5module.c"
        "Modules/mmapmodule.c"
        "Modules/_multiprocessing/multiprocessing.c"
        "Modules/_multiprocessing/posixshmem.c"
        "Modules/_multiprocessing/semaphore.c"
        "Modules/_opcode.c"
        "Modules/_operator.c"
        "Modules/_pickle.c"
        "Modules/posixmodule.c"
        "Modules/_posixsubprocess.c"
        "Modules/pwdmodule.c"
        "Modules/pyexpat.c"
        "Modules/_queuemodule.c"
        "Modules/_randommodule.c"
        "Modules/resource.c"
        "Modules/rotatingtree.c"
        "Modules/selectmodule.c"
        "Modules/sha1module.c"
        "Modules/sha256module.c"
        "Modules/_sha3/sha3module.c"
        "Modules/sha512module.c"
        "Modules/signalmodule.c"
        "Modules/socketmodule.c"
        "Modules/_sqlite/blob.c"
        "Modules/_sqlite/connection.c"
        "Modules/_sqlite/cursor.c"
        "Modules/_sqlite/microprotocols.c"
        "Modules/_sqlite/module.c"
        "Modules/_sqlite/prepare_protocol.c"
        "Modules/_sqlite/row.c"
        "Modules/_sqlite/statement.c"
        "Modules/_sqlite/util.c"
        "Modules/_sre/sre.c"
        "Modules/_ssl.c"
        "Modules/_stat.c"
        "Modules/_statisticsmodule.c"
        "Modules/_struct.c"
        "Modules/symtablemodule.c"
        "Modules/syslogmodule.c"
        "Modules/termios.c"
        "Modules/_threadmodule.c"
        "Modules/timemodule.c"
        "Modules/_tracemalloc.c"
        "Modules/_typingmodule.c"
        "Modules/unicodedata.c"
        "Modules/_weakref.c"
        "Modules/_xxsubinterpretersmodule.c"
        "Modules/xxsubtype.c"
        "Modules/zlibmodule.c"
        "Modules/_zoneinfo.c"

        "Modules/expat/xmlparse.c"
        "Modules/expat/xmlrole.c"
        "Modules/expat/xmltok.c"
        "Modules/expat/xmltok_impl.c"
        "Modules/expat/xmltok_ns.c"

        "android/Python/deepfreeze/deepfreeze.c"
        "Modules/getpath.c"
        "Python/frozen.c"

        "android/linux_arm64/config.c"

        "extern/ffi/sysv.S"
        "extern/ffi/ffi.c"
        "extern/ffi/types.c"
        "extern/ffi/closures.c"
        "extern/ffi/prep_cif.c"
        )

# Searches for a specified prebuilt library and stores the path as a
# variable. Because CMake includes system libraries in the search path by
# default, you only need to specify the name of the public NDK library
# you want to add. CMake verifies that the library exists before
# completing its build.

target_include_directories(cpython PUBLIC
        Include
        Include/internal
        android/bionic/pyconfig
        extern
        Modules/_ctypes/libffi_osx/include
        Modules/expat
        android/Python
        extern/ffi
        )

# Specifies libraries CMake should link to your target library. You
# can link multiple libraries, such as libraries you define in this
# build script, prebuilt third-party libraries, or system libraries.

add_library(zib SHARED IMPORTED)
set_target_properties(zib PROPERTIES IMPORTED_LOCATION ${CMAKE_CURRENT_SOURCE_DIR}/extern/libzip.so)

add_library(sqlite SHARED IMPORTED)
set_target_properties(sqlite PROPERTIES IMPORTED_LOCATION ${CMAKE_CURRENT_SOURCE_DIR}/extern/libsqlite.so)

add_library(crypto SHARED IMPORTED)
set_target_properties(crypto PROPERTIES IMPORTED_LOCATION ${CMAKE_CURRENT_SOURCE_DIR}/extern/libcrypto.so)

add_library(ssl SHARED IMPORTED)
set_target_properties(ssl PROPERTIES IMPORTED_LOCATION ${CMAKE_CURRENT_SOURCE_DIR}/extern/libssl.so)



target_link_libraries( # Specifies the target library.
                       cpython

                       # Links the target library to the log library
                       # included in the NDK.
        zib
        sqlite
        crypto
        ssl
        F:/FreeProjects/android/BZip2/app/build/intermediates/cmake/release/obj/arm64-v8a/libbzip2.a
        log
        )

add_subdirectory(extern/numpy/)