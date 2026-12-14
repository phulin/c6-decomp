#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class PolicyPrereqCivicReferencePropertyBuilder : public ScalerPropertyBuilder<PolicyPrereqCivicReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Policy * policy, const GameCore::Definition::Civic * prereqCivicReference);
};

} // namespace GameCore::Definition
