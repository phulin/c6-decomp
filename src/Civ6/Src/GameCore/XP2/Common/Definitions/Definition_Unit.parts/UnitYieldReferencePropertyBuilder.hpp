#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Unit; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class UnitYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324960
    static const char * GetPropertySql();
    // XP2 declaration 0x2324970
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
