#include "../../Pch.hpp"

#include "../../../Logging/LoggerNames.hpp"
#include "../../../Logging/GLLogging.hpp"

#include "GLContext.hpp"
#include "GLDevice.hpp"
#include "GLViewport.hpp"
#include "GLShaderModule.hpp"
#include "GLShader.hpp"
#include "GLVertexBuffer.hpp"
#include "GLIndexBuffer.hpp"
#include "GLMeshBinding.hpp"
#include "GLConstantBuffer.hpp"
#include "GLSampler.hpp"
#include "GLTexture2D.hpp"
#include "GLFrameBuffer.hpp"
#include "GLDepthStencilState.hpp"
#include "GLDepthStencilAttachment.hpp"
#include "GLColorAttachment.hpp"
#include "GLState.hpp"
#include "GLStructuredBuffer.hpp"
#include <VelyraCore/Context/VertexLayout.hpp>

namespace Velyra::Core {

    template<typename T>
    void clearResources(std::vector<UP<T>>& resources) {
        resources.clear();
    }

    template<typename T>
    void destroyResource(std::vector<UP<T>>& resources, const View<T>& resource) {
        if (resource == nullptr) {
            return;
        }
        std::erase_if(resources, [&resource](const UP<T>& item) {
            return item.get() == resource.get();
        });
    }

    U64 GLContext::m_ContextCount = 0;

    GLContext::GLContext(const ContextDesc &desc, UP<GLPlatformContext> platformContext):
    Context(desc.api),
    m_PlatformContext(std::move(platformContext)),
    m_Logger(Utils::getLogger(VL_LOGGER_OGL)){
        VL_PRECONDITION(m_PlatformContext != nullptr, "Platform context is null")

        initGlad();
        // Every pixel transfer in this wrapper uses tightly packed rows, the default alignment of 4 would pad them
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glPixelStorei(GL_PACK_ALIGNMENT, 1);
        m_Device = createUP<GLDevice>();
        m_DefaultFrameBuffer = createUP<GLDefaultFrameBuffer>(desc.defaultFrameBufferDesc, *m_Device);
    }

    GLContext::~GLContext() {
        // Clear all resources before terminating glad to ensure that all OpenGL resources are properly released
        clearResources(m_Viewports);
        clearResources(m_ShaderModules);
        clearResources(m_Shaders);
        clearResources(m_VertexLayouts);
        clearResources(m_VertexBuffers);
        clearResources(m_IndexBuffers);
        clearResources(m_MeshBindings);
        clearResources(m_ConstantBuffers);
        clearResources(m_Samplers);
        clearResources(m_Texture2Ds);
        clearResources(m_FrameBufferLayouts);
        clearResources(m_FrameBuffers);
        clearResources(m_DepthStencilStates);
        clearResources(m_StructuredBuffers);

        terminateGlad();
    }

    void GLContext::setVerticalSynchronisation(const bool enable) {
        VL_PRECONDITION(m_PlatformContext != nullptr, "Platform context is null")

        m_PlatformContext->setVerticalSynchronisation(enable);
    }

    bool GLContext::isVerticalSynchronisationEnabled() const {
        VL_PRECONDITION(m_PlatformContext != nullptr, "Platform context is null")

        return m_PlatformContext->isVerticalSynchronisationEnabled();
    }

    void GLContext::swapBuffers() {
        VL_PRECONDITION(m_PlatformContext != nullptr, "Platform context is null")

        VL_CORE_OPENGL_CALL(m_PlatformContext->swapBuffers())
    }

    void GLContext::makeCurrent() {
        VL_PRECONDITION(m_PlatformContext != nullptr, "Platform context is null")

        m_PlatformContext->makeCurrent();
    }

    void GLContext::createImGuiContext(const ImGuiContextDesc &desc) {
        Context::createImGuiContext(desc);
        m_PlatformContext->initPlatformImGui(desc);
        ImGui_ImplOpenGL3_Init("#version 150");
        Context::checkImGuiFlags();
    }

    void GLContext::DestroyImGuiContext() {
        ImGui_ImplOpenGL3_Shutdown();
        m_PlatformContext->terminatePlatformImGui();
        Context::DestroyImGuiContext();
    }

    void GLContext::onImGuiBegin() {
        VL_PRECONDITION(m_ImGuiEnabled, "There is no ImGui context created!")
        VL_PRECONDITION(!m_ImGuiRendering, "ImGui rendering already started!")

        ImGui_ImplOpenGL3_NewFrame();
        m_PlatformContext->onPlatformImGuiBegin();
        ImGui::NewFrame();

        m_ImGuiRendering = true;
    }

