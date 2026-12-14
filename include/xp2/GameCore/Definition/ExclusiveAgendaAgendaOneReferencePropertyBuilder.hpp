#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class ExclusiveAgendaAgendaOneReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::ExclusiveAgendaAgendaOneReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2292900
    static const char * GetPropertySql();
    // XP2 declaration 0x2292940
    static void AssignProperty(GameCore::Definition::ExclusiveAgenda * exclusiveAgenda, const GameCore::Definition::Agenda * agendaOneReference);
};

} // namespace xp2::GameCore::Definition
