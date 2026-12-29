#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class CongressAiChange; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class CongressAiChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CongressAiChangeYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228bba0
    static const char * GetPropertySql();
    // XP2 declaration 0x228bbb0
    static void AssignProperty(GameCore::Definition::CongressAiChange * congressAiChange, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
