#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class GreatPersonClass; }
namespace GameCore::Definition { class ObsoletePolicy; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229a6f0
    static const char * GetPropertySql();
    // XP2 declaration 0x229a700
    static void AssignProperty(GameCore::Definition::ObsoletePolicy * obsoletePolicy, const GameCore::Definition::GreatPersonClass * requiresAvailableGreatPersonClassReference);
};

} // namespace GameCore::Definition
