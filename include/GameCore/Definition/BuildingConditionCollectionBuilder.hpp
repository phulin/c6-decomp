#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class BuildingConditionCollectionBuilder {
public:
    // XP2 declaration 0x21ed730
    static GameCore::Definition::BuildingCondition * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
