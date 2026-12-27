#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Unit; }

#include "GameCore/Definition/BuildingReferenceCollection.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

class UnitPrereqBuildingCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitPrereqBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building> > {
public:
    // XP2 declaration 0x2324400
    static const char * GetPropertySql();
    // XP2 declaration 0x2324410
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::BuildingReferenceCollection && prereqBuildingCollection);
};

} // namespace GameCore::Definition
