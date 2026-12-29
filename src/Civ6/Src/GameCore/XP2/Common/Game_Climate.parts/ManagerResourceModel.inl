#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2a13520
inline const ResourceModel & Manager::GetResourceModel() const { return m_kValues; }

} // namespace GameCore::Game::Climate
