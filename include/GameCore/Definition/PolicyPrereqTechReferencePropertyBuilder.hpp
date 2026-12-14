#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class PolicyPrereqTechReferencePropertyBuilder : public ScalerPropertyBuilder<PolicyPrereqTechReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Policy * policy, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace GameCore::Definition
