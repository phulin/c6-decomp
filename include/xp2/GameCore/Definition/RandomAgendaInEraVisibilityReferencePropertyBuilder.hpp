#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class RandomAgendaInEraVisibilityReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::RandomAgendaInEraVisibilityReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229c700
    static const char * GetPropertySql();
    // XP2 declaration 0x229c710
    static void AssignProperty(GameCore::Definition::RandomAgendaInEra * randomAgendaInEra, const GameCore::Definition::Visibility * visibilityReference);
};

} // namespace xp2::GameCore::Definition
