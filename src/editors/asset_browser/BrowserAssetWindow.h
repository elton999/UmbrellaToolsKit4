#pragma once
#include "../../engine/render/IRenderComponent.h"
#include "imgui.h"
#include "imgui_internal.h"

namespace Asset
{
    class BrowserAssetWindow : public Umbrella::IRenderComponent
    {
        private:
            ImGuiID dockspace_id;
            ImGuiViewport* viewport;

        public:
            BrowserAssetWindow(std::string gameObjectId, Umbrella::Scene* scene, std::string componentId)
                : Umbrella::IRenderComponent(gameObjectId, scene, componentId)
            {
            }

            virtual void Draw() override
            {
                ImGui::Begin("Test Control Panel");

                ImGui::Text("Hello, World! GLAD, GLFW, and ImGui are working.");

                ImGui::End();
            }
    };
} // namespace Asset
