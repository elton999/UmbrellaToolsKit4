#include "AssetsManager.h"

void Asset::AssetManager::AddFile(Asset::File* file)
{
}

bool Asset::AssetManager::HasFile(std::string path)
{
    return false;
}

bool Asset::AssetManager::HasFileById(std::string id)
{
    return false;
}

void Asset::AssetManager::RemoveFileById(std::string id)
{
}

void Asset::AssetManager::ScanPath(std::string path)
{
}

std::list<Asset::File*> Asset::AssetManager::GetAllFiles()
{
    return {};
}

bool Asset::AssetManager::HasFolder(std::string path)
{
    return false;
}

Asset::FolderTree* Asset::AssetManager::GetFolderTreeByPath(std::string path)
{
    return {};
}

std::string Asset::AssetManager::GetContentList()
{
    return "";
}
