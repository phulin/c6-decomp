#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder : public ScalerPropertyBuilder<ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::ObsoletePolicy * obsoletePolicy, const GameCore::Definition::GreatPersonClass * requiresAvailableGreatPersonClassReference);
};

} // namespace GameCore::Definition
