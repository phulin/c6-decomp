#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class RandomEventYieldCollectionPropertyBuilder : public CollectionPropertyBuilder<RandomEventYieldCollectionPropertyBuilder, RandomEvent_YieldReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::RandomEvent * randomEvent, GameCore::Definition::RandomEvent_YieldReferenceCollection && yieldCollection);
};

} // namespace GameCore::Definition
