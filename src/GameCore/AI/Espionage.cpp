#include "AutoVariable/Functions.hpp"
#include "c6elems.hpp"
#include "GameCore/AI/CivicAnalysis.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/PlotEvaluation.hpp"
#include "GameCore/AI/PolicyAnalysis.hpp"
#include "GameCore/AI/ResolutionAnalysis.hpp"
#include "GameCore/AI/RockBandAnalysis.hpp"
#include "GameCore/AI/TechTreeAnalysis.hpp"
#include "GameCore/Player/Operations/Request.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "FAutoArchive.hpp"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FixedPointT.inl"
#include "GameCore/AI/AiEvent.hpp"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/Espionage.hpp"
#include "GameCore/AI/EspionageCityAnalysis.inl"
#include "GameCore/AI/Functions.hpp"
#include "GameCore/AI/GameEffectAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/GlobalAi.inl"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueHorizon.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Logging.inl"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Definition/UnitPromotion.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Rules/EspionageResultTypes.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Commands/Promote.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/SpyDisruptRocketry.hpp"
#include "GameCore/Unit/Operations/SpyGainSources.hpp"
#include "GameCore/Unit/Operations/SpyGreatWorkHeist.hpp"
#include "GameCore/Unit/Operations/SpyListeningPost.hpp"
#include "GameCore/Unit/Operations/SpyRecruitPartisans.hpp"
#include "GameCore/Unit/Operations/SpySabotageProduction.hpp"
#include "GameCore/Unit/Operations/SpySiphonFunds.hpp"
#include "GameCore/Unit/Operations/SpyStealTechBoost.hpp"
#include "GameCore/Unit/Operations/XP1/SpyFabricateScandal.hpp"
#include "GameCore/Unit/Operations/XP1/SpyFomentUnrest.hpp"
#include "GameCore/Unit/Operations/XP1/SpyNeutralizeGovernor.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/DatabaseUtility.hpp"
#include "GameEffects/Instance.hpp"
#include "String/BasicT.inl"
#include "Types/Vector.inl"

#include <algorithm>

// (conversion instantiation removed)

