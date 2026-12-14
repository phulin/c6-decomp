#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::UnitYieldReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2324960
    static const char * GetPropertySql();
    // XP2 declaration 0x2324970
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