    void GLContext::onImGuiEnd() {
        VL_PRECONDITION(m_ImGuiEnabled, "There is no ImGui context created!")
        VL_PRECONDITION(m_ImGuiRendering, "ImGui rendering already started!")

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        m_PlatformContext->onPlatformImGuiEnd();

        m_ImGuiRendering = false;
    }

    U32 GLContext::getClientWidth() const {
        VL_PRECONDITION(m_PlatformContext != nullptr, "Platform context is null")

        return m_PlatformContext->getClientWidth();
    }

    U32 GLContext::getClientHeight() const {
        VL_PRECONDITION(m_PlatformContext != nullptr, "Platform context is null")

        return m_PlatformContext->getClientHeight();
    }

    void GLContext::beginFrame() {
        // Make context current if there are multiple contexts
        if (m_ContextCount > 1) {
            makeCurrent();
        }
        SPDLOG_LOGGER_TRACE(m_Logger, "===============Begin Frame===============");
    }

    void GLContext::endFrame() {
        SPDLOG_LOGGER_TRACE(m_Logger, "================End Frame================");
    }

    View<Viewport> GLContext::createViewport(const ViewportDesc &desc) {
        m_Viewports.emplace_back(createUP<GLViewport>(desc));
        return m_Viewports.back();
    }

    View<ShaderModule> GLContext::createShaderModule(const ShaderModuleDesc &desc) {
        m_ShaderModules.emplace_back(createUP<GLShaderModule>(desc));
        return m_ShaderModules.back();
    }

    View<ShaderModule> GLContext::createShaderModule(const ShaderModuleFileDesc &desc) {
        m_ShaderModules.emplace_back(createUP<GLShaderModule>(desc));
        return m_ShaderModules.back();
    }

    View<Shader> GLContext::createShader(const ShaderDesc &desc) {
        m_Shaders.emplace_back(createUP<GLShader>(desc));
        return m_Shaders.back();
    }

    View<VertexLayout> GLContext::createVertexLayout() {
        m_VertexLayouts.emplace_back(createUP<VertexLayout>(*m_Device));
        return m_VertexLayouts.back();
    }

    View<VertexBuffer> GLContext::createVertexBuffer(const VertexBufferDesc &desc) {
        m_VertexBuffers.emplace_back(createUP<GLVertexBuffer>(desc));
        return m_VertexBuffers.back();
    }

    View<IndexBuffer> GLContext::createIndexBuffer(const IndexBufferDesc &desc) {
        m_IndexBuffers.emplace_back(createUP<GLIndexBuffer>(desc));
        return m_IndexBuffers.back();
    }

    View<MeshBinding> GLContext::createMeshBinding(const MeshBindingDesc &desc) {
        if (desc.vertexBuffer == nullptr) {
            SPDLOG_LOGGER_ERROR(m_Logger, "Cannot create MeshBinding: VertexBuffer is nullptr");
            return nullptr;
        }

        if (desc.indexBuffer != nullptr) {
            m_MeshBindings.emplace_back(createUP<GLIndexedMeshBinding>(desc));
        }
        else {
            m_MeshBindings.emplace_back(createUP<GLArrayMeshBinding>(desc));
        }
        return m_MeshBindings.back();
    }

    View<ConstantBuffer> GLContext::createConstantBuffer(const ConstantBufferDesc &desc) {
        if (desc.size > m_Device->getMaxConstantBufferSize()) {
            SPDLOG_LOGGER_ERROR(m_Logger, "ConstantBuffer {}: supplied size {} exceeds the maximum constant buffer size {}",
                desc.name, desc.size, m_Device->getMaxConstantBufferSize());
            return nullptr;
        }
        m_ConstantBuffers.emplace_back(createUP<GLConstantBuffer>(desc, *m_Device));
        return m_ConstantBuffers.back();
    }

    View<Sampler> GLContext::createSampler(const SamplerDesc &desc) {
        m_Samplers.emplace_back(createUP<GLSampler>(*m_Device, desc));
        return m_Samplers.back();
    }

    View<Texture2D> GLContext::createTexture2D(const Texture2DDesc &desc) {
        m_Texture2Ds.emplace_back(createUP<GLTexture2D>(desc, *m_Device));
        return m_Texture2Ds.back();
    }

    View<Texture2D> GLContext::createTexture2D(const Texture2DImageDesc &desc) {
        m_Texture2Ds.emplace_back(createUP<GLTexture2D>(desc, *m_Device));
        return m_Texture2Ds.back();
    }

