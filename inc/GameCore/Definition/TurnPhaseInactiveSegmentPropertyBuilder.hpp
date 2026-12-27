#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class TurnPhase; }
namespace GameCore::Definition { class TurnSegment; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class TurnPhaseInactiveSegmentPropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TurnPhaseInactiveSegmentPropertyBuilder> {
public:
    // XP2 declaration 0x2323830
    static const char * GetPropertySql();
    // XP2 declaration 0x2323840
    static void AssignProperty(GameCore::Definition::TurnPhase * turnPhase, const GameCore::Definition::TurnSegment * inactiveSegment);
};

} // namespace GameCore::Definition
