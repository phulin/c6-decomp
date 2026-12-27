#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class BarbarianTribe_MapConditionSet; }

namespace GameCore::Definition {

class BarbarianTribe_MapConditionSetCollectionBuilder {
public:
    // XP2 declaration 0x21eabc0
    static GameCore::Definition::BarbarianTribe_MapConditionSet * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eaca0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eacb0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
