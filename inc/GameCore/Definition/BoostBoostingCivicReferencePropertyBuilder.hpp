#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Boost; }
namespace GameCore::Definition { class Civic; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BoostBoostingCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostBoostingCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284230
    static const char * GetPropertySql();
    // XP2 declaration 0x2284270
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Civic * boostingCivicReference);
};

} // namespace GameCore::Definition
