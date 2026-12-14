#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class UnitCaptureBecomeUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::UnitCaptureBecomeUnitReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2324db0
    static const char * GetPropertySql();
    // XP2 declaration 0x2324dc0
    static void AssignProperty(GameCore::Definition::UnitCapture * unitCapture, const GameCore::Definition::Unit * becomeUnitReference);
};

} // namespace xp2::GameCore::Definition
