cmake_minimum_required(VERSION 3.25)
project(VelyraCore DESCRIPTION "Velyra Core components (like window manager and context manager)")

set(VL_CORE_LOG_LEVEL "INFO" CACHE STRING "")
string(TOUPPER ${VL_CORE_LOG_LEVEL} VL_CORE_LOG_LEVEL_UPPER)

include(VelyraBuildUtils/VelyraBuildUtils.cmake)
include(cmake/Glad.cmake)
include(cmake/ImLib.cmake)

set(VELYRA_UTILS_PATH)
vl_include_or_fetch(VelyraUtils VELYRA_UTILS_PATH)
message(STATUS "VelyraUtils found at ${VELYRA_UTILS_PATH}")

set(VELYRA_IMAGE_PATH)
vl_include_or_fetch(VelyraImage VELYRA_IMAGE_PATH)
message(STATUS "VelyraImage found at ${VELYRA_IMAGE_PATH}")

set(VELYRA_CORE_LIBS)

set(VELYRA_CORE_PLATFORM_HEADERS)
set(VELYRA_CORE_PLATFORM_SRC)

set(VELYRA_CORE_PLATFORM_TEST_SRC)

if (WIN32)
    include(cmake/VelyraCoreWin32.cmake)
elseif (UNIX)
    include(cmake/VelyraCoreUnix.cmake)
endif ()

set(VELYRA_CORE_LOGGING_HEADERS
    src/VelyraCore/Logging/LoggerNames.hpp
    src/VelyraCore/Logging/GLLogging.hpp
)

set(VELYRA_CORE_LOGGING_SRC
    src/VelyraCore/Logging/GLLogging.cpp
)

set(VELYRA_CORE_WINDOW_HEADERS
    include/VelyraCore/Window/Window.hpp
    include/VelyraCore/Window/Event.hpp
    include/VelyraCore/Window/KeyboardButtons.hpp
    include/VelyraCore/Window/MouseButtons.hpp
    include/VelyraCore/Window/WindowFactory.hpp
)

set(VELYRA_CORE_WINDOW_SRC
    src/VelyraCore/Window/WindowFactory.cpp
    src/VelyraCore/Window/Window.cpp
)

