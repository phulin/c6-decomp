#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class ObsoletePolicyObsoletePolicyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::ObsoletePolicyObsoletePolicyReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229a660
    static const char * GetPropertySql();
    // XP2 declaration 0x229a6a0
    static void AssignProperty(GameCore::Definition::ObsoletePolicy * obsoletePolicy, const GameCore::Definition::Policy * obsoletePolicyReference);
};

} // namespace GameCore::Definition
