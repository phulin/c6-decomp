#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class ResourceIndustryCollectionBuilder {
public:
    // XP2 declaration 0x2215860
    static GameCore::Definition::ResourceIndustry * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2215960
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2215970
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
