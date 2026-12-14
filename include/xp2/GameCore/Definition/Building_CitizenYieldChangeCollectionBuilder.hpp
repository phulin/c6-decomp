#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Building_CitizenYieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x21edc00
    static GameCore::Definition::Building_CitizenYieldChange * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21edcc0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21edcd0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
