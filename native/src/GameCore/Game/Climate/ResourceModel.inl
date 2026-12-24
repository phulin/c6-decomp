#pragma once

#include "GameCore/Game/Climate/ResourceModel.hpp"

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2a13540
inline const GameCore::Game::Climate::CO2ByUsageTypeList & ResourceModel::GetCO2ByUsageTypeList() const {
    return ClimateData::GetCO2ByUsageTypeList();
}

} // namespace GameCore::Game::Climate
