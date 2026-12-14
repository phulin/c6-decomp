#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class MomentMinimumGameEraReferencePropertyBuilder : public ScalerPropertyBuilder<MomentMinimumGameEraReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Moment * moment, const GameCore::Definition::Era * minimumGameEraReference);
};

} // namespace GameCore::Definition
