#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class LeaderTraitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::LeaderTraitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>">> {
public:
    // XP2 declaration 0x22997a0
    static const char * GetPropertySql();
    // XP2 declaration 0x22997b0
    static void AssignProperty(GameCore::Definition::Leader * leader, GameCore::Definition::TraitReferenceCollection && traitCollection);
};

} // namespace xp2::GameCore::Definition
