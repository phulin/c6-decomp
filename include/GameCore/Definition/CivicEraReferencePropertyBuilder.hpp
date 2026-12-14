#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivicEraReferencePropertyBuilder : public ScalerPropertyBuilder<CivicEraReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Civic * civic, const GameCore::Definition::Era * eraReference);
};

} // namespace GameCore::Definition
