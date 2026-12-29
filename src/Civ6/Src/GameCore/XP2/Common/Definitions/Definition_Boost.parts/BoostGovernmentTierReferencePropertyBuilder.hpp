#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Boost; }
namespace GameCore::Definition { class GovernmentTier; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class BoostGovernmentTierReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostGovernmentTierReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22843e0
    static const char * GetPropertySql();
    // XP2 declaration 0x2284440
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::GovernmentTier * governmentTierReference);
};

} // namespace GameCore::Definition
