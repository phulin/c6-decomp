#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class PseudoYield; }
namespace GameCore::Definition { class Unit; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class UnitPseudoYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPseudoYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23244f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2324500
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::PseudoYield * pseudoYieldReference);
};

} // namespace GameCore::Definition
