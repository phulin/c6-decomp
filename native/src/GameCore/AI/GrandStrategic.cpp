#include "GameCore/Message/Functions.inl"
#include "FixedPointT.inl"
#include "FAutoVariable.inl"
#include "GameCore/IndexList.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/PlotCoord.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/IndexSerializer/Functions.hpp"
#include "GameCore/AI/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/AI/GrandStrategic.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CitySettleSiteEvaluation.hpp"
#include "GameCore/AI/Economic.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/PlotEvaluation.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/AI/SettleScoreInformation.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/CityHexspace.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/SettlementPreference.hpp"
#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Region/Container.hpp"
#include "GameCore/Map/Region/Chokepoint.hpp"
#include "GameCore/Map/Region/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include <algorithm>
#include <utility>

namespace GameCore::AI {
extern CitySettlementPreferences SETTLEMENT_MIN_VALUE_NEEDED;
extern CitySettlementPreferences SETTLEMENT_ADDITIONAL_VALUE_PER_CITY;
extern AiEvent AI_EVENT_RELIGIOUS_CITY_CONVERTED;
}

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_GPP_GENERAL;
extern PseudoYieldTypes PSEUDOYIELD_GPP_MUSICIAN;
extern PseudoYieldTypes PSEUDOYIELD_GOLDENAGE_POINT;
extern PseudoYieldTypes PSEUDOYIELD_DISTRICT;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x21214c0
void GrandStrategic::InitializePostLoad() {
    m_victoryManager.edit().InitializePostLoad();
    auto& cities = m_pPlayer->EditCities();
    for (auto& city : cities) city.EditCityBuildAI().InitializePostLoad();
}

// Linux XP2 RVA 0x2120740
void GrandStrategic::Initialize(GameCore::Player::Instance* player) {
    m_pPlayer = player;
    InitArchive();
    if (Context::Globals::GetParameters()) {
        m_unitProduction.Initialize(player);
        m_victoryManager.edit().Initialize(player);
    }
    m_cityPlanner.edit().Initialize(player);
    m_cityPlanner.edit().ResetExpansionScore(
        m_settlementValues[static_cast<long>(SETTLEMENT_MIN_VALUE_NEEDED)],
        m_settlementValues[static_cast<long>(SETTLEMENT_ADDITIONAL_VALUE_PER_CITY)]);
    auto& pseudoYieldAdjustments = m_pseudoYieldAdjustments;
    FixedPointT<8> zeroPseudoYieldAdjustment(0);
    pseudoYieldAdjustments.Initialize(zeroPseudoYieldAdjustment);
    auto& yieldSensitivityBoost = m_yieldSensitivityBoost.edit();
    FixedPointT<8> zeroYieldSensitivityBoost(0);
    yieldSensitivityBoost.Initialize(zeroYieldSensitivityBoost);
    auto& yieldSensitivity = m_yieldSensitivity;
    FixedPointT<8> zeroYieldSensitivity(0);
    yieldSensitivity.Initialize(zeroYieldSensitivity);
    bool doneIslandCheck;
    bool isOnIsland;
    bool commemorateEra;
    doneIslandCheck = false;
    m_doneIslandCheck = std::move(doneIslandCheck);
    isOnIsland = false;
    m_isOnIsland = std::move(isOnIsland);
    commemorateEra = false;
    m_commemorateEra = std::move(commemorateEra);
    InitializeSignals();
}

// Linux XP2 RVA 0x2120ea0
void GrandStrategic::InitializeSignals() {
    m_unitProduction.Reset();
    m_turnActivatedSignal = m_pPlayer->GetSignals().OnTurnActivate.Subscribe(
        Message::Slot(this, &GrandStrategic::DoTurnActivate));
    m_startTurnSignal = m_pPlayer->GetSignals().OnStartNewTurn.Subscribe(
        Message::Slot(this, &GrandStrategic::BeginTurn));
    m_offTurnSignal = m_pPlayer->GetSignals().OnOffTurnProcessing.Subscribe(
        Message::Slot(this, &GrandStrategic::DoOffTurn));
    m_playerYieldBonus = m_pPlayer->GetSignals().YieldBonus.Subscribe(
        Message::Slot(this, &GrandStrategic::DesiredYieldBonus));
    m_cityConverted = Context::Globals::GetGame()->GetSignals().OnCityChangesReligion.Subscribe(
        Message::Slot(this, &GrandStrategic::OnCityConverted));
    m_eraChanged = Context::Globals::GetGame()->GetSignals().OnGameEraChanged.Subscribe(
        Message::Slot(this, &GrandStrategic::OnEraChanged));
    m_populationChangedHandle = Context::Globals::GetGame()->GetSignals().OnCityPopulationChanged.Subscribe(
        Message::Slot(this, &GrandStrategic::OnPopulationChanged));
}