set(VELYRA_CORE_CONTEXT_HEADERS
    include/VelyraCore/Context/Definitions.hpp
    include/VelyraCore/Context/Device.hpp
    include/VelyraCore/Context/Context.hpp
    include/VelyraCore/Context/Viewport.hpp
    include/VelyraCore/Context/ShaderModule.hpp
    include/VelyraCore/Context/Shader.hpp
    include/VelyraCore/Context/VertexLayout.hpp
    include/VelyraCore/Context/VertexBuffer.hpp
    include/VelyraCore/Context/IndexBuffer.hpp
    include/VelyraCore/Context/MeshBinding.hpp
    include/VelyraCore/Context/ConstantBuffer.hpp
    include/VelyraCore/Context/Sampler.hpp
    include/VelyraCore/Context/Texture2D.hpp
    include/VelyraCore/Context/FrameBufferLayout.hpp
    include/VelyraCore/Context/ColorAttachment.hpp
    include/VelyraCore/Context/FrameBuffer.hpp
    include/VelyraCore/Context/DepthStencilAttachment.hpp
    include/VelyraCore/Context/DepthStencilState.hpp
    include/VelyraCore/Context/ApiState.hpp
    include/VelyraCore/Context/StructuredBuffer.hpp

    ####### OpenGL #######

    src/VelyraCore/Context/OpenGL/GLContext.hpp
    src/VelyraCore/Context/OpenGL/GLDevice.hpp
    src/VelyraCore/Context/OpenGL/GLViewport.hpp
    src/VelyraCore/Context/OpenGL/GLShaderModule.hpp
    src/VelyraCore/Context/OpenGL/GLShader.hpp
    src/VelyraCore/Context/OpenGL/GLVertexBuffer.hpp
    src/VelyraCore/Context/OpenGL/GLIndexBuffer.hpp
    src/VelyraCore/Context/OpenGL/GLMeshBinding.hpp
    src/VelyraCore/Context/OpenGL/GLConstantBuffer.hpp
    src/VelyraCore/Context/OpenGL/GLSampler.hpp
    src/VelyraCore/Context/OpenGL/GLTexture2D.hpp
    src/VelyraCore/Context/OpenGL/GLColorAttachment.hpp
    src/VelyraCore/Context/OpenGL/GLFrameBuffer.hpp
    src/VelyraCore/Context/OpenGL/GLDepthStencilState.hpp
    src/VelyraCore/Context/OpenGL/GLDepthStencilAttachment.hpp
    src/VelyraCore/Context/OpenGL/GLState.hpp
    src/VelyraCore/Context/OpenGL/GLStructuredBuffer.hpp

    src/VelyraCore/Context/OpenGL/Internal/GLPlatformContext.hpp
    src/VelyraCore/Context/OpenGL/Internal/GLTranslations.hpp
    src/VelyraCore/Context/OpenGL/Internal/GLBuffer.hpp
    src/VelyraCore/Context/OpenGL/Internal/GLTexture.hpp
    src/VelyraCore/Context/OpenGL/Internal/GLRenderBuffer.hpp
    src/VelyraCore/Context/OpenGL/Internal/GLTextureStorage.hpp
    src/VelyraCore/Context/OpenGL/Internal/GLRenderBufferStorage.hpp

    ####### OpenGL ES #######
    src/VelyraCore/Context/OpenGLES/GLESContext.hpp
    src/VelyraCore/Context/OpenGLES/GLESDevice.hpp
    src/VelyraCore/Context/OpenGLES/GLESTexture2D.hpp
    src/VelyraCore/Context/OpenGLES/GLESColorAttachment.hpp
    src/VelyraCore/Context/OpenGLES/GLESDepthStencilAttachment.hpp
    src/VelyraCore/Context/OpenGLES/GLESFrameBuffer.hpp

    src/VelyraCore/Context/OpenGLES/Internal/GLESPlatformContext.hpp
    src/VelyraCore/Context/OpenGLES/Internal/Glfw3GLESPlatformContext.hpp
    src/VelyraCore/Context/OpenGLES/Internal/GLESTranslations.hpp
    src/VelyraCore/Context/OpenGLES/Internal/GLESTexture.hpp
    src/VelyraCore/Context/OpenGLES/Internal/GLESStateGuards.hpp

)

set(VELYRA_CORE_CONTEXT_SRC
    src/VelyraCore/Context/Context.cpp
    src/VelyraCore/Context/VertexLayout.cpp
    src/VelyraCore/Context/Definitions.cpp
    src/VelyraCore/Context/FrameBufferLayout.cpp
    src/VelyraCore/Context/Texture2D.cpp
    src/VelyraCore/Context/VertexBuffer.cpp
    src/VelyraCore/Context/FrameBuffer.cpp

    ####### OpenGL #######

    src/VelyraCore/Context/OpenGL/GLContext.cpp
    src/VelyraCore/Context/OpenGL/GLDevice.cpp
    src/VelyraCore/Context/OpenGL/GLViewport.cpp
    src/VelyraCore/Context/OpenGL/GLShaderModule.cpp
    src/VelyraCore/Context/OpenGL/GLShader.cpp
    src/VelyraCore/Context/OpenGL/GLVertexBuffer.cpp
    src/VelyraCore/Context/OpenGL/GLIndexBuffer.cpp
    src/VelyraCore/Context/OpenGL/GLMeshBinding.cpp
    src/VelyraCore/Context/OpenGL/GLConstantBuffer.cpp
    src/VelyraCore/Context/OpenGL/GLSampler.cpp
    src/VelyraCore/Context/OpenGL/GLTexture2D.cpp
    src/VelyraCore/Context/OpenGL/GLColorAttachment.cpp
    src/VelyraCore/Context/OpenGL/GLFrameBuffer.cpp
    src/VelyraCore/Context/OpenGL/GLDepthStencilState.cpp
    src/VelyraCore/Context/OpenGL/GLDepthStencilAttachment.cpp
    src/VelyraCore/Context/OpenGL/GLState.cpp
    src/VelyraCore/Context/OpenGL/GLStructuredBuffer.cpp

    src/VelyraCore/Context/OpenGL/Internal/GLTranslations.cpp
    src/VelyraCore/Context/OpenGL/Internal/GLBuffer.cpp
    src/VelyraCore/Context/OpenGL/Internal/GLTexture.cpp
    src/VelyraCore/Context/OpenGL/Internal/GLRenderBuffer.cpp
    src/VelyraCore/Context/OpenGL/Internal/GLTextureStorage.cpp
    src/VelyraCore/Context/OpenGL/Internal/GLRenderBufferStorage.cpp

    ####### OpenGL ES #######

    src/VelyraCore/Context/OpenGLES/GLESContext.cpp
    src/VelyraCore/Context/OpenGLES/GLESDevice.cpp
    src/VelyraCore/Context/OpenGLES/GLESTexture2D.cpp
    src/VelyraCore/Context/OpenGLES/GLESColorAttachment.cpp
    src/VelyraCore/Context/OpenGLES/GLESDepthStencilAttachment.cpp
    src/VelyraCore/Context/OpenGLES/GLESFrameBuffer.cpp

    src/VelyraCore/Context/OpenGLES/Internal/Glfw3GLESPlatformContext.cpp
    src/VelyraCore/Context/OpenGLES/Internal/GLESTranslations.cpp
    src/VelyraCore/Context/OpenGLES/Internal/GLESTexture.cpp
)

