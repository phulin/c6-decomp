#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class BarbarianTribe_MapConditionSetCollectionBuilder {
public:
    // XP2 declaration 0x21eabc0
    static GameCore::Definition::BarbarianTribe_MapConditionSet * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eaca0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eacb0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