// Linux XP2 RVA 0x1fe2950
bool GrandStrategic::IsProjectFavored(GameCore::ProjectTypes project) const {
    return m_favoredProjects[static_cast<long>(project)] > 0;
}

// Linux XP2 RVA 0x1fe4760
GameCore::AI::UnitProduction & GrandStrategic::GetUnitProduction() {
    return m_unitProduction;
}

// Linux XP2 RVA 0x200dc10
int GrandStrategic::GetUnitPriorityBoost(GameCore::UnitTypes unit) const {
    return m_unitPriorityBoost[static_cast<long>(unit)];
}

// Linux XP2 RVA 0x20def80
const GameCore::AI::UnitProduction & GrandStrategic::GetUnitProduction() const {
    return m_unitProduction;
}

// Linux XP2 RVA 0x210a6c0
::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::EditSettlementValues() {
    return m_settlementValues;
}

// Linux XP2 RVA 0x210b410
::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::EditFavoredAgendas() {
    return m_favoredAgendas;
}

// Linux XP2 RVA 0x210e3c0
::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::EditFavoredProjects() {
    return m_favoredProjects;
}

// Linux XP2 RVA 0x2110130
::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::GetYieldPriorityBoosts() {
    return m_yieldPriorityBoost;
}

// Linux XP2 RVA 0x2112870
::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::EditFavoredCommemorations() {
    return m_favoredCommemorations;
}

// Linux XP2 RVA 0x2122f70
GameCore::AI::OffTurnProcessingStatus GrandStrategic::DoOffTurn(
    GameCore::AI::ShouldContinueFunction shouldContinue) {
    if (m_unitProduction.IsReady())
        return GameCore::AI::OffTurnProcessingStatus::NOT_PROCESSED;

    auto& globalAi = Context::Globals::GetGame()->GetGlobalAi();
    globalAi.SubmitJob(m_victoryManager.edit(), "Victory Conditions");
    for (auto& region : m_settleCities.edit())
        globalAi.SubmitJob(region, "Settle City Evaluation");
    globalAi.RunJobs();
    m_unitProduction.CalculateBestUnits();
    return shouldContinue();
}

// Linux XP2 RVA 0x2123670
int GrandStrategic::GetBestSettleLocationInArea(GameCore::PlotCoord& location,
                                                GameCore::IDType area) const {
    GameCore::FixedPoint bestScore(0);
    const auto& regions = Context::Globals::GetMap()->GetRegions();
    for (const auto& evaluator : m_settleCities.get()) {
        if (!evaluator.HasLocation()) continue;
        const auto* region = regions.Get(evaluator.GetRegion());
        if (!region || region->GetArea() != area) continue;
        if (evaluator.begin()->Score > bestScore) {
            bestScore = evaluator.begin()->Score;
            location = evaluator.begin()->Location;
        }
    }
    return bestScore.AsInt();
}

