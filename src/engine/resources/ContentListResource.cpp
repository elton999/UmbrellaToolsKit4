#include "ContentListResource.h"
#include "../core/UniqueId.h"
#include "platform/FileSystem.h"
#include <iostream>
#include <sstream>
#include <string>

void Umbrella::ContentListResource::Load(std::string path)
{
}

void Umbrella::ContentListResource::Unload()
{
    _contentPath.clear();
    _instanceByType.clear();
}

void Umbrella::ContentListResource::AddNewTypeFile(std::string fileType, ResourceContentIntegration resourceIntegration)
{
    if (HasTypeFile(fileType))
        return;
    _instanceByType.insert({fileType, resourceIntegration});
}

bool Umbrella::ContentListResource::HasTypeFile(std::string fileType)
{
    for (auto item : _instanceByType)
    {
        if (fileType.compare(item.first) == 0)
        {
            return true;
        }
    }
    return false;
}

void Umbrella::ContentListResource::AddAsset(std::string path)
{
    if (HasAsset(path))
        return;

    if (!FileSystem::HasPath(path))
        return;

    std::string fileType = "";
    std::istringstream p(path);

    while (getline(p, fileType, '.'))
    {
    }

    _contentsById.insert({Umbrella::UniqueId::GetId(), {path, fileType}});
}

bool Umbrella::ContentListResource::HasAsset(std::string path)
{
    for (auto item : _contentsById)
    {
        if (path.compare(item.second.Path) == 0)
        {
            return true;
        }
    }
    return false;
}

std::string Umbrella::ContentListResource::GetAssetId(std::string path)
{
    for (auto item : _contentsById)
    {
        if (item.second.Path.compare(path) == 0)
        {
            return item.first;
        }
    }

    return "";
}

Umbrella::ResourceSettings Umbrella::ContentListResource::GetAssetById(std::string id)
{
    for (auto item : _contentsById)
    {
        if (item.first.compare(id) == 0)
        {
            return item.second;
        }
    }
    return {};
}

void Umbrella::ContentListResource::BuildAsset(std::string id)
{
}

void Umbrella::ContentListResource::SetBuildPath(std::string path)
{
    _pathBuild = path;
}

std::string Umbrella::ContentListResource::GetBuildPath()
{
    return _pathBuild;
}

void Umbrella::ContentListResource::SetContentPath(std::string path)
{
    _contentPath = path;
}

std::string Umbrella::ContentListResource::GetContentPath()
{
    return _contentPath;
}
