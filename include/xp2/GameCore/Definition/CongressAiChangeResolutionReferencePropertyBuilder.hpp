#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class CongressAiChangeResolutionReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::CongressAiChangeResolutionReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228bb70
    static const char * GetPropertySql();
    // XP2 declaration 0x228bb80
    static void AssignProperty(GameCore::Definition::CongressAiChange * congressAiChange, const GameCore::Definition::Resolution * resolutionReference);
};

} // namespace xp2::GameCore::Definition
