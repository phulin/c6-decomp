#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class UnitAbility; }

namespace GameCore::Definition {

class UnitAbilityCollectionBuilder {
public:
    // XP2 declaration 0x221c2a0
    static GameCore::Definition::UnitAbility * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221c400
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221c410
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
