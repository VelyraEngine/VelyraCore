/*
 * Compiles ImGui's OpenGL 3 renderer backend against glad instead of the gl3w based loader it embeds.
 *
 * The embedded loader opens libGL / libOpenGL itself and loads desktop OpenGL functions, next to the function pointers
 * glad already loaded for our context. With glad there is one set of function pointers for the whole process, loaded
 * for the context we actually created: desktop OpenGL (gladLoadGL) or OpenGL ES (gladLoadGLES2Loader). The backend is
 * still built for desktop OpenGL and detects an ES 3 context at runtime (GlProfileIsES3), it then skips the desktop only
 * calls (glPolygonMode, primitive restart, ...), whose glad pointers stay null on an ES context.
 *
 * Requirement: glad must be loaded before ImGui_ImplOpenGL3_Init(), which GLContext and GLESContext do in their
 * constructor. The ImGui sources are copied into the source tree by cmake/ImLib.cmake, so this wrapper is the only
 * place where the loader is chosen and the copied files stay untouched.
 */
#include <glad/glad.h>

#define IMGUI_IMPL_OPENGL_LOADER_CUSTOM
#include "imgui_impl_opengl3.cpp"
