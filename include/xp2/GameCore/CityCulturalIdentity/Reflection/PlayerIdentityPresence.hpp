#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::CityCulturalIdentity::Reflection {

class PlayerIdentityPresence {
public:
    // XP2 declaration 0x2712fa0
    PlayerIdentityPresence();
    // XP2 declaration 0x2713b10
    GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence & operator=(const GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence &);
    // XP2 declaration 0x2713c40
    PlayerIdentityPresence(const GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence &);
    // XP2 declaration 0x27146d0
    PlayerIdentityPresence(GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence &&);
    // XP2 declaration 0x2714810
    GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence & operator=(GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence &&);
private:
    GameCore::PlayerTypes ePlayer;  // 0x0
    GameCore::FixedPoint xIdentityTotal;  // 0x4
    GameCore::FixedPoint xIdentityPerTurn;  // 0x8
};

} // namespace xp2::GameCore::CityCulturalIdentity::Reflection
