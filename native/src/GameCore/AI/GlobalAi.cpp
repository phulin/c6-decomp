#include "Platform/JobSet.inl"
#include "GameCore/Message/Functions.inl"
#include "FixedPointT.inl"
#include "FAutoVariableCopy.inl"
#include "AutoVariable/Functions.hpp"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "AutoVariableString.hpp"
#include "Types/VectorLifetime.inl"

#include "String/BasicT.inl"
#include "GameCore/AI/Lists/Handler.inl"
#include "GameCore/AI/Lists/QueryValue.hpp"
#include "GameCore/AI/GrandStrategic.inl"
#include "GameCore/AI/BoostSupport.inl"
#include "GameCore/AI/TriggeredTreeInfo.inl"
#include "GameCore/AI/CitySiteEvaluation.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "Platform/Memory.hpp"

#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/AI/BehaviorTree/Functions.hpp"
#include "GameCore/AI/Functions.hpp"
#include "GameCore/AI/Lists/Functions.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/BehaviorTree/Factory.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CultureAi.inl"
#include "GameCore/AI/DiplomaticActionEvaluators.hpp"
#include "GameCore/AI/Diplomatic.inl"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.inl"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/AI/Operation/OperationEvaluator.hpp"
#include "GameCore/AI/Research.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/AiBuildSpecialization.hpp"
#include "GameCore/Definition/AiEvent.hpp"
#include "GameCore/Definition/AiOperationType.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/AllowedMove.hpp"
#include "GameCore/Definition/BoostHandler.hpp"
#include "GameCore/Definition/BoostName.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/CityEvent.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/PlotEvalCondition.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/SavingType.hpp"
#include "GameCore/Definition/SettlementPreference.hpp"
#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Definition/TriggeredBehaviorTree.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/DatabaseUtility.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/Instance.hpp"
#include "Platform/Job.hpp"
#include "Platform/JobID.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace Platform {

class JobManager {
public:
    static JobListHandle CreateJobList();
    static void FreeJobList(JobListHandle);
    static void PushJobOntoList(JobListHandle, Job *, JobSet *, JobID);
    static void SpawnList(JobListHandle);
};

} // namespace Platform


// Linux XP2 RVA 0x20fafb0
void GameCore::AI::GlobalAi::InitializePostLoad() {
}

// Linux XP2 RVA 0x20fb0c0
bool GameCore::AI::GlobalAi::AreJobsRunning() const {
    return m_bJobsRunning;
}

namespace GameCore::AI {

int GlobalAi::s_barbarianLeader = -1;

// Linux XP2 RVA 0x20f59a0
GlobalAi::GlobalAi()
    : m_syncArchive(*this, AutoVariableString("GlobalAI"), AutoVariable::GetSyncManager()),
      m_yieldAdvantage(AutoVariableString("m_yieldAdvantage"), m_syncArchive),
      m_yieldError(AutoVariableString("m_yieldError"), m_syncArchive),
      m_numStartingCities(AutoVariableString("m_numStartingCities"), m_syncArchive, 0u, false),
      m_processingAis(AutoVariableString("m_processingAis"), m_syncArchive, 0, false),
      m_defaultAiDiscount(AutoVariableString("m_defaultAiDiscount"), m_syncArchive, FixedPoint{2}, false),
      m_valueHorizons(AutoVariableString("m_valueHorizons"), m_syncArchive),
      m_mayhemTracker(AutoVariableString("m_mayhemTracker"), m_syncArchive),
      m_controlFactory(AutoVariableString("m_controlFactory"), m_syncArchive),
      m_aiJobList(0) {
    m_eState = InitializationState::UNINITIALIZED;
    m_bJobsRunning = false;
    m_bJobsReleasedGameCoreLock = false;
    s_barbarianLeader = -1;
}

// Linux XP2 RVA 0x20f46e0
void MayhemTracker::Reset(GameCore::AI::GlobalAi &) {
    m_currentMayhem = 0.0f;
    Context::Globals::GetLogging()->SetLogFileName(
        AI_MAYHEM_TRACKER, L"AI_MayhemTracker.csv", 0,
        "Game Turn, Event, Attacker, Unit, Defender, Unit, Mayhem, Current Total");
    auto* logging = Context::Globals::GetLogging();
    logging->SetTypeEnabled(AI_MAYHEM_TRACKER, Context::Globals::GetLogging()->IsEnabled(0x10b39140u));
}

// Linux XP2 RVA 0x20f50a0
void MayhemTracker::LogNuclearLaunch(const Unit::Instance* attacker, const Map::Plot::Instance*, WMDTypes) {
    const float amount = Context::Globals::GetParameters()->MAYHEM_NUCLEAR_LAUNCH();
    m_currentMayhem += amount;
    if (auto* log = Context::Globals::GetLogging()->GetLogFile(AI_MAYHEM_TRACKER)) {
        if (attacker) {
            log->Message("%d, %s, %d, %s, , , %2.1f, %3.1f",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), "Nuclear Strike",
                         static_cast<int>(attacker->GetOwner()),
                         Definitions::GetUnitDefinitions().At(static_cast<uint>(attacker->GetType()))->GetUnitType(),
                         amount, m_currentMayhem);
        } else {
            log->Message("%d, %s, No Unit, No Unit, , , %2.1f, %3.1f",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), "Nuclear Strike", amount, m_currentMayhem);
        }
    }
}

