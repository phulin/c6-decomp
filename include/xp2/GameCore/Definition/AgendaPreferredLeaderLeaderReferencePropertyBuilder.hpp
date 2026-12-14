#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class AgendaPreferredLeaderLeaderReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::AgendaPreferredLeaderLeaderReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2282ce0
    static const char * GetPropertySql();
    // XP2 declaration 0x2282d70
    static void AssignProperty(GameCore::Definition::AgendaPreferredLeader * agendaPreferredLeader, const GameCore::Definition::Leader * leaderReference);
};

} // namespace xp2::GameCore::Definition
