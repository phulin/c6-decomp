#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class AgendaPreferredLeader; }
namespace GameCore::Definition { class Leader; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class AgendaPreferredLeaderLeaderReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::AgendaPreferredLeaderLeaderReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2282ce0
    static const char * GetPropertySql();
    // XP2 declaration 0x2282d70
    static void AssignProperty(GameCore::Definition::AgendaPreferredLeader * agendaPreferredLeader, const GameCore::Definition::Leader * leaderReference);
};

} // namespace GameCore::Definition
