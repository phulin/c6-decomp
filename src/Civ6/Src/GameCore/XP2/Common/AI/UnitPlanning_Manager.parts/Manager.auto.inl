#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
inline bool GameCore::AI::Planning::Manager::IsInitialized() const {
    return m_Initialized;
}
