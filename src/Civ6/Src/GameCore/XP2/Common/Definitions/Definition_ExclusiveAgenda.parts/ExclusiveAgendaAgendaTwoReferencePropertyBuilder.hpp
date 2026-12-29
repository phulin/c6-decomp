#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Agenda; }
namespace GameCore::Definition { class ExclusiveAgenda; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class ExclusiveAgendaAgendaTwoReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ExclusiveAgendaAgendaTwoReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2292960
    static const char * GetPropertySql();
    // XP2 declaration 0x2292970
    static void AssignProperty(GameCore::Definition::ExclusiveAgenda * exclusiveAgenda, const GameCore::Definition::Agenda * agendaTwoReference);
};

} // namespace GameCore::Definition
