// file-local operators declared elsewhere: leave them as external calls
#define C6_LENIENT
#include "GameEffects/Memory/Allocator.inl"
#include "c6ops.hpp"
#include "c6prog.hpp"
#include "GameCore/AI/Trade/CityTradeConnection.hpp"
#include "ASL/StdLib/Sort.inl"
#include "AutoVariable/Functions.hpp"
#include "Data/TypedVariantVectorMap.hpp"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariable.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FixedPointT.inl"
#include "GameAttribute.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CitySettleSiteEvaluation.hpp"
#include "GameCore/AI/Economic.hpp"
#include "GameCore/AI/Functions.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.inl"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/PlotEvaluation.hpp"
#include "GameCore/AI/RegionEvaluator.inl"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/AI/SettleScoreInformation.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/CityHexspace.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Logging.inl"
#include "GameCore/Context/Parameters.inl"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/SettlementPreference.hpp"
#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Definition/UnitSettlement.inl"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GlobalParametersStrategy.inl"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/IndexList.inl"
#include "GameCore/IndexSerializer/Functions.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Map/Area/Container.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Region/Chokepoint.hpp"
#include "GameCore/Map/Region/Container.hpp"
#include "GameCore/Map/Region/Instance.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentIDAssignment.inl"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Operations/Manager.hpp"
#include "GameCore/Player/Operations/Request.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "RecycledIDContainer.inl"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "String/Basic.hpp"
#include "Types/Vector.inl"
#include "Types/VectorSize.inl"
#include <algorithm>
#include <functional>
#include <utility>

// The XP2 analysis records can unwind through their last fixed-point copy.
extern template FixedPointT<8>::FixedPointT(const FixedPointT&);

// (conversion instantiation removed)
template const GameCore::AI::CitySettleSiteEvaluation*
Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1, 0>>::begin() const;
template const GameCore::AI::CitySettleSiteEvaluation*
Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1, 0>>::end() const;

namespace GameCore::AI {
extern CitySettlementPreferences SETTLEMENT_MIN_VALUE_NEEDED;
extern CitySettlementPreferences SETTLEMENT_ADDITIONAL_VALUE_PER_CITY;
extern CitySettlementPreferences SETTLEMENT_DECAY_AMOUNT;
extern CitySettlementPreferences SETTLEMENT_DECAY_TURNS;
extern CitySettlementPreferences SETTLEMENT_CITY_MINIMUM_VALUE;
extern CitySettlementPreferences SETTLEMENT_CITY_VALUE_MULTIPLIER;
extern AiEvent AI_EVENT_RELIGIOUS_CITY_CONVERTED;
extern AiEvent AI_EVENT_DESIRE_SETTLE;
extern AiEvent AI_EVENT_MANAGE_GREAT_PERSON;
}

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_GOLDENAGE_POINT;
extern PseudoYieldTypes PSEUDOYIELD_UNIT_SETTLER;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x211fe30
GrandStrategic::GrandStrategic()
    : m_syncArchive(*this, AutoVariableString("AI::GrandStrategic"), AutoVariable::GetSyncManager()),
      m_pPlayer(nullptr),
      m_priority("m_priority", m_syncArchive, static_cast<Control::ControlPriority>(4), false),
      m_settleCities("m_settleCities", m_syncArchive),
      m_cityPlanner("m_cityPlanner", m_syncArchive),
      m_primaryRegions("m_primaryRegions", m_syncArchive),
      m_expansionRegions("m_expansionRegions", m_syncArchive),
      m_tertiaryRegions("m_tertiaryRegions", m_syncArchive),
      m_doneIslandCheck("m_doneIslandCheck", m_syncArchive, false, false),
      m_isOnIsland("m_isOnIsland", m_syncArchive, false, false),
      m_commemorateEra("m_commemorateEra", m_syncArchive, false, false),
      m_victoryManager("m_victoryManager", m_syncArchive),
      m_yieldSensitivityBoost("m_yieldSensitivityBoost", m_syncArchive) {
    auto* logging = Context::Globals::GetLogging();
    logging->SetLogFileName(
        GameCore::Utilities::MakeHash("PLAYER_SETTLEMENT_ANALYSIS_LOG_ID"), L"AI_SiteEval.csv", 0,
        "Game Turn, Player, Region, Plot, Yield Inner, Yields Total, Terrains, My nearest, Enemy nearest, Coastal, River, Valid, New Resources, Num Resources Inner, Num Resources Total, Num Features");
}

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
        m_settlementValues[static_cast<long long>(SETTLEMENT_MIN_VALUE_NEEDED)],
        m_settlementValues[static_cast<long long>(SETTLEMENT_ADDITIONAL_VALUE_PER_CITY)]);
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
    return m_favoredProjects[static_cast<long long>(project)] > 0;
}

