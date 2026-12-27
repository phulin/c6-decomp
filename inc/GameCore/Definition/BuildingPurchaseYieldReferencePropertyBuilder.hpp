#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Yield; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingPurchaseYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingPurchaseYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2285870
    static const char * GetPropertySql();
    // XP2 declaration 0x2285880
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Yield * purchaseYieldReference);
};

} // namespace GameCore::Definition
