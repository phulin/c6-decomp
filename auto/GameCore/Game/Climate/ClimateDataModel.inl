#pragma once
#include "GameCore/Game/Climate/ClimateDataModel.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Game/Climate/ClimateDataModel.inl"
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
inline ClimateDataModel::ClimateDataModel() = default;
}
