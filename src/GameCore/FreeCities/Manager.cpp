#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/IndexList.inl"
#include "GameCore/ParentPtr.inl"
#include "Platform/Memory.hpp"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "Types/Vector.inl"
#include "GameCore/Message/Functions.inl"
#include "AutoVariable/Functions.hpp"
#include "GameCore/FreeCities/Manager.hpp"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "au/GameCore/FreeCities/Manager.cpp.h"

namespace GameCore::FreeCities {

// Linux XP2 RVA 0x2cead50
const GameCore::Player::Instance& Manager::GetPlayer() const {
    return *m_player;
}

} // namespace GameCore::FreeCities

#include "GameCore/Combat/CombatMemberTypes.hpp"
#include "GameCore/Combat/Member.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/IInstance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/FreeCities/Instance.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/ComponentIDFixedVector.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/TPlotCoord2.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "Platform/Functions.hpp"

namespace GameCore::FreeCities {

uint Manager::ms_uiComponentIndex = ~0u;
uint Manager::ms_uiComponentID;

// Linux XP2 RVA 0x294da20
void Manager::InitializeSignals() {
    UninitializeSignals();
    if (!m_player.get()) return;

    auto& gameSignals = static_cast<GameCore::Game::Instance*>(m_pkParent)->GetSignals();
    m_cityTransferredHandle = gameSignals.OnCityTransferred.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnCityTransferred));
    m_improvementPillagedHandle = gameSignals.OnImprovementPillaged.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnImprovementPillaged));
    m_buildingPillagedHandle = gameSignals.OnBuildingPillageChanged.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnBuildingPillaged));
    m_districtPillagedHandle = gameSignals.OnDistrictPillaged.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnDistrictPillaged));
    m_combatOccurredHandle = gameSignals.OnCombatOccurred.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnCombatOccurred));
    auto& playerSignals = m_player->GetSignals();
    m_cityLocationHandle = playerSignals.RequestCampLocation.Subscribe(
        GameCore::Message::Slot(this, &Manager::GetFreeCityLocation));
}

