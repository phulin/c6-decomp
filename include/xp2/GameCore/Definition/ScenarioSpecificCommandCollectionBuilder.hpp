#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class ScenarioSpecificCommandCollectionBuilder {
public:
    // XP2 declaration 0x2217060
    static GameCore::Definition::ScenarioSpecificCommand * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2217140
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2217150
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
