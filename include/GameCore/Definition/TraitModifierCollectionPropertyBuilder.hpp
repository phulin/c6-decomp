#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class TraitModifierCollectionPropertyBuilder : public CollectionPropertyBuilder<TraitModifierCollectionPropertyBuilder, TraitModifierReferenceCollection> {
public:
    // XP2 declaration 0x2323300
    static const char * GetPropertySql();
    // XP2 declaration 0x2323390
    static void AssignProperty(GameCore::Definition::Trait * trait, GameCore::Definition::TraitModifierReferenceCollection && modifierCollection);
};

} // namespace GameCore::Definition
