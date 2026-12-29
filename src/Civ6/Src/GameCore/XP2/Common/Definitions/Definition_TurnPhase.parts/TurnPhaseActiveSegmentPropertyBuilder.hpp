#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class TurnPhase; }
namespace GameCore::Definition { class TurnSegment; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class TurnPhaseActiveSegmentPropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TurnPhaseActiveSegmentPropertyBuilder> {
public:
    // XP2 declaration 0x2323790
    static const char * GetPropertySql();
    // XP2 declaration 0x2323800
    static void AssignProperty(GameCore::Definition::TurnPhase * turnPhase, const GameCore::Definition::TurnSegment * activeSegment);
};

} // namespace GameCore::Definition