// Linux XP2 RVA 0x20f6b10
void GlobalAi::Initialize() {
    m_eState = InitializationState::INITIALIZING;
    s_barbarianLeader = -1;
    InitializeIndices();
    BehaviorTree::InitializeBehaviorTreeNodeIndices();
    Operation::OperationEvaluator::StartupGame();
    m_aiJobList = Platform::JobManager::CreateJobList();
    m_controlFactory.edit().Initialize();
    m_unitEfficiencies.Initialize();
    m_boostSupport.Initialize();
    m_congressSupport.Initialize();
    m_diplomaticSupport.Initialize();
    m_operationsSupport.Initialize();
    m_victorySupport.Initialize();
    m_mayhemTracker.edit().Reset(*this);
    m_diplomaticActionEvaluators.reset(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.cpp",
        0x216, 0x33, 0) DiplomaticActionEvaluators());
    m_diplomaticActionEvaluators->Initialize();
    m_processingAis = 0;
    m_defaultAiDiscount = Rules::Economic::Get().AdjustForGameSpeedInverted(
        FixedPoint{Context::Globals::GetParameters()->AI_DISCOUNT_RATE()});
    m_valueHorizons.edit().assign(4, 0);
    m_valueHorizons.edit()[0] = Rules::Economic::Get().AdjustForGameSpeed(50);
    m_valueHorizons.edit()[1] = Rules::Economic::Get().AdjustForGameSpeed(100);
    m_valueHorizons.edit()[2] = Rules::Economic::Get().AdjustForGameSpeed(200);
    m_valueHorizons.edit()[3] = 50;
    const int yieldCount = Definitions::GetYieldDefinitions().GetCount();
    m_yieldAdvantage.edit().assign(yieldCount, FixedPoint{0.0f});
    m_yieldError.edit().assign(yieldCount, FixedPoint{0.0f});

    m_citySettlementQuery.Initialize("SettlementPreferences", "PreferenceType", 0,
        Definitions::GetSettlementPreferenceDefinitions(),
        // Linux XP2 RVA 0x20fb320
        [](Player::Instance& player) -> auto& {
            return player.GetGrandStrategicAI().EditSettlementValues();
        });
    m_citySpecializationQuery.Initialize("AiBuildSpecializations", "SpecializationType", 0,
        Definitions::GetAiBuildSpecializationDefinitions(), {});
    m_favoredAgendaQuery.Initialize("Agendas", "AgendaType", 0,
        Definitions::GetAgendaDefinitions(),
        // Linux XP2 RVA 0x20fb3e0
        [](Player::Instance& player) -> auto& {
            return player.GetGrandStrategicAI().EditFavoredAgendas();
        });
    m_favoredCivicQuery.Initialize("Civics", "CivicType", false,
        Definitions::GetCivicDefinitions(), {});
    m_favoredPolicyQuery.Initialize("Policies", "PolicyType", false,
        Definitions::GetPolicyDefinitions(), {});
    m_favoredTechQuery.Initialize("Technologies", "TechnologyType", false,
        Definitions::GetTechnologyDefinitions(),
        // Linux XP2 RVA 0x20fb4a0
        [](Player::Instance& player) -> auto& {
            return player.GetResearchAI().EditFavoredTechs();
        });
    m_savingsQuery.Initialize("SavingTypes", "SavingType", 0,
        Definitions::GetSavingTypeDefinitions(), {});
    m_cityTriggersQuery.Initialize("CityEvents", "EventType", ::String::Basic(nullptr),
        Definitions::GetCityEventDefinitions(), {});

    const auto& projects = Definitions::GetProjectDefinitions();
    m_favoredProjectQuery.Initialize("Projects", "ProjectType", "Projects", 0,
        // Linux XP2 RVA 0x20fb680
        [&projects] { return projects.GetCount(); },
        // Linux XP2 RVA 0x20fb780
        [&projects](int row) { return projects.AtRow(row)->GetCollectionIndex(); },
        [](::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >&) {},
        // Linux XP2 RVA 0x20fb910
        [](Database::IDatabaseQuery1* query, int& value, bool remove) {
            value += (remove ? -1 : 1) * (Lists::GetQueryVal<bool>(query) ? 1 : -1);
        },
        // Linux XP2 RVA 0x20fb9f0
        [](Player::Instance& player) -> auto& {
            return player.GetGrandStrategicAI().EditFavoredProjects();
        });

    const auto& resolutions = Definitions::GetResolutionDefinitions();
    m_favoredResolutionQuery.Initialize("Resolutions", "ResolutionType", "Resolutions", 0,
        // Linux XP2 RVA 0x20fbbd0
        [&resolutions] { return resolutions.GetCount(); },
        // Linux XP2 RVA 0x20fbcd0
        [&resolutions](int row) { return resolutions.AtRow(row)->GetCollectionIndex(); },
        [](::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >&) {},
        // Linux XP2 RVA 0x20fbe60
        [](Database::IDatabaseQuery1* query, int& value, bool remove) {
            value += (remove ? -1 : 1) * (Lists::GetQueryVal<bool>(query) ? 1 : -1);
        },
        // Linux XP2 RVA 0x20fbf40
        [](Player::Instance& player) -> auto& {
            return player.GetCultureAI().EditFavoredResolutions();
        });

    const auto& discussions = Definitions::GetDiscussionDefinitions();
    m_favoredDiscussionQuery.Initialize("Discussions", "DiscussionType", "Discussions", 0,
        // Linux XP2 RVA 0x20fc120
        [&discussions] { return discussions.GetCount(); },
        // Linux XP2 RVA 0x20fc220
        [&discussions](int row) { return discussions.AtRow(row)->GetCollectionIndex(); },
        [](::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >&) {},
        // Linux XP2 RVA 0x20fc3b0
        [](Database::IDatabaseQuery1* query, int& value, bool remove) {
            value += (remove ? -1 : 1) * (Lists::GetQueryVal<bool>(query) ? 1 : -1);
        },
        // Linux XP2 RVA 0x20fc490
        [](Player::Instance& player) -> auto& {
            return player.GetCultureAI().EditFavoredDiscussions();
        });

    m_playerPseudoYieldBonusQuery.Initialize("PseudoYields", "PseudoYieldType", FixedPoint{0},
        Definitions::GetPseudoYieldDefinitions(),
        // Linux XP2 RVA 0x20fc550
        [](Player::Instance& player) -> auto& {
            return player.GetGrandStrategicAI().GetPseudoyieldPriorityBoosts();
        });
    m_scoutUseQuery.Initialize("AiScoutUses", "ScoutUseType", FixedPoint{0},
        Definitions::GetAiScoutUseDefinitions(),
        // Linux XP2 RVA 0x20fc610
        [](Player::Instance& player) -> auto& { return player.GetMilitaryAI().GetScoutUses(); });
    m_playerYieldBonusQuery.Initialize("Yields", "YieldType", FixedPoint{0},
        Definitions::GetYieldDefinitions(),
        // Linux XP2 RVA 0x20fc6d0
        [](Player::Instance& player) -> auto& {
            return player.GetGrandStrategicAI().GetYieldPriorityBoosts();
        });
    m_unitPreferenceQuery.Initialize("UnitPromotionClasses", "PromotionClassType", FixedPoint{1},
        Definitions::GetUnitPromotionClassDefinitions(), {});
    m_playerYieldSensitivityQuery.Initialize("Yields", "YieldType", "YieldSensitivities", FixedPoint{0},
        Definitions::GetYieldDefinitions(),
        // Linux XP2 RVA 0x20fc790
        [](Player::Instance& player) -> auto& {
            return player.GetGrandStrategicAI().GetYieldSensitivities();
        });

    if (Context::Globals::GetGame()) {
        auto& signals = Context::Globals::GetGame()->GetSignals();
        signals.OnCombatOccurred.Unsubscribe(m_combatHandle);
        m_combatHandle = signals.OnCombatOccurred.Subscribe(
            // Linux XP2 RVA 0x20fc870
            [this](const Combat::Results& results) {
                m_mayhemTracker.edit().LogCombatEvent(results);
            });
        signals.OnWarDeclared.Unsubscribe(m_warHandle);
        m_warHandle = signals.OnWarDeclared.Subscribe(
            // Linux XP2 RVA 0x20fc960
            [this](const Player::Instance* attacker, const Player::Instance* defender,
                   WarTypes warType, bool) {
                m_mayhemTracker.edit().LogWarDeclaration(attacker, defender, warType);
            });
        signals.OnPlayerDenounced.Unsubscribe(m_denounceHandle);
        m_denounceHandle = signals.OnPlayerDenounced.Subscribe(
            // Linux XP2 RVA 0x20fca70
            [this](const Player::Instance* denouncer, const Player::Instance* denounced) {
                m_mayhemTracker.edit().LogDenouncement(denouncer, denounced);
            });
        signals.OnBuildingPillageChanged.Unsubscribe(m_buildingPillageHandle);
        m_buildingPillageHandle = signals.OnBuildingPillageChanged.Subscribe(
            // Linux XP2 RVA 0x20fcb70
            [this](const City::Instance* city, BuildingTypes building, bool pillaged) {
                if (pillaged) m_mayhemTracker.edit().LogBuildingPillageEvent(city, building);
            });
        signals.OnDistrictPillaged.Unsubscribe(m_districtPillageHandle);
        m_districtPillageHandle = signals.OnDistrictPillaged.Subscribe(
            // Linux XP2 RVA 0x20fcc80
            [this](District::Instance* district) {
                m_mayhemTracker.edit().LogDistrictPillageEvent(district);
            });
        signals.OnImprovementPillaged.Unsubscribe(m_pillageHandle);
        m_pillageHandle = signals.OnImprovementPillaged.Subscribe(
            // Linux XP2 RVA 0x20fcd70
            [this](Map::Plot::Instance* plot, ImprovementTypes improvement) {
                m_mayhemTracker.edit().LogPillageEvent(plot, improvement);
            });
        signals.OnPlayerDestroyed.Unsubscribe(m_playerLostHandle);
        m_playerLostHandle = signals.OnPlayerDestroyed.Subscribe(
            // Linux XP2 RVA 0x20fce70
            [this](Player::Instance* player) {
                m_mayhemTracker.edit().LogPlayerDestruction(player);
            });
        signals.OnUnitWMDStrike.Unsubscribe(m_nuclearLaunchHandle);
        m_nuclearLaunchHandle = signals.OnUnitWMDStrike.Subscribe(
            // Linux XP2 RVA 0x20fcf60
            [this](Unit::Instance* unit, const Map::Plot::Instance* plot, WMDTypes type) {
                m_mayhemTracker.edit().LogNuclearLaunch(unit, plot, type);
            });
        signals.OnPlayerIntroduced.Unsubscribe(m_playerIntroducedHandle);
        m_playerIntroducedHandle = signals.OnPlayerIntroduced.Subscribe(
            Message::Slot(this, &GlobalAi::OnPlayerIntroduced));
    }

    const auto& events = Definitions::GetAiEventDefinitions();
    const auto& triggeredTrees = Definitions::GetTriggeredBehaviorTreeDefinitions();
    m_triggeredBehaviorTreesQuery.Initialize("TriggeredBehaviorTrees", "TriggerType", "TriggeredTrees",
        TriggeredTreeInfo{},
        // Linux XP2 RVA 0x20fd160
        [&events] { return events.GetCount(); },
        // Linux XP2 RVA 0x20fd260
        [&triggeredTrees](int row) {
            return triggeredTrees.AtRow(row)->GetEventReference()->GetCollectionIndex();
        },
        [](::Types::Vector<TriggeredTreeInfo, ::Types::LinearAlloc::Default<1, 0> >&) {},
        // Linux XP2 RVA 0x20fd420
        [&triggeredTrees](Database::IDatabaseQuery1* query, TriggeredTreeInfo& info, bool remove) {
            if (remove) {
                info.TreeName.Empty();
                info.OpName.Empty();
            } else if (info.TreeName.IsEmpty() && info.OpName.IsEmpty()) {
                const auto* tree = triggeredTrees.AtRow(Lists::Handler<TriggeredTreeInfo>::GetIndexRow(query));
                info.TreeName = tree->GetTreeName();
                info.OpName = tree->GetOperationName();
                info.Priority = tree->GetPriority();
            }
        },
        // Linux XP2 RVA 0x20fd580
        [](Player::Instance& player) -> auto& {
            return player.GetBehaviorTreeManager().EditTriggeredTrees();
        });

    const auto& buildings = Definitions::GetBuildingDefinitions();
    m_favoredWonderQuery.Initialize("Buildings", "BuildingType", "Buildings", 0,
        // Linux XP2 RVA 0x20fd760
        [&buildings] { return buildings.GetCount(); },
        // Linux XP2 RVA 0x20fd860
        [&buildings](int row) { return buildings.AtRow(row)->GetCollectionIndex(); },
        [](::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >&) {},
        // Linux XP2 RVA 0x20fd9f0
        [](Database::IDatabaseQuery1* query, int& value, bool remove) {
            value += (remove ? -1 : 1) * (Lists::GetQueryVal<bool>(query) ? 1 : -1);
        }, {});

    const auto& districts = Definitions::GetDistrictDefinitions();
    m_favoredDistrictQuery.Initialize("Districts", "DistrictType", "Districts", 0,
        // Linux XP2 RVA 0x20fdbf0
        [&districts] { return districts.GetCount(); },
        // Linux XP2 RVA 0x20fdcf0
        [&districts](int row) { return districts.AtRow(row)->GetCollectionIndex(); },
        [](::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >&) {},
        // Linux XP2 RVA 0x20fde80
        [](Database::IDatabaseQuery1* query, int& value, bool remove) {
            value += (remove ? -1 : 1) * (Lists::GetQueryVal<bool>(query) ? 1 : -1);
        },
        // Linux XP2 RVA 0x20fdf60
        [](Player::Instance& player) -> auto& {
            return player.GetGrandStrategicAI().GetCityPlanner().EditDistrictPreferences();
        });

    const auto& commemorations = Definitions::GetCommemorationTypeDefinitions();
    m_favoredCommemorationsQuery.Initialize("CommemorationTypes", "CommemorationType", "Commemorations", 0,
        // Linux XP2 RVA 0x20fe150
        [&commemorations] { return commemorations.GetCount(); },
        // Linux XP2 RVA 0x20fe250
        [&commemorations](int row) { return commemorations.AtRow(row)->GetCollectionIndex(); },
        [](::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >&) {},
        // Linux XP2 RVA 0x20fe3e0
        [](Database::IDatabaseQuery1* query, int& value, bool remove) {
            value += (remove ? -1 : 1) * (Lists::GetQueryVal<bool>(query) ? 1 : -1);
        },
        // Linux XP2 RVA 0x20fe4c0
        [](Player::Instance& player) -> auto& {
            return player.GetGrandStrategicAI().EditFavoredCommemorations();
        });

    const auto& alliances = Definitions::GetAllianceDefinitions();
    m_favoredAllianceQuery.Initialize("Alliances", "AllianceType", "Alliances", DiplomaticPreference::NEUTRAL,
        // Linux XP2 RVA 0x20fe6a0
        [&alliances] { return alliances.GetCount(); },
        // Linux XP2 RVA 0x20fe7a0
        [&alliances](int row) { return alliances.AtRow(row)->GetCollectionIndex(); },
        [](::Types::Vector<DiplomaticPreference, ::Types::LinearAlloc::Default<1, 0> >&) {},
        // Linux XP2 RVA 0x20fe930
        [](Database::IDatabaseQuery1* query, DiplomaticPreference& value, bool remove) {
            value = Lists::GetQueryVal<bool>(query) != remove
                ? DiplomaticPreference::FAVORED : DiplomaticPreference::DISFAVORED;
        },
        // Linux XP2 RVA 0x20fea10
        [](Player::Instance& player) -> auto& {
            return player.GetDiplomaticAI().EditAlliancePreferences().edit();
        });

    const auto& actions = Definitions::GetDiplomaticActionDefinitions();
    m_favoredDiploActionQuery.Initialize("DiplomaticActions", "DiplomaticActionType", "DiplomaticActions", 0,
        // Linux XP2 RVA 0x20fec00
        [&actions] { return actions.GetCount(); },
        // Linux XP2 RVA 0x20fed00
        [&actions](int row) { return actions.AtRow(row)->GetCollectionIndex(); },
        [](::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >&) {},
        // Linux XP2 RVA 0x20fee90
        [](Database::IDatabaseQuery1* query, int& value, bool remove) {
            value += (remove ? -1 : 1) * (Lists::GetQueryVal<bool>(query) ? 1 : -1);
        },
        // Linux XP2 RVA 0x20fef70
        [](Player::Instance& player) -> auto& {
            return player.GetDiplomaticAI().EditDiplomaticPreferences();
        });

    const auto& conditions = Definitions::GetPlotEvalConditionDefinitions();
    m_citySiteQuery.Initialize("PlotEvalConditions", "ConditionType", "PlotEvaluations", CitySiteEvaluation{},
        // Linux XP2 RVA 0x20ff160
        [&conditions] { return conditions.GetCount(); },
        // Linux XP2 RVA 0x20ff260
        [&conditions](int row) { return conditions.AtRow(row)->GetCollectionIndex(); },
        // Linux XP2 RVA 0x20ff370
        [&conditions](::Types::Vector<CitySiteEvaluation, ::Types::LinearAlloc::Default<1, 0> >& list) {
            for (unsigned int i = 0; i < conditions.GetCount(); ++i)
                list[i].Initialize(i);
        },
        // Linux XP2 RVA 0x20ff480
        [](Database::IDatabaseQuery1* query, CitySiteEvaluation& site, bool remove) {
            int delta = Lists::GetQueryVal<int>(query);
            delta = remove ? -delta : delta;
            if (Lists::GetQueryVal<bool>(query))
                site.ThresholdValue += delta;
            else
                site.Value += delta;
            site.AddSubValue(delta, Lists::GetQueryVal<::String::Basic>(query));
            site.TooltipString = Lists::GetTooltipString(query).IsEmpty()
                ? site.TooltipString : Lists::GetTooltipString(query);
        },
        // Linux XP2 RVA 0x20ff630
        [](Player::Instance& player) -> auto& {
            return player.GetGrandStrategicAI().GetCityPlanner().GetSettlePreferences();
        });

    const auto& boostNames = Definitions::GetBoostNameDefinitions();
    const auto& boostHandlers = Definitions::GetBoostHandlerDefinitions();
    m_techBoostSupportQuery.Initialize("BoostHandlers", "HandlerId", "TechBoosts", BoostSupport{},
        // Linux XP2 RVA 0x20ff830
        [&boostNames] { return boostNames.GetCount(); },
        // Linux XP2 RVA 0x20ff930
        [&boostHandlers](int row) {
            return boostHandlers.AtRow(row)->GetBoostTypeReference()->GetBoostValue();
        },
        [](::Types::Vector<BoostSupport, ::Types::LinearAlloc::Default<1, 0> >&) {},
        // Linux XP2 RVA 0x20ffaf0
        [&boostHandlers](Database::IDatabaseQuery1* query, BoostSupport& support, bool) {
            const auto* handler = boostHandlers.AtRow(Lists::Handler<BoostSupport>::GetIndexRow(query));
            support.BehaviorTreeName.Assign(handler->GetBehaviorTree());
            support.OperationNameHash = handler->GetOperationNameHash();
            support.UniquenessHash = handler->GetUniquenessTagHash();
            support.TestFunctionHash = handler->GetWinnowFunctionHash();
        }, {});

    const auto& moves = Definitions::GetAllowedMoveDefinitions();
    m_homelandMoveQuery.Initialize("AllowedMoves", "AllowedMoveType", "Homeland", -1,
        // Linux XP2 RVA 0x20ffd20
        [&moves] { return moves.GetCount(); },
        // Linux XP2 RVA 0x20ffe20
        [&moves](int row) { return moves.AtRow(row)->GetCollectionIndex(); },
        [](::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >&) {},
        // Linux XP2 RVA 0x20fffb0
        [](Database::IDatabaseQuery1* query, int& priority, bool) {
            const int value = Lists::GetQueryVal<int>(query) > 0
                ? Lists::GetQueryVal<int>(query) : Lists::Handler<int>::GetRow(query);
            priority += value;
        }, {});
    m_tacticalMoveQuery.Initialize("AllowedMoves", "AllowedMoveType", "Tactics", -1,
        // Linux XP2 RVA 0x21001b0
        [&moves] { return moves.GetCount(); },
        // Linux XP2 RVA 0x21002b0
        [&moves](int row) { return moves.AtRow(row)->GetCollectionIndex(); },
        [](::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >&) {},
        // Linux XP2 RVA 0x2100440
        [](Database::IDatabaseQuery1* query, int& priority, bool) {
            const int value = Lists::GetQueryVal<int>(query) > 0
                ? Lists::GetQueryVal<int>(query) : Lists::Handler<int>::GetRow(query);
            priority += value;
        }, {});

    const auto& operationTypes = Definitions::GetAiOperationTypeDefinitions();
    m_operationsQuery.Initialize("AiOperationTypes", "OperationType", 0,
        Definitions::GetAiOperationTypeDefinitions(),
        // Linux XP2 RVA 0x2100520
        [](Player::Instance& player) -> auto& {
            return player.GetMilitaryAI().GetAllowedOperationTypes();
        });
    m_perWarOperationsQuery.Initialize("AiOperationTypes", "OperationType", "PerWarOperationTypes", 0,
        // Linux XP2 RVA 0x2100700
        [&operationTypes] { return operationTypes.GetCount(); },
        // Linux XP2 RVA 0x2100800
        [&operationTypes](int row) { return operationTypes.AtRow(row)->GetCollectionIndex(); },
        [](::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >&) {},
        // Linux XP2 RVA 0x2100990
        [](Database::IDatabaseQuery1* query, int& current, bool remove) {
            const int value = Lists::GetQueryVal<int>(query);
            current += remove ? -value : value;
        }, {});
    m_unitPriorityQuery.Initialize("Units", "UnitType", 0, Definitions::GetUnitDefinitions(), {});
    m_victoryStrategyQuery.Initialize("Strategies", "StrategyType", 0,
        Definitions::GetStrategyDefinitions(), {});

    InitArchive();
    m_eState = InitializationState::INITIALIZED;
}

