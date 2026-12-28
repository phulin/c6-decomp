#pragma once
#include "GameCore/AI/Planning/Manager.hpp"
#include "GameCore/Map/Route/Manager.hpp"
inline bool GameCore::AI::Planning::Manager::IsInitialized() const {
    return m_Initialized;
}
