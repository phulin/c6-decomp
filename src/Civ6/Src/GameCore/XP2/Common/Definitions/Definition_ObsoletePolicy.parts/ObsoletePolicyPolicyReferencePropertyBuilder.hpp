#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class ObsoletePolicy; }
namespace GameCore::Definition { class Policy; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class ObsoletePolicyPolicyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ObsoletePolicyPolicyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229a6c0
    static const char * GetPropertySql();
    // XP2 declaration 0x229a6d0
    static void AssignProperty(GameCore::Definition::ObsoletePolicy * obsoletePolicy, const GameCore::Definition::Policy * policyReference);
};

} // namespace GameCore::Definition
