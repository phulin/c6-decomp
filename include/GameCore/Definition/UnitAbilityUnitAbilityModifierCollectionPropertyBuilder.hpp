#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitAbilityUnitAbilityModifierCollectionPropertyBuilder : public CollectionPropertyBuilder<UnitAbilityUnitAbilityModifierCollectionPropertyBuilder, UnitAbilityModifierReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::UnitAbility * unitAbility, GameCore::Definition::UnitAbilityModifierReferenceCollection && unitAbilityModifierCollection);
};

} // namespace GameCore::Definition