// Linux XP2 RVA 0x1fe5720
uint GlobalAi::GetNumStartingCities() const {
    return m_numStartingCities.get();
}

// Linux XP2 RVA 0x1fcc8e0
int GlobalAi::GetHorizon(ValueHorizon horizon) const {
    return m_valueHorizons.get()[static_cast<unsigned long>(static_cast<int>(horizon))];
}

// Linux XP2 RVA 0x2127fd0
GameCore::FixedPoint GlobalAi::GetDefaultAiDiscount() const {
    return m_defaultAiDiscount.get();
}

// Linux XP2 RVA 0x20faff0
GameCore::FixedPoint GlobalAi::GetAverageYieldError(GameCore::YieldTypes yield) const {
    return m_yieldError.get()[static_cast<unsigned long>(static_cast<int>(yield))];
}

// Linux XP2 RVA 0x20fafc0
GameCore::FixedPoint GlobalAi::GetAverageYield(GameCore::YieldTypes yield) const {
    return m_yieldAdvantage.get()[static_cast<unsigned long>(static_cast<int>(yield))];
}

// Linux XP2 RVA 0x20faa30
void GlobalAi::WaitForJobs() {
    m_aiJobs.Wait(nullptr, 0);
    m_bJobsRunning = false;
    if (m_bJobsReleasedGameCoreLock) {
        Context::Globals::GetEngineUtility()->GetGameCoreLock();
    }
    m_bJobsReleasedGameCoreLock = false;
}

