#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Unit; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class BuildingUnitsPermittedCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingUnitsPermittedCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> > {
public:
    // XP2 declaration 0x2286320
    static const char * GetPropertySql();
    // XP2 declaration 0x2286360
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::UnitReferenceCollection && unitsPermittedCollection);
};

} // namespace GameCore::Definition
