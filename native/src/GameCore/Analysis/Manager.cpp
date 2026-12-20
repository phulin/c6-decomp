#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Analysis/Manager.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::Analysis {

// Linux XP2 RVA 0x21e1900
void Manager::Initialize() {
    InitializeLogging();
    m_Technology.Initialize();
    m_Civic.Initialize();
    SubscribeToSignals();
}

// Linux XP2 RVA 0x21e1a90
void Manager::InitializePostLoad() {
    m_Technology.Initialize();
    m_Civic.Initialize();
}

// Linux XP2 RVA 0x21e3290
void Manager::OnPlayerTurnStarted(const GameCore::Player::Instance * player) {
    RunPlayerEconomyAnalysis(player);
}

// Linux XP2 RVA 0x21e39e0
const GameCore::Analysis::Technology & Manager::GetTechnology() const { return m_Technology; }

// Linux XP2 RVA 0x21e3a40
const GameCore::Analysis::Civic & Manager::GetCivic() const { return m_Civic; }

// Linux XP2 RVA 0x21e3a70
const GameCore::Analysis::Economy & Manager::GetEconomy() const {
    return m_Economy;
}

} // namespace GameCore::Analysis

namespace GameCore::Analysis {

// Linux XP2 RVA 0x21e18a0
Manager::Manager() = default;

} // namespace GameCore::Analysis
