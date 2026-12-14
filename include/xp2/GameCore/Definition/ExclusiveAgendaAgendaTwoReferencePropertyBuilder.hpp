#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class ExclusiveAgendaAgendaTwoReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::ExclusiveAgendaAgendaTwoReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2292960
    static const char * GetPropertySql();
    // XP2 declaration 0x2292970
    static void AssignProperty(GameCore::Definition::ExclusiveAgenda * exclusiveAgenda, const GameCore::Definition::Agenda * agendaTwoReference);
};

} // namespace xp2::GameCore::Definition
