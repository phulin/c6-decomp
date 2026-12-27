#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore { class NationalParkID; }
namespace GameCore { struct PlotCoord; }

#include "GameCore/PlayerTypes.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"

namespace GameCore::Game {

class ParkData {
public:
    GameCore::PlayerTypes m_eFounder;
    int m_iTurnFounded;
    eastl::vector<int, eastl::allocator> m_aPlotIndices;
    ::String::Basic m_szName;
    // XP2 declaration 0x2a04a30
    ParkData();
    // XP2 declaration 0x2a04a80
    ParkData(GameCore::PlayerTypes eFounder, GameCore::PlotCoord kBaseTile);
    // XP2 declaration 0x2a816a0
    ::String::Basic GetName() const;
    // XP2 declaration 0x2a04b60
    GameCore::NationalParkID GetID() const;
    // XP2 declaration 0x2a04ae0
    AutoVariableString toString() const;
};

} // namespace GameCore::Game
