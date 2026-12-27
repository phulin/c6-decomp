#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Civic; }

#include "GameCore/Definition/BuildingReferenceCollection.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

class CivicBuildingCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicBuildingCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building> > {
public:
    // XP2 declaration 0x22880c0
    static const char * GetPropertySql();
    // XP2 declaration 0x22880d0
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::BuildingReferenceCollection && buildingCollectionReference);
};

} // namespace GameCore::Definition
