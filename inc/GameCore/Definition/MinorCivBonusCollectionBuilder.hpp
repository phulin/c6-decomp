#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class MinorCivBonus; }

namespace GameCore::Definition {

class MinorCivBonusCollectionBuilder {
public:
    // XP2 declaration 0x22027a0
    static GameCore::Definition::MinorCivBonus * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2202840
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2202850
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
