#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Leader; }
namespace GameCore::Definition { class Trait; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/TraitReferenceCollection.hpp"

namespace GameCore::Definition {

class LeaderTraitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::LeaderTraitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait> > {
public:
    // XP2 declaration 0x22997a0
    static const char * GetPropertySql();
    // XP2 declaration 0x22997b0
    static void AssignProperty(GameCore::Definition::Leader * leader, GameCore::Definition::TraitReferenceCollection && traitCollection);
};

} // namespace GameCore::Definition
