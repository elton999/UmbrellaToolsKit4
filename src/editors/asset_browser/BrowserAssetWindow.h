#pragma once
#include "../../engine/render/IRenderComponent.h"
#include "imgui.h"
#include "imgui_internal.h"

namespace Asset
{
    class BrowserAssetWindow : public Umbrella::IRenderComponent
    {
        private:
            int _selectableItem = -1;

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

                    ImGui::DockBuilderDockWindow("Asset Browser", dock_id_main);
                    ImGui::DockBuilderFinish(dockspace_id);
                }

                ImGui::DockSpaceOverViewport(dockspace_id, ImGui::GetMainViewport(), ImGuiDockNodeFlags_PassthruCentralNode);

                ImGui::Begin("Asset Browser");
                {
                    if (ImGui::Button("Root"))
                    {
                    }
                    ImGui::SameLine();
                    if (ImGui::Button("Build"))
                    {
                    }
                    ImGui::SameLine();
                    if (ImGui::Button("Scan New Items"))
                    {
                    }
                    ImGui::Text("Content > Game");
                    ImGui::BeginTable("table asset browser", 3, ImGuiTableFlags_ScrollY | ImGuiTableFlags_BordersOuter);
                    {
                        ImGui::TableNextRow();
                        ImGui::TableNextColumn();
                        if (ImGui::Selectable("..", _selectableItem == 0, ImGuiSelectableFlags_SpanAllColumns))
                        {
                            _selectableItem = 0;
                        }
                        ImGui::TableNextColumn();
                        ImGui::Text(" ");

                        ImGui::TableNextRow();
                        ImGui::TableNextColumn();
                        if (ImGui::Selectable("sprites/", _selectableItem == 1, ImGuiSelectableFlags_SpanAllColumns))
                        {
                            _selectableItem = 1;
                        }
                        ImGui::TableNextColumn();
                        ImGui::Text("FOLDER");

                        ImGui::TableNextRow();
                        ImGui::TableNextColumn();
                        if (ImGui::Selectable("levels/", _selectableItem == 2, ImGuiSelectableFlags_SpanAllColumns))
                        {
                            _selectableItem = 2;
                        }
                        ImGui::TableNextColumn();
                        ImGui::Text("FOLDER");

                        ImGui::TableNextRow();
                        ImGui::TableNextColumn();

                        if (ImGui::Selectable("sounds/", _selectableItem == 3, ImGuiSelectableFlags_SpanAllColumns))
                        {
                            _selectableItem = 3;
                        }
                        ImGui::TableNextColumn();
                        ImGui::Text("FOLDER");

                        ImGui::TableNextRow();
                        ImGui::TableNextColumn();
                        ImGui::Text("player.png");
                        ImGui::TableNextColumn();
                        ImGui::Text("PNG");
                    }
                    ImGui::EndTable();
                }
                ImGui::End();
            }
    };
} // namespace Asset
