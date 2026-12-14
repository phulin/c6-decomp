#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class ExclusiveAgendaAgendaTwoReferencePropertyBuilder : public ScalerPropertyBuilder<ExclusiveAgendaAgendaTwoReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::ExclusiveAgenda * exclusiveAgenda, const GameCore::Definition::Agenda * agendaTwoReference);
};

} // namespace GameCore::Definition
