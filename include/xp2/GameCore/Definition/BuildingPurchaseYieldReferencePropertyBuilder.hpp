#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class BuildingPurchaseYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BuildingPurchaseYieldReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2285870
    static const char * GetPropertySql();
    // XP2 declaration 0x2285880
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Yield * purchaseYieldReference);
};

} // namespace xp2::GameCore::Definition
