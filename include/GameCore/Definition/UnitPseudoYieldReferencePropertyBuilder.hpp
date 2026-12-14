#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitPseudoYieldReferencePropertyBuilder : public ScalerPropertyBuilder<UnitPseudoYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23244f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2324500
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::PseudoYield * pseudoYieldReference);
};

} // namespace GameCore::Definition
