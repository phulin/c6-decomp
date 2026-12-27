#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class DiplomaticState; }
namespace GameCore::Definition { class DiplomaticStateAction; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticStateActionTransitionStateReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticStateActionTransitionStateReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228c990
    static const char * GetPropertySql();
    // XP2 declaration 0x228c9a0
    static void AssignProperty(GameCore::Definition::DiplomaticStateAction * diplomaticStateAction, const GameCore::Definition::DiplomaticState * transitionStateReference);
};

} // namespace GameCore::Definition
