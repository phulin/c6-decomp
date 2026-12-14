#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivicRandomCostCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::CivicRandomCostCivicReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2289670
    static const char * GetPropertySql();
    // XP2 declaration 0x22896b0
    static void AssignProperty(GameCore::Definition::CivicRandomCost * civicRandomCost, const GameCore::Definition::Civic * civicReference);
};

} // namespace GameCore::Definition
