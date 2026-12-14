#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder : public ScalerPropertyBuilder<AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::AgendaPreferredLeader * agendaPreferredLeader, const GameCore::Definition::RandomAgenda * randomAgendaReference);
};

} // namespace GameCore::Definition
