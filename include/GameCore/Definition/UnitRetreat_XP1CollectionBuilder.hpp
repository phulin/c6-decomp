#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class UnitRetreat_XP1CollectionBuilder {
public:
    // XP2 declaration 0x221e110
    static GameCore::Definition::UnitRetreat_XP1 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