// Linux XP2 RVA 0x20fb070
void GlobalAi::RunJobs() {
    if (!m_bJobsRunning) {
        m_bJobsReleasedGameCoreLock = Context::Globals::GetEngineUtility()->HasGameCoreLock();
        if (m_bJobsReleasedGameCoreLock) {
            Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
        }
        m_bJobsRunning = true;
    }
    Platform::JobManager::SpawnList(m_aiJobList);
}

// Linux XP2 RVA 0x20fb020
void GlobalAi::SubmitJob(Platform::Job & job, const char * jobName) {
    const Platform::JobListHandle jobList = m_aiJobList;
    Platform::JobSet * pkJobSet = &m_aiJobs;
    Platform::JobID jobID(jobName, 31);
    Platform::JobManager::PushJobOntoList(jobList, &job, pkJobSet, jobID);
}

// Linux XP2 RVA 0x20fb0f0
GameCore::LeaderTypes GlobalAi::GetLeaderType(const GameCore::Player::Instance * player) {
    if (player->IsBarbarian()) {
        if (s_barbarianLeader < 0) {
            const GameCore::Definition::LeaderCollection & leaders = Definitions::GetLeaderDefinitions();
            for (auto it = leaders.begin(); it != leaders.end(); ++it) {
                if ((*it)->IsIsBarbarianLeader()) {
                    s_barbarianLeader = (*it)->GetCollectionIndex();
                    break;
                }
            }
        }
        return static_cast<GameCore::LeaderTypes>(s_barbarianLeader);
    }

    const GameCore::Configuration::Player::Instance & kConfig =
        Context::Globals::GetConfiguration()->GetPlayerConfiguration(
            static_cast<unsigned int>(player->GetID()));
    GameCore::LeaderTypes eLeaderType = kConfig.GetLeaderTypeID();
    return Types::GetIndex(eLeaderType);
}

