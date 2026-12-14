#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingGreatWorkCollectionPropertyBuilder : public CollectionPropertyBuilder<BuildingGreatWorkCollectionPropertyBuilder, Building_GreatWorkReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_GreatWorkReferenceCollection && greatWorkCollection);
};

} // namespace GameCore::Definition
