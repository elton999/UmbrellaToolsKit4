#include "BrowserAssetWindow.h"
#include "../../engine/core/Utils.h"
#include "../../engine/core/config/ResourcesConfig.cpp"
#include "../../engine/core/platform/FileSystem.h"
#include "AssetsManager.h"
#include "BuildListResource.h"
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

    Asset::CopyFileBuildContentIntegration* contentBuildMethod = new Asset::CopyFileBuildContentIntegration;;
    _listResources->AddTypeBuild("png", contentBuildMethod);
    _listResources->AddTypeBuild("ogg", contentBuildMethod);
    _listResources->AddTypeBuild("json", contentBuildMethod);
    _listResources->AddTypeBuild("xml", contentBuildMethod);
    _listResources->AddTypeBuild("ttf", contentBuildMethod);
    _listResources->SetContentPath(UMBRELLA_RESOURCE_PATH);
    _listResources->SetBuidlPath(UMBRELLA_RESOURCE_BUILD_PATH);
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
            _listResources->BuildAllAssets();
        }
        ImGui::SameLine();
        if (ImGui::Button("Scan New Items"))
        {
            ScanDirectoryContent();
        }
        ImGui::Text("%s", _currentPath.c_str());
        ImGui::BeginTable("table asset browser", 3, ImGuiTableFlags_ScrollY | ImGuiTableFlags_BordersOuter);
        {
            if (_currentPath.compare("") != 0)
            {
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                if (ImGui::Selectable("..", false, ImGuiSelectableFlags_SpanAllColumns))
                {
                    BackToLastPath();
                }
                ImGui::TableNextColumn();
                ImGui::Text(" ");
            }

            for (auto item : _assetsManager->GetAllFilesFromPath(_currentPath))
            {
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
                    if (ImGui::Selectable(item.c_str(), false, ImGuiSelectableFlags_SpanAllColumns))
                    {
                        _currentPath += item + "/";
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

void Asset::BrowserAssetWindow::ScanDirectoryContent()
{
    _assetsManager->ScanPath(UMBRELLA_RESOURCE_PATH);

    for (auto asset : _assetsManager->GetAllFiles())
    {
        _listResources->AddAsset({asset->Id, asset->Path, asset->Path});
    }

    std::string resource_list = "";
    for (auto resource : _listResources->GetAllAssets())
    {
        resource_list += resource.Id;
        resource_list += "\n";
        resource_list += resource.Path;
        resource_list += "\n";
        resource_list += resource.BuildPath;
        resource_list += "\n";
    }

    Umbrella::FileSystem::Write(UMBRELLA_RESOURCE_LIST_PATH, resource_list);
}

void Asset::BrowserAssetWindow::BackToLastPath()
{
    std::vector<std::string> folders = Umbrella::Utils_SplitString(_currentPath, "/");
    std::string newPath = "";

    for (int folderIndex = 0; folderIndex < folders.size() - 1; folderIndex++)
    {
        newPath += folders[folderIndex];
        newPath += "/";
    }
    _currentPath = newPath;
}

std::string Asset::BrowserAssetWindow::GetPath()
{
    return _currentPath;
}
