#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class ObsoletePolicyPolicyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::ObsoletePolicyPolicyReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229a6c0
    static const char * GetPropertySql();
    // XP2 declaration 0x229a6d0
    static void AssignProperty(GameCore::Definition::ObsoletePolicy * obsoletePolicy, const GameCore::Definition::Policy * policyReference);
};

} // namespace GameCore::Definition
