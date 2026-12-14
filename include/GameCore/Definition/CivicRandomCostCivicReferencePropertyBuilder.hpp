#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivicRandomCostCivicReferencePropertyBuilder : public ScalerPropertyBuilder<CivicRandomCostCivicReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::CivicRandomCost * civicRandomCost, const GameCore::Definition::Civic * civicReference);
};

} // namespace GameCore::Definition
