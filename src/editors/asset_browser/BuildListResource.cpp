#include "BuildListResource.h"
#include "../../engine/core/Utils.cpp"
#include "../../engine/core/debug/Log.h"
#include "content_build/BuildContentMethod.h"

void Asset::BuildListResource::Load(std::string path)
{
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
        return {};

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
            std::list<std::string> fileType = utils_splitString(item.Path, ".");
            if (fileType.size() != 2)
                return;

            std::string type = fileType.back();
            Log::Msg(item.Path);

            Asset::BuildContentMethod* buildMehtod = GetTypeBuild(type);
            buildMehtod->SetBuildPath(item.Path);
            buildMehtod->Build(item.BuildPath);

            return;
        }
    }
}
