#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Agenda; }
namespace GameCore::Definition { class RandomAgenda_XP2; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class RandomAgenda_XP2AgendaReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomAgenda_XP2AgendaReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229c730
    static const char * GetPropertySql();
    // XP2 declaration 0x229c770
    static void AssignProperty(GameCore::Definition::RandomAgenda_XP2 * randomAgenda_XP2, const GameCore::Definition::Agenda * agendaReference);
};

} // namespace GameCore::Definition
