#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class District; }

#include "GameCore/Definition/BuildingReferenceCollection.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

class DistrictBuildingCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictBuildingCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building> > {
public:
    // XP2 declaration 0x228dc70
    static const char * GetPropertySql();
    // XP2 declaration 0x228dc80
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::BuildingReferenceCollection && buildingCollectionReference);
};

} // namespace GameCore::Definition
