#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Technology; }
namespace GameCore::Definition { class Unit; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class UnitPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324490
    static const char * GetPropertySql();
    // XP2 declaration 0x23244a0
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace GameCore::Definition
