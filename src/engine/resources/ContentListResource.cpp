#include "ContentListResource.h"

void Umbrella::ContentListResource::Load(std::string path)
{
}

void Umbrella::ContentListResource::Unload()
{
}

void Umbrella::ContentListResource::AddNewTypeFile(std::string filetype, ResourceContentIntegration resourceIntegration)
{
}

bool Umbrella::ContentListResource::HasTypeFile(std::string fileType)
{
    return false;
}

void Umbrella::ContentListResource::AddAsset(std::string path)
{
}

bool Umbrella::ContentListResource::HasAsset(std::string path)
{
    return false;
}

std::string Umbrella::ContentListResource::GetAssetId(std::string path)
{
    return "";
}

Umbrella::ResourceSettings Umbrella::ContentListResource::GetAssetById(std::string id)
{
    return {};
}

void Umbrella::ContentListResource::BuildAsset(std::string id)
{
}

void Umbrella::ContentListResource::SetBuildPath(std::string path)
{
}

std::string Umbrella::ContentListResource::GetBuildPath()
{
    return "";
}

void Umbrella::ContentListResource::SetContentPath(std::string path)
{
}

std::string Umbrella::ContentListResource::GetContentPath()
{
    return "";
}
