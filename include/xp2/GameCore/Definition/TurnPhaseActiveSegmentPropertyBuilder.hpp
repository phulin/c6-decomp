#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class TurnPhaseActiveSegmentPropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::TurnPhaseActiveSegmentPropertyBuilder">> {
public:
    // XP2 declaration 0x2323790
    static const char * GetPropertySql();
    // XP2 declaration 0x2323800
    static void AssignProperty(GameCore::Definition::TurnPhase * turnPhase, const GameCore::Definition::TurnSegment * activeSegment);
};

} // namespace xp2::GameCore::Definition
