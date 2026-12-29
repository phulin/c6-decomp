#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::GameNationalParks::Reflection {

struct ParkData1 {
    GameCore::PlayerTypes m_eFounder;
    int m_iTurnFounded;
    eastl::vector<int, eastl::allocator> m_aPlotIndices;
    GameCore::NationalParkID m_kID;
    ::String::Basic m_szName;
    bool operator==(const GameCore::GameNationalParks::Reflection::ParkData1 &) const;
};

} // namespace GameCore::GameNationalParks::Reflection
