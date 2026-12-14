#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class StartingCivicEraReferencePropertyBuilder : public ScalerPropertyBuilder<StartingCivicEraReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::StartingCivic * startingCivic, const GameCore::Definition::Era * eraReference);
};

} // namespace GameCore::Definition