// Linux XP2 RVA 0x1fcc340
GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport> & GlobalAi::GetTechBoostHandler() {
    return m_techBoostSupportQuery;
}

// Linux XP2 RVA 0x1fcc610
GameCore::AI::BoostSupportFunctions & GlobalAi::GetBoostSupport() {
    return m_boostSupport;
}

// Linux XP2 RVA 0x1fe2740
const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GlobalAi::GetProjectModifierAnalyzers() const {
    return m_projectModifiers;
}

// Linux XP2 RVA 0x2037ae0
const GameCore::AI::CongressSupport & GlobalAi::GetCongressSupport() const {
    return m_congressSupport;
}

// Linux XP2 RVA 0x203a900
GameCore::AI::Lists::Handler<bool> & GlobalAi::GetCivicsHandler() {
    return m_favoredCivicQuery;
}

// Linux XP2 RVA 0x203a910
GameCore::AI::Lists::Handler<bool> & GlobalAi::GetPoliciesHandler() {
    return m_favoredPolicyQuery;
}

// Linux XP2 RVA 0x203a920
GameCore::AI::Lists::Handler<int> & GlobalAi::GetResolutionHandler() {
    return m_favoredResolutionQuery;
}

// Linux XP2 RVA 0x203a930
GameCore::AI::Lists::Handler<int> & GlobalAi::GetDiscussionHandler() {
    return m_favoredDiscussionQuery;
}

// Linux XP2 RVA 0x206e310
GameCore::AI::Lists::Handler<GameCore::AI::DiplomaticPreference> & GlobalAi::GetAllianceHandler() {
    return m_favoredAllianceQuery;
}

// Linux XP2 RVA 0x206e320
GameCore::AI::Lists::Handler<int> & GlobalAi::GetDiploActionHandler() {
    return m_favoredDiploActionQuery;
}

// Linux XP2 RVA 0x208e540
GameCore::AI::DiplomaticActionEvaluators & GlobalAi::GetDiplomaticActionEvaluators() {
    return *m_diplomaticActionEvaluators;
}

// Linux XP2 RVA 0x208ebb0
const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GlobalAi::GetAllianceModifierAnalyzers(int allianceLevel) const {
    return m_allianceModifiers[allianceLevel];
}

// Linux XP2 RVA 0x2096830
const GameCore::AI::DiplomaticSupport & GlobalAi::GetDiplomaticSupport() const {
    return m_diplomaticSupport;
}

// Linux XP2 RVA 0x20a8a90
GameCore::AI::Lists::Handler<int> & GlobalAi::GetSavingsHandler() {
    return m_savingsQuery;
}

// Linux XP2 RVA 0x20b9ee0
GameCore::AI::EspionageManager & GlobalAi::GetEspionageManager() {
    return m_espionageManager;
}

// Linux XP2 RVA 0x20f99d0
void GlobalAi::InitArchive() {
    m_syncArchive.SetID(Player::ComponentID{PlayerTypes{-1}, 0, Player::ComponentID::AI_GLOBALAI}.GetBits());
}

// Linux XP2 RVA 0x20f9a10
void GlobalAi::InitializeAiSystems() {
    m_espionageManager.Initialize();
    m_religiousManager.Initialize();
}

// Linux XP2 RVA 0x20f9a30
void GlobalAi::InitializeAnalyzers() {
    InitializeModifierAnalyzers();
}

