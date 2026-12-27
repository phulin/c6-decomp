#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class UnitAbilityModifier; }

namespace GameCore::Definition {

class UnitAbilityModifierCollectionBuilder {
public:
    // XP2 declaration 0x221c460
    static GameCore::Definition::UnitAbilityModifier * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221c500
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221c510
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
