#include "FAutoVariableAccess.inl"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"

// Linux XP2 RVA 0x2a1c010
void GameCore::Game::Stats::DoTurn() {
}

namespace GameCore::Game {

uint Stats::ms_uiComponentIndex = ~0u;
uint Stats::ms_uiComponentID = 0;

// Linux XP2 RVA 0x2a1b730
const GameCore::Game::Stats & Stats::Get() {
    return *static_cast<const Stats*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a1b750
GameCore::Game::Stats & Stats::Edit() {
    return *static_cast<Stats*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a1b770
void Stats::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x2a1c4d0
GameCore::Game::Instance & Stats::EditParent() {
    return *static_cast<Game::Instance*>(m_pkParent);
}

} // namespace GameCore::Game

// Linux XP2 RVA 0x2c88de0
int GameCore::Game::Stats::GetTotalAlliancesFormed() const { return m_TotalAlliancesFormed.get(); }

// Linux XP2 RVA 0x2c88df0
int GameCore::Game::Stats::GetTotalEmergencyAlliances() const { return m_TotalEmergencyAlliancesFormed.get(); }

// Linux XP2 RVA 0x2c88e00
int GameCore::Game::Stats::GetTotalFreeCities() const { return m_TotalFreeCities.get(); }

// Linux XP2 RVA 0x2c88e10
int GameCore::Game::Stats::GetSmallestEmergencyAllianceSize() const { return m_SmallestEmergencyAllianceSize.get(); }

// Linux XP2 RVA 0x2c88e20
int GameCore::Game::Stats::GetLargestEmergencyAllianceSize() const { return m_LargestEmergencyAllianceSize.get(); }

// Linux XP2 RVA 0x241f0f0
int GameCore::Game::Stats::GetNumUnitsKilled() const { return m_NumUnitsKilled.get(); }
