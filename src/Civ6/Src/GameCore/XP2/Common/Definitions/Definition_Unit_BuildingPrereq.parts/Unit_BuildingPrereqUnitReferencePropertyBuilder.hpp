#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Unit; }
namespace GameCore::Definition { class Unit_BuildingPrereq; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Unit_BuildingPrereqUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Unit_BuildingPrereqUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23257a0
    static const char * GetPropertySql();
    // XP2 declaration 0x23257b0
    static void AssignProperty(GameCore::Definition::Unit_BuildingPrereq * unit_BuildingPrereq, const GameCore::Definition::Unit * unitReference);
};

} // namespace GameCore::Definition