// Linux XP2 RVA 0x2121570
void GrandStrategic::Uninitialize() {
    m_syncArchive.SetID(UINT32_MAX);
    m_cityPlanner.edit().Uninitialize();
    if (m_pPlayer) {
        m_pPlayer->GetSignals().OnTurnActivate.Unsubscribe(m_turnActivatedSignal);
        m_pPlayer->GetSignals().OnStartNewTurn.Unsubscribe(m_startTurnSignal);
        m_pPlayer->GetSignals().OnOffTurnProcessing.Unsubscribe(m_offTurnSignal);
        m_pPlayer->GetSignals().YieldBonus.Unsubscribe(m_playerYieldBonus);
        Context::Globals::GetGame()->GetSignals().OnCityChangesReligion.Unsubscribe(m_cityConverted);
        Context::Globals::GetGame()->GetSignals().OnCityPopulationChanged.Unsubscribe(m_populationChangedHandle);
        Context::Globals::GetGame()->GetSignals().OnGameEraChanged.Unsubscribe(m_eraChanged);
    }
    m_pPlayer = nullptr;
    m_settleCities.edit().clear();
    m_unitProduction.Uninitialize();
    m_victoryManager.edit().Uninitialize();
    m_scenarioSpecificCommands.clear();
    m_primaryRegions.edit().clear();
    m_expansionRegions.edit().clear();
    m_tertiaryRegions.edit().clear();
}

// Linux XP2 RVA 0x2121710
bool GrandStrategic::BeginTurn(GameCore::AI::Control::ControlPriority priority) {
    (void)priority;
    m_unitProduction.Reset();
    m_victoryManager.edit().BeginTurn();
    for (auto& region : m_settleCities.edit()) region.Reset();
    return true;
}

// Linux XP2 RVA 0x29fbcc0
int GrandStrategic::GetAgendaPreference(GameCore::AgendaTypes agenda) const {
    return m_favoredAgendas[static_cast<long>(agenda)];
}

// Linux XP2 RVA 0x2123af0
GameCore::FixedPoint GrandStrategic::GetPlayerDiscount() const {
    return Context::Globals::GetGame()->GetGlobalAi().GetDefaultAiDiscount();
}

// Linux XP2 RVA 0x21205d0
GrandStrategic::~GrandStrategic() = default;

} // namespace GameCore::AI

// Linux XP2 RVA 0x21d65f0
const GameCore::AI::CityPlanner & GameCore::AI::GrandStrategic::GetCityPlanner() const { return m_cityPlanner.get(); }

// Linux XP2 RVA 0x21de290
bool GameCore::AI::GrandStrategic::IsOnIsland() const { return m_isOnIsland.get(); }

// Linux XP2 RVA 0x2702e50
const ::Types::Vector<::Types::pair<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> >, ::Types::LinearAlloc::Default<1, 0> > & GameCore::AI::GrandStrategic::GetScriptedUnitCommands() const { return m_scenarioSpecificCommands; }

namespace GameCore::AI {

// Linux XP2 RVA 0x2121260
void GrandStrategic::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& agendaHandler = Context::Globals::GetGame()->GetGlobalAi().GetAgendaHandler();
    auto& commemorationsHandler = Context::Globals::GetGame()->GetGlobalAi().GetCommemorationsHandler();
    auto& citySettlementHandler = Context::Globals::GetGame()->GetGlobalAi().GetCitySettlementHandler();
    auto& unitPriorityHandler = Context::Globals::GetGame()->GetGlobalAi().GetUnitPriorityHandler();
    auto& yieldBonusHandler = Context::Globals::GetGame()->GetGlobalAi().GetYieldBonusHandler();
    auto& yieldSensitivityHandler = Context::Globals::GetGame()->GetGlobalAi().GetYieldSensitivityHandler();
    auto& pseudoYieldBonusHandler = Context::Globals::GetGame()->GetGlobalAi().GetPseudoYieldBonusHandler();
    auto& projectsHandler = Context::Globals::GetGame()->GetGlobalAi().GetProjectsHandler();
    agendaHandler.ExecuteAgendaQuery(m_favoredAgendas, agenda, m_pPlayer->GetHandicap());
    commemorationsHandler.ExecuteAgendaQuery(m_favoredCommemorations, agenda, m_pPlayer->GetHandicap());
    citySettlementHandler.ExecuteAgendaQuery(m_settlementValues, agenda, m_pPlayer->GetHandicap());
    unitPriorityHandler.ExecuteAgendaQuery(m_unitPriorityBoost, agenda, m_pPlayer->GetHandicap());
    yieldBonusHandler.ExecuteAgendaQuery(m_yieldPriorityBoost, agenda, m_pPlayer->GetHandicap());
    yieldSensitivityHandler.ExecuteAgendaQuery(m_yieldSensitivity.edit(), agenda, m_pPlayer->GetHandicap());
    pseudoYieldBonusHandler.ExecuteAgendaQuery(m_pseudoYieldPriorityBoost.edit(), agenda, m_pPlayer->GetHandicap());
    projectsHandler.ExecuteAgendaQuery(m_favoredProjects, agenda, m_pPlayer->GetHandicap());
    m_victoryManager.edit().AddPlayerAgenda(agenda);
    m_cityPlanner.edit().AddPlayerAgenda(agenda);
}

