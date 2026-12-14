#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class AgendaPreferredLeaderLeaderReferencePropertyBuilder : public ScalerPropertyBuilder<AgendaPreferredLeaderLeaderReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::AgendaPreferredLeader * agendaPreferredLeader, const GameCore::Definition::Leader * leaderReference);
};

} // namespace GameCore::Definition
