#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingUnitsPermittedCollectionPropertyBuilder : public CollectionPropertyBuilder<BuildingUnitsPermittedCollectionPropertyBuilder, UnitReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::UnitReferenceCollection && unitsPermittedCollection);
};

} // namespace GameCore::Definition
