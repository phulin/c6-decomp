#pragma once

#include "XP2/Types.hpp"
#include "FixedPointT.hpp"

namespace GameCore::CityCulturalIdentity::Reflection {

// Implicit special members.
// Linux XP2 RVA 0x2712fa0 0x2713b10 0x2713c40 0x27146d0 0x2714810
class PlayerIdentityPresence {
public:
    GameCore::PlayerTypes ePlayer;  // 0x0
    c6::FixedPointT<8> xIdentityTotal;  // 0x4
    c6::FixedPointT<8> xIdentityPerTurn;  // 0x8
};

} // namespace GameCore::CityCulturalIdentity::Reflection
