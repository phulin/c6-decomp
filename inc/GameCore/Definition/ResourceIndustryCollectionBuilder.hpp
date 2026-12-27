#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class ResourceIndustry; }

namespace GameCore::Definition {

class ResourceIndustryCollectionBuilder {
public:
    // XP2 declaration 0x2215860
    static GameCore::Definition::ResourceIndustry * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2215960
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2215970
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
