#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class EraStartingBuildingCollectionPropertyBuilder : public CollectionPropertyBuilder<EraStartingBuildingCollectionPropertyBuilder, StartingBuildingReferenceCollection> {
public:
    // XP2 declaration 0x2291670
    static const char * GetPropertySql();
    // XP2 declaration 0x2291680
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::StartingBuildingReferenceCollection && startingBuildingCollection);
};

} // namespace GameCore::Definition
