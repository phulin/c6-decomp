#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game {

class ParkData {
public:
    // XP2 declaration 0x2a04a80
    ParkData(GameCore::PlayerTypes eFounder, GameCore::PlotCoord kBaseTile);
    // XP2 declaration 0x2a04ae0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x2a091d0
    ~ParkData();
    // XP2 declaration 0x2a0a5e0
    GameCore::Game::ParkData & operator=(GameCore::Game::ParkData &&);
    // XP2 declaration 0x2a0ac30
    GameCore::Game::ParkData & operator=(const GameCore::Game::ParkData &);
    // XP2 declaration 0x2a816a0
    String::Basic GetName() const;
private:
    GameCore::PlayerTypes m_eFounder;  // 0x0
    int m_iTurnFounded;  // 0x4
    xp2::Type<"eastl::vector<int, eastl::allocator>"> m_aPlotIndices;  // 0x8
    String::Basic m_szName;  // 0x28
};

} // namespace xp2::GameCore::Game
