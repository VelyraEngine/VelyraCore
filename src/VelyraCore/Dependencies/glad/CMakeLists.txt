# glad 2 loader, generated with glad 2.0.8 (https://gen.glad.sh), C generator, options: LOADER (no MX, no HEADER_ONLY)
#   gl.h / gl.c   : --merge --api='gl:compatibility=4.6,gles2=3.2'   (one header with both desktop GL and GLES)
#   wgl.h / wgl.c : --api='wgl=1.0'                                   (Windows only)
# Do not generate gl and gles2 separately: gl.h and gles2.h cannot be included in the same translation unit.
# Do not enable MX: with MX there are no global gl* functions, only a GladGLContext struct.

add_library(glad STATIC src/gl.c)

if (WIN32)
    target_sources(glad PRIVATE src/wgl.c)
    # wgl.c calls wglGetProcAddress
    target_link_libraries(glad PUBLIC opengl32)
endif ()

target_include_directories(glad PUBLIC include)
# The LOADER option makes gl.c open libGL / opengl32 itself for gladLoaderLoadGL
target_link_libraries(glad PRIVATE ${CMAKE_DL_LIBS})
set_target_properties(glad PROPERTIES LINKER_LANGUAGE C POSITION_INDEPENDENT_CODE ON)
