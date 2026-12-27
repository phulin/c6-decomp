#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Boost; }
namespace GameCore::Definition { class BoostName; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BoostBoostReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostBoostReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22842c0
    static const char * GetPropertySql();
    // XP2 declaration 0x2284320
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::BoostName * boostReference);
};

} // namespace GameCore::Definition
