#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class GreatPersonIndividual; }
namespace GameCore::Definition { class GreatWork; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class GreatWorkGreatPersonReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatWorkGreatPersonReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22964a0
    static const char * GetPropertySql();
    // XP2 declaration 0x22964b0
    static void AssignProperty(GameCore::Definition::GreatWork * greatWork, const GameCore::Definition::GreatPersonIndividual * greatPersonReference);
};

} // namespace GameCore::Definition
