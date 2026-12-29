#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Government; }
namespace GameCore::Definition { class Policy; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class GovernmentPolicyToUnlockReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GovernmentPolicyToUnlockReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2294d40
    static const char * GetPropertySql();
    // XP2 declaration 0x2294d50
    static void AssignProperty(GameCore::Definition::Government * government, const GameCore::Definition::Policy * policyToUnlockReference);
};

} // namespace GameCore::Definition
