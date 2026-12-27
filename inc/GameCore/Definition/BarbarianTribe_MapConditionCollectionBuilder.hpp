#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class BarbarianTribe_MapCondition; }

namespace GameCore::Definition {

class BarbarianTribe_MapConditionCollectionBuilder {
public:
    // XP2 declaration 0x21ea950
    static GameCore::Definition::BarbarianTribe_MapCondition * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eaad0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eaae0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
