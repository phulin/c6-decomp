#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class DiplomaticStartState; }
namespace GameCore::Definition { class DiplomaticState; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class DiplomaticStartStateDiplomaticStateReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticStartStateDiplomaticStateReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228c0f0
    static const char * GetPropertySql();
    // XP2 declaration 0x228c120
    static void AssignProperty(GameCore::Definition::DiplomaticStartState * diplomaticStartState, const GameCore::Definition::DiplomaticState * diplomaticStateReference);
};

} // namespace GameCore::Definition
