#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class TurnPhaseInactiveSegmentPropertyBuilder : public ScalerPropertyBuilder<TurnPhaseInactiveSegmentPropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::TurnPhase * turnPhase, const GameCore::Definition::TurnSegment * inactiveSegment);
};

} // namespace GameCore::Definition
