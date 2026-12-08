#pragma once
#include "BuildContentMethod.h"

namespace Asset
{
    class CopyFileBuildContentIntegration : public Asset::BuildContentMethod
    {
        public:
            void Build(std::string path) override;
    };
} // namespace Asset
