#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class MajorStartingUnitUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::MajorStartingUnitUnitReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2299850
    static const char * GetPropertySql();
    // XP2 declaration 0x2299860
    static void AssignProperty(GameCore::Definition::MajorStartingUnit * majorStartingUnit, const GameCore::Definition::Unit * unitReference);
};

} // namespace xp2::GameCore::Definition
