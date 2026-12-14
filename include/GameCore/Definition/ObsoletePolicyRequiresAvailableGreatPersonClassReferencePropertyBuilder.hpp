#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder : public ScalerPropertyBuilder<ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229a6f0
    static const char * GetPropertySql();
    // XP2 declaration 0x229a700
    static void AssignProperty(GameCore::Definition::ObsoletePolicy * obsoletePolicy, const GameCore::Definition::GreatPersonClass * requiresAvailableGreatPersonClassReference);
};

} // namespace GameCore::Definition
