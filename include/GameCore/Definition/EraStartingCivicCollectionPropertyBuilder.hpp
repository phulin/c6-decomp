#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class EraStartingCivicCollectionPropertyBuilder : public CollectionPropertyBuilder<EraStartingCivicCollectionPropertyBuilder, StartingCivicReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::StartingCivicReferenceCollection && startingCivicCollection);
};

} // namespace GameCore::Definition
