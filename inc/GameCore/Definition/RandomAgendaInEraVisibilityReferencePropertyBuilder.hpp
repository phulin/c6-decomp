#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class RandomAgendaInEra; }
namespace GameCore::Definition { class Visibility; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class RandomAgendaInEraVisibilityReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomAgendaInEraVisibilityReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229c700
    static const char * GetPropertySql();
    // XP2 declaration 0x229c710
    static void AssignProperty(GameCore::Definition::RandomAgendaInEra * randomAgendaInEra, const GameCore::Definition::Visibility * visibilityReference);
};

} // namespace GameCore::Definition
