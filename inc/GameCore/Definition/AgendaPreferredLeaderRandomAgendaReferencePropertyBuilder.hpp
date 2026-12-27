#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class AgendaPreferredLeader; }
namespace GameCore::Definition { class RandomAgenda; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2282da0
    static const char * GetPropertySql();
    // XP2 declaration 0x2282db0
    static void AssignProperty(GameCore::Definition::AgendaPreferredLeader * agendaPreferredLeader, const GameCore::Definition::RandomAgenda * randomAgendaReference);
};

} // namespace GameCore::Definition
