#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"

namespace GameCore::Cache::Game::Climate {

class StormUpdateData {
public:
    // XP2 declaration 0x273ec80
    StormUpdateData();
    // XP2 declaration 0x273ec90
    ~StormUpdateData();
    // XP2 declaration 0x2742b70
    StormUpdateData(GameCore::Cache::Game::Climate::StormUpdateData &&);
    // XP2 declaration 0x2742f80
    StormUpdateData(const GameCore::Cache::Game::Climate::StormUpdateData &);
private:
    unsigned int m_uiID;  // 0x0
    GameCore::Game::Climate::Storm m_kStorm;  // 0x8
};

} // namespace GameCore::Cache::Game::Climate
