#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class UnitAbilityUnitAbilityModifierCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::UnitAbilityUnitAbilityModifierCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier>">> {
public:
    // XP2 declaration 0x2324990
    static const char * GetPropertySql();
    // XP2 declaration 0x2324a30
    static void AssignProperty(GameCore::Definition::UnitAbility * unitAbility, GameCore::Definition::UnitAbilityModifierReferenceCollection && unitAbilityModifierCollection);
};

} // namespace xp2::GameCore::Definition
