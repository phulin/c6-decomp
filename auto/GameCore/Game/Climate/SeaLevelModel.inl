#pragma once
#include "GameCore/Game/Climate/SeaLevelModel.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
namespace GameCore::Game::Climate {
inline int SeaLevelModel::GetClimateChangeForLastSeaLevelEvent() const {
    return ClimateData::GetClimateChangeForLastSeaLevelEvent();
}
}
namespace GameCore::Game::Climate {
inline int SeaLevelModel::GetSeverityForLastSeaLevelEvent() const {
    return ClimateData::GetSeverityForLastSeaLevelEvent();
}
}
namespace GameCore::Game::Climate {
inline int SeaLevelModel::GetTilesFlooded() const {
    return ClimateData::GetTilesFlooded();
}
}
namespace GameCore::Game::Climate {
inline int SeaLevelModel::GetTilesSubmerged() const {
    return ClimateData::GetTilesSubmerged();
}
}
