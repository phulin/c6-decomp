#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class CongressAiChange; }
namespace GameCore::Definition { class PseudoYield; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class CongressAiChangePseudoYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CongressAiChangePseudoYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228bb40
    static const char * GetPropertySql();
    // XP2 declaration 0x228bb50
    static void AssignProperty(GameCore::Definition::CongressAiChange * congressAiChange, const GameCore::Definition::PseudoYield * pseudoYieldReference);
};

} // namespace GameCore::Definition
