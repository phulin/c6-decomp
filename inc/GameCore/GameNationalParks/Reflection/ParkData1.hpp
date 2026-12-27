#pragma once

#include "Libraries.hpp"

#include "GameCore/NationalParkID.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"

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
