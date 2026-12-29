#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataModel.inl"
namespace GameCore::Game::Climate {
inline int ClimateDataModel::GetClimateChangeFromRealism() const {
    return ClimateData::GetClimateChangeFromRealism();
}
}
namespace GameCore::Game::Climate {
inline const GameCore::Game::Climate::ClimateData & ClimateDataModel::GetValues() const { return *this; }
}
namespace GameCore::Game::Climate {
inline int ClimateDataModel::GetClimateChangeLevel() const {
    return ClimateData::GetClimateChangeLevel();
}
}
namespace GameCore::Game::Climate {
inline int ClimateDataModel::GetClimateChangeFromTemperature() const {
    return ClimateData::GetClimateChangeFromTemperature();
}
}
namespace GameCore::Game::Climate {
}
