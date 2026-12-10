#pragma once

#include <VelyraCore/Context/Context.hpp>

VL_ENUM(VL_GL_PLATFORM_API, int,
    VL_GL_PLATFORM_NONE,
    VL_GL_PLATFORM_WGL,
    VL_GL_PLATFORM_GLFW3,
    VL_GL_PLATFORM_GLX,
    VL_GL_PLATFORM_EGL
);

namespace Velyra::Core {

    class GLPlatformContext {
    public:
        virtual ~GLPlatformContext() = default;

        virtual void setVerticalSynchronisation(bool enable) = 0;

        [[nodiscard]] virtual bool isVerticalSynchronisationEnabled() const = 0;

        virtual void swapBuffers() = 0;

        virtual void makeCurrent() = 0;

        virtual void initPlatformImGui(const ImGuiContextDesc& desc) = 0;

        virtual void terminatePlatformImGui() = 0;

        virtual void onPlatformImGuiBegin() = 0;

        virtual void onPlatformImGuiEnd() = 0;

        /**
         * @brief Loads the glad OpenGL function pointers for this platform, the context must be current.
         * @return The glad version (decode with GLAD_VERSION_MAJOR / GLAD_VERSION_MINOR), 0 on failure.
         */
        [[nodiscard]] virtual int loadGlad() const = 0;

        /**
         * @brief Releases what loadGlad() acquired, called once the last OpenGL context is destroyed.
         */
        virtual void unloadGlad() const = 0;

        [[nodiscard]] virtual U32 getClientWidth() const = 0;

        [[nodiscard]] virtual U32 getClientHeight() const = 0;

        [[nodiscard]] VL_GL_PLATFORM_API getType() const {
            return m_Type;
        }

    protected:
        explicit GLPlatformContext(const VL_GL_PLATFORM_API type): m_Type(type) {}

    protected:
        const VL_GL_PLATFORM_API m_Type;
    };
}

