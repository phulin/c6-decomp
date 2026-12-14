#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"

namespace GameCore::Cache::Game::Climate {

class DroughtUpdateData {
public:
    // XP2 declaration 0x273eca0
    DroughtUpdateData();
    // XP2 declaration 0x273ecb0
    ~DroughtUpdateData();
    // XP2 declaration 0x27431b0
    DroughtUpdateData(GameCore::Cache::Game::Climate::DroughtUpdateData &&);
    // XP2 declaration 0x27435c0
    DroughtUpdateData(const GameCore::Cache::Game::Climate::DroughtUpdateData &);
private:
    unsigned int m_uiID;  // 0x0
    GameCore::Game::Climate::Drought m_kDrought;  // 0x8
};

} // namespace GameCore::Cache::Game::Climate
