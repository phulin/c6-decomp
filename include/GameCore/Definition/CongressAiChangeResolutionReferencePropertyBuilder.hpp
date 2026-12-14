#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class CongressAiChangeResolutionReferencePropertyBuilder : public ScalerPropertyBuilder<CongressAiChangeResolutionReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228bb70
    static const char * GetPropertySql();
    // XP2 declaration 0x228bb80
    static void AssignProperty(GameCore::Definition::CongressAiChange * congressAiChange, const GameCore::Definition::Resolution * resolutionReference);
};

} // namespace GameCore::Definition
