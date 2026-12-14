#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class BarbarianTribe_UnitConditionCollectionBuilder {
public:
    // XP2 declaration 0x21eadd0
    static GameCore::Definition::BarbarianTribe_UnitCondition * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eaed0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eaee0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