namespace GameCore::AI {
extern AiEvent AI_EVENT_MANAGE_SPY;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20b2040
void Espionage::DoTurnActivate(GameCore::AI::Control::ControlPriority priority,
                               bool firstActivation) {
    if (priority != m_priority.get() || m_player->IsHuman() || !firstActivation) return;

    GameCore::FixedPoint discount = m_player->GetGrandStrategicAI().GetPlayerDiscount();
    GameEffects::DatabaseUtility & databaseUtility =
        GameCore::Context::Globals::GetGame()->GetGameEffects()->GetDatabaseUtility();
    const char * modQuery = databaseUtility.GetUnitPromotionModifiersSql();
    GameCore::Interfaces::ILogFile1 * log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(AI_ESPIONAGE_LOGGING);
    if (log && log->IsEnabled()) {
        const int gameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        for (const GameCore::AI::EspionageCityAnalysis & analysis : m_analyses.get()) {
            const GameCore::City::Instance * city =
                GameCore::City::CManager::GetCity(analysis.GetCity());
            if (!city) continue;
            String::Basic extraInfo;
            String::Basic number;
            for (const GameCore::FixedPoint & mission : analysis) {
                number.Format(", %3.2f", mission.AsFloat());
                extraInfo.Append(number.c_str());
            }
            String::Basic logInfo;
            logInfo.Format("%d, %d, %s", gameTurn, m_player->GetID(), city->GetName());
            logInfo.Append(extraInfo);
            log->Message(logInfo.c_str());
        }
    }

    const int clearTurn = static_cast<int>(
        static_cast<unsigned>(GameCore::Game::GetInstance().GetCurrentGameTurn()) -
        static_cast<unsigned>(GameCore::Game::GetInstance().GetGlobalAi().GetHorizon(
            GameCore::AI::ValueHorizon::STANDARD)));
    bool removedItem;
    do {
        removedItem = false;
        for (unsigned i = 0; i < m_citySpyMemoryTurn.get().size(); ++i) {
            if (m_citySpyMemoryTurn.get().at(i) < clearTurn) {
                m_citySpyMemoryCityId.edit().erase(
                    m_citySpyMemoryCityId.edit().get_iterator(i));
                m_citySpyMemoryCaptures.edit().erase(
                    m_citySpyMemoryCaptures.edit().get_iterator(i));
                m_citySpyMemoryTurn.edit().erase(
                    m_citySpyMemoryTurn.edit().get_iterator(i));
                removedItem = true;
                break;
            }
        }
    } while (removedItem);

    for (GameCore::Unit::Instance & unit : m_player->EditUnits()) {
        if (unit.GetType() == static_cast<GameCore::UnitTypes>(-1) || unit.IsDelayedDeath()) continue;
        if (unit.GetAiController() != 0xffffffffu || !unit.GetDefinition()->IsSpy() ||
            !unit.GetPlot()) continue;
        if (unit.GetExperience().CanPromote()) {
            const GameCore::Unit::Experience & experience = unit.GetExperience();
            GameCore::UnitPromotionTypes bestPromotion = static_cast<GameCore::UnitPromotionTypes>(-1);
            GameCore::FixedPoint bestValue(0);
            const GameCore::FixedPoint promotionDiscount = m_player->GetGrandStrategicAI().GetPlayerDiscount();
            for (GameCore::Definition::UnitPromotion * const & promotion :
                 GameCore::Definitions::GetUnitPromotionDefinitions()) {
                const GameCore::UnitPromotionTypes promotionType =
                    static_cast<GameCore::UnitPromotionTypes>(promotion->GetCollectionIndex());
                if (!experience.CanEarnPromotion(promotionType, false)) continue;
                GameEffects::ModifierDefinitionReferenceList modifiers =
                    databaseUtility.GetModifierDefinitions(modQuery,
                                                           promotion->GetUnitPromotionType());
                ::Types::Vector<GameCore::AI::ModifierAnalyzer,
                                ::Types::LinearAlloc::Default<1, 0>> modList;
                modList.reserve(static_cast<unsigned int>(modifiers.size()));
                for (std::shared_ptr<GameEffects::IModifierDefinition> & mod : modifiers) {
                    auto & analyzer = modList.emplace_back();
                    GameCore::Context::Globals::GetGame()->GetGlobalAi().GetEffectAnalyzer()
                        .InitializeModifierAnalysis(mod, analyzer);
                }
                const GameCore::FixedPoint promotionValue = GameCore::AI::ValueManager::Value(
                    promotionType, promotionDiscount, 0,
                    GameCore::Context::Globals::GetGame()->GetGlobalAi().GetHorizon(
                        GameCore::AI::ValueHorizon::SHORT),
                    unit, &modList);
                if (promotionValue > bestValue) {
                    bestValue = promotionValue;
                    bestPromotion = promotionType;
                }
            }
            if (bestPromotion != static_cast<GameCore::UnitPromotionTypes>(-1)) {
                GameCore::Unit::Commands::Request request;
                GameCore::Unit::Commands::Promote::MakeRequests(bestPromotion, &request);
                if (GameCore::Unit::Commands::Manager::Edit().CanStart(&unit, request, false, nullptr))
                    GameCore::Unit::Commands::Manager::Edit().Start(&unit, request);
            }
        } else {
            GameCore::AI::GameModifierAnalysis trigger;
            trigger.UnitList.push_back(unit.GetID());
            GameCore::FixedPoint bestValue(0);
            for (const GameCore::AI::EspionageCityAnalysis & analysis : m_analyses.get()) {
                const GameCore::City::Instance * city =
                    GameCore::City::CManager::GetCity(analysis.GetCity());
                if (!city) continue;
                for (int spyAction = 0; spyAction < static_cast<int>(GameCore::AI::EspionageAct::NUM_ESPIONAGE_ACTIONS); ++spyAction) {
                    GameCore::FixedPoint baseScore = analysis.GetBaseScoreFor(
                        static_cast<GameCore::AI::EspionageAct>(spyAction));
                    if (!(baseScore > bestValue)) continue;
                    const GameCore::UnitOperationTypes operationType =
                        GetUnitOperationOperationType(
                            static_cast<GameCore::AI::EspionageAct>(spyAction));
                    GameCore::FixedPoint odds =
                        GameCore::Rules::Espionage::Get().GetResultProbability(
                            GameCore::Rules::EspionageResultTypes::ESPIONAGE_SUCCESS_MUST_ESCAPE,
                            operationType, &unit, nullptr, city->GetLocation()) +
                        GameCore::Rules::Espionage::Get().GetResultProbability(
                            GameCore::Rules::EspionageResultTypes::ESPIONAGE_SUCCESS_UNDETECTED,
                            operationType, &unit, nullptr, city->GetLocation());
                    baseScore *= odds;
                    if (baseScore > bestValue) {
                        const int timeNeeded =
                            GameCore::Rules::Espionage::Get().GetTimeToComplete(operationType, &unit);
                        baseScore = GameCore::AI::ValueManager::DiscountFixedAmount(
                            baseScore, discount, timeNeeded);
                        if (baseScore > bestValue) {
                            bestValue = baseScore;
                            trigger.Plot = city->GetPlot();
                        }
                    }
                }
            }
            if (bestValue > GameCore::FixedPoint(0)) {
                m_player->GetSignals().OnAiUnitEvent.Dispatch(
                    GameCore::AI::AI_EVENT_MANAGE_SPY, &trigger);
            }
        }
        unit.SetProcessedTurn(true);
    }
}

// Linux XP2 RVA 0x20b1c40
bool Espionage::Initialize(GameCore::Player::Instance * player) {
    if (m_Initialized) return true;
    m_player = player;
    m_doneOffTurn = false;
    InitArchive();
    InitializeSignals();
    m_citySpyMemoryCityId.edit().clear();
    m_citySpyMemoryCaptures.edit().clear();
    m_citySpyMemoryTurn.edit().clear();
    m_spyMissionsAgainstMe.edit().assign(static_cast<unsigned>(EspionageAct::NUM_ESPIONAGE_ACTIONS), 0);
    m_Initialized = true;
    return true;
}

// Linux XP2 RVA 0x20b2c70
GameCore::AI::OffTurnProcessingStatus Espionage::DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue) {
    if (m_doneOffTurn.get() || !m_player->GetResearchAI().HasAnalyzedTechTree()
        || !(m_player->GetCultureAI().HasAnalyzedPolicyTree() || m_player->IsBarbarian()))
        return OffTurnProcessingStatus::NOT_PROCESSED;

    const auto& knownCities = m_player->GetTargets().GetKnowledgeBase().GetKnownCities();
    m_analyses.edit().clear();
    m_analyses.edit().reserve(knownCities.size());
    for (const CityKnowledge& knownCity : knownCities) {
        m_analyses.edit().push_back();
        int numCaptures = 0;
        for (size_t i = 0; i < m_citySpyMemoryCityId.get().size(); ++i) {
            if (knownCity.GetId() == m_citySpyMemoryCityId.get().at(i)) {
                numCaptures = m_citySpyMemoryCaptures.get().at(i);
                break;
            }
        }
        m_analyses.edit().back().Initialize(knownCity.GetId(), numCaptures);
    }

    m_analyzer.Initialize(m_analyses.edit(), m_player->GetID());
    GlobalAi& globalAi = Context::Globals::GetGame()->GetGlobalAi();
    globalAi.SubmitJob(m_analyzer, "Espionage");
    globalAi.RunJobs();
    m_doneOffTurn = true;
    return shouldContinue();
}

