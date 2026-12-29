#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Leader; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class LeaderInheritLeaderReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::LeaderInheritLeaderReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22993d0
    static const char * GetPropertySql();
    // XP2 declaration 0x22993e0
    static void AssignProperty(GameCore::Definition::Leader * leader, const GameCore::Definition::Leader * inheritLeaderReference);
};

} // namespace GameCore::Definition
