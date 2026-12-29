#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class Unit; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class UnitPrereqDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPrereqDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324460
    static const char * GetPropertySql();
    // XP2 declaration 0x2324470
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::District * prereqDistrictReference);
};

} // namespace GameCore::Definition
