#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class RandomAgendaInEraEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::RandomAgendaInEraEraReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229c6d0
    static const char * GetPropertySql();
    // XP2 declaration 0x229c6e0
    static void AssignProperty(GameCore::Definition::RandomAgendaInEra * randomAgendaInEra, const GameCore::Definition::Era * eraReference);
};

} // namespace xp2::GameCore::Definition
