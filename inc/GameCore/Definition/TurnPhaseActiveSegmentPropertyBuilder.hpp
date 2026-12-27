#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class TurnPhase; }
namespace GameCore::Definition { class TurnSegment; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class TurnPhaseActiveSegmentPropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TurnPhaseActiveSegmentPropertyBuilder> {
public:
    // XP2 declaration 0x2323790
    static const char * GetPropertySql();
    // XP2 declaration 0x2323800
    static void AssignProperty(GameCore::Definition::TurnPhase * turnPhase, const GameCore::Definition::TurnSegment * activeSegment);
};

} // namespace GameCore::Definition
