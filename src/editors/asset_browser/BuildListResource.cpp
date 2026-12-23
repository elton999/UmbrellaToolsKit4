#include "BuildListResource.h"
#include "../../engine/core/Utils.h"
#include "../../engine/core/debug/Log.h"
#include "../../engine/core/platform/FileSystem.h"
#include "content_build/BuildContentMethod.h"
#include <list>
#include <vector>

void Asset::BuildListResource::Load(std::string path)
{
    if (!Umbrella::FileSystem::HasPath(path))
        return;

    std::string content = Umbrella::FileSystem::Read(path);

    std::vector<std::string> lines = Umbrella::Utils_SplitString(content, "\n");
    if (lines.size() <= 1)
        return;

    for (int lineIndex = 0; lineIndex < lines.size(); lineIndex++)
    {
        std::string id = lines[lineIndex];
        std::string assetPath = lines[lineIndex + 1];
        std::string assetBuildPath = lines[lineIndex + 2];

        AddAsset({id, assetPath, assetBuildPath});
        lineIndex += 2;
    }
}

void Asset::BuildListResource::Unload()
{
    SetBuidlPath("");
    _assets.clear();
    _buildMethodsByType.clear();
}

void Asset::BuildListResource::SetBuidlPath(std::string path)
{
    _buildPath = path;
}

std::string Asset::BuildListResource::GetBuildPath()
{
    return _buildPath;
}

void Asset::BuildListResource::SetContentPath(std::string path)
{
    _contentPath = path;
}

std::string Asset::BuildListResource::GetContentPath()
{
    return _contentPath;
}

void Asset::BuildListResource::AddAsset(Asset::AssetBuildSettings asset)
{
    if (HasAsset(asset))
        return;

    _assets.push_back(asset);
}

bool Asset::BuildListResource::HasAsset(Asset::AssetBuildSettings asset)
{
    return HasAssetId(asset.Id);
}

bool Asset::BuildListResource::HasAssetId(std::string id)
{
    for (auto item : _assets)
    {
        if (item.Id.compare(id) == 0)
        {
            return true;
        }
    }

    return false;
}

Asset::AssetBuildSettings Asset::BuildListResource::GetAssetById(std::string id)
{
    for (auto item : _assets)
    {
        if (item.Id.compare(id) == 0)
        {
            return item;
        }
    }

    return {};
}

std::list<Asset::AssetBuildSettings> Asset::BuildListResource::GetAllAssets()
{
    return _assets;
}

void Asset::BuildListResource::RemoveAsset(std::string id)
{
    if (!HasAssetId(id))
        return;

    std::list<Asset::AssetBuildSettings> newAssets = {};

    for (auto item : _assets)
    {
        if (!(item.Id.compare(id) == 0))
        {
            newAssets.push_back(item);
        }
    }
    _assets = newAssets;
}

void Asset::BuildListResource::AddTypeBuild(std::string type, Asset::BuildContentMethod* buildMethod)
{
    if (HasTypeBuild(type))
        return;

    _buildMethodsByType.insert({type, buildMethod});
}

bool Asset::BuildListResource::HasTypeBuild(std::string type)
{
    for (auto item : _buildMethodsByType)
    {
        if (item.first.compare(type) == 0)
        {
            return true;
        }
    }
    return false;
}

Asset::BuildContentMethod* Asset::BuildListResource::GetTypeBuild(std::string type)
{
    if (!HasTypeBuild(type))
    {
        Asset::BuildContentMethod* buildMethod = new Asset::BuildContentMethod;
        return buildMethod;
    }

    return _buildMethodsByType.at(type);
}

void Asset::BuildListResource::BuildAllAssets()
{
    Log::Msg("building...");
    for (auto item : _assets)
    {
        BuildAsset(item.Id);
    }
    Log::Msg("Build done");
}

void Asset::BuildListResource::BuildAsset(std::string id)
{
    if (!HasAssetId(id))
        return;

    for (auto item : _assets)
    {
        if (item.Id.compare(id) == 0)
        {
            std::vector<std::string> fileType = Umbrella::Utils_SplitString(item.Path, ".");
            if (fileType.size() != 2)
                return;

            std::string type = fileType.back();
            Log::Msg(item.Path);

            auto buildMehtod = GetTypeBuild(type);
            buildMehtod->SetBuildPath(GetContentPath() + item.Path);
            std::string buildPathAsset = GetBuildPath();
            buildPathAsset += item.BuildPath;
            buildMehtod->Build(buildPathAsset);

            return;
        }
    }
}
