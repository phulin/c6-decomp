#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class RandomAgendaAgendaReferencePropertyBuilder : public ScalerPropertyBuilder<RandomAgendaAgendaReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229bea0
    static const char * GetPropertySql();
    // XP2 declaration 0x229bed0
    static void AssignProperty(GameCore::Definition::RandomAgenda * randomAgenda, const GameCore::Definition::Agenda * agendaReference);
};

} // namespace GameCore::Definition
