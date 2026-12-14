#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class StartingGovernmentEraReferencePropertyBuilder : public ScalerPropertyBuilder<StartingGovernmentEraReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::StartingGovernment * startingGovernment, const GameCore::Definition::Era * eraReference);
};

} // namespace GameCore::Definition
