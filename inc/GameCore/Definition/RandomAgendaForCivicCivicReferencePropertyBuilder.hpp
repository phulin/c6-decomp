#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class RandomAgendaForCivic; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class RandomAgendaForCivicCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomAgendaForCivicCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229c5b0
    static const char * GetPropertySql();
    // XP2 declaration 0x229c5c0
    static void AssignProperty(GameCore::Definition::RandomAgendaForCivic * randomAgendaForCivic, const GameCore::Definition::Civic * civicReference);
};

} // namespace GameCore::Definition
