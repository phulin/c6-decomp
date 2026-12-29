#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Building_GreatPersonPoint; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class BuildingGreatPersonPointsReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingGreatPersonPointsReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatPersonPoint> > {
public:
    // XP2 declaration 0x2284d30
    static const char * GetPropertySql();
    // XP2 declaration 0x2284dc0
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_GreatPersonPointReferenceCollection && greatPersonPointsReference);
};

} // namespace GameCore::Definition
