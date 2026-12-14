#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class ResourceIndustryCollectionBuilder {
public:
    // XP2 declaration 0x2215860
    static GameCore::Definition::ResourceIndustry * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
