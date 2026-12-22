#pragma once
#include <list>
#include <string>

namespace Asset
{
    struct File
    {
            std::string Id;
            std::string Name;
            std::string Path;
    };

    struct FolderTree
    {
            std::string Name;
            FolderTree* ParentFolder;
            std::list<FolderTree*> Folder = {};
            std::list<File*> Files = {};
            bool Valid = false;
    };

    class AssetManager
    {
        private:
            FolderTree* _directoryNavegation = {};
            std::list<File*> _allFiles = {};

        public:
            void AddFile(File* file);
            bool HasFile(std::string path);
            bool HasFileById(std::string id);
            void RemoveFileById(std::string id);

            void ScanPath(std::string path);
            std::list<File*> GetAllFiles();
            bool HasFolder(std::string path);
            FolderTree* GetFolderTreeByPath(std::string path);
            std::string GetContentList();
    };
} // namespace Asset
