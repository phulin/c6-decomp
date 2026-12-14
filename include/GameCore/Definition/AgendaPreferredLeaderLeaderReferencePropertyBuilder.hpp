#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class AgendaPreferredLeaderLeaderReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::AgendaPreferredLeaderLeaderReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2282ce0
    static const char * GetPropertySql();
    // XP2 declaration 0x2282d70
    static void AssignProperty(GameCore::Definition::AgendaPreferredLeader * agendaPreferredLeader, const GameCore::Definition::Leader * leaderReference);
};

} // namespace GameCore::Definition
