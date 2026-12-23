#include "BrowserAssetWindow.h"
#include "../../engine/core/config/ResourcesConfig.cpp"
#include "../../engine/core/platform/FileSystem.h"
#include "AssetsManager.h"
#include "BuildListResource.h"

#include "Utils.h"
#include "boost/exception/exception.hpp"
#include "content_build/CopyFileBuildContentIntegration.h"
#include "imgui.h"
#include "imgui_internal.h"

void Asset::BrowserAssetWindow::OnInit()
{
    _assetsManager = new Asset::AssetManager;
    _listResources = new Asset::BuildListResource;

    if (!Umbrella::FileSystem::HasPath(UMBRELLA_RESOURCE_LIST_PATH))
    {
        Umbrella::FileSystem::Write(UMBRELLA_RESOURCE_LIST_PATH, "");
    }

    Asset::CopyFileBuildContentIntegration* contentBuildMethod = new Asset::CopyFileBuildContentIntegration;
    _listResources->AddTypeBuild("png", contentBuildMethod);
    _listResources->AddTypeBuild("ogg", contentBuildMethod);
    _listResources->AddTypeBuild("json", contentBuildMethod);
    _listResources->AddTypeBuild("xml", contentBuildMethod);
    _listResources->Load(UMBRELLA_RESOURCE_LIST_PATH);

    for (auto asset : _listResources->GetAllAssets())
    {
        Asset::File* file = new Asset::File{asset.Id, asset.Path};
        _assetsManager->AddFile(file);
    }
}

void Asset::BrowserAssetWindow::Draw()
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
            _currentPath = "";
        }
        ImGui::SameLine();
        if (ImGui::Button("Build"))
        {
        }
        ImGui::SameLine();
        if (ImGui::Button("Scan New Items"))
        {
            _assetsManager->ScanPath(UMBRELLA_RESOURCE_PATH);
        }
        ImGui::Text("%s", _currentPath.c_str());
        ImGui::BeginTable("table asset browser", 3, ImGuiTableFlags_ScrollY | ImGuiTableFlags_BordersOuter);
        {
            if (_currentPath.compare("") != 0)
            {
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                if (ImGui::Selectable("..", _selectableItem == 0, ImGuiSelectableFlags_SpanAllColumns))
                {
                }
                ImGui::TableNextColumn();
                ImGui::Text(" ");
            }

            int selectIndex = 0;
            for (auto item : _assetsManager->GetAllFilesFromPath(_currentPath))
            {
                selectIndex++;
                ImGui::TableNextRow();
                ImGui::TableNextColumn();

                if (Umbrella::Utils_SplitString(item, ".").size() > 1)
                {
                    ImGui::Text("%s", item.c_str());
                    ImGui::TableNextColumn();
                    ImGui::Text(" ");
                }
                else
                {
                    if (ImGui::Selectable(item.c_str(), _selectableItem == selectIndex, ImGuiSelectableFlags_SpanAllColumns))
                    {
                        _currentPath += item;
                    }
                    ImGui::TableNextColumn();
                    ImGui::Text("FOLDER");
                }
            }
        }
        ImGui::EndTable();
    }
    ImGui::End();
}
