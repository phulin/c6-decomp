#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Boost; }
namespace GameCore::Definition { class Building; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BoostBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284350
    static const char * GetPropertySql();
    // XP2 declaration 0x2284360
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Building * buildingReference);
};

} // namespace GameCore::Definition
