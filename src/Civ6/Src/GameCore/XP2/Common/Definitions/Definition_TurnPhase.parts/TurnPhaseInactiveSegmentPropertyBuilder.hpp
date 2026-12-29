#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class TurnPhase; }
namespace GameCore::Definition { class TurnSegment; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class TurnPhaseInactiveSegmentPropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TurnPhaseInactiveSegmentPropertyBuilder> {
public:
    // XP2 declaration 0x2323830
    static const char * GetPropertySql();
    // XP2 declaration 0x2323840
    static void AssignProperty(GameCore::Definition::TurnPhase * turnPhase, const GameCore::Definition::TurnSegment * inactiveSegment);
};

} // namespace GameCore::Definition
