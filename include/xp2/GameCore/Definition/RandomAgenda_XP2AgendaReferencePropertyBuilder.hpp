#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class RandomAgenda_XP2AgendaReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::RandomAgenda_XP2AgendaReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229c730
    static const char * GetPropertySql();
    // XP2 declaration 0x229c770
    static void AssignProperty(GameCore::Definition::RandomAgenda_XP2 * randomAgenda_XP2, const GameCore::Definition::Agenda * agendaReference);
};

} // namespace xp2::GameCore::Definition
