#pragma once

#include "Libraries.hpp"

namespace GameCore::Unit { class Instance; }

#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Rules::Espionage::Shared {

class Instance {
public:
    // XP2 declaration 0x26ae230
    Instance() = default;
    // XP2 declaration 0x26ae240
    void AwardCounterYield(GameCore::Unit::Instance * pkUnit, GameCore::PlayerTypes ePlayer);
};

} // namespace GameCore::Rules::Espionage::Shared
