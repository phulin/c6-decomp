#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class MomentMaximumGameEraReferencePropertyBuilder : public ScalerPropertyBuilder<MomentMaximumGameEraReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Moment * moment, const GameCore::Definition::Era * maximumGameEraReference);
};

} // namespace GameCore::Definition
