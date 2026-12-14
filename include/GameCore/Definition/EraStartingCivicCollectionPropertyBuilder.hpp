#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class EraStartingCivicCollectionPropertyBuilder : public CollectionPropertyBuilder<EraStartingCivicCollectionPropertyBuilder, StartingCivicReferenceCollection> {
public:
    // XP2 declaration 0x2291a20
    static const char * GetPropertySql();
    // XP2 declaration 0x2291a30
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::StartingCivicReferenceCollection && startingCivicCollection);
};

} // namespace GameCore::Definition
