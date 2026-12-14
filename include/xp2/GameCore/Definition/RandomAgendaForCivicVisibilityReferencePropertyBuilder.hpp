#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class RandomAgendaForCivicVisibilityReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::RandomAgendaForCivicVisibilityReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229c5e0
    static const char * GetPropertySql();
    // XP2 declaration 0x229c640
    static void AssignProperty(GameCore::Definition::RandomAgendaForCivic * randomAgendaForCivic, const GameCore::Definition::Visibility * visibilityReference);
};

} // namespace xp2::GameCore::Definition
