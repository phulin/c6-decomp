#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class EraStartingTechnologyBoostedCollectionPropertyBuilder : public CollectionPropertyBuilder<EraStartingTechnologyBoostedCollectionPropertyBuilder, StartingBoostedTechnologyReferenceCollection> {
public:
    // XP2 declaration 0x2292150
    static const char * GetPropertySql();
    // XP2 declaration 0x22921e0
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::StartingBoostedTechnologyReferenceCollection && startingTechnologyBoostedCollection);
};

} // namespace GameCore::Definition
