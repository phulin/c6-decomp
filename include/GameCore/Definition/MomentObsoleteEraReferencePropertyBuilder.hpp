#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class MomentObsoleteEraReferencePropertyBuilder : public ScalerPropertyBuilder<MomentObsoleteEraReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Moment * moment, const GameCore::Definition::Era * obsoleteEraReference);
};

} // namespace GameCore::Definition
