#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class TurnPhaseInactiveSegmentPropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::TurnPhaseInactiveSegmentPropertyBuilder">> {
public:
    // XP2 declaration 0x2323830
    static const char * GetPropertySql();
    // XP2 declaration 0x2323840
    static void AssignProperty(GameCore::Definition::TurnPhase * turnPhase, const GameCore::Definition::TurnSegment * inactiveSegment);
};

} // namespace xp2::GameCore::Definition
