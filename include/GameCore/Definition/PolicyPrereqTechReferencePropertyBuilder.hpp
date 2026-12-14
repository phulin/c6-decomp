#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class PolicyPrereqTechReferencePropertyBuilder : public ScalerPropertyBuilder<PolicyPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229aaf0
    static const char * GetPropertySql();
    // XP2 declaration 0x229ab00
    static void AssignProperty(GameCore::Definition::Policy * policy, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace GameCore::Definition