// Linux XP2 RVA 0x2123170
void GrandStrategic::OnEraChanged(GameCore::EraTypes, GameCore::EraTypes) {
    if (!m_pPlayer->IsHuman()) m_commemorateEra = true;
}

// Linux XP2 RVA 0x213cd50
const GameCore::IdList& GrandStrategic::GetPrimaryRegions() const {
    return m_primaryRegions.get();
}

// Linux XP2 RVA 0x213cd60
const GameCore::IdList& GrandStrategic::GetSecondaryRegions() const {
    return m_expansionRegions.get();
}

// Linux XP2 RVA 0x213cd70
const GameCore::IdList& GrandStrategic::GetTertiaryRegions() const {
    return m_tertiaryRegions.get();
}

// Linux XP2 RVA 0x2123b20
void GrandStrategic::CreateTertiaryRegions(
    const std::MSVC2012::unordered_set<unsigned int, std::MSVC2012::hash<unsigned int>,
                                       std::equal_to<unsigned int>, std::allocator<unsigned int>>& knownRegions) {
    m_tertiaryRegions.edit().clear();
    for (const auto& regionId : knownRegions) m_tertiaryRegions.edit().push_back(regionId);
}

// Linux XP2 RVA 0x2123770
GameCore::FixedPoint GrandStrategic::GetSettleScoreFor(const GameCore::PlotCoord& location) const {
    FixedPointT<8> plotScore(-1);
    for (const auto& settleRegions : m_settleCities.get()) {
        for (const auto& plotEval : settleRegions) {
            if (plotEval.Location == location) return plotEval.Score;
        }
    }
    return plotScore;
}

// Linux XP2 RVA 0x2122b50
int GrandStrategic::GetBestSettleLocation(GameCore::PlotCoord& location,
                                          GameCore::PlotCoord excludeLocation) const {
    FixedPointT<8> bestScore(0);
    for (const auto& settleCity : m_settleCities.get()) {
        if (settleCity.HasLocation() && settleCity.begin()->Score > bestScore &&
            excludeLocation != settleCity.begin()->Location) {
            bestScore = settleCity.begin()->Score;
            location = settleCity.begin()->Location;
        }
    }
    return bestScore.AsInt();
}

// Linux XP2 RVA 0x2123a00
GameCore::FixedPoint GrandStrategic::YieldBonus(GameCore::YieldTypes yield) const {
    return m_yieldPriorityBoost[static_cast<long>(yield)] +
           m_victoryManager.get().YieldBonus(yield) +
           m_yieldSensitivityBoost.get()[static_cast<int>(yield)] +
           m_pPlayer->GetEconomicAI().YieldBonus(yield) +
           m_pPlayer->GetReligiousAI().YieldBonus(yield);
}

// Linux XP2 RVA 0x21232f0
void GrandStrategic::OnFoundCity(const GameCore::City::Instance* city) {
    m_cityPlanner.edit().ResetExpansionScore(
        m_settlementValues[static_cast<long>(SETTLEMENT_MIN_VALUE_NEEDED)],
        m_settlementValues[static_cast<long>(SETTLEMENT_ADDITIONAL_VALUE_PER_CITY)]);

    const auto* cityPlot = city->GetPlot();
    const auto* area = cityPlot->GetArea();
    (void)area;
    const auto* cityRegion = cityPlot->GetRegion();
    if (cityRegion) {
        AddPrimaryRegion(cityRegion->GetID());
        const int numCityPlots = static_cast<int>(GameCore::City::CityHexspace::GetNumPlots());
        for (int plotIndex = 0; plotIndex < numCityPlots; ++plotIndex) {
            const auto* plot = GameCore::City::CityHexspace::GetPlotFromCityIndex(city, plotIndex);
            if (plot) {
                if (plot->GetRegion() != cityRegion && plot->GetRegion()) {
                    const GameCore::IDType plotRegion = plot->GetRegion()->GetID();
                    AddPrimaryRegion(plotRegion);
                }
            }
        }
    } else {
        AddPrimaryRegion(UINT32_MAX);
    }
}

