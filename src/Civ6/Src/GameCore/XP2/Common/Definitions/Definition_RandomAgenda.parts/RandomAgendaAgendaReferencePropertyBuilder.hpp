#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Agenda; }
namespace GameCore::Definition { class RandomAgenda; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class RandomAgendaAgendaReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomAgendaAgendaReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229bea0
    static const char * GetPropertySql();
    // XP2 declaration 0x229bed0
    static void AssignProperty(GameCore::Definition::RandomAgenda * randomAgenda, const GameCore::Definition::Agenda * agendaReference);
};

} // namespace GameCore::Definition
