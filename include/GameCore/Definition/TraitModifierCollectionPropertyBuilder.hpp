#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class TraitModifierCollectionPropertyBuilder : public CollectionPropertyBuilder<TraitModifierCollectionPropertyBuilder, TraitModifierReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Trait * trait, GameCore::Definition::TraitModifierReferenceCollection && modifierCollection);
};

} // namespace GameCore::Definition
