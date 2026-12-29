#pragma once

#include "Civ6/Src/GameCore/XP2/Common/City_TurnManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
inline void GameCore::City::TurnManager::DoFoundCity() {
}
inline void GameCore::City::TurnManager::DoTurn() {
}
namespace GameCore::City {
inline void TurnManager::DoTurnDeactivate() {
    if (m_pCity) m_pCity->EditBuildQueue().DoTurnDeactivate();
}
}
namespace GameCore::City {
inline TurnManager::TurnManager() = default;
}
namespace GameCore::City {
inline TurnManager::~TurnManager() = default;
}
