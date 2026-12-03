#pragma once
#include "BuildContentMethod.h"

namespace Asset
{
    class CopyFileBuildContentIntegration : public BuilContentMethod
    {
        public:
            void Build() override;
    };
} // namespace Asset
