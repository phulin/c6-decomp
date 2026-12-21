#include "GameCore/Game/Economic/PlayerCorporation.hpp"
#include "GameCore/Game/Economic/PlayerIndustry.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Economic/ResourceMonopolySummary.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::Game::Economic {

uint Manager::ms_uiComponentIndex = ~0u;
uint Manager::ms_uiComponentID = 0;

// Linux XP2 RVA 0x26472b0
void Manager::DoTurn() { RecalculateValues(); }

// Linux XP2 RVA 0x26472c0
void Manager::RecalculateValues() {
    if (!IsActive()) return;
    CalculatePlayerControlledResources();
    CalculateResourceMonopolies();
}

// Linux XP2 RVA 0x2646460
const GameCore::Game::Economic::Manager & Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2646480
GameCore::Game::Economic::Manager & Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x26464a0
void Manager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

} // namespace GameCore::Game::Economic

namespace GameCore::Game::Economic {

// Linux XP2 RVA 0x26471c0
bool Manager::IsActive() const {
    return Capabilities::Manager::Get().HasCapability(0x10c40410u);
}

// Linux XP2 RVA 0x2646e50
void Manager::Uninitialize() {
    m_aResourceMonopolies.edit().clear();
    m_aMapResources.edit().clear();
    m_aPlayerControlledResources.edit().clear();
    m_aPlayerIndustries.edit().clear();
    m_aPlayerCorporations.edit().clear();
    UnsubscribeFromSignals();
}

} // namespace GameCore::Game::Economic
