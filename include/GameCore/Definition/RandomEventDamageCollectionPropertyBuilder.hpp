#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class RandomEventDamageCollectionPropertyBuilder : public CollectionPropertyBuilder<RandomEventDamageCollectionPropertyBuilder, RandomEvent_DamageReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::RandomEvent * randomEvent, GameCore::Definition::RandomEvent_DamageReferenceCollection && damageCollection);
};

} // namespace GameCore::Definition
