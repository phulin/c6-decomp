#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class StartingBoostedTechnologyCollectionBuilder {
public:
    // XP2 declaration 0x2218680
    static GameCore::Definition::StartingBoostedTechnology * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2218720
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2218730
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
