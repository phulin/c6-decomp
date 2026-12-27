#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Unit; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/UnitReferenceCollection.hpp"

namespace GameCore::Definition {

class BuildingUnitsPermittedCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingUnitsPermittedCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> > {
public:
    // XP2 declaration 0x2286320
    static const char * GetPropertySql();
    // XP2 declaration 0x2286360
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::UnitReferenceCollection && unitsPermittedCollection);
};

} // namespace GameCore::Definition