// Linux XP2 RVA 0x2123050
void GrandStrategic::OnCityConverted(GameCore::City::Instance* city, GameCore::ReligionTypes from,
                                     GameCore::ReligionTypes to) {
    const auto* config = Context::Globals::GetConfiguration();
    if (config && config->IsWorldBuilderEditor()) return;

    const auto& player = GameCore::Player::Manager::GetInstance().GetPlayer(city->GetOwner());
    if (!player.IsMajor()) return;
    const GameCore::ReligionTypes favoredReligion = m_pPlayer->GetReligiousAI().GetFavoredReligion();
    if (favoredReligion == GameCore::ReligionTypes{-1}) return;
    if (from == to) return;
    if (m_pPlayer->GetReligiousAI().GetFavoredReligion() != from) return;

    GameModifierAnalysis treeTrigger;
    treeTrigger.CityId = city->GetComponentID();
    m_pPlayer->GetSignals().OnAiUnitEvent.Dispatch(AI_EVENT_RELIGIOUS_CITY_CONVERTED, &treeTrigger);
}

// Linux XP2 RVA 0x2123840
GameCore::FixedPoint GrandStrategic::PseudoYieldBonus(GameCore::PseudoYieldTypes yield) const {
    const int index = static_cast<int>(yield);
    FixedPointT<8> value = std::max(
        FixedPointT<8>(-1.0f),
        m_pseudoYieldPriorityBoost[index] + m_pseudoYieldAdjustments[index] +
            m_victoryManager.get().PseudoYieldBonus(yield) + m_pPlayer->GetMilitaryAI().PseudoYieldBonus(yield));

    if (yield >= PSEUDOYIELD_GPP_GENERAL && yield <= PSEUDOYIELD_GPP_MUSICIAN) {
        const int points = GameCore::Game::Eras::Get().GetPlayerEraScorePerGreatPersonEarned(m_pPlayer->GetID());
        value += ValueManager::NormalizePseudoYields(
            FixedPointT<8>(points), PSEUDOYIELD_GOLDENAGE_POINT, m_pPlayer, GameCore::PlayerTypes{-1});
    }
    if (yield == PSEUDOYIELD_DISTRICT) {
        const auto* era = Definitions::GetEraDefinitions().At(
            static_cast<uint32_t>(m_pPlayer->GetEra()));
        value += FixedPointT<8>(era->GetChronologyIndex() * 0.5f);
    }
    return value;
}

// Linux XP2 RVA 0x2123400
bool GrandStrategic::AddPrimaryRegion(GameCore::IDType regionId) {
    const auto& primaryRegions = m_primaryRegions.get();
    if (std::find(primaryRegions.begin(), primaryRegions.end(), regionId) != primaryRegions.end()) return true;

    m_primaryRegions.edit().push_back(regionId);
    auto& secondaryRegions = m_expansionRegions.edit();
    const auto newEnd = std::remove(m_expansionRegions.edit().begin(), m_expansionRegions.edit().end(), regionId);
    secondaryRegions.erase(newEnd, m_expansionRegions.edit().end());

    const auto& regions = Context::Globals::GetMap()->GetRegions();
    const auto* region = regions.Get(regionId);
    if (region) {
        for (const auto& chokepointId : *region) {
            const auto* chokepoint = regions.GetChokepoint(chokepointId);
            const GameCore::IDType expansionRegionId =
                chokepoint->GetFront() == regionId ? chokepoint->GetBack() : chokepoint->GetFront();
            const auto& currentSecondary = m_expansionRegions.get();
            if (std::find(currentSecondary.begin(), currentSecondary.end(), expansionRegionId) ==
                m_expansionRegions.get().end()) {
                m_expansionRegions.edit().push_back(expansionRegionId);
            }
        }
    }
    return true;
}

} // namespace GameCore::AI
