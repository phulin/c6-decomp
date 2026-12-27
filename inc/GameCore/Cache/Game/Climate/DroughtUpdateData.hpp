#pragma once

#include "Libraries.hpp"

#include "GameCore/Game/Climate/Drought.hpp"
#include "uint.hpp"

namespace GameCore::Cache::Game::Climate {

struct DroughtUpdateData {
    uint m_uiID;
    GameCore::Game::Climate::Drought m_kDrought;
    // XP2 declaration 0x273eca0
    DroughtUpdateData();
};

} // namespace GameCore::Cache::Game::Climate
