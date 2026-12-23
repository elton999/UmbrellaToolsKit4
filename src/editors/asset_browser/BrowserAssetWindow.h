#pragma once
#include "../../engine/render/IRenderComponent.h"

namespace Asset
{
    class BuildListResource;
    class AssetManager;

    class BrowserAssetWindow : public Umbrella::IRenderComponent
    {
        private:
            Asset::BuildListResource* _listResources;
            Asset::AssetManager* _assetsManager;
            std::string _currentPath = "";

        public:
            BrowserAssetWindow(std::string gameObjectId, Umbrella::Scene* scene, std::string componentId)
                : Umbrella::IRenderComponent(gameObjectId, scene, componentId)
            {
            }

            void OnInit() override;
            void Draw() override;

            void ScanDirectoryContent();

            void BackToLastPath();
            std::string GetPath();
    };
} // namespace Asset