// Linux XP2 RVA 0x20b9ef0
FAutoArchive & Espionage::GetAutoArchive() {
    return m_syncArchive;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20b1b30
Espionage::~Espionage() = default;

// Linux XP2 RVA 0x20b1dc0
GameCore::PlayerTypes Espionage::GetOwner() const {
    return m_player->GetID();
}

// Linux XP2 RVA 0x20aff30
void Espionage::InitArchive() {
    m_syncArchive.SetID(m_player->IsParticipant()
        ? Player::ComponentID{m_player->GetID(), 0, Player::ComponentID::AI_ESPIONAGE}.GetBits()
        : UINT32_MAX);
}

// Linux XP2 RVA 0x20b2ef0
void Espionage::OnSpyMissionCompleted(GameCore::AI::EspionageAct spyMission, GameCore::PlayerTypes player, GameCore::City::Instance * city, bool detected) {
    if (!detected || city->GetOwner() != m_player->GetID()) return;
    auto& count = m_spyMissionsAgainstMe.edit()[static_cast<unsigned>(spyMission)];
    count = int(unsigned(count) + 1u);
}

// Linux XP2 RVA 0x20b13b0
GameCore::UnitOperationTypes Espionage::GetUnitOperationOperationType(
    GameCore::AI::EspionageAct act) {
    switch (static_cast<unsigned>(act)) {
    case 0:
        return GameCore::Unit::Operations::SpyListeningPost::GetOperationType();
    case 1:
        return GameCore::Unit::Operations::SpyGainSources::GetOperationType();
    case 2:
        return GameCore::Unit::Operations::SpyStealTechBoost::GetOperationType();
    case 3:
        return GameCore::Unit::Operations::SpyGreatWorkHeist::GetOperationType();
    case 4:
        return GameCore::Unit::Operations::SpySabotageProduction::GetOperationType();
    case 5:
        return GameCore::Unit::Operations::SpySiphonFunds::GetOperationType();
    case 6:
        return GameCore::Unit::Operations::SpyRecruitPartisans::GetOperationType();
    case 7:
        return GameCore::Unit::Operations::SpyDisruptRocketry::GetOperationType();
    case 8:
        return GameCore::Unit::Operations::XP1::SpyFabricateScandal::GetOperationType();
    case 9:
        return GameCore::Unit::Operations::XP1::SpyFomentUnrest::GetOperationType();
    case 10:
        return GameCore::Unit::Operations::XP1::SpyNeutralizeGovernor::GetOperationType();
    default:
        return static_cast<GameCore::UnitOperationTypes>(-1);
    }
}

// Linux XP2 RVA 0x20b1410
Espionage::Espionage()
    : m_syncArchive(*this, AutoVariableString("AI::Espionage"),
                    AutoVariable::GetSyncManager()),
      m_Initialized(false),
      m_player(nullptr),
      m_priority("m_priority", m_syncArchive, static_cast<Control::ControlPriority>(2), false),
      m_analyses("m_analyses", m_syncArchive),
      m_analyzer(),
      m_citySpyMemoryCityId("m_citySpyMemoryCityId", m_syncArchive),
      m_citySpyMemoryCaptures("m_citySpyMemoryCaptures", m_syncArchive),
      m_citySpyMemoryTurn("m_citySpyMemoryTurn", m_syncArchive),
      m_spyMissionsAgainstMe("m_spyMissionsAgainstMe", m_syncArchive),
      m_startTurnSignal(),
      m_turnActivatedSignal(),
      m_offTurnSignal(),
      m_onSpyDisruptRocketry(),
      m_onSpyGreatWorkHeist(),
      m_onSpyRecruitPartisans(),
      m_onSpySabotageProduction(),
      m_onSpySiphonFunds(),
      m_onSpyStealTechBoost(),
      m_onSpyFabricateScandal(),
      m_onSpyFomentUnrest(),
      m_onSpyNeutralizeGovernor(),
      m_onSpyBreachDam(),
      m_doneOffTurn("m_doneOffTurn", m_syncArchive, false, false) {
    String::Basic number;
    String::Basic extraInfo;
    number.Assign("Game Turn, Player, City");
    for (int i = 0; i < 11; ++i) {
        const GameCore::UnitOperationTypes opType =
            GetUnitOperationType(static_cast<GameCore::AI::EspionageAct>(i));
        const GameCore::Definition::UnitOperation * opDefinition =
            GameCore::Definitions::GetUnitOperationDefinitions().At(
                static_cast<unsigned>(opType));
        if (opDefinition) {
            extraInfo.Format(", %s", opDefinition->GetTypeName());
            number.Append(extraInfo.c_str());
        }
    }
    GameCore::Context::Globals::GetLogging()->SetLogFileName(AI_ESPIONAGE_LOGGING, L"AI_Espionage.csv", 0, number.c_str());
    GameCore::Context::Globals::GetLogging()->SetTypeEnabled(
        AI_ESPIONAGE_LOGGING,
        GameCore::Context::Globals::GetLogging()->IsEnabled(0x10b39140u));
}

// Linux XP2 RVA 0x20b1ad0
GameCore::UnitOperationTypes Espionage::GetUnitOperationType(
    GameCore::AI::EspionageAct act) {
    static const char * const operationNames[11] = {
        "UNITOPERATION_SPY_LISTENING_POST",
        "UNITOPERATION_SPY_GAIN_SOURCES",
        "UNITOPERATION_SPY_STEAL_TECH_BOOST",
        "UNITOPERATION_SPY_GREAT_WORK_HEIST",
        "UNITOPERATION_SPY_SABOTAGE_PRODUCTION",
        "UNITOPERATION_SPY_SIPHON_FUNDS",
        "UNITOPERATION_SPY_RECRUIT_PARTISANS",
        "UNITOPERATION_SPY_DISRUPT_ROCKETRY",
        "UNITOPERATION_SPY_FABRICATE_SCANDAL",
        "UNITOPERATION_SPY_FOMENT_UNREST",
        "UNITOPERATION_SPY_NEUTRALIZE_GOVERNOR"
    };
    const int index = static_cast<int>(act);
    if (static_cast<unsigned>(index) > 10) return static_cast<GameCore::UnitOperationTypes>(-1);
    const char * operationName = operationNames[index];
    const GameCore::Definition::UnitOperation * operationDef =
        GameCore::Definitions::GetUnitOperationDefinitions().Find(
            GameCore::Utilities::MakeHash(operationName));
    if (!operationDef) return static_cast<GameCore::UnitOperationTypes>(-1);
    return static_cast<GameCore::UnitOperationTypes>(operationDef->GetCollectionIndex());
}

// Linux XP2 RVA 0x20b1d00
void Espionage::Uninitialize() {
    if (!m_Initialized) return;
    m_startTurnSignal.Unsubscribe();
    m_offTurnSignal.Unsubscribe();
    m_turnActivatedSignal.Unsubscribe();
    m_onSpyDisruptRocketry.Unsubscribe();
    m_onSpyGreatWorkHeist.Unsubscribe();
    m_onSpyRecruitPartisans.Unsubscribe();
    m_onSpySabotageProduction.Unsubscribe();
    m_onSpySiphonFunds.Unsubscribe();
    m_onSpyStealTechBoost.Unsubscribe();
    m_onSpyFabricateScandal.Unsubscribe();
    m_onSpyNeutralizeGovernor.Unsubscribe();
    m_onSpyFomentUnrest.Unsubscribe();
    m_Initialized = false;
    m_syncArchive.SetID(0xfffffffful);
}

// Linux XP2 RVA 0x20af990
void Espionage::InitializeSignals() {
    m_startTurnSignal = m_player->GetSignals().OnStartNewTurn.Subscribe(
        // Linux XP2 RVA 0x20b3160
        [this](const GameCore::AI::Control::ControlPriority&) {
            m_doneOffTurn = false;
            return true;
        });
    m_turnActivatedSignal = m_player->GetSignals().OnTurnActivate.Subscribe(
        GameCore::Message::Slot(this, &Espionage::DoTurnActivate));
    if (m_player->IsMajor()) {
        m_offTurnSignal = m_player->GetSignals().OnOffTurnProcessing.Subscribe(
            GameCore::Message::Slot(this, &Espionage::DoOffTurn));
    }

    GameCore::Game::Signals & gameSignals = GameCore::Game::GetInstance().GetSignals();
    m_onSpyDisruptRocketry = gameSignals.OnSpyDisruptRocketry.Subscribe(
        [this](GameCore::PlayerTypes player, GameCore::City::Instance * city, bool detected) {
            OnSpyMissionCompleted(GameCore::AI::EspionageAct::DISRUPT_ROCKETRY,
                                  player, city, detected);
        });
    m_onSpyGreatWorkHeist = gameSignals.OnSpyGreatWorkHeist.Subscribe(
        [this](GameCore::PlayerTypes player, GameCore::City::Instance * city, bool detected) {
            OnSpyMissionCompleted(GameCore::AI::EspionageAct::STEAL_GREAT_WORK,
                                  player, city, detected);
        });
    m_onSpyRecruitPartisans = gameSignals.OnSpyRecruitPartisans.Subscribe(
        [this](GameCore::PlayerTypes player, GameCore::City::Instance * city, bool detected) {
            OnSpyMissionCompleted(GameCore::AI::EspionageAct::RECRUIT_PARTISANS,
                                  player, city, detected);
        });
    m_onSpySabotageProduction = gameSignals.OnSpySabotageProduction.Subscribe(
        [this](GameCore::PlayerTypes player, GameCore::City::Instance * city, bool detected) {
            OnSpyMissionCompleted(GameCore::AI::EspionageAct::SABOTAGE_PRODUCTION,
                                  player, city, detected);
        });
    m_onSpySiphonFunds = gameSignals.OnSpySiphonFunds.Subscribe(
        [this](GameCore::PlayerTypes player, GameCore::City::Instance * city, bool detected) {
            OnSpyMissionCompleted(GameCore::AI::EspionageAct::STEAL_FUNDS,
                                  player, city, detected);
        });
    m_onSpyStealTechBoost = gameSignals.OnSpyStealTechBoost.Subscribe(
        [this](GameCore::PlayerTypes player, GameCore::City::Instance * city, bool detected) {
            OnSpyMissionCompleted(GameCore::AI::EspionageAct::STEAL_TECH_BOOST,
                                  player, city, detected);
        });
    m_onSpyFabricateScandal = gameSignals.OnSpyFabricateScandal.Subscribe(
        [this](GameCore::PlayerTypes player, GameCore::City::Instance * city, bool detected) {
            OnSpyMissionCompleted(GameCore::AI::EspionageAct::FABRICATE_SCANDAL,
                                  player, city, detected);
        });
    m_onSpyNeutralizeGovernor = gameSignals.OnSpyNeutralizeGovernor.Subscribe(
        [this](GameCore::PlayerTypes player, GameCore::City::Instance * city, bool detected) {
            OnSpyMissionCompleted(GameCore::AI::EspionageAct::NEUTRALIZE_GOVERNOR,
                                  player, city, detected);
        });
    m_onSpyFomentUnrest = gameSignals.OnSpyFomentUnrest.Subscribe(
        [this](GameCore::PlayerTypes player, GameCore::City::Instance * city, bool detected) {
            OnSpyMissionCompleted(GameCore::AI::EspionageAct::FOMENT_UNREST,
                                  player, city, detected);
        });
}

// Linux XP2 RVA 0x20b2a90
void Espionage::NoteCapturedSpy(const GameCore::Player::CityID & cityId,
                                GameCore::PlayerTypes player) {
    bool haveCity = false;
    for (unsigned i = 0; i < m_citySpyMemoryCityId.get().size(); ++i) {
        if (m_citySpyMemoryCityId.get().at(i) == cityId) {
            m_citySpyMemoryCaptures.edit()[i] += 1;
            m_citySpyMemoryTurn.edit()[i] =
                GameCore::Game::GetInstance().GetCurrentGameTurn();
            haveCity = true;
        }
    }
    if (haveCity) return;
    m_citySpyMemoryCityId.edit().push_back(cityId);
    m_citySpyMemoryCaptures.edit().push_back(1);
    m_citySpyMemoryTurn.edit().push_back(
        GameCore::Game::GetInstance().GetCurrentGameTurn());
}

// Linux XP2 RVA 0x20b2bd0
GameCore::UnitOperationTypes Espionage::GetMostUsedSpyMission() const {
    const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> & counts =
        m_spyMissionsAgainstMe.get();
    const int * biggestElement = std::max_element(counts.begin(), counts.end());
    if (biggestElement == counts.end()) return static_cast<GameCore::UnitOperationTypes>(-1);
    const int bestAction = static_cast<int>(biggestElement - counts.begin());
    return GetUnitOperationType(static_cast<GameCore::AI::EspionageAct>(bestAction));
}

// Linux XP2 RVA 0x20b1dd0
GameCore::AI::EspionageAct Espionage::GetBestOpFor(
    GameCore::Player::CityID city, const GameCore::Unit::Instance * spy) const {
    EspionageAct bestAct = static_cast<EspionageAct>(-1);
    FixedPoint bestValue(0);
    const FixedPoint discount = m_player->GetGrandStrategicAI().GetPlayerDiscount();
    for (const EspionageCityAnalysis & analysis : m_analyses.get()) {
        if (!(analysis.GetCity() == city)) continue;
        const City::Instance * target = City::CManager::GetCity(city);
        if (!target) continue;
        for (int i = 0; i < 11; ++i) {
            const EspionageAct act = static_cast<EspionageAct>(i);
            FixedPoint value = analysis.GetBaseScoreFor(act);
            if (!(value > bestValue)) continue;
            const UnitOperationTypes operation = GetUnitOperationOperationType(act);
            const FixedPoint mustEscape = Rules::Espionage::Get().GetResultProbability(
                Rules::EspionageResultTypes::ESPIONAGE_SUCCESS_MUST_ESCAPE, operation, spy, nullptr,
                target->GetLocation());
            const FixedPoint probability = mustEscape + Rules::Espionage::Get().GetResultProbability(
                Rules::EspionageResultTypes::ESPIONAGE_SUCCESS_UNDETECTED, operation, spy, nullptr,
                target->GetLocation());
            value *= probability;
            if (!(value > bestValue)) continue;
            const int turns = Rules::Espionage::Get().GetTimeToComplete(operation, spy);
            value = ValueManager::DiscountFixedAmount(value, discount, turns);
            if (value > bestValue) {
                bestValue = value;
                bestAct = act;
            }
        }
    }
    return bestAct;
}

} // namespace GameCore::AI
