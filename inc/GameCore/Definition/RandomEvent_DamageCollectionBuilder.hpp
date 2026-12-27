#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class RandomEvent_Damage; }

namespace GameCore::Definition {

class RandomEvent_DamageCollectionBuilder {
public:
    // XP2 declaration 0x2208d20
    static GameCore::Definition::RandomEvent_Damage * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2208f80
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2208f90
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
