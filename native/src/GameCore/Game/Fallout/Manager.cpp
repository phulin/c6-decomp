#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "Localization/String.hpp"
#include "String/BasicT.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/Instance.inl"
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
    for (auto it = m_aNuclearReactors.begin(); it != m_aNuclearReactors.end(); ++it)
        it->iBuildingAge = static_cast<int>(it->iBuildingAge + 1u);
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
    for (auto it = m_aNuclearReactors.begin(); it != m_aNuclearReactors.end(); ++it)
        if (it->iPlotIndex == plot) return true;
    return false;
}

// Linux XP2 RVA 0x29a90b0
int Manager::GetReactorAge(int plot) const {
    if (plot < 0) return 0;
    for (auto it = m_aNuclearReactors.begin(); it != m_aNuclearReactors.end(); ++it)
        if (it->iPlotIndex == plot) return it->iBuildingAge;
    return 0;
}

// Linux XP2 RVA 0x29a9110
int Manager::GetReactorAge(const City::Instance* city) const {
    if (!city) return 0;
    const auto& buildings = city->GetBuildings();
    const auto& definitions = Definitions::GetBuildingDefinitions();
    auto it = definitions.begin();
    const auto end = definitions.end();
    for (; it != end; ++it) {
        const auto* xp2 = Definitions::GetBuilding_XP2Definitions().Find((*it)->GetTypeHash());
        if (!xp2 || !xp2->IsNuclearReactor()) continue;
        const int plot = buildings.GetBuildingLocation(static_cast<BuildingTypes>((*it)->GetCollectionIndex()));
        if (plot >= 0) return GetReactorAge(plot);
    }
    return 0;
}

