#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class GovernmentPolicyToUnlockReferencePropertyBuilder : public ScalerPropertyBuilder<GovernmentPolicyToUnlockReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Government * government, const GameCore::Definition::Policy * policyToUnlockReference);
};

} // namespace GameCore::Definition
