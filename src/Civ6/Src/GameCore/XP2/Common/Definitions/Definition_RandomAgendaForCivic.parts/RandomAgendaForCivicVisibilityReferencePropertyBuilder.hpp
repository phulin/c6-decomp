#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class RandomAgendaForCivic; }
namespace GameCore::Definition { class Visibility; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class RandomAgendaForCivicVisibilityReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomAgendaForCivicVisibilityReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229c5e0
    static const char * GetPropertySql();
    // XP2 declaration 0x229c640
    static void AssignProperty(GameCore::Definition::RandomAgendaForCivic * randomAgendaForCivic, const GameCore::Definition::Visibility * visibilityReference);
};

} // namespace GameCore::Definition
