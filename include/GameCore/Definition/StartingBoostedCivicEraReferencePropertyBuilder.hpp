#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class StartingBoostedCivicEraReferencePropertyBuilder : public ScalerPropertyBuilder<StartingBoostedCivicEraReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::StartingBoostedCivic * startingBoostedCivic, const GameCore::Definition::Era * eraReference);
};

} // namespace GameCore::Definition
