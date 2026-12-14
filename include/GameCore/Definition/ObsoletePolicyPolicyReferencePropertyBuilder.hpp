#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class ObsoletePolicyPolicyReferencePropertyBuilder : public ScalerPropertyBuilder<ObsoletePolicyPolicyReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::ObsoletePolicy * obsoletePolicy, const GameCore::Definition::Policy * policyReference);
};

} // namespace GameCore::Definition
