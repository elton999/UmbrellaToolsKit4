#pragma once
#include "ResourceContentIntegration.h"
#include <map>

namespace Umbrella
{
    struct ResourceSettings
    {
            std::string Path;
            std::string Types;
    };

    class ContentListResource : public ResourceContentIntegration
    {
        private:
            std::map<std::string, ResourceSettings> _contentsById = {};
            std::map<std::string, ResourceContentIntegration> _instanceByType = {};
            std::string _pathBuild;
            std::string _contentPath;

        public:
            void Load(std::string path) override;
            void Unload() override;

            void AddNewTypeFile(std::string fileType, ResourceContentIntegration resourceIntegration);
            bool HasTypeFile(std::string fileType);

            void AddAsset(std::string path);
            bool HasAsset(std::string path);
            std::string GetAssetId(std::string path);
            ResourceSettings GetAssetById(std::string id);

            void BuildAsset(std::string id);

            void SetBuildPath(std::string path);
            std::string GetBuildPath();

            void SetContentPath(std::string path);
            std::string GetContentPath();
    };
} // namespace Umbrella
