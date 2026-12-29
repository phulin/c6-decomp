#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Improvement_ValidBuildUnit; }
namespace GameCore::Definition { class Unit; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Improvement_ValidBuildUnitUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidBuildUnitUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298d40
    static const char * GetPropertySql();
    // XP2 declaration 0x2298d70
    static void AssignProperty(GameCore::Definition::Improvement_ValidBuildUnit * improvement_ValidBuildUnit, const GameCore::Definition::Unit * unitReference);
};

} // namespace GameCore::Definition
