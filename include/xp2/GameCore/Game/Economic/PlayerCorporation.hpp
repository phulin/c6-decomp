#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game::Economic {

class PlayerCorporation {
public:
    // XP2 declaration 0x264cc80
    ~PlayerCorporation();
    // XP2 declaration 0x264d140
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x2651ea0
    PlayerCorporation(GameCore::Game::Economic::PlayerCorporation &&);
    // XP2 declaration 0x2652010
    GameCore::Game::Economic::PlayerCorporation & operator=(GameCore::Game::Economic::PlayerCorporation &&);
    // XP2 declaration 0x2654610
    GameCore::Game::Economic::PlayerCorporation & operator=(const GameCore::Game::Economic::PlayerCorporation &);
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    GameCore::ResourceTypes m_eResource;  // 0x4
    bool m_bDisabled;  // 0x8
    GameCore::PlotCoord m_kLocation;  // 0xc
    String::BasicU8 m_sName;  // 0x18
};

} // namespace xp2::GameCore::Game::Economic
