#include "Pch.hpp"

#include "ImGuiWidgets.hpp"

namespace Velyra::SandBox {

    void drawMeshBindingWidget(const View<Core::MeshBinding> &meshBinding) {
        auto drawMode = meshBinding->getDrawMode();
        ImGui::Text("%s", Utils::toString(drawMode).c_str());
        if (ImGui::BeginCombo("Draw Mode", Utils::toString(drawMode).c_str())) {
            for (const VL_DRAW_MODE mode: Utils::enumValues<VL_DRAW_MODE>()) {
                const bool isSelected = (drawMode == mode);
                if (ImGui::Selectable(Utils::enumToString(mode).data(), isSelected)) {
                    meshBinding->setDrawMode(mode);
                }
                if (isSelected) {
                    ImGui::SetItemDefaultFocus();
                }
            }
            ImGui::EndCombo();
        }
    }
}
