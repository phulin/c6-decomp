#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class RandomEvent_DamageCollectionBuilder {
public:
    // XP2 declaration 0x2208d20
    static GameCore::Definition::RandomEvent_Damage * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
