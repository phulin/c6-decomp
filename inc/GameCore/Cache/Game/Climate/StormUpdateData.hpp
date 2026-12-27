#pragma once

#include "Libraries.hpp"

#include "GameCore/Game/Climate/Storm.hpp"
#include "uint.hpp"

namespace GameCore::Cache::Game::Climate {

struct StormUpdateData {
    uint m_uiID;
    GameCore::Game::Climate::Storm m_kStorm;
    // XP2 declaration 0x273ec80
    StormUpdateData();
};

} // namespace GameCore::Cache::Game::Climate
