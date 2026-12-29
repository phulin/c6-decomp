#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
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
