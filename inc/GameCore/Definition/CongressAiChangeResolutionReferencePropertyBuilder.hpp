#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class CongressAiChange; }
namespace GameCore::Definition { class Resolution; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class CongressAiChangeResolutionReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CongressAiChangeResolutionReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228bb70
    static const char * GetPropertySql();
    // XP2 declaration 0x228bb80
    static void AssignProperty(GameCore::Definition::CongressAiChange * congressAiChange, const GameCore::Definition::Resolution * resolutionReference);
};

} // namespace GameCore::Definition
