#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class StartEraEraReferencePropertyBuilder : public ScalerPropertyBuilder<StartEraEraReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::StartEra * startEra, const GameCore::Definition::Era * eraReference);
};

} // namespace GameCore::Definition
