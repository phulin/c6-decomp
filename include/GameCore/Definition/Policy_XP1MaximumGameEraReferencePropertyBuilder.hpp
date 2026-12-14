#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Policy_XP1MaximumGameEraReferencePropertyBuilder : public ScalerPropertyBuilder<Policy_XP1MaximumGameEraReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Policy_XP1 * policy_XP1, const GameCore::Definition::Era * maximumGameEraReference);
};

} // namespace GameCore::Definition