// Linux XP2 RVA 0x29a9c20
void Manager::SetReactorAccidentTurn(int plot, int turn) {
    if (plot < 0) return;
    for (auto it = m_aNuclearReactors.begin(); it != m_aNuclearReactors.end(); ++it) {
        if (it->iPlotIndex == plot) {
            it->iLastAccidentTurn = turn;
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

namespace Localization {
String Lookup(const char*);
}

template<class T>
Localization::String& operator<<(Localization::String&, T);

namespace GameCore::Game::Fallout {

// Linux XP2 RVA 0x29a8690
void Manager::UpdateFallout() {
    const auto* map = Context::Globals::GetMap();
    const int count = static_cast<int>(m_Plots.get().size());
    for (int i = 0; i < count; ++i) {
        if (m_Plots.get()[i].iTurnsRemaining <= 0) continue;
        const int turns = --m_Plots.edit()[i].iTurnsRemaining;
        const int prevent = m_Plots.get()[i].bPreventWork;
        const auto location = map->GetPlotXY(i);
        Context::Globals::GetGame()->GetSignals().FalloutChanged.Dispatch(location, turns, prevent);
        Reporting::Event::Send(Reporting::Event::Type(0x8e5e1e95u), location, turns, prevent);
        const auto& visibility = Map::GetInstance().GetPlayerVisibility().GetVisibility(Context::Globals::GetLocalObserver());
        const auto state = visibility.GetRevealedState(map->GetPlotXY(i));
        Reporting::Event::Send(Reporting::Event::Type(0x8cbda9f3u), map->GetPlotXY(i),
            state == RevealedState::VISIBLE ? 2 : 0);
    }
}

// Linux XP2 RVA 0x29a8870
bool Manager::AddFallout(int plot, int turns) {
    if (plot < 0 || plot >= static_cast<int>(m_Plots.get().size())) return false;
    const auto* tile = Context::Globals::GetMap()->GetPlot(plot);
    if (!tile) return false;
    const int previous = m_Plots.get()[plot].iTurnsRemaining;
    if (previous > turns) turns = previous;
    m_Plots.edit()[plot].iTurnsRemaining = turns;
    const int prevent = m_Plots.get()[plot].bPreventWork;
    const auto location = tile->GetLocation();
    Context::Globals::GetGame()->GetSignals().FalloutChanged.Dispatch(location, turns, prevent);
    Reporting::Event::Send(Reporting::Event::Type(0x8e5e1e95u), location, turns, prevent);
    const auto& visibility = Map::GetInstance().GetPlayerVisibility().GetVisibility(Context::Globals::GetLocalObserver());
    const auto state = visibility.GetRevealedState(tile->GetIndex());
    if (state == RevealedState::VISIBLE)
        Reporting::Event::Send(Reporting::Event::Type(0x8cbda9f3u), tile->GetLocation(), static_cast<int>(state));
    return true;
}

// Linux XP2 RVA 0x29a8b00
void Manager::SetFalloutTurnsRemaining(int plot, int turns) {
    if (plot < 0 || plot >= static_cast<int>(m_Plots.get().size())) return;
    if (turns <= 0) return RemoveFallout(plot);
    m_Plots.edit()[plot].iTurnsRemaining = turns;
    const int prevent = m_Plots.get()[plot].bPreventWork;
    const auto location = Context::Globals::GetMap()->GetPlotXY(plot);
    Context::Globals::GetGame()->GetSignals().FalloutChanged.Dispatch(location, turns, prevent);
    Reporting::Event::Send(Reporting::Event::Type(0x8e5e1e95u), location, turns, prevent);
}

// Linux XP2 RVA 0x29a8c40
void Manager::SetFalloutPreventsWork(int plot, bool prevent) {
    if (plot < 0 || plot >= static_cast<int>(m_Plots.get().size())) return;
    if (m_Plots.get()[plot].bPreventWork == prevent) return;
    m_Plots.edit()[plot].bPreventWork = prevent;
    const int turns = m_Plots.get()[plot].iTurnsRemaining;
    const auto location = Context::Globals::GetMap()->GetPlotXY(plot);
    Context::Globals::GetGame()->GetSignals().FalloutChanged.Dispatch(location, turns, prevent);
    Reporting::Event::Send(Reporting::Event::Type(0x8e5e1e95u), location, turns, prevent);
}

// Linux XP2 RVA 0x29a8f30
void Manager::ResetReactorAge(int plot) {
    if (plot < 0) return;
    for (auto it = m_aNuclearReactors.begin(); it != m_aNuclearReactors.end(); ++it) {
        if (it->iPlotIndex != plot) continue;
        it->iBuildingAge = 0;
        if (const auto* tile = Context::Globals::GetMap()->GetPlot(plot)) {
            for (const auto* xp2 : Definitions::GetBuilding_XP2Definitions()) {
                if (!xp2->IsNuclearReactor()) continue;
                const auto* building = Definitions::GetBuildingDefinitions().Find(xp2->GetBuildingTypeHash());
                if (!building) continue;
                const auto type = static_cast<BuildingTypes>(building->GetCollectionIndex());
                if (type != BuildingTypes::NO_BUILDING && tile->GetDistrictType() != DistrictTypes::NO_DISTRICT &&
                    !tile->IsCity()) {
                    if (auto* city = City::CManager::EditCity(tile->GetCityAttributes().GetOwningCity()))
                        city->EditBuildings().SetPillaged(type, false, false, PlayerTypes::NO_PLAYER);
                }
                break;
            }
        }
        Reporting::Event::Send(Reporting::Event::Type(0x686fdce3u), plot);
        return;
    }
}

// Linux XP2 RVA 0x29a9cc0
void Manager::SendNotification(const City::Instance* city, const PlotCoord& location, RandomEventTypes event,
                               int tiles, int population, int units) {
    RandomEvents::Get();
    const auto* definition = Definitions::GetRandomEventDefinitions().Find(static_cast<unsigned>(event));
    const int turn = Game::GetInstance().GetCurrentGameTurn();
    if (!city || !definition) return;
    Localization::String message, summary;
    if (definition->GetSeverity() == 0) {
        message = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_NUCLEAR_ACCIDENT_SEV0_MESSAGE"));
        summary = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_NUCLEAR_ACCIDENT_SEV0_SUMMARY"));
        summary << city->GetName();
        summary << tiles;
        summary << population;
        summary << units;
        const auto& players = Player::Manager::GetInstance().GetAliveMajors();
        auto player = players.begin();
        const auto playerEnd = players.end();
        for (; player != playerEnd; ++player) {
            if ((*player)->GetVisibility().IsRevealed(location))
                Reporting::Notification::Send((*player)->GetID(), Reporting::Notification::Type(0x68aaa411u), location, message, summary);
        }
    } else if (definition->GetSeverity() == 1) {
        message = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_NUCLEAR_ACCIDENT_SEV1_MESSAGE"));
        summary = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_NUCLEAR_ACCIDENT_SEV1_SUMMARY"));
        summary << city->GetName();
        summary << tiles;
        summary << population;
        summary << units;
        const auto& players = Player::Manager::GetInstance().GetAliveMajors();
        auto player = players.begin();
        const auto playerEnd = players.end();
        for (; player != playerEnd; ++player) {
            if ((*player)->GetVisibility().IsRevealed(location))
                Reporting::Notification::Send((*player)->GetID(), Reporting::Notification::Type(0x1fad9487u), location, message, summary);
        }
    } else if (definition->GetSeverity() == 2) {
        message = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_NUCLEAR_ACCIDENT_SEV2_MESSAGE"));
        summary = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_NUCLEAR_ACCIDENT_SEV2_SUMMARY"));
        summary << city->GetName();
        summary << tiles;
        summary << population;
        summary << units;
        const auto& players = Player::Manager::GetInstance().GetAliveMajors();
        auto player = players.begin();
        const auto playerEnd = players.end();
        for (; player != playerEnd; ++player) {
            if ((*player)->GetVisibility().IsRevealed(location))
                Reporting::Notification::Send((*player)->GetID(), Reporting::Notification::Type(0x86a4c53du), location, message, summary);
        }
    }
    if (auto* log = Context::Globals::GetLogging()->GetLogFile(0x139cb572u)) {
        ::String::Basic text;
        text.Reserve(128);
        const int severity = definition->GetSeverity();
        text.Format("%d, NUCLEAR_ACCIDENT, Severity=%d, %s, Location: (%d - %d), Tiles Damaged = %d, Pop Lost = %d, Units Killed = %d",
                    turn, severity, city->GetName(), location.x, location.y, tiles, population, units);
        log->Message(text.c_str());
    }
}

} // namespace GameCore::Game::Fallout