// Linux XP2 RVA 0x20f9a40
void GlobalAi::InitializeModifierAnalyzers() {
    if (!Context::Globals::GetGame()) return;

    const auto& databaseUtility = Context::Globals::GetGame()->GetGameEffects()->GetDatabaseUtility();
    const auto& alliances = Definitions::GetAllianceDefinitions();
    for (int i = 0; i < 4; ++i)
        m_allianceModifiers[i].reserve(alliances.GetCount());
    const char* modQuery = GameEffects::DatabaseUtility::GetAllianceModifiersSql();
    for (const auto& allianceDef : alliances) {
        ::String::Basic level;
        for (int i = 0; i < 4; ++i) {
            level.Format("%d", i + 1);
            auto modifiers = databaseUtility.GetModifierDefinitions(
                modQuery, allianceDef->GetAllianceType(), level.c_str());
            auto& modifierList = m_allianceModifiers[i].emplace_back();
            modifierList.reserve(static_cast<unsigned int>(modifiers.size()));
            for (const auto& mod : modifiers) {
                auto& analyzer = modifierList.emplace_back();
                m_gameEffectsAnalyzer.InitializeModifierAnalysis(mod, analyzer);
            }
        }
    }

    const auto& buildings = Definitions::GetBuildingDefinitions();
    m_buildingModifiers.reserve(buildings.GetCount());
    modQuery = GameEffects::DatabaseUtility::GetBuildingModifiersSql();
    for (const auto& buildingDef : buildings) {
        auto modifiers = databaseUtility.GetModifierDefinitions(modQuery, buildingDef->GetBuildingType());
        auto& modifierList = m_buildingModifiers.emplace_back();
        modifierList.reserve(static_cast<unsigned int>(modifiers.size()));
        for (const auto& mod : modifiers) {
            auto& analyzer = modifierList.emplace_back();
            m_gameEffectsAnalyzer.InitializeModifierAnalysis(mod, analyzer);
        }
    }

    const auto& commemorations = Definitions::GetCommemorationTypeDefinitions();
    m_commemorationModifiers.reserve(commemorations.GetCount());
    modQuery = GameEffects::DatabaseUtility::GetCommemorationModifiersSql();
    for (const auto& commemorationDef : commemorations) {
        auto modifiers = databaseUtility.GetModifierDefinitions(modQuery, commemorationDef->GetCommemorationType());
        auto& modifierList = m_commemorationModifiers.emplace_back();
        modifierList.reserve(static_cast<unsigned int>(modifiers.size()));
        for (const auto& mod : modifiers) {
            auto& analyzer = modifierList.emplace_back();
            m_gameEffectsAnalyzer.InitializeModifierAnalysis(mod, analyzer);
        }
    }

    const auto& congressResolutions = Definitions::GetResolutionDefinitions();
    m_congressResolutionOptOneModifiers.reserve(congressResolutions.GetCount());
    m_congressResolutionOptTwoModifiers.reserve(congressResolutions.GetCount());
    modQuery = GameEffects::DatabaseUtility::GetCongressResolutionModifiersSql();
    for (const auto& resolutionDef : congressResolutions) {
        auto modifiers = databaseUtility.GetModifierDefinitions(
            modQuery, resolutionDef->GetResolutionType(), "1");
        auto& modifierOneList = m_congressResolutionOptOneModifiers.emplace_back();
        modifierOneList.reserve(static_cast<unsigned int>(modifiers.size()));
        for (const auto& mod : modifiers) {
            auto& analyzer = modifierOneList.emplace_back();
            m_gameEffectsAnalyzer.InitializeModifierAnalysis(mod, analyzer);
        }

        modifiers = databaseUtility.GetModifierDefinitions(
            modQuery, resolutionDef->GetResolutionType(), "2");
        auto& modifierTwoList = m_congressResolutionOptTwoModifiers.emplace_back();
        modifierTwoList.reserve(static_cast<unsigned int>(modifiers.size()));
        for (const auto& mod : modifiers) {
            auto& analyzer = modifierTwoList.emplace_back();
            m_gameEffectsAnalyzer.InitializeModifierAnalysis(mod, analyzer);
        }
    }

    const auto& districts = Definitions::GetDistrictDefinitions();
    m_districtModifiers.reserve(districts.GetCount());
    modQuery = GameEffects::DatabaseUtility::GetDistrictModifiersSql();
    for (const auto& districtDef : districts) {
        auto modifiers = databaseUtility.GetModifierDefinitions(modQuery, districtDef->GetDistrictType());
        auto& modifierList = m_districtModifiers.emplace_back();
        modifierList.reserve(static_cast<unsigned int>(modifiers.size()));
        for (const auto& mod : modifiers) {
            auto& analyzer = modifierList.emplace_back();
            m_gameEffectsAnalyzer.InitializeModifierAnalysis(mod, analyzer);
        }
    }

    const auto& governors = Definitions::GetGovernorDefinitions();
    m_governorModifiers.reserve(governors.GetCount());
    modQuery = GameEffects::DatabaseUtility::GetGovernorModifiersSql();
    for (const auto& governorDef : governors) {
        auto modifiers = databaseUtility.GetModifierDefinitions(modQuery, governorDef->GetGovernorType());
        auto& modifierList = m_governorModifiers.emplace_back();
        modifierList.reserve(static_cast<unsigned int>(modifiers.size()));
        for (const auto& mod : modifiers) {
            auto& analyzer = modifierList.emplace_back();
            m_gameEffectsAnalyzer.InitializeModifierAnalysis(mod, analyzer);
        }
    }

    const auto& govPromotions = Definitions::GetGovernorPromotionDefinitions();
    m_governorPromotionModifiers.reserve(govPromotions.GetCount());
    modQuery = GameEffects::DatabaseUtility::GetGovernorPromotionsModifiersSql();
    for (const auto& promotionDef : govPromotions) {
        auto modifiers = databaseUtility.GetModifierDefinitions(modQuery, promotionDef->GetGovernorPromotionType());
        auto& modifierList = m_governorPromotionModifiers.emplace_back();
        modifierList.reserve(static_cast<unsigned int>(modifiers.size()));
        for (const auto& mod : modifiers) {
            auto& analyzer = modifierList.emplace_back();
            m_gameEffectsAnalyzer.InitializeModifierAnalysis(mod, analyzer);
        }
    }

    const auto& improvements = Definitions::GetImprovementDefinitions();
    m_improvementModifiers.reserve(improvements.GetCount());
    modQuery = GameEffects::DatabaseUtility::GetImprovementModifiersSql();
    for (const auto& improvementDef : improvements) {
        auto modifiers = databaseUtility.GetModifierDefinitions(modQuery, improvementDef->GetImprovementType());
        auto& modifierList = m_improvementModifiers.emplace_back();
        modifierList.reserve(static_cast<unsigned int>(modifiers.size()));
        for (const auto& mod : modifiers) {
            auto& analyzer = modifierList.emplace_back();
            m_gameEffectsAnalyzer.InitializeModifierAnalysis(mod, analyzer);
        }
    }

    const auto& leaders = Definitions::GetLeaderDefinitions();
    m_playerModifiers.reserve(leaders.GetCount());
    modQuery = GameEffects::DatabaseUtility::GetPlayerTraitModifiersSql();
    for (const auto& leaderDef : leaders) {
        auto& modifierList = m_playerModifiers.emplace_back();
        int numCivsForLeader = 0;
        for (const auto& civilizationDef : leaderDef->GetCivilizationCollection()) {
            if (numCivsForLeader++ != 0) break;
            auto modifiers = databaseUtility.GetModifierDefinitions(
                modQuery, leaderDef->GetLeaderType(), civilizationDef->GetCivilizationType());
            modifierList.reserve(static_cast<unsigned int>(modifiers.size()));
            for (const auto& mod : modifiers) {
                auto& analyzer = modifierList.emplace_back();
                m_gameEffectsAnalyzer.InitializeModifierAnalysis(mod, analyzer);
            }
        }
    }

    const auto& projects = Definitions::GetProjectDefinitions();
    m_projectModifiers.reserve(projects.GetCount());
    modQuery = GameEffects::DatabaseUtility::GetProjectModifiersSql();
    for (const auto& projectDef : projects) {
        auto modifiers = databaseUtility.GetModifierDefinitions(modQuery, projectDef->GetProjectType());
        auto& modifierList = m_projectModifiers.emplace_back();
        modifierList.reserve(static_cast<unsigned int>(modifiers.size()));
        for (const auto& mod : modifiers) {
            auto& analyzer = modifierList.emplace_back();
            m_gameEffectsAnalyzer.InitializeModifierAnalysis(mod, analyzer);
        }
    }

    const auto& policies = Definitions::GetPolicyDefinitions();
    m_policyModifiers.reserve(policies.GetCount());
    modQuery = GameEffects::DatabaseUtility::GetPolicyModifiersSql();
    for (const auto& policyDef : policies) {
        auto modifiers = databaseUtility.GetModifierDefinitions(modQuery, policyDef->GetPolicyType());
        auto& modifierList = m_policyModifiers.emplace_back();
        modifierList.reserve(static_cast<unsigned int>(modifiers.size()));
        for (const auto& mod : modifiers) {
            auto& analyzer = modifierList.emplace_back();
            m_gameEffectsAnalyzer.InitializeModifierAnalysis(mod, analyzer);
        }
    }

    const auto& units = Definitions::GetUnitDefinitions();
    m_unitAbilityModifiers.reserve(units.GetCount());
    modQuery = GameEffects::DatabaseUtility::GetUnitAbilityModifiersForUnitSql();
    for (const auto& unitDef : units) {
        auto modifiers = databaseUtility.GetModifierDefinitions(modQuery, unitDef->GetUnitType());
        auto& modifierList = m_unitAbilityModifiers.emplace_back();
        modifierList.reserve(static_cast<unsigned int>(modifiers.size()));
        for (const auto& mod : modifiers) {
            auto& analyzer = modifierList.emplace_back();
            m_gameEffectsAnalyzer.InitializeModifierAnalysis(mod, analyzer);
        }
    }
}

// Linux XP2 RVA 0x20fb200
const GameCore::AI::GlobalAi & GlobalAi::Get() {
    const GameCore::Game::Instance & game = GameCore::Game::Instance::Get();
    return game.GetGlobalAi();
}

// Linux XP2 RVA 0x20fb240
bool GlobalAi::IsInstanced() {
    if (!GameCore::Game::Instance::IsInstanced()) {
        return false;
    }
    const GameCore::Game::Instance & game = GameCore::Game::Instance::Get();
    return game.HasGlobalAi();
}

// Linux XP2 RVA 0x2118e40
const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GlobalAi::GetGovernorModifierAnalyzers() const {
    return m_governorModifiers;
}

// Linux XP2 RVA 0x2118f90
const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GlobalAi::GetGovernorPromotionModifierAnalyzers() const {
    return m_governorPromotionModifiers;
}

// Linux XP2 RVA 0x2126540
GameCore::AI::Lists::Handler<int> & GlobalAi::GetWondersHandler() {
    return m_favoredWonderQuery;
}

// Linux XP2 RVA 0x2126550
GameCore::AI::Lists::Handler<int> & GlobalAi::GetDistrictsHandler() {
    return m_favoredDistrictQuery;
}

// Linux XP2 RVA 0x2126560
GameCore::AI::Lists::Handler<int> & GlobalAi::GetCitySpecializationHandler() {
    return m_citySpecializationQuery;
}

// Linux XP2 RVA 0x2126570
GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation> & GlobalAi::GetCitySiteHandler() {
    return m_citySiteQuery;
}

// Linux XP2 RVA 0x21272d0
GameCore::AI::Lists::Handler<int> & GlobalAi::GetAgendaHandler() {
    return m_favoredAgendaQuery;
}

// Linux XP2 RVA 0x21272e0
GameCore::AI::Lists::Handler<int> & GlobalAi::GetCommemorationsHandler() {
    return m_favoredCommemorationsQuery;
}

// Linux XP2 RVA 0x21272f0
GameCore::AI::Lists::Handler<int> & GlobalAi::GetCitySettlementHandler() {
    return m_citySettlementQuery;
}

