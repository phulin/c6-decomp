#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class BarbarianTribe_UnitCondition; }

namespace GameCore::Definition {

class BarbarianTribe_UnitConditionCollectionBuilder {
public:
    // XP2 declaration 0x21eadd0
    static GameCore::Definition::BarbarianTribe_UnitCondition * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eaed0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eaee0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
