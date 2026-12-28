#pragma once
#include "GameCore/City/TurnManager.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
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