// Linux XP2 RVA 0x294dd50
const Manager& Manager::Get() {
    return *static_cast<const Manager*>(GameCore::Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x294dd70
Manager& Manager::Edit() {
    return *static_cast<Manager*>(GameCore::Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x294dd90
void Manager::RegisterComponent(const char* pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = GameCore::Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = GameCore::Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x294de10
Manager* Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/FreeCities_Manager.cpp",
        0x49, 0x33, 0) Manager();
}

// Linux XP2 RVA 0x294de80
Manager::Manager()
    : m_syncArchive(*this, AutoVariableString("FreeCities:Manager"), AutoVariable::GetSyncManager()),
      m_priority(AutoVariableString("m_priority"), m_syncArchive,
                 GameCore::AI::Control::ControlPriority(4), false),
      m_freeCities(AutoVariableString("m_freeCities"), m_syncArchive),
      m_player(nullptr) {}

// Linux XP2 RVA 0x294e0b0
void Manager::Initialize(GameCore::Game::IInstance* pkParent) {
    m_pkParent = pkParent;
}

// Linux XP2 RVA 0x294e150
void Manager::Uninitialize() {
    Reset();
    m_syncArchive.SetID(0xffffffffu);
}

// Linux XP2 RVA 0x294e0c0
void Manager::Reset() {
    UninitializeSignals();
    m_player = nullptr;
}

// Linux XP2 RVA 0x294e100
void Manager::UninitializeSignals() {
    m_cityTransferredHandle.Unsubscribe();
    m_improvementPillagedHandle.Unsubscribe();
    m_buildingPillagedHandle.Unsubscribe();
    m_districtPillagedHandle.Unsubscribe();
    m_combatOccurredHandle.Unsubscribe();
    m_cityLocationHandle.Unsubscribe();
}

// Linux XP2 RVA 0x294e170
void Manager::InitializePlayer(GameCore::Player::Instance* freeCitiesPlayer) {
    if (!freeCitiesPlayer->IsFreeCities()) return;

    m_player = freeCitiesPlayer;
    GameCore::Context::Globals::EditPlayerVisibility().RevealAllPlots(m_player->GetID());
    InitializeSignals();
}

// Linux XP2 RVA 0x294e1f0
void Manager::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    if (!firstActivation) return;
    if (priority != m_priority.get()) return;
    if (m_player != nullptr) {
        for (auto& freeCity : m_freeCities.edit()) freeCity.OnTurnActivate();
    }
}

// Linux XP2 RVA 0x294e290
void Manager::OnCityTransferred(const GameCore::City::Instance* oldCity,
                                GameCore::PlayerTypes newOwner,
                                GameCore::CityTransferTypes transfer) {
    if (oldCity->GetOwner() != m_player->GetID() && newOwner == m_player->GetID()) {
        int cityIndex = static_cast<int>(m_freeCities.get().size());
        const GameCore::Player::Instance& oldOwner =
            GameCore::Player::Manager::GetInstance().GetPlayer(oldCity->GetOwner());
        auto& freeCity = m_freeCities.edit().emplace_back();
        return freeCity.Initialize(m_player.edit(), oldCity, cityIndex);
    }

    if (oldCity->GetOwner() == m_player->GetID() && newOwner != m_player->GetID()) {
        GameCore::PlotCoord cityLocation = oldCity->GetLocation();
        for (auto& freeCity : m_freeCities.edit()) {
            if (freeCity.m_cityLocation == cityLocation) freeCity.SetAlive(false);
        }
    }
}

// Linux XP2 RVA 0x294e400
void Manager::OnImprovementPillaged(GameCore::Map::Plot::Instance* plot,
                                    GameCore::ImprovementTypes improvement) {
    if (plot->GetOwner() == m_player->GetID()) {
        auto* map = GameCore::Context::Globals::GetMap();
        GameCore::Map::ComponentIDFixedVector plotUnits =
            map->GetUnits().GetUnits(plot->GetLocation(), static_cast<uint>(0));
        GameCore::PlayerTypes pillager = GameCore::PlayerTypes(-1);
        for (auto& unit : plotUnits) pillager = unit.GetOwner();

        const GameCore::City::Instance* const city =
            GameCore::City::CManager::GetCity(plot->GetCityAttributes().GetOwningCity());
        if (pillager != GameCore::PlayerTypes(-1) && city) {
            RetaliateForCityAt(city->GetLocation(), pillager);
        }
    }
}

// Linux XP2 RVA 0x294e530
void Manager::OnBuildingPillaged(const GameCore::City::Instance* city,
                                 GameCore::BuildingTypes building, bool pillaged) {
    if (city && pillaged && city->GetOwner() == m_player->GetID()) {
        auto* map = GameCore::Context::Globals::GetMap();
        GameCore::Map::ComponentIDFixedVector plotUnits =
            map->GetUnits().GetUnits(city->GetLocation(), static_cast<uint>(0));
        GameCore::PlayerTypes pillager = GameCore::PlayerTypes(-1);
        for (auto& unit : plotUnits) pillager = unit.GetOwner();
        if (pillager != GameCore::PlayerTypes(-1)) {
            RetaliateForCityAt(city->GetLocation(), pillager);
        }
    }
}

// Linux XP2 RVA 0x294e630
void Manager::OnDistrictPillaged(GameCore::District::Instance* district) {
    if (district && district->GetOwner() == m_player->GetID()) {
        auto* map = GameCore::Context::Globals::GetMap();
        GameCore::Map::ComponentIDFixedVector plotUnits =
            map->GetUnits().GetUnits(district->GetLocation(), static_cast<uint>(0));
        GameCore::PlayerTypes pillager = GameCore::PlayerTypes(-1);
        for (auto& unit : plotUnits) pillager = unit.GetOwner();
        if (pillager != GameCore::PlayerTypes(-1)) {
            RetaliateForCityAt(district->GetCity()->GetLocation(), pillager);
        }
    }
}

// Linux XP2 RVA 0x294e740
void Manager::OnCombatOccurred(const GameCore::Combat::Results& combat) {
    const GameCore::Combat::Member* defender = combat.GetCombatMember(GameCore::Combat::MEMBER_DEFENDER);
    if (defender->GetPlayer() == m_player->GetID() &&
        combat.GetDistrict(GameCore::Combat::MEMBER_DEFENDER) &&
        combat.GetDistrict(GameCore::Combat::MEMBER_DEFENDER)->GetCity()) {
        RetaliateForCityAt(
            combat.GetDistrict(GameCore::Combat::MEMBER_DEFENDER)->GetCity()->GetLocation(),
            combat.GetCombatMember(GameCore::Combat::MEMBER_ATTACKER)->GetPlayer());
    }
}

// Linux XP2 RVA 0x294e7f0
GameCore::PlotCoord Manager::GetFreeCityLocation(GameCore::PlayerTypes player, int cityNumber) {
    if (m_player->GetID() != player) return GameCore::PlotCoord();
    if (cityNumber < 0 || cityNumber >= static_cast<int>(m_freeCities.get().size())) {
        return GameCore::PlotCoord();
    }
    return m_freeCities.get()[cityNumber].m_cityLocation;
}

// Linux XP2 RVA 0x294e870
void Manager::RetaliateForCityAt(const GameCore::PlotCoord& location,
                                 GameCore::PlayerTypes target) {
    for (auto& freeCity : m_freeCities.edit()) {
        if (freeCity.m_living && freeCity.m_cityLocation == location) {
            freeCity.StartRetaliationBehaviorTree(target);
            return;
        }
    }
}

// Linux XP2 RVA 0x294e8f0
const GameCore::FreeCities::Instance* Manager::GetFreeCityAt(const GameCore::PlotCoord& location) const {
    if (!location.IsValid()) return nullptr;
    const auto& freeCities = m_freeCities.get();
    const GameCore::FreeCities::Instance* freeCity = nullptr;
    for (auto it = freeCities.begin(); it != freeCities.end(); ++it) {
        if (it->m_living && it->m_cityLocation == location) {
            freeCity = it;
            break;
        }
    }
    return freeCity;
}

} // namespace GameCore::FreeCities

#include "AutoVariableBodies.hpp"
