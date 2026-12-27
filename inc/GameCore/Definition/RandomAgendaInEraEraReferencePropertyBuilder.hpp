#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Era; }
namespace GameCore::Definition { class RandomAgendaInEra; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class RandomAgendaInEraEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomAgendaInEraEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229c6d0
    static const char * GetPropertySql();
    // XP2 declaration 0x229c6e0
    static void AssignProperty(GameCore::Definition::RandomAgendaInEra * randomAgendaInEra, const GameCore::Definition::Era * eraReference);
};

} // namespace GameCore::Definition
