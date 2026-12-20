#include "GameCore/City/TurnManager.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"

// Linux XP2 RVA 0x28c8f40
void GameCore::City::TurnManager::DoFoundCity() {
}

// Linux XP2 RVA 0x28c8fe0
void GameCore::City::TurnManager::DoTurn() {
}

namespace GameCore::City {

// Linux XP2 RVA 0x28c8f30
void TurnManager::Initialize(GameCore::City::Instance * city) { m_pCity = city; }

} // namespace GameCore::City

namespace GameCore::City {

// Linux XP2 RVA 0x28c8f10
TurnManager::TurnManager() = default;

// Linux XP2 RVA 0x28c8f20
TurnManager::~TurnManager() = default;

} // namespace GameCore::City
