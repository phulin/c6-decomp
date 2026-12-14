#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Game::Climate {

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
    xp2::Type<"GameCore::Game::Climate::Storm"> m_kStorm;  // 0x8
};

} // namespace xp2::GameCore::Cache::Game::Climate