// Linux XP2 RVA 0x2127300
GameCore::AI::Lists::Handler<int> & GlobalAi::GetUnitPriorityHandler() {
    return m_unitPriorityQuery;
}

// Linux XP2 RVA 0x2127310
GameCore::AI::Lists::Handler<FixedPointT<8> > & GlobalAi::GetYieldBonusHandler() {
    return m_playerYieldBonusQuery;
}

// Linux XP2 RVA 0x2127320
GameCore::AI::Lists::Handler<FixedPointT<8> > & GlobalAi::GetYieldSensitivityHandler() {
    return m_playerYieldSensitivityQuery;
}

// Linux XP2 RVA 0x2127330
GameCore::AI::Lists::Handler<FixedPointT<8> > & GlobalAi::GetPseudoYieldBonusHandler() {
    return m_playerPseudoYieldBonusQuery;
}

// Linux XP2 RVA 0x2127340
GameCore::AI::Lists::Handler<int> & GlobalAi::GetProjectsHandler() {
    return m_favoredProjectQuery;
}

// Linux XP2 RVA 0x2127d20
const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GlobalAi::GetCommemorationModifierAnalyzers() const {
    return m_commemorationModifiers;
}

// Linux XP2 RVA 0x214f620
GameCore::AI::Lists::Handler<int> & GlobalAi::GetOperationsHandler() {
    return m_operationsQuery;
}

// Linux XP2 RVA 0x214f630
GameCore::AI::Lists::Handler<int> & GlobalAi::GetPerWarOperationsHandler() {
    return m_perWarOperationsQuery;
}

// Linux XP2 RVA 0x214f640
GameCore::AI::Lists::Handler<FixedPointT<8> > & GlobalAi::GetUnitPreferenceHandler() {
    return m_unitPreferenceQuery;
}

// Linux XP2 RVA 0x214f650
GameCore::AI::Lists::Handler<FixedPointT<8> > & GlobalAi::GetScoutUseHandler() {
    return m_scoutUseQuery;
}

// Linux XP2 RVA 0x215a9f0
GameCore::AI::Lists::Handler<int> & GlobalAi::GetTacticsMoveHandler() {
    return m_tacticalMoveQuery;
}

// Linux XP2 RVA 0x215aa00
GameCore::AI::Lists::Handler<int> & GlobalAi::GetHomelandMoveHandler() {
    return m_homelandMoveQuery;
}

// Linux XP2 RVA 0x21664a0
GameCore::AI::Operation::OperationConditionFunctions & GlobalAi::GetOperationsSupport() {
    return m_operationsSupport;
}

// Linux XP2 RVA 0x2183450
GameCore::AI::ReligiousManager & GlobalAi::GetReligiousManager() {
    return m_religiousManager;
}

// Linux XP2 RVA 0x218a100
GameCore::AI::Lists::Handler<bool> & GlobalAi::GetTechsHandler() {
    return m_favoredTechQuery;
}

// Linux XP2 RVA 0x21c1230
const GameCore::AI::UnitEfficiencyManager & GlobalAi::GetUnitEfficiencyManager() const {
    return m_unitEfficiencies;
}

// Linux XP2 RVA 0x21c14b0
bool GlobalAi::IsInitialized() const {
    return m_eState == InitializationState::INITIALIZED;
}

// Linux XP2 RVA 0x21d5230
const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GlobalAi::GetBuildingModifierAnalyzers() const {
    return m_buildingModifiers;
}

// Linux XP2 RVA 0x21d5700
const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GlobalAi::GetDistrictModifierAnalyzers() const {
    return m_districtModifiers;
}

// Linux XP2 RVA 0x21d5d60
const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GlobalAi::GetImprovementModifierAnalyzers() const {
    return m_improvementModifiers;
}

// Linux XP2 RVA 0x21d6210
const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GlobalAi::GetCongressResolutionOptionOneModifierAnalyzers() const {
    return m_congressResolutionOptOneModifiers;
}

// Linux XP2 RVA 0x21d6220
const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GlobalAi::GetCongressResolutionOptionTwoModifierAnalyzers() const {
    return m_congressResolutionOptTwoModifiers;
}

// Linux XP2 RVA 0x21d6310
const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GlobalAi::GetPolicyModifierAnalyzers() const {
    return m_policyModifiers;
}

// Linux XP2 RVA 0x21d63b0
const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GlobalAi::GetUnitAbilityModifierAnalyzers() const {
    return m_unitAbilityModifiers;
}

// Linux XP2 RVA 0x21dd450
GameCore::AI::VictorySupportFunctions & GlobalAi::GetVictorySupport() {
    return m_victorySupport;
}

// Linux XP2 RVA 0x21dd530
GameCore::AI::Lists::Handler<int> & GlobalAi::GetVictoryStrategyHandler() {
    return m_victoryStrategyQuery;
}

// Linux XP2 RVA 0x21ddad0
GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo> & GlobalAi::GetTriggeredTreesHandler() {
    return m_triggeredBehaviorTreesQuery;
}

// Linux XP2 RVA 0x20f6760
GlobalAi::~GlobalAi() = default;

} // namespace GameCore::AI

#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/StartingValues.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Serialization/Array.inl"
#include "Serialization/FieldStreams.inl"

#include <cmath>

