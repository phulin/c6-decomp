#pragma once
#include "Civ6/Src/GameCore/Core/Common/Autoplay_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
namespace GameCore::Game::Autoplay {
inline bool Manager::IsActive() { return m_bActive; }
}
