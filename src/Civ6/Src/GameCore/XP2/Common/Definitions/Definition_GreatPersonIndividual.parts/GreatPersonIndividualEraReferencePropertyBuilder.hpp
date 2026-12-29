#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Era; }
namespace GameCore::Definition { class GreatPersonIndividual; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class GreatPersonIndividualEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonIndividualEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2296040
    static const char * GetPropertySql();
    // XP2 declaration 0x2296050
    static void AssignProperty(GameCore::Definition::GreatPersonIndividual * greatPersonIndividual, const GameCore::Definition::Era * eraReference);
};

} // namespace GameCore::Definition
