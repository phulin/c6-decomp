#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class CivilizationLevel; }
namespace GameCore::Definition { class DiplomaticStartState; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228c1c0
    static const char * GetPropertySql();
    // XP2 declaration 0x228c1d0
    static void AssignProperty(GameCore::Definition::DiplomaticStartState * diplomaticStartState, const GameCore::Definition::CivilizationLevel * playerCivLevelReference);
};

} // namespace GameCore::Definition
