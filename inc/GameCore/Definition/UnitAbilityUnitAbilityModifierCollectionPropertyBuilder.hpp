#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class UnitAbility; }
namespace GameCore::Definition { class UnitAbilityModifier; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/UnitAbilityModifierReferenceCollection.hpp"

namespace GameCore::Definition {

class UnitAbilityUnitAbilityModifierCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitAbilityUnitAbilityModifierCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier> > {
public:
    // XP2 declaration 0x2324990
    static const char * GetPropertySql();
    // XP2 declaration 0x2324a30
    static void AssignProperty(GameCore::Definition::UnitAbility * unitAbility, GameCore::Definition::UnitAbilityModifierReferenceCollection && unitAbilityModifierCollection);
};

} // namespace GameCore::Definition
