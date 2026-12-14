#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class ExclusiveAgendaAgendaOneReferencePropertyBuilder : public ScalerPropertyBuilder<ExclusiveAgendaAgendaOneReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::ExclusiveAgenda * exclusiveAgenda, const GameCore::Definition::Agenda * agendaOneReference);
};

} // namespace GameCore::Definition
