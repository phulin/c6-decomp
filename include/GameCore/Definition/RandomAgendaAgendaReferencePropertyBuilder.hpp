#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class RandomAgendaAgendaReferencePropertyBuilder : public ScalerPropertyBuilder<RandomAgendaAgendaReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::RandomAgenda * randomAgenda, const GameCore::Definition::Agenda * agendaReference);
};

} // namespace GameCore::Definition
