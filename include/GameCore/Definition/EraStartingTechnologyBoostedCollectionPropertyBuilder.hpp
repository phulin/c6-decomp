#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class EraStartingTechnologyBoostedCollectionPropertyBuilder : public CollectionPropertyBuilder<EraStartingTechnologyBoostedCollectionPropertyBuilder, StartingBoostedTechnologyReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::StartingBoostedTechnologyReferenceCollection && startingTechnologyBoostedCollection);
};

} // namespace GameCore::Definition
