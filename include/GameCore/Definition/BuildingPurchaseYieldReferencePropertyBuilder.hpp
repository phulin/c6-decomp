#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingPurchaseYieldReferencePropertyBuilder : public ScalerPropertyBuilder<BuildingPurchaseYieldReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Yield * purchaseYieldReference);
};

} // namespace GameCore::Definition
