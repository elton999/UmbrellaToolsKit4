#pragma once
#include "../../engine/render/IRenderComponent.h"
#include "imgui.h"
#include "imgui_internal.h"

namespace Asset
{
    class BrowserAssetWindow : public Umbrella::IRenderComponent
    {
        public:
            BrowserAssetWindow(std::string gameObjectId, Umbrella::Scene* scene, std::string componentId)
                : Umbrella::IRenderComponent(gameObjectId, scene, componentId)
            {
            }
            virtual void OnInit() override
            {
            }

            virtual void Draw() override
            {
                ImGuiID dockspace_id = ImGui::GetID("Asset Browser Dockspace");
                ImGuiViewport* viewport = ImGui::GetMainViewport();

                // Create settings
                if (ImGui::DockBuilderGetNode(dockspace_id) == nullptr)
                {
                    ImGui::DockBuilderAddNode(dockspace_id, ImGuiDockNodeFlags_DockSpace);
                    ImGui::DockBuilderSetNodeSize(dockspace_id, viewport->Size);
                    ImGuiID dock_id_main = dockspace_id;
                    ImGuiID dock_id_left = 0;
                    ImGuiID dock_id_left_top = 0;
                    ImGuiID dock_id_left_bottom = 0;
                    dock_id_left = ImGui::DockBuilderSplitNode(dock_id_main, ImGuiDir_Left, 0.3f, &dock_id_left, &dock_id_main);
                    dock_id_left_top = ImGui::DockBuilderSplitNode(dock_id_left, ImGuiDir_Up, 0.5f, &dock_id_left_top, &dock_id_left_bottom);

                    ImGui::DockBuilderDockWindow("Game", dock_id_main);
                    ImGui::DockBuilderDockWindow("Properties", dock_id_left_top);
                    ImGui::DockBuilderDockWindow("Scene", dock_id_left_bottom);
                    ImGui::DockBuilderFinish(dockspace_id);
                }
                ImGui::DockSpaceOverViewport(dockspace_id, ImGui::GetMainViewport(), ImGuiDockNodeFlags_PassthruCentralNode);

                ImGui::Begin("Game");
                ImGui::End();

                ImGui::Begin("Properties");
                ImGui::End();

                ImGui::Begin("Scene");
                ImGui::End();
            }
    };
} // namespace Asset
