#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class EraStartingCivicBoostedCollectionPropertyBuilder : public CollectionPropertyBuilder<EraStartingCivicBoostedCollectionPropertyBuilder, StartingBoostedCivicReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::StartingBoostedCivicReferenceCollection && startingCivicBoostedCollection);
};

} // namespace GameCore::Definition
