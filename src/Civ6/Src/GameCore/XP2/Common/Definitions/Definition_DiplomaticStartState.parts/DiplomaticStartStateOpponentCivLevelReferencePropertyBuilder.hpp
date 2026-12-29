#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class CivilizationLevel; }
namespace GameCore::Definition { class DiplomaticStartState; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228c140
    static const char * GetPropertySql();
    // XP2 declaration 0x228c1a0
    static void AssignProperty(GameCore::Definition::DiplomaticStartState * diplomaticStartState, const GameCore::Definition::CivilizationLevel * opponentCivLevelReference);
};

} // namespace GameCore::Definition
