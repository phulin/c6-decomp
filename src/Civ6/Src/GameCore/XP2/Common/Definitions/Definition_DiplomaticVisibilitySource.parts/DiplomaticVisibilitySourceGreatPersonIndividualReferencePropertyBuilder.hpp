#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class DiplomaticVisibilitySource; }
namespace GameCore::Definition { class GreatPersonIndividual; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class DiplomaticVisibilitySourceGreatPersonIndividualReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticVisibilitySourceGreatPersonIndividualReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228cc40
    static const char * GetPropertySql();
    // XP2 declaration 0x228ccd0
    static void AssignProperty(GameCore::Definition::DiplomaticVisibilitySource * diplomaticVisibilitySource, const GameCore::Definition::GreatPersonIndividual * greatPersonIndividualReference);
};

} // namespace GameCore::Definition
