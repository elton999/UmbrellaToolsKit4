#pragma once
#include "../../engine/resources/ResourceContentIntegration.h"
#include "content_build/BuildContentMethod.h"
#include <list>
#include <map>
#include <string>

namespace Asset
{
    struct AssetBuildSettings
    {
            std::string Id;
            std::string Path;
            std::string BuildPath;
    };

    class BuildListResource : Umbrella::ResourceContentIntegration
    {
        private:
            std::string _buildPath;
            std::string _contentPath;
            std::list<AssetBuildSettings> _assets = {};
            std::map<std::string, Asset::BuildContentMethod*> _buildMethodsByType = {};

        public:
            void Load(std::string path) override;
            void Unload() override;

            void SetBuidlPath(std::string path);
            std::string GetBuildPath();

            void SetContentPath(std::string path);
            std::string GetContentPath();

            void AddAsset(AssetBuildSettings asset);
            bool HasAsset(AssetBuildSettings asset);
            bool HasAssetId(std::string id);
            void RemoveAsset(std::string id);
            AssetBuildSettings GetAssetById(std::string id);
            std::list<AssetBuildSettings> GetAllAssets();

            void AddTypeBuild(std::string type, Asset::BuildContentMethod* buildMethod);
            bool HasTypeBuild(std::string type);
            Asset::BuildContentMethod* GetTypeBuild(std::string type);

            void BuildAllAssets();
            void BuildAsset(std::string id);
    };
} // namespace Asset
