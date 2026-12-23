#include "FAutoVariableAccess.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "FixedPointT.inl"
#include "GameCore/IndexList.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/AI/Control/Contract.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/Economic.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/AI/TechTreeAnalysis.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Route_XP2.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameEffects/Instance.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2185920
bool GameCore::AI::Research::IsInitialized() const {
    return m_Initialized;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x1fe50b0
bool Research::HasAnalyzedTechTree() const {
    return m_treeAnalyzer.IsUpdated() && m_doneOffTurn.get();
}

// Linux XP2 RVA 0x2187060
void Research::IncreasePriority(GameCore::TechTypes tech, GameCore::FixedPoint amount) {
    const auto& kTechAnalysis = m_treeAnalysis.get()[static_cast<int>(tech)];
    if (kTechAnalysis.Value() >= GameCore::FixedPoint{0}) {
        m_treeAnalysis.edit()[static_cast<int>(tech)].Increase(amount);
    }
}

// Linux XP2 RVA 0x2186f60
int Research::EstimatedTurnsToResearch(GameCore::TechTypes tech) const {
    if (tech == GameCore::TechTypes{-1}) return 0;
    const auto& kTechAnalysis = m_treeAnalysis.get()[static_cast<int>(tech)];
    if (kTechAnalysis.HasTech()) return 0;
    int numTurns = kTechAnalysis.GetNumTurns();
    if (numTurns > 0) {
        numTurns = kTechAnalysis.GetNumTurns();
    } else {
        numTurns = 500;
    }
    GameCore::TechTypes currentResearch = m_pPlayer->GetTechs().GetResearchingTech();
    if (numTurns <= 499 && kTechAnalysis.NextTech() != currentResearch &&
        kTechAnalysis.GoalTech() != currentResearch) {
        numTurns += m_turnsRemainingOnCurrentResearch.get();
    }
    return numTurns;
}

// Linux XP2 RVA 0x2186b50
void Research::OnResearchCompleted(GameCore::TechTypes completedTech) {
    m_turnsRemainingOnCurrentResearch = 0;
    auto& rows = m_treeAnalysis.edit();
    for (auto& techAnalysis : rows) {
        techAnalysis.CalculateFullValue(
            m_treeAnalysis.get(), m_favoredTechs.get()[static_cast<int>(techAnalysis.GoalTech())]);
    }
    const auto& controlManager = m_pPlayer->GetAiControlManager();
    (void)controlManager;
    for (auto& handle : m_managedContracts.edit()) {
        if (handle.get() &&
            (handle->GetProgress() == Control::Contract::ContractProgress::CP_IN_PROGRESS ||
             handle->GetProgress() == Control::Contract::ContractProgress::CP_ACCEPTED)) {
            handle->Update(*this);
            handle->Execute(*this);
        } else {
            handle.Release();
        }
    }
    for (const auto* const roadDef : Definitions::GetRoute_XP2Definitions()) {
        if (!roadDef) continue;
        if (!roadDef->GetPrereqTechReference()) continue;
        const GameCore::RouteTypes road =
            static_cast<GameCore::RouteTypes>(roadDef->GetCollectionIndex());
        const GameCore::TechTypes roadUnlock = static_cast<GameCore::TechTypes>(
            roadDef->GetPrereqTechReference()->GetCollectionIndex());
        if (roadUnlock != GameCore::TechTypes{-1} && road != GameCore::RouteTypes{-1} &&
            roadUnlock == completedTech) {
            m_pPlayer->GetEconomicAI().UnlockNewTradeRoute(road);
        }
    }
    QueueNextTech(completedTech);
}

// Linux XP2 RVA 0x210ce40
::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> > & Research::EditFavoredTechs() {
    return m_favoredTechs.edit().edit();
}

// Linux XP2 RVA 0x2185090
bool Research::Initialize(GameCore::Player::Instance * pPlayer) {
    if (!m_Initialized) {
        m_pPlayer = pPlayer;
        InitArchive();
        InitializeLists(m_pPlayer);
        m_researchTarget = TechTypes{-1};
        m_turnsRemainingOnCurrentResearch = 0;
        m_Initialized = true;
    }
    return true;
}

// Linux XP2 RVA 0x2185930
void Research::Uninitialize() {
    if (!m_Initialized) return;
    m_Initialized = false;
    m_syncArchive.SetID(UINT32_MAX);
    m_managedContracts.edit().clear();
    m_boostManager.edit().Uninitialize();
    if (!m_pPlayer) return;
    m_pPlayer->GetSignals().OnTechAdded.Unsubscribe(m_techAddedSignal);
    m_pPlayer->GetSignals().OnTurnActivate.Unsubscribe(m_turnActivatedSignal);
    m_pPlayer->GetSignals().OnDoTurnDeactivate.Unsubscribe(m_turnDeactivatedSignal);
    m_pPlayer->GetSignals().OnStartNewTurn.Unsubscribe(m_startNewTurnSignal);
    m_pPlayer->GetSignals().OnOffTurnProcessing.Unsubscribe(m_offTurnProcessingSignal);
    m_pPlayer->GetSignals().OnReceivedNewContract.Unsubscribe(m_receivedContractSignal);
    m_pPlayer->GetSignals().NeedsUnitEfficiency.Unsubscribe(m_getEfficiencySignal);
}

// Linux XP2 RVA 0x2186af0
void Research::AnalyzeMilitaryTech() {
    auto& global = Context::Globals::GetGame()->GetGlobalAi();
    (void)Definitions::GetTechnologyDefinitions().GetCount();
    global.SubmitJob(m_treeAnalyzer, "Tech Tree Analysis");
    global.RunJobs();
}

// Linux XP2 RVA 0x2186d90
void Research::SetResearchTarget(GameCore::TechTypes tech) {
    m_researchTarget = tech;
}

// Linux XP2 RVA 0x21d6250
bool Research::IsFavoredTech(GameCore::TechTypes tech) const {
    return m_favoredTechs.get()[static_cast<int>(tech)];
}

// Linux XP2 RVA 0x2187100
void Research::AddFavoredTech(GameCore::TechTypes tech, bool favored) {
    if (m_favoredTechs.get()[static_cast<int>(tech)] != favored) {
        m_favoredTechs.edit()[static_cast<int>(tech)] = favored;
    }
}

// Linux XP2 RVA 0x21871b0
void Research::InitializePostLoad() {
    for (auto& contract : m_managedContracts.edit()) contract.InitializePostLoad();
}

// Linux XP2 RVA 0x2189660
const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & Research::GetTechModifierAnalyzers() const {
    return m_techModifiers;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x2184fa0
Research::~Research() = default;

// Linux XP2 RVA 0x2187200
void Research::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& handler = Context::Globals::GetGame()->GetGlobalAi().GetTechsHandler();
    handler.ExecuteAgendaQuery(m_favoredTechs.edit().edit(), agenda, m_pPlayer->GetHandicap());
    m_boostManager.edit().AddPlayerAgenda(agenda);
}

// Linux XP2 RVA 0x2186b40
GameCore::PlayerTypes Research::GetOwner() const {
    return m_pPlayer->GetID();
}

// Linux XP2 RVA 0x2186d70
GameCore::TechTypes Research::GetCurrentResearch() const {
    return m_pPlayer->GetTechs().GetResearchingTech();
}

// Linux XP2 RVA 0x2186db0
bool Research::HasTech(GameCore::TechTypes tech) const {
    return m_pPlayer->GetTechs().HasTech(tech);
}

// Linux XP2 RVA 0x2187040
bool Research::HasTechBoostFor(GameCore::TechTypes tech) const {
    return m_pPlayer->GetTechs().HasBoostBeenTriggered(tech);
}

// Linux XP2 RVA 0x2185100
void Research::InitArchive() {
    if (m_pPlayer->IsParticipant()) {
        m_syncArchive.SetID(
            Player::ComponentID{m_pPlayer->GetID(), 0, Player::ComponentID::AI_RESEARCH}.GetBits());
    } else {
        m_syncArchive.SetID(UINT32_MAX);
    }
    Context::Globals::GetLogging()->SetLogFileName(
        AI_TECH_RESEARCH,
        L"AI_Research.csv",
        0,
        "Game Turn, Player, Action, Tech, Score, Boost, Turns");
    GameCore::Interfaces::ILoggingManager1* logging = Context::Globals::GetLogging();
    logging->SetTypeEnabled(
        AI_TECH_RESEARCH,
        Context::Globals::GetLogging()->IsEnabled(0x10b39140u));
}

} // namespace GameCore::AI