// Linux XP2 RVA 0x200dc10
int GrandStrategic::GetUnitPriorityBoost(GameCore::UnitTypes unit) const {
    return m_unitPriorityBoost[static_cast<long long>(unit)];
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

// Linux XP2 RVA 0x21217a0
void GrandStrategic::DoTurnActivate(GameCore::AI::Control::ControlPriority priority,
                                    bool firstActivation) {
    if (priority != m_priority.get() || !firstActivation) return;

    if (m_settleCities.get().size() == 0) {
        const auto& map = Context::Globals::GetMap();
        const auto& regions = map->GetRegions();
        m_settleCities.edit().reserve(regions.GetCount());
        for (const auto& region : regions) {
            const auto& area = map->GetAreas().Get(region.GetArea());
            if (!area || region.GetPlotCount() <= 0) continue;
            m_settleCities.edit().push_back();
            m_settleCities.edit().back().Initialize(
                static_cast<GameCore::PlayerTypes>(m_pPlayer->GetID()), region.GetID(),
                [this](const GameCore::Map::Plot::Instance* plot,
                       GameCore::AI::CitySettleSiteEvaluation& site,
                       GameCore::AI::PlotEvaluation& scratch) {
                    return m_cityPlanner.get().EvaluateSettleLocation(plot, site, scratch);
                },
                [](GameCore::AI::PlotEvaluation& scratch) { scratch.Initialize(); });
        }

        auto& globalAi = Context::Globals::GetGame()->GetGlobalAi();
        for (auto& region : m_settleCities.edit()) globalAi.SubmitJob(region, "Settle City Evaluation");
        globalAi.RunJobs();
        globalAi.WaitForJobs();
    }

    m_cityPlanner.edit().SetBaseExpansionScore(
        m_settlementValues[static_cast<long long>(SETTLEMENT_MIN_VALUE_NEEDED)]);
    m_cityPlanner.edit().DoTurnActivate(
        m_settlementValues[static_cast<long long>(SETTLEMENT_DECAY_TURNS)],
        m_settlementValues[static_cast<long long>(SETTLEMENT_DECAY_AMOUNT)]);
    m_victoryManager.edit().DoTurnActivate();

    GameCore::PlotCoord settleLocation;
    const int settleScore = GetBestSettleLocation(settleLocation, GameCore::PlotCoord());
    const GameCore::Definition::Era* const& playerEra = Definitions::GetEraDefinitions().At(
        static_cast<unsigned>(m_pPlayer->GetEra()));
    const FixedPoint eraMultiplier(
        playerEra ? 1.0f + playerEra->GetChronologyIndex() * 0.5f : 1.0f);
    FixedPoint baseScore(m_settlementValues[static_cast<long long>(SETTLEMENT_CITY_MINIMUM_VALUE)]);
    const int cityMultiplier = m_settlementValues[static_cast<long long>(SETTLEMENT_CITY_VALUE_MULTIPLIER)];
    FixedPoint basePriorityMod(0);

    if (settleScore >= m_cityPlanner.get().GetExpansionScore() && !m_pPlayer->IsHuman()) {
        GameModifierAnalysis treeTrigger;
        GameCore::UnitTypes settler = static_cast<GameCore::UnitTypes>(-1);
        for (const auto& unitDef : Definitions::GetUnitDefinitions()) {
            if (!unitDef->IsFoundCity()) continue;
            settler = static_cast<GameCore::UnitTypes>(static_cast<int>(unitDef->GetCollectionIndex()));
            break;
        }

        if (settler == static_cast<GameCore::UnitTypes>(-1)) {
            treeTrigger.Count = (eraMultiplier *
                FixedPoint(std::max(cityMultiplier * settleScore, baseScore.AsInt()))).AsInt();
        } else {
            for (const auto& city : m_pPlayer->GetCities()) {
                baseScore = std::max(baseScore, city.GetCityBuildAI().PresentValueOf(settler));
            }
            treeTrigger.Count = (eraMultiplier * baseScore).AsInt();
        }

        treeTrigger.Count -= 50 * ValueManager::NormalizePseudoYields(
            FixedPoint(Context::Globals::GetParameters()->THRESHOLD_SHIFT_PER_CITY()),
            PSEUDOYIELD_GOLDENAGE_POINT, m_pPlayer, static_cast<GameCore::PlayerTypes>(-1)).Abs().AsInt();
        m_pPlayer->GetSignals().OnAiUnitEvent.Dispatch(AI_EVENT_DESIRE_SETTLE, &treeTrigger);

        baseScore = eraMultiplier * std::max(baseScore, FixedPoint(1));
        basePriorityMod = std::max(FixedPoint(settleScore) / baseScore, FixedPoint(1));
    }

    m_pseudoYieldAdjustments[static_cast<int>(PSEUDOYIELD_UNIT_SETTLER)] =
        basePriorityMod * cityMultiplier;

    if (!m_pPlayer->IsHuman()) {
        for (const auto& unit : m_pPlayer->GetUnits()) {
            if (!unit.GetGreatPerson().IsGreatPerson() || unit.GetAiController() != UINT32_MAX) continue;
            GameModifierAnalysis treeTrigger;
            treeTrigger.UnitList.push_back(unit.GetID());
            if (unit.GetGreatPerson().HasPassiveEffect() &&
                unit.GetGreatPerson().GetGreatPersonEra() != static_cast<GameCore::EraTypes>(-1) &&
                unit.GetGreatPerson().GetGreatPersonEraChronologyIndex() + 1 >=
                    static_cast<int>(m_pPlayer->GetEra()))
                continue;
            m_pPlayer->GetSignals().OnAiUnitEvent.Dispatch(AI_EVENT_MANAGE_GREAT_PERSON, &treeTrigger);
        }
    }

    if (m_commemorateEra.get()) {
        CommemorateEraChange();
        m_commemorateEra = false;
    }

    m_yieldSensitivityBoost.edit().Reset(FixedPoint(0));
    for (const auto& yield : Definitions::GetYieldDefinitions()) {
        const auto yieldType = static_cast<GameCore::YieldTypes>(static_cast<int>(yield->GetCollectionIndex()));
        const int yieldIndex = static_cast<int>(yieldType);
        const FixedPoint& weight = m_yieldSensitivity[yieldIndex];
        if (!(weight > FixedPoint(0))) continue;

        int numKnownMajors = 0;
        FixedPoint yieldTotal(0);
        FixedPoint maxYield(0);
        FixedPoint myYield = m_pPlayer->GetStats().GetYield(yieldType, true);
        for (auto* const majorCiv : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (m_pPlayer->GetID() == majorCiv->GetID() ||
                m_pPlayer->GetDiplomacy().HasMet(majorCiv->GetID())) {
                ++numKnownMajors;
                const FixedPoint majorYield = majorCiv->GetStats().GetYield(yieldType, true);
                yieldTotal += majorYield;
                maxYield = std::max(majorYield, maxYield);
            }
        }

        FixedPoint stdDev(0);
        if (numKnownMajors > 1) {
            const FixedPoint yieldAverage = yieldTotal / FixedPoint(numKnownMajors);
            for (auto* const majorCiv : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
                if (m_pPlayer->GetID() == majorCiv->GetID() ||
                    m_pPlayer->GetDiplomacy().HasMet(majorCiv->GetID())) {
                    const FixedPoint difference = majorCiv->GetStats().GetYield(yieldType, true) - yieldAverage;
                    stdDev += difference * difference;
                }
            }

            stdDev = std::sqrt(stdDev.AsFloat() / (numKnownMajors - 1));
        }
        if (stdDev > FixedPoint(0) && myYield < maxYield) {
            const FixedPoint gap = (maxYield - myYield) / stdDev;
            m_yieldSensitivityBoost.edit()[yieldIndex] = m_yieldSensitivity[yieldIndex] * gap;
        }
    }

    if (!m_doneIslandCheck.get() || m_isOnIsland.get()) {
        for (const auto& city : m_pPlayer->GetCities().GetList()) {
            const auto* area = city.GetPlot()->GetArea();
            if (!(m_pPlayer->GetTargets().GetAreaPercentRevealed(area->GetID()) > 0.5f)) continue;
            m_doneIslandCheck = true;
            const int numAreaPlots = area->GetPlotCount();
            const int numAreaCoastPlots = area->GetCoastalPlotCount();
            const int minimum = numAreaPlots *
                Context::Globals::GetParameters()->AI_ISLAND_COAST_PERCENTAGE() / 100;
            if (numAreaCoastPlots < minimum) {
                m_isOnIsland = false;
                break;
            }
            m_isOnIsland = true;
        }
    }

    const auto& timeline = GameCore::Game::GreatPeople::Get();
    for (const auto& gpClass : Definitions::GetGreatPersonClassDefinitions()) {
        if (!gpClass->GetPseudoYieldReference()) continue;
        const GameCore::PseudoYieldTypes pseudoYieldType = static_cast<GameCore::PseudoYieldTypes>(static_cast<int>(
            gpClass->GetPseudoYieldReference()->GetCollectionIndex()));
        const GameCore::GreatPersonClassTypes greatPersonClass = static_cast<GameCore::GreatPersonClassTypes>(static_cast<int>(gpClass->GetCollectionIndex()));
        const int pseudoYieldIndex = static_cast<int>(pseudoYieldType);
        m_pseudoYieldAdjustments[pseudoYieldIndex] = 0;

        if (!timeline.IsClassAvailable(greatPersonClass) ||
            (gpClass->GetMaxPlayerInstances().IsValid() &&
             timeline.CountPeopleReceivedByPlayer(greatPersonClass,
                                                  static_cast<GameCore::PlayerTypes>(m_pPlayer->GetID())) >=
                 gpClass->GetMaxPlayerInstances().Get())) {
            m_pseudoYieldAdjustments[pseudoYieldIndex] =
                FixedPoint(-1) - m_pseudoYieldPriorityBoost[pseudoYieldIndex];
            continue;
        }

        if (!(m_pseudoYieldPriorityBoost[pseudoYieldIndex] > FixedPoint(0)) &&
            !(m_victoryManager.get().PseudoYieldBonus(static_cast<GameCore::PseudoYieldTypes>(pseudoYieldIndex)) >
              FixedPoint(0)))
            continue;

        const FixedPoint pointsEarnedThisTurn =
            m_pPlayer->GetGreatPeoplePoints().GetPointsEarnedThisTurn(greatPersonClass);
        int competitionNumber = GameCore::Player::Manager::GetInstance().GetAliveMajorsCount() / 3;
        for (const auto& major : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (major->GetGreatPeoplePoints().GetPointsEarnedThisTurn(greatPersonClass) >
                pointsEarnedThisTurn) --competitionNumber;
        }
        if (competitionNumber >= 0) {
            const float MIN_GPP_BOOST = 0.1f;
            m_pseudoYieldAdjustments[pseudoYieldIndex] = std::max(
                m_pseudoYieldPriorityBoost[pseudoYieldIndex] +
                    m_victoryManager.get().PseudoYieldBonus(static_cast<GameCore::PseudoYieldTypes>(pseudoYieldIndex)),
                FixedPoint(MIN_GPP_BOOST));
        }
    }

    const auto logId = GameCore::Utilities::MakeHash("PLAYER_SETTLEMENT_ANALYSIS_LOG_ID");
    if (!Context::Globals::GetLogging()->GetTypeLevel(logId)) return;
    GameCore::Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(logId);
    if (!log) return;

    const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
    String::Basic temp;
    for (const auto& region : m_settleCities.get()) {
        log->Message("%d, %d, REGION START %d", turn, m_pPlayer->GetID(), region.GetRegion());
        for (const auto& site : region) {
            log->Message(", , %d:%d, %3.2f", site.Location.x, site.Location.y,
                         static_cast<double>(site.Score.AsFloat()));
        }
    }
}

// Linux XP2 RVA 0x2123ba0
void GrandStrategic::GetBestSettleLocations(
    uint numSpots, GameCore::FixedPoint minScore,
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>& locations,
    ::Types::Vector<GameCore::AI::SettleScoreInformation, ::Types::LinearAlloc::Default<1, 0>>& scores) const {
    locations.clear();
    scores.clear();
    ::Types::Vector<FixedPoint, ::Types::LinearAlloc::Default<1, 0>> bestScores;
    FixedPoint lowestScore = minScore;
    const auto* map = Context::Globals::GetMap();
    ::Types::Vector<PlotCoord, ::Types::LinearAlloc::Default<1, 0>> chosen(numSpots);
    for (const auto& region : m_settleCities.get()) {
        if (!region.HasLocation()) continue;
        chosen.clear();
        for (const CitySettleSiteEvaluation& evaluation : region) {
            if (evaluation.Score <= minScore) break;
            if (bestScores.size() >= numSpots && evaluation.Score < lowestScore) break;
            bool isTooClose = false;
            for (const PlotCoord& location : chosen) {
                if (map->GetPlotDistance(location, evaluation.Location) < 3) {
                    isTooClose = true;
                    break;
                }
            }
            if (isTooClose) continue;
            chosen.push_back(evaluation.Location);
            if (bestScores.size() < numSpots) {
                lowestScore = bestScores.size() ? std::min(lowestScore, evaluation.Score) : evaluation.Score;
                locations.push_back(map->GetPlot(evaluation.Location)->GetIndex());
                bestScores.push_back(evaluation.Score);
            } else {
                const int index = std::min_element(bestScores.begin(), bestScores.end()) - bestScores.begin();
                locations[index] = map->GetPlot(evaluation.Location)->GetIndex();
                bestScores[index] = evaluation.Score;
                lowestScore = *std::min_element(bestScores.begin(), bestScores.end());
            }
        }
    }

    PlotEvaluation scratchpad;
    scratchpad.Initialize();
    CitySettleSiteEvaluation evaluation;
    for (size_t i = 0; i < bestScores.size(); ++i) {
        const Map::Plot::Instance* plot = map->GetPlot(locations[i]);
        if (!plot) continue;
        m_cityPlanner.get().EvaluateSettleLocation(plot, evaluation, scratchpad);
        SettleScoreInformation information;
        m_cityPlanner.get().ScorePlot(scratchpad, &information);
        scores.push_back(information);
    }
}

// Linux XP2 RVA 0x29fbcc0
int GrandStrategic::GetAgendaPreference(GameCore::AgendaTypes agenda) const {
    return m_favoredAgendas[static_cast<long long>(agenda)];
}

// Linux XP2 RVA 0x2123af0
GameCore::FixedPoint GrandStrategic::GetPlayerDiscount() const {
    return Context::Globals::GetGame()->GetGlobalAi().GetDefaultAiDiscount();
}

// Linux XP2 RVA 0x2121790
bool GrandStrategic::IsPursuingStrategy(int strategyIndex) const {
    return m_victoryManager.get().IsPursuingStrategy(strategyIndex);
}

// Linux XP2 RVA 0x21232e0
GameCore::FixedPoint GrandStrategic::DesiredYieldBonus(GameCore::YieldTypes) {
    return FixedPointT<8>(0);
}

// Linux XP2 RVA 0x2123270
void GrandStrategic::OnPopulationChanged(const GameCore::City::Instance* city, int) {
    if (city->GetOwner() == m_pPlayer->GetID()) {
        m_cityPlanner.edit().ChangeExpansionScore(
            -2 * m_settlementValues[static_cast<long long>(SETTLEMENT_DECAY_AMOUNT)]);
    }
}

// Linux XP2 RVA 0x21235f0
bool GrandStrategic::IsDoneOffTurn() const {
    bool doneOffTurn = true;
    for (const auto& siteEval : m_settleCities.get()) doneOffTurn &= siteEval.IsReady();
    return doneOffTurn && m_unitProduction.IsReady();
}

// Linux XP2 RVA 0x2122c30
void GrandStrategic::CommemorateEraChange() {
    struct CommemorationCompare {
        GameCore::CommemorationTypes Type;
        FixedPointT<8> Value;
        bool IsFavored;
    };

    eastl::vector<GameCore::CommemorationTypes, eastl::allocator> commemorationOptions;
    const auto& gameEras = GameCore::Game::Eras::Get();
    gameEras.GetPlayerCommemorateChoices(m_pPlayer->GetID(), commemorationOptions);
    const int numChoices = gameEras.GetPlayerNumAllowedCommemorations(m_pPlayer->GetID());
    bool isGoldenAge = gameEras.HasGoldenAge(m_pPlayer->GetID());
    if (!isGoldenAge) isGoldenAge = gameEras.HasHeroicGoldenAge(m_pPlayer->GetID());

    const auto& commemorationModifiers =
        Context::Globals::GetGame()->GetGlobalAi().GetCommemorationModifierAnalyzers();
    ::Types::Vector<CommemorationCompare, ::Types::LinearAlloc::Default<1, 0> >
        commemorationComparisons;
    for (const auto& option : commemorationOptions) {
        auto& comparison = commemorationComparisons.emplace_back();
        comparison.Type = option;
        comparison.IsFavored = m_favoredCommemorations[static_cast<long long>(option)] > 0;
        comparison.Value = ValueManager::Value(
            option, *m_pPlayer, &commemorationModifiers[static_cast<long long>(option)]);
    }

    ASL::StdLib::Sort::sort(
        commemorationComparisons.begin(), commemorationComparisons.end(),
        [](const CommemorationCompare& left, const CommemorationCompare& right) {
            if (left.IsFavored != right.IsFavored) return left.IsFavored;
            return left.Value > right.Value;
        });

    int choice = 1;
    for (auto commemoration = commemorationComparisons.begin();
         commemoration != commemorationComparisons.end() && choice <= numChoices;
         ++choice, ++commemoration) {
        Data::TypedVariantVectorMap momentData;
        momentData.SetVariant(0x6a475e64, static_cast<int>(commemoration->Type));
        GameCore::Player::Operations::Request request;
        if (GameCore::Player::Operations::Manager::MakeRequest(
                m_pPlayer->GetID(), GameCore::Player::Operations::Types::COMMEMORATE,
                momentData, &request) &&
            GameCore::Player::Operations::Manager::CanStart(
                m_pPlayer->GetID(), request, false, nullptr)) {
            GameCore::Messages::PlayerOperation momentOp(m_pPlayer->GetID(), request);
            momentOp.Execute();
        }
    }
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

// Linux XP2 RVA 0x2123b20
void GrandStrategic::CreateTertiaryRegions(
    const std::MSVC2012::unordered_set<unsigned int, std::MSVC2012::hash<unsigned int>,
                                       std::equal_to<unsigned int>, std::allocator<unsigned int>>& knownRegions) {
    m_tertiaryRegions.edit().clear();
    for (const auto& regionId : knownRegions) m_tertiaryRegions.edit().push_back(regionId);
}

// Linux XP2 RVA 0x21232f0
void GrandStrategic::OnFoundCity(const GameCore::City::Instance* city) {
    m_cityPlanner.edit().ResetExpansionScore(
        m_settlementValues[static_cast<long long>(SETTLEMENT_MIN_VALUE_NEEDED)],
        m_settlementValues[static_cast<long long>(SETTLEMENT_ADDITIONAL_VALUE_PER_CITY)]);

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

    if (GameCore::Player::Manager::GetInstance().GetPlayer(city->GetOwner()).IsMajor() &&
        m_pPlayer->GetReligiousAI().GetFavoredReligion() != static_cast<GameCore::ReligionTypes>(-1)) {
        if (from == m_pPlayer->GetReligiousAI().GetFavoredReligion() && from != to) {
            GameModifierAnalysis treeTrigger;
            treeTrigger.CityId = city->GetComponentID();
            m_pPlayer->GetSignals().OnAiUnitEvent.Dispatch(AI_EVENT_RELIGIOUS_CITY_CONVERTED, &treeTrigger);
        }
    }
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

namespace GameCore::AI {

// XP2 defines this CityPlanner method in GrandStrategic.cpp at line 292.
// Linux XP2 RVA 0x211f060
void CityPlanner::InitializeCityPriorities(
    const ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >& yieldAdvantages,
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >& yieldPreferences) const {
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > yieldPriorityList;
    yieldPriorityList.reserve(yieldAdvantages.size());
    for (const FixedPointT<8>& curAdvantage : yieldAdvantages) {
        int& priority = yieldPriorityList.emplace_back();
        priority = 0;
        for (const FixedPointT<8>& compareAdvantage : yieldAdvantages) {
            if (compareAdvantage > curAdvantage) ++priority;
        }
    }

    yieldPreferences.assign(yieldAdvantages.size(), FixedPointT<8>(0));
    for (uint i = 0; i < yieldAdvantages.size(); ++i) {
        if (yieldPriorityList[i] == 0) {
            yieldPreferences[i] = 0.1f;
        } else if (yieldPriorityList[i] == yieldPriorityList.size() - 1) {
            yieldPreferences[i] = -0.1f;
        }
    }
}

} // namespace GameCore::AI
