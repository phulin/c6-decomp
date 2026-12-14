#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class TurnPhaseActiveSegmentPropertyBuilder : public ScalerPropertyBuilder<TurnPhaseActiveSegmentPropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::TurnPhase * turnPhase, const GameCore::Definition::TurnSegment * activeSegment);
};

} // namespace GameCore::Definition
