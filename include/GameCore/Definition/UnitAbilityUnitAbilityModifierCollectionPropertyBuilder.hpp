#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitAbilityUnitAbilityModifierCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::UnitAbilityUnitAbilityModifierCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier>">> {
public:
    // XP2 declaration 0x2324990
    static const char * GetPropertySql();
    // XP2 declaration 0x2324a30
    static void AssignProperty(GameCore::Definition::UnitAbility * unitAbility, GameCore::Definition::UnitAbilityModifierReferenceCollection && unitAbilityModifierCollection);
};

} // namespace GameCore::Definition
