#include "../TestPch.hpp"

#include <VelyraCore/VelyraCore.hpp>
#include <VelyraCore/Context/Context.hpp>
#include <VelyraCore/Context/Device.hpp>
#include <VelyraCore/Context/ShaderModule.hpp>
#include <VelyraCore/Context/Viewport.hpp>
#include <VelyraCore/Context/Shader.hpp>
#include <VelyraCore/Context/VertexLayout.hpp>
#include <VelyraCore/Context/VertexBuffer.hpp>
#include <VelyraCore/Context/IndexBuffer.hpp>
#include <VelyraCore/Context/MeshBinding.hpp>
#include <VelyraCore/Context/ConstantBuffer.hpp>
#include <VelyraCore/Context/Sampler.hpp>
#include <VelyraCore/Context/Texture2D.hpp>
#include <VelyraCore/Context/FrameBufferLayout.hpp>
#include <VelyraCore/Context/DepthStencilAttachment.hpp>
#include <VelyraCore/Context/ColorAttachment.hpp>
#include <VelyraCore/Context/DepthStencilState.hpp>
#include <VelyraCore/Context/ApiState.hpp>
#include "../Context/Environment.hpp"

using namespace Velyra;
using namespace Velyra::Core;

class TestWindow : public ::testing::Test {
protected:
    void TearDown() override {
        // Restore the Environment's OpenGL context after creating/destroying test windows
        if (Environment<ApiWrapper<VL_API_OPENGL>>::m_Init && 
            Environment<ApiWrapper<VL_API_OPENGL>>::m_Window) {
            Environment<ApiWrapper<VL_API_OPENGL>>::m_Window->getContext()->makeCurrent();
        }
    }
};

TEST_F(TestWindow, CreateWindow) {
    WindowDesc desc;
    desc.width = 1024;
    desc.height = 768;
    desc.xPosition = 100;
    desc.yPosition = 100;
    desc.title = "Test Window";
    const auto window = WindowFactory::createWindow(desc);
    ASSERT_NE(window, nullptr);

    EXPECT_EQ(window->isOpen(), true);
    EXPECT_EQ(window->isFocused(), true); // Newly created windows should be focused
    EXPECT_EQ(window->getWidth(), desc.width);
    EXPECT_EQ(window->getHeight(), desc.height);
    EXPECT_EQ(window->getTitle(), desc.title);

#if !defined(VL_PLATFORM_LINUX)
    // Wayland/X11 is flaky with window position, so we skip this test on Linux
    EXPECT_EQ(window->getPositionX(), desc.xPosition);
    EXPECT_EQ(window->getPositionY(), desc.yPosition);
#endif
}

TEST_F(TestWindow, ResizeWindow) {
    const auto window = WindowFactory::createWindow();
    ASSERT_NE(window, nullptr);

    window->setPosition(300, 300);
#if !defined(VL_PLATFORM_LINUX)
    EXPECT_EQ(window->getPositionX(), 300);
    EXPECT_EQ(window->getPositionY(), 300);
#endif
}

TEST_F(TestWindow, SetTitle) {
    const auto window = WindowFactory::createWindow();
    ASSERT_NE(window, nullptr);

    const std::string newTitle = "New Window Title";
    window->setTitle(newTitle);
    EXPECT_EQ(window->getTitle(), newTitle);
}

TEST_F(TestWindow, UpdatePosition) {
    const auto window = WindowFactory::createWindow();
    ASSERT_NE(window, nullptr);

    window->setPosition(400, 400);
#if !defined(VL_PLATFORM_LINUX)
    EXPECT_EQ(window->getPositionX(), 400);
    EXPECT_EQ(window->getPositionY(), 400);
#endif
}

TEST_F(TestWindow, CreateContextBestResolvesToAnAPI) {
    const auto window = WindowFactory::createWindow();
    ASSERT_NE(window, nullptr);

    ContextDesc contextDesc;
    contextDesc.api = VL_API_BEST;
    const UP<Context>& context = window->createContext(contextDesc);
    ASSERT_NE(context, nullptr);

    // The context reports the API that was selected, never VL_API_BEST itself
    EXPECT_NE(context->getType(), VL_API_BEST);
    EXPECT_TRUE(window->isOpen());
}

#if defined(VL_PLATFORM_LINUX)

TEST_F(TestWindow, CreateContextOpenGLESRendersImGui) {
    const auto window = WindowFactory::createWindow();
    ASSERT_NE(window, nullptr);

    ContextDesc contextDesc;
    contextDesc.api = VL_API_OPENGL_ES;
    const UP<Context>& context = window->createContext(contextDesc);
    ASSERT_NE(context, nullptr);
    EXPECT_EQ(context->getType(), VL_API_OPENGL_ES);

    ImGuiContextDesc imGuiDesc;
    imGuiDesc.useImPlot = false;
    context->createImGuiContext(imGuiDesc);

    // ImGui compiles its shaders in the first frame and only reports a failure on stderr
    testing::internal::CaptureStderr();
    context->beginFrame();
    context->onImGuiBegin();
    ImGui::Text("Hello OpenGL ES");
    context->onImGuiEnd();
    context->endFrame();
    context->swapBuffers();
    const std::string errors = testing::internal::GetCapturedStderr();

    EXPECT_EQ(errors.find("failed to compile"), std::string::npos) << errors;
    EXPECT_EQ(errors.find("failed to link"), std::string::npos) << errors;

    context->DestroyImGuiContext();
}

TEST_F(TestWindow, CreateContextUnsupportedAPIKeepsWindow) {
    const auto window = WindowFactory::createWindow();
    ASSERT_NE(window, nullptr);

    ContextDesc contextDesc;
    contextDesc.api = VL_API_DIRECT3D11; // Not available with GLFW
    const UP<Context>& context = window->createContext(contextDesc);
    EXPECT_EQ(context, nullptr);

    // The window is recreated without context, so it can still be used
    EXPECT_TRUE(window->isOpen());
    window->setTitle("Still usable");
    EXPECT_EQ(window->getTitle(), "Still usable");
}

#endif