set(VELYRA_CORE_HEADERS
    ${VELYRA_CORE_PLATFORM_HEADERS}
    ${VELYRA_CORE_LOGGING_HEADERS}
    ${VELYRA_CORE_WINDOW_HEADERS}
    ${VELYRA_CORE_CONTEXT_HEADERS}

    include/VelyraCore/VelyraCore.hpp

    include/VelyraCore/ImGui/ImGui.hpp

    src/VelyraCore/Pch.hpp
)

set(VELYRA_CORE_SRC
    ${VELYRA_CORE_PLATFORM_SRC}
    ${VELYRA_CORE_LOGGING_SRC}
    ${VELYRA_CORE_WINDOW_SRC}
    ${VELYRA_CORE_CONTEXT_SRC}

    src/VelyraCore/VelyraCore.cpp
)

add_library(VelyraCore STATIC ${VELYRA_CORE_HEADERS} ${VELYRA_CORE_SRC})
vl_configure_target(VelyraCore)
target_precompile_headers(VelyraCore PRIVATE src/VelyraCore/Pch.hpp)
target_include_directories(VelyraCore PUBLIC include)
target_include_directories(VelyraCore PRIVATE include/VelyraCore/ImGui)
target_link_libraries(VelyraCore PUBLIC VelyraUtils VelyraImage ImLib)
target_link_libraries(VelyraCore PRIVATE ${VELYRA_CORE_LIBS})
target_compile_definitions(VelyraCore PRIVATE SPDLOG_ACTIVE_LEVEL=SPDLOG_LEVEL_${VL_CORE_LOG_LEVEL})

################# Sandbox #################