    View<FrameBufferLayout> GLContext::createFrameBufferLayout() {
        m_FrameBufferLayouts.emplace_back(createUP<FrameBufferLayout>(*m_Device));
        return m_FrameBufferLayouts.back();
    }

    View<FrameBuffer> GLContext::createFrameBuffer(const View<FrameBufferLayout> &frameBufferLayout) {
        if (frameBufferLayout == nullptr || !frameBufferLayout->isValid()) {
            SPDLOG_LOGGER_ERROR(m_Logger, "Cannot create FrameBuffer: the FrameBufferLayout is missing or invalid");
            return nullptr;
        }
        m_FrameBuffers.emplace_back(createUP<GLFrameBuffer>(frameBufferLayout, *m_Device));
        return m_FrameBuffers.back();
    }

    View<DepthStencilState> GLContext::createDepthStencilState(const DepthStencilStateDesc &desc) {
        m_DepthStencilStates.emplace_back(createUP<GLDepthStencilState>(desc, *m_Device));
        return m_DepthStencilStates.back();
    }

    View<StructuredBuffer> GLContext::createStructuredBuffer(const StructuredBufferDesc &desc) {
        m_StructuredBuffers.emplace_back(createUP<GLStructuredBuffer>(desc, *m_Device));
        return m_StructuredBuffers.back();
    }

    void GLContext::destroyStructuredBuffer(const View<StructuredBuffer> &structuredBuffer) {
        destroyResource(m_StructuredBuffers, structuredBuffer);
    }

    UP<ApiState> GLContext::getState() {
        return createUP<GLState>();
    }

    void GLContext::destroyViewport(const View<Viewport>& viewport) {
        destroyResource(m_Viewports, viewport);
    }

    void GLContext::destroyShaderModule(const View<ShaderModule>& shaderModule) {
        destroyResource(m_ShaderModules, shaderModule);
    }

    void GLContext::destroyShader(const View<Shader>& shader) {
        destroyResource(m_Shaders, shader);
    }

    void GLContext::destroyVertexLayout(const View<VertexLayout>& vertexLayout) {
        destroyResource(m_VertexLayouts, vertexLayout);
    }

    void GLContext::destroyVertexBuffer(const View<VertexBuffer>& vertexBuffer) {
        destroyResource(m_VertexBuffers, vertexBuffer);
    }

    void GLContext::destroyIndexBuffer(const View<IndexBuffer>& indexBuffer) {
        destroyResource(m_IndexBuffers, indexBuffer);
    }

    void GLContext::destroyMeshBinding(const View<MeshBinding>& meshBinding) {
        destroyResource(m_MeshBindings, meshBinding);
    }

    void GLContext::destroyConstantBuffer(const View<ConstantBuffer>& constantBuffer) {
        destroyResource(m_ConstantBuffers, constantBuffer);
    }

    void GLContext::destroySampler(const View<Sampler>& sampler) {
        destroyResource(m_Samplers, sampler);
    }

    void GLContext::destroyTexture2D(const View<Texture2D>& texture2D) {
        destroyResource(m_Texture2Ds, texture2D);
    }

    void GLContext::destroyFrameBufferLayout(const View<FrameBufferLayout>& frameBufferLayout) {
        destroyResource(m_FrameBufferLayouts, frameBufferLayout);
    }

    void GLContext::destroyFrameBuffer(const View<FrameBuffer>& frameBuffer) {
        destroyResource(m_FrameBuffers, frameBuffer);
    }

    void GLContext::destroyDepthStencilState(const View<DepthStencilState>& depthStencilState) {
        destroyResource(m_DepthStencilStates, depthStencilState);
    }


    void GLContext::initGlad() const {
        if (m_ContextCount == 0) {
            const int version = m_PlatformContext->loadGlad();
            if (version == 0) {
                SPDLOG_LOGGER_ERROR(m_Logger, "Failed to initialize OpenGL context");
                return;
            }
            SPDLOG_LOGGER_INFO(m_Logger, "Initialized OpenGL context with version {}.{}", GLAD_VERSION_MAJOR(version), GLAD_VERSION_MINOR(version));

#if defined(VL_DEBUG)
            glEnable(GL_DEBUG_OUTPUT);
            glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
            const auto callback = static_cast<GLDEBUGPROC>(openGLMessageCallback);
            glDebugMessageCallback(callback, nullptr);
#endif
        }
        m_ContextCount++;
    }

    void GLContext::terminateGlad() {
        if (m_ContextCount == 0) {
            return;
        }
        m_ContextCount--;
        if (m_ContextCount == 0) {
            m_PlatformContext->unloadGlad();
        }
    }


}