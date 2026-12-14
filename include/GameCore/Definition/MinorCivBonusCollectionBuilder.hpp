#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class MinorCivBonusCollectionBuilder {
public:
    // XP2 declaration 0x22027a0
    static GameCore::Definition::MinorCivBonus * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