set(VELYRA_CORE_SANDBOX_SRC
    src/VelyraCoreSandBox/SandBox.cpp
    src/VelyraCoreSandBox/SandBox.hpp
    src/VelyraCoreSandBox/SandBoxInclude.hpp
    src/VelyraCoreSandBox/DataTypes.hpp
    src/VelyraCoreSandBox/IComponent.hpp
    src/VelyraCoreSandBox/IProcedure.hpp
    src/VelyraCoreSandBox/ProcedureExecutor.cpp
    src/VelyraCoreSandBox/ProcedureExecutor.hpp
    src/VelyraCoreSandBox/Utils.cpp
    src/VelyraCoreSandBox/Utils.hpp
    src/VelyraCoreSandBox/Meshes.cpp
    src/VelyraCoreSandBox/Meshes.hpp
    src/VelyraCoreSandBox/ImGuiWidgets.cpp
    src/VelyraCoreSandBox/ImGuiWidgets.hpp

    src/VelyraCoreSandBox/Procedures/EventProcedure.cpp
    src/VelyraCoreSandBox/Procedures/EventProcedure.hpp
    src/VelyraCoreSandBox/Procedures/ImGuiProcedure.cpp
    src/VelyraCoreSandBox/Procedures/ImGuiProcedure.hpp
    src/VelyraCoreSandBox/Procedures/ContextInfoProcedure.cpp
    src/VelyraCoreSandBox/Procedures/ContextInfoProcedure.hpp
    src/VelyraCoreSandBox/Procedures/FileDialogProcedure.hpp
    src/VelyraCoreSandBox/Procedures/FileDialogProcedure.cpp
    src/VelyraCoreSandBox/Procedures/VertexDrawProcedure.hpp
    src/VelyraCoreSandBox/Procedures/VertexDrawProcedure.cpp
    src/VelyraCoreSandBox/Procedures/IndexDrawProcedure.cpp
    src/VelyraCoreSandBox/Procedures/IndexDrawProcedure.hpp
    src/VelyraCoreSandBox/Procedures/CameraProcedure.cpp
    src/VelyraCoreSandBox/Procedures/CameraProcedure.hpp
    src/VelyraCoreSandBox/Procedures/ProjectionProcedure.cpp
    src/VelyraCoreSandBox/Procedures/ProjectionProcedure.hpp
    src/VelyraCoreSandBox/Procedures/MVPProcedure.cpp
    src/VelyraCoreSandBox/Procedures/MVPProcedure.hpp
    src/VelyraCoreSandBox/Procedures/SamplerProcedure.cpp
    src/VelyraCoreSandBox/Procedures/SamplerProcedure.hpp
    src/VelyraCoreSandBox/Procedures/TextureProcedure.cpp
    src/VelyraCoreSandBox/Procedures/TextureProcedure.hpp
    src/VelyraCoreSandBox/Procedures/MeshBindingProcedure.cpp
    src/VelyraCoreSandBox/Procedures/MeshBindingProcedure.hpp
    src/VelyraCoreSandBox/Procedures/TexturedMVPProcedure.cpp
    src/VelyraCoreSandBox/Procedures/TexturedMVPProcedure.hpp
    src/VelyraCoreSandBox/Procedures/DepthStencilStateProcedure.cpp
    src/VelyraCoreSandBox/Procedures/DepthStencilStateProcedure.hpp
    src/VelyraCoreSandBox/Procedures/FrameBufferProcedure.cpp
    src/VelyraCoreSandBox/Procedures/FrameBufferProcedure.hpp
)

if (BUILD_SANDBOX)
    vl_fetch_glm()

    add_executable(VelyraCoreSandBox main.cpp ${VELYRA_CORE_SANDBOX_SRC})
    vl_configure_target(VelyraCoreSandBox)
    target_link_libraries(VelyraCoreSandBox PRIVATE VelyraCore glm::glm)
    target_precompile_headers(VelyraCoreSandBox PRIVATE src/VelyraCoreSandBox/Pch.hpp)

endif ()

################# Testing #################

set(VELYRA_CORE_TEST_SRC
    ${VELYRA_CORE_PLATFORM_TEST_SRC}

    test/Window/TestWindow.cpp

    test/Context/TestContext.cpp
    test/Context/TestShaderModule.cpp
    test/Context/TestShader.cpp
    test/Context/TestVertexLayout.cpp
    test/Context/TestVertexBuffer.cpp
    test/Context/TestIndexBuffer.cpp
    test/Context/TestConstantBuffer.cpp
    test/Context/TestSampler.cpp
    test/Context/TestDefinitions.cpp
    test/Context/TestTexture2D.cpp
    test/Context/TestFrameBuffer.cpp
    test/Context/TestStructuredBuffer.cpp

    test/Context/OpenGL/TestGLTranslations.cpp
    test/Context/OpenGL/TestGLBehavior.cpp
)

if (BUILD_TESTING)
    add_executable(TestVelyraCore ${VELYRA_CORE_TEST_SRC})
    target_include_directories(TestVelyraCore PUBLIC include)
    target_include_directories(TestVelyraCore PRIVATE include/VelyraCore/ImGui)
    target_precompile_headers(TestVelyraCore PUBLIC test/TestPch.hpp)
    target_link_libraries(TestVelyraCore PUBLIC ${VELYRA_CORE_LIBS} VelyraCore)
    vl_configure_test_target(TestVelyraCore)
    
    # Add code coverage targets
    add_coverage_target(
        TARGET_NAME TestVelyraCore
        COVERAGE_NAME coverage
        EXECUTABLE TestVelyraCore
    )
endif ()

