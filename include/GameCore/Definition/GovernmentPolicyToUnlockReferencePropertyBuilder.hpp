#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class GovernmentPolicyToUnlockReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::GovernmentPolicyToUnlockReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2294d40
    static const char * GetPropertySql();
    // XP2 declaration 0x2294d50
    static void AssignProperty(GameCore::Definition::Government * government, const GameCore::Definition::Policy * policyToUnlockReference);
};

} // namespace GameCore::Definition
