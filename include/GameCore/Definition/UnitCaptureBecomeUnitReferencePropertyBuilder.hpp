#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitCaptureBecomeUnitReferencePropertyBuilder : public ScalerPropertyBuilder<UnitCaptureBecomeUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324db0
    static const char * GetPropertySql();
    // XP2 declaration 0x2324dc0
    static void AssignProperty(GameCore::Definition::UnitCapture * unitCapture, const GameCore::Definition::Unit * becomeUnitReference);
};

} // namespace GameCore::Definition
