#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Agenda; }
namespace GameCore::Definition { class ExclusiveAgenda; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class ExclusiveAgendaAgendaOneReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ExclusiveAgendaAgendaOneReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2292900
    static const char * GetPropertySql();
    // XP2 declaration 0x2292940
    static void AssignProperty(GameCore::Definition::ExclusiveAgenda * exclusiveAgenda, const GameCore::Definition::Agenda * agendaOneReference);
};

} // namespace GameCore::Definition
