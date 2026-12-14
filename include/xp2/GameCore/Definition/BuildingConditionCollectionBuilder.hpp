#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class BuildingConditionCollectionBuilder {
public:
    // XP2 declaration 0x21ed730
    static GameCore::Definition::BuildingCondition * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ed7d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ed7e0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
