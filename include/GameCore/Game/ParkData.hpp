#pragma once

#include "AutoVariableString.hpp"
#include "GameCore/NationalParkID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "String/Basic.hpp"

#include <EASTL/vector.h>

namespace GameCore::Game {

struct ParkData {
    PlayerTypes founder;
    int turn;
    eastl::vector<int> plots;
    String::Basic name;

    ParkData();
    ParkData(PlayerTypes founder, PlotCoord baseTile);
    // Linux XP2 RVA 0x2a0a450
    ParkData(ParkData&&) noexcept = default;
    // Linux XP2 RVA 0x2a0aac0
    ParkData(const ParkData&) = default;
    // Linux XP2 RVA 0x2a0ac30
    ParkData& operator=(const ParkData&) = default;
    // Linux XP2 RVA 0x2a0a5e0
    ParkData& operator=(ParkData&&) noexcept = default;
    // Linux XP2 RVA 0x2a091d0
    ~ParkData() = default;

    [[nodiscard]] NationalParkID GetID() const;
    [[nodiscard]] String::Basic GetName() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Game
