#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class TechnologyEraReferencePropertyBuilder : public ScalerPropertyBuilder<TechnologyEraReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Technology * technology, const GameCore::Definition::Era * eraReference);
};

} // namespace GameCore::Definition
