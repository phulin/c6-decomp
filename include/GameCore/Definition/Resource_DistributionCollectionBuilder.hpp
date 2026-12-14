#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Resource_DistributionCollectionBuilder {
public:
    // XP2 declaration 0x2215cb0
    static GameCore::Definition::Resource_Distribution * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
