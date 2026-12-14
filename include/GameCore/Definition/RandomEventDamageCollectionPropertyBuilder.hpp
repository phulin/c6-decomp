#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class RandomEventDamageCollectionPropertyBuilder : public CollectionPropertyBuilder<RandomEventDamageCollectionPropertyBuilder, RandomEvent_DamageReferenceCollection> {
public:
    // XP2 declaration 0x229c7c0
    static const char * GetPropertySql();
    // XP2 declaration 0x229c880
    static void AssignProperty(GameCore::Definition::RandomEvent * randomEvent, GameCore::Definition::RandomEvent_DamageReferenceCollection && damageCollection);
};

} // namespace GameCore::Definition
