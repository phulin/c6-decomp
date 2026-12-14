#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class LeaderTraitCollectionPropertyBuilder : public CollectionPropertyBuilder<LeaderTraitCollectionPropertyBuilder, TraitReferenceCollection> {
public:
    // XP2 declaration 0x22997a0
    static const char * GetPropertySql();
    // XP2 declaration 0x22997b0
    static void AssignProperty(GameCore::Definition::Leader * leader, GameCore::Definition::TraitReferenceCollection && traitCollection);
};

} // namespace GameCore::Definition
