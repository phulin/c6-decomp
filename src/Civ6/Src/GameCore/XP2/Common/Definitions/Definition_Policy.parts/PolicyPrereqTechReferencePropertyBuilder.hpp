#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Policy; }
namespace GameCore::Definition { class Technology; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class PolicyPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::PolicyPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229aaf0
    static const char * GetPropertySql();
    // XP2 declaration 0x229ab00
    static void AssignProperty(GameCore::Definition::Policy * policy, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace GameCore::Definition
