#include "BuildListResource.h"

void Asset::BuildListResource::SetBuidlPath(std::string path)
{
}

std::string Asset::BuildListResource::GetBuildPath()
{
    return "";
}

void Asset::BuildListResource::AddAsset(Asset::AssetBuildSettings asset)
{
}

bool Asset::BuildListResource::HasAsset(Asset::AssetBuildSettings asset)
{
    return false;
}

bool Asset::BuildListResource::HasAssetId(std::string id)
{
    return false;
}

void Asset::BuildListResource::RemoveAsset(std::string id)
{
}

void Asset::BuildListResource::AddTypeBuild(std::string type, Asset::BuildContentMethod buildMethod)
{
}

bool Asset::BuildListResource::HasTypeBuild(std::string type)
{
    return false;
}

void Asset::BuildListResource::BuildAllAssets()
{
}

void Asset::BuildListResource::BuildAsset(std::string id)
{
}
