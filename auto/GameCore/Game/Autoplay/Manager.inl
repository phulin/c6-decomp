#pragma once
#include "GameCore/Game/Autoplay/Manager.hpp"
#include "GameCore/Player/Manager.hpp"
namespace GameCore::Game::Autoplay {
inline bool Manager::IsActive() { return m_bActive; }
}
namespace GameCore::Game::Autoplay {
inline void Manager::Uninitialize() {}
}
