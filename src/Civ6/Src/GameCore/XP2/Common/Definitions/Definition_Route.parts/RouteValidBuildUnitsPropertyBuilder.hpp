#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Route; }
namespace GameCore::Definition { class Route_ValidBuildUnit; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class RouteValidBuildUnitsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RouteValidBuildUnitsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Route_ValidBuildUnit> > {
public:
    // XP2 declaration 0x2320620
    static const char * GetPropertySql();
    // XP2 declaration 0x23206b0
    static void AssignProperty(GameCore::Definition::Route * route, GameCore::Definition::Route_ValidBuildUnitReferenceCollection && validBuildUnits);
};

} // namespace GameCore::Definition
