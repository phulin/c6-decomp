#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class CivicRandomCost; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivicRandomCostCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CivicRandomCostCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2289670
    static const char * GetPropertySql();
    // XP2 declaration 0x22896b0
    static void AssignProperty(GameCore::Definition::CivicRandomCost * civicRandomCost, const GameCore::Definition::Civic * civicReference);
};

} // namespace GameCore::Definition
