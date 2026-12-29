#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Technology; }
namespace GameCore::Definition { class Unit; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class UnitObsoleteTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitObsoleteTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23243d0
    static const char * GetPropertySql();
    // XP2 declaration 0x23243e0
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Technology * obsoleteTechReference);
};

} // namespace GameCore::Definition
