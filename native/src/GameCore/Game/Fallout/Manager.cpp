#include "FAutoVariableAccess.inl"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Game/HistoricalEvent.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/PossibleEvent.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_XP2.hpp"

namespace GameCore::Game::Fallout {

// Linux XP2 RVA 0x29a8530
void Manager::Initialize(Game::IInstance* parent) {
    m_pkParent = parent;
    auto& signals = static_cast<Game::Instance*>(parent)->GetSignals();
    m_kMapInitializedSignal = signals.OnMapInitialized.Subscribe(
        Message::Slot(this, &Manager::OnMapInitialized));
}

// Linux XP2 RVA 0x29a8650
void Manager::Reset() {
    m_aNuclearReactors.clear();
}

// Linux XP2 RVA 0x29a8830
void Manager::UpdateNuclearReactorStatus() {
    for (auto& reactor : m_aNuclearReactors)
        reactor.iBuildingAge = static_cast<int>(reactor.iBuildingAge + 1u);
}

// Linux XP2 RVA 0x29a89f0
void Manager::RemoveFallout(int plot) {
    if (plot < 0 || plot >= static_cast<int>(m_Plots.get().size())) return;
    const auto* map = Context::Globals::GetMap();
    m_Plots.edit()[plot].iTurnsRemaining = 0;
    const int preventWork = m_Plots.get()[plot].bPreventWork;
    const PlotCoord location = map->GetPlotXY(plot);
    Context::Globals::GetGame()->GetSignals().FalloutChanged.Dispatch(location, 0, preventWork);
    Reporting::Event::Send(Reporting::Event::Type(0x8e5e1e95u), location, 0, preventWork);
}

// Linux XP2 RVA 0x29a8e70
void Manager::RemoveNuclearReactor(int plot) {
    if (plot < 0) return;
    for (auto it = m_aNuclearReactors.begin(); it != m_aNuclearReactors.end(); ++it) {
        if (it->iPlotIndex == plot) {
            m_aNuclearReactors.erase(it);
            return;
        }
    }
}

// Linux XP2 RVA 0x29a8ed0
bool Manager::HasNuclearReactor(int plot) const {
    if (plot < 0) return false;
    for (const auto& reactor : m_aNuclearReactors)
        if (reactor.iPlotIndex == plot) return true;
    return false;
}

// Linux XP2 RVA 0x29a90b0
int Manager::GetReactorAge(int plot) const {
    if (plot < 0) return 0;
    for (const auto& reactor : m_aNuclearReactors)
        if (reactor.iPlotIndex == plot) return reactor.iBuildingAge;
    return 0;
}

// Linux XP2 RVA 0x29a9110
int Manager::GetReactorAge(const City::Instance* city) const {
    if (!city) return 0;
    const auto& buildings = city->GetBuildings();
    for (const auto* building : Definitions::GetBuildingDefinitions()) {
        const auto* xp2 = Definitions::GetBuilding_XP2Definitions().Find(building->GetTypeHash());
        if (!xp2 || !xp2->IsNuclearReactor()) continue;
        const int plot = buildings.GetBuildingLocation(static_cast<BuildingTypes>(building->GetCollectionIndex()));
        if (plot >= 0) return GetReactorAge(plot);
    }
    return 0;
}

// Linux XP2 RVA 0x29a9c20
void Manager::SetReactorAccidentTurn(int plot, int turn) {
    if (plot < 0) return;
    for (auto& reactor : m_aNuclearReactors) {
        if (reactor.iPlotIndex == plot) {
            reactor.iLastAccidentTurn = turn;
            return;
        }
    }
}

// Linux XP2 RVA 0x29aa4e0
const NuclearReactors* Manager::GetReactorByIndex(int index) const {
    return static_cast<unsigned>(index) < m_aNuclearReactors.size() ? &m_aNuclearReactors[index] : nullptr;
}

// Linux XP2 RVA 0x2ceb110
int Manager::GetReactorCount() const {
    return static_cast<int>(m_aNuclearReactors.size());
}

uint Manager::ms_uiComponentIndex = ~0u;
uint Manager::ms_uiComponentID = 0;

// Linux XP2 RVA 0x29a8670
void Manager::DoTurn() {
    UpdateFallout();
    UpdateNuclearReactorStatus();
}

// Linux XP2 RVA 0x29a8210
const GameCore::Game::Fallout::Manager & Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x29a8230
GameCore::Game::Fallout::Manager & Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x29a8250
void Manager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

} // namespace GameCore::Game::Fallout

namespace GameCore::Game::Fallout {

// Linux XP2 RVA 0x29a84b0
// Linux XP2 RVA 0x29a8510
Manager::~Manager() = default;

} // namespace GameCore::Game::Fallout

// Linux XP2 RVA 0x27526c0
int GameCore::Game::Fallout::Manager::GetFalloutDamageOverride() const { return m_damageOverride.get(); }
