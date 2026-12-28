#include "GameCore/City/TurnManager.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "au/GameCore/City/TurnManager.cpp.h"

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



// Linux XP2 RVA 0x28c8f50
void TurnManager::DoTurnActivate() {
    if (!m_pCity) return;
    m_pCity->EditBuildQueue().DoTurnActivate();
    m_pCity->EditGrowth().DoCityGrowth();
    m_pCity->EditCulture().DoBorderExpansion();
    m_pCity->EditCulturalIdentity().DoTurnActivate();
    m_pCity->EditCitizens().AssignCitizens();
    m_pCity->EditCombat().Restore();
    m_pCity->SetProjectProduction(false);
    m_pCity->EditPower().DoTurnActivate();
}

// Linux XP2 RVA 0x28c8ff0
void TurnManager::DoTurnDeactivate() {
    if (m_pCity) m_pCity->EditBuildQueue().DoTurnDeactivate();
}

} // namespace GameCore::City

namespace GameCore::City {
TurnManager::TurnManager() = default;
}

namespace GameCore::City {
TurnManager::~TurnManager() = default;
}
