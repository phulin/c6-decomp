#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class GovernmentPolicyToUnlockReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::GovernmentPolicyToUnlockReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2294d40
    static const char * GetPropertySql();
    // XP2 declaration 0x2294d50
    static void AssignProperty(GameCore::Definition::Government * government, const GameCore::Definition::Policy * policyToUnlockReference);
};

} // namespace xp2::GameCore::Definition