namespace GameCore::AI {

// Linux XP2 RVA 0x20fb210
const GlobalAi & GlobalAi::Get(const GameCore::Game::IInstance * pkGame) {
    return static_cast<const GameCore::Game::Instance *>(pkGame)->GetGlobalAi();
}

// Linux XP2 RVA 0x2667960
bool GlobalAi::IsProcessingAi() const {
    return m_processingAis.get() > 0;
}

// Linux XP2 RVA 0x20fb260
bool GlobalAi::IsInstanced(const GameCore::Game::IInstance * pkGame) {
    return pkGame && static_cast<const GameCore::Game::Instance *>(pkGame)->HasGlobalAi();
}

// Linux XP2 RVA 0x2020cb0
void GlobalAi::ProcessAi() {
    ++m_processingAis;
}

// Linux XP2 RVA 0x2020e80
void GlobalAi::EndAiProcessing() {
    --m_processingAis;
}

// Linux XP2 RVA 0x20fb190
GameCore::AgendaTypes GlobalAi::GetHistoricalAgenda(const GameCore::Player::Instance * pkPlayer) {
    if (pkPlayer->IsBarbarian()) {
        return GameCore::AgendaTypes::NO_AGENDUM;
    }

    const auto * configuration = Context::Globals::GetConfiguration();
    const GameCore::AgendaTypes eAgendaType = configuration->GetPlayerConfiguration(
        static_cast<uint>(pkPlayer->GetID())).GetAgendaTypeID();
    if (static_cast<uint>(eAgendaType) + 1u < 2u) {
        return GameCore::AgendaTypes::NO_AGENDUM;
    }

    const auto & agenda = Definitions::GetAgendaDefinitions().Find(static_cast<uint>(eAgendaType));
    if (!agenda) {
        return GameCore::AgendaTypes::NO_AGENDUM;
    }
    return static_cast<GameCore::AgendaTypes>(agenda->GetCollectionIndex());
}

// Linux XP2 RVA 0x20f41d0
void GlobalAi::Write(Serialization::OStream & stream) const {
    const uint version = 4;
    stream << version;
    stream << m_numStartingCities;
    stream << m_mayhemTracker;
    stream << m_controlFactory;
    stream << m_espionageManager;
    stream << m_religiousManager;
    stream << m_defaultAiDiscount;
    stream << m_valueHorizons;
    Serialization::WriteIndexHashArray(stream, &m_yieldAdvantage.get().front(),
                                       Definitions::GetYieldDefinitions());
    Serialization::WriteIndexHashArray(stream, &m_yieldError.get().front(),
                                       Definitions::GetYieldDefinitions());
}

// Linux XP2 RVA 0x20fa820
void GlobalAi::Uninitialize() {
    m_eState = InitializationState::UNINITIALIZING;
    WaitForJobs();
    m_unitEfficiencies.Uninitialize();
    m_boostSupport.Uninitialize();
    m_operationsSupport.Uninitialize();
    m_victorySupport.Uninitialize();
    m_congressSupport.Uninitialize();
    m_diplomaticSupport.Uninitialize();
    Platform::JobManager::FreeJobList(m_aiJobList);
    m_aiJobList = 0;
    if (m_diplomaticActionEvaluators) {
        m_diplomaticActionEvaluators->Uninitialize();
        m_diplomaticActionEvaluators.reset();
    }
    m_espionageManager.Destroy();
    m_religiousManager.Destroy();
    m_yieldAdvantage.edit().clear();
    m_yieldError.edit().clear();
    m_favoredCivicQuery.Uninitialize();
    m_favoredPolicyQuery.Uninitialize();
    m_favoredTechQuery.Uninitialize();
    m_favoredWonderQuery.Uninitialize();
    m_triggeredBehaviorTreesQuery.Uninitialize();
    m_homelandMoveQuery.Uninitialize();
    m_savingsQuery.Uninitialize();
    m_tacticalMoveQuery.Uninitialize();
    m_techBoostSupportQuery.Uninitialize();
    m_cityTriggersQuery.Uninitialize();
    m_playerYieldBonusQuery.Uninitialize();
    m_playerYieldSensitivityQuery.Uninitialize();
    m_unitPreferenceQuery.Uninitialize();
    Operation::OperationEvaluator::ShutdownGame();
    m_combatHandle.Unsubscribe();
    m_warHandle.Unsubscribe();
    m_denounceHandle.Unsubscribe();
    m_buildingPillageHandle.Unsubscribe();
    m_districtPillageHandle.Unsubscribe();
    m_pillageHandle.Unsubscribe();
    m_playerLostHandle.Unsubscribe();
    m_nuclearLaunchHandle.Unsubscribe();
    m_playerIntroducedHandle.Unsubscribe();
    m_eState = InitializationState::UNINITIALIZED;
}

// Linux XP2 RVA 0x20f42d0
void GlobalAi::Read(Serialization::IStream & stream) {
    InitializeAnalyzers();
    uint version;
    stream >> version;
    stream >> m_numStartingCities;
    stream >> m_mayhemTracker;
    stream >> m_controlFactory;
    if (version >= 2) {
        stream >> m_espionageManager;
    }
    stream >> m_religiousManager;
    Serialization::ReadVersioned(stream, m_defaultAiDiscount, version, 3, FixedPoint{2});
    Serialization::ReadVersioned(stream, m_valueHorizons, version, 3, m_valueHorizons);
    m_processingAis = 0;

    Serialization::ReadIndexHashArrayVersioned(
        stream, &m_yieldAdvantage.edit().front(), Definitions::GetYieldDefinitions(),
        version, 4, FixedPoint{0});
    Serialization::ReadIndexHashArrayVersioned(
        stream, &m_yieldError.edit().front(), Definitions::GetYieldDefinitions(),
        version, 4, FixedPoint{0});

    if (version <= 3) {
        ::Types::Vector<float, ::Types::LinearAlloc::Default<1, 0> > yieldInfo;
        yieldInfo.assign(Definitions::GetYieldDefinitions().size(), 0.0f);
        Serialization::ReadIndexHashArray(stream, &yieldInfo.front(), Definitions::GetYieldDefinitions());
        for (uint i = 0; i < yieldInfo.size(); ++i) {
            m_yieldAdvantage.edit()[i] = FixedPoint{yieldInfo[i]};
        }
        Serialization::ReadIndexHashArray(stream, &yieldInfo.front(), Definitions::GetYieldDefinitions());
        for (uint i = 0; i < yieldInfo.size(); ++i) {
            m_yieldError.edit()[i] = FixedPoint{yieldInfo[i]};
        }
    }
    InitArchive();
}

// Linux XP2 RVA 0x20faa70
void GlobalAi::InitializeFromStartPositions() {
    const uint numYields = Definitions::GetYieldDefinitions().GetCount();
    m_numStartingCities = 0u;
    int numHexesChecked = 0;

    for (GameCore::Player::Instance * pkPlayer : GameCore::Player::Manager::GetInstance().GetAlive()) {
        if (pkPlayer->IsBarbarian()) {
            continue;
        }
        ++m_numStartingCities;
        const GameCore::PlayerTypes ePlayer = pkPlayer->GetID();
        const GameCore::PlotCoord kStartPlot = pkPlayer->GetStartingValues().GetLocation();
        for (int x = -1; x < 2; ++x) {
            for (int y = -1; y < 2; ++y) {
                const GameCore::Map::Plot::Instance * plot =
                    Context::Globals::GetMap()->GetPlotFromDeltaWithRangeCheck(kStartPlot, x, y, 1);
                if (!plot) {
                    continue;
                }
                ++numHexesChecked;
                for (uint yield = 0; yield < numYields; ++yield) {
                    m_yieldAdvantage.edit()[yield] +=
                        plot->GetYield(static_cast<GameCore::YieldTypes>(yield), ePlayer, false);
                }
            }
        }
    }

    if (numHexesChecked > 0) {
        for (uint yield = 0; yield < numYields; ++yield) {
            m_yieldAdvantage.edit()[yield] /= FixedPoint{numHexesChecked};
        }
    }

    for (GameCore::Player::Instance * pkPlayer : GameCore::Player::Manager::GetInstance().GetAlive()) {
        if (pkPlayer->IsBarbarian()) {
            continue;
        }
        const GameCore::PlayerTypes ePlayer = pkPlayer->GetID();
        const GameCore::PlotCoord kStartPlot = pkPlayer->GetStartingValues().GetLocation();
        for (int x = -1; x < 2; ++x) {
            for (int y = -1; y < 2; ++y) {
                if (x != 0 && x == y) {
                    continue;
                }
                const GameCore::Map::Plot::Instance * plot =
                    Context::Globals::GetMap()->GetPlotAtHex(kStartPlot.x + x, kStartPlot.y + y);
                if (!plot || !numYields) {
                    continue;
                }
                for (uint yield = 0; yield < numYields; ++yield) {
                    const FixedPoint average = m_yieldAdvantage.edit()[yield];
                    const FixedPoint plotYield(
                        plot->GetYield(static_cast<GameCore::YieldTypes>(yield), ePlayer, false));
                    m_yieldError.edit()[yield] +=
                        (plotYield - average) * (plotYield - average);
                }
            }
        }
    }

    if (numHexesChecked < 2) {
        return;
    }
    for (uint yield = 0; yield < numYields; ++yield) {
        float value = m_yieldError.edit()[yield].AsFloat();
        value /= static_cast<float>(numHexesChecked - 1);
        value = std::sqrt(value);
        m_yieldError.edit()[yield] = value;
    }
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x1fe4270
GameCore::AI::Lists::Handler<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > & GameCore::AI::GlobalAi::GetCityEventHandler() { return m_cityTriggersQuery; }

namespace GameCore::AI {

// Linux XP2 RVA 0x20fb0d0
bool GlobalAi::HasAiPersonality(const GameCore::Player::Instance * player) {
    return player->IsBarbarian() || player->WasEverAlive();
}

// Linux XP2 RVA 0x20f8560
void GlobalAi::OnPlayerIntroduced(const GameCore::Player::Instance * pkPlayer, GameCore::PlayerIntroductionTypes) {
    if (!pkPlayer) return;
    m_espionageManager.OnPlayerIntroduced(pkPlayer->GetID());
    m_religiousManager.OnPlayerIntroduced(pkPlayer->GetID());
}

} // namespace GameCore::AI
