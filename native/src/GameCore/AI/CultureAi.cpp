#include "GameCore/Message/Functions.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "FAutoVariable.hpp"
#include "AutoVariable/Functions.hpp"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/Player/Operations/Request.hpp"
#include "Types/Vector.inl"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CivicAnalysis.hpp"
#include "GameCore/AI/Control/Handle.inl"
#include "GameCore/AI/Control/Contract.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Functions.hpp"
#include "GameCore/AI/AiEvent.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/AI/PolicyAnalysis.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/ResolutionAnalysis.hpp"
#include "GameCore/AI/RockBandAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/ValueHorizon.hpp"
#include "GameCore/AI/Lists/Handler.inl"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/CongressAiChange.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/EmergencyAlliance_XP2.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/Government.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/ArchaeologicalRecord.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "FixedPointT.inl"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/City/GreatWorkBuilding.hpp"
#include "GameCore/City/GreatWorkSlot.hpp"
#include "GameCore/Messages/CivicsCommand.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/PlayerCulture/Reflection/SlotValuePair.hpp"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/Player/Culture.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/Operations/Manager.hpp"
#include "GameCore/Player/Operations/ParameterMap.hpp"
#include "GameCore/Player/Operations/Types/TypeHash.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/PromiseTypes.hpp"
#include "GameCore/ProposalRestrictionReasons.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Unit/Archaeology.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Utilities/Queue.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameCore/Utilities/WeightedVector.inl"
#include "GameEffects/Instance.hpp"

#include "ASL/StdLib/Sort.inl"
#include "fastdelegate/MakeDelegate.inl"

#include <algorithm>

namespace GameCore::AI {
extern AiEvent AI_EVENT_MANAGE_ARCHAEOLOGIST;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x202bd40
CultureAi::CultureAi()
    : m_syncArchive(*this, AutoVariableString("AI::CultureAi"),
                    AutoVariable::GetSyncManager()),
      m_player(nullptr),
      m_turnActivatedSignal(),
      m_startTurnSignal(),
      m_offTurnSignal(),
      m_civicCompletedSignal(),
      m_policySlotsChangedSignal(),
      m_receivedContractSignal(),
      m_worldCongressResolutionVote(),
      m_worldCongressResolutionBid(),
      m_worldCongressChooseOption(),
      m_emergencyStarted(),
      m_emergencyEnded(),
      m_doneOffTurn(AutoVariableString("m_doneOffTurn"), m_syncArchive, false, false),
      m_priority(AutoVariableString("m_priority"), m_syncArchive,
                 Control::ControlPriority::CP_MEDIUM_PRIORITY, false),
      m_favoredCivics(AutoVariableString("m_favoredCivics"), m_syncArchive),
      m_favoredPolicies(AutoVariableString("m_favoredPolicies"), m_syncArchive),
      m_favoredResolutions(AutoVariableString("m_favoredResolutions"), m_syncArchive),
      m_favoredDiscussions(AutoVariableString("m_favoredDiscussions"), m_syncArchive),
      m_managedContracts(AutoVariableString("m_managedContracts"), m_syncArchive),
      m_boostManager(AutoVariableString("m_boostManager"), m_syncArchive),
      m_congressPseudoYieldPreferences(
          AutoVariableString("m_congressPseudoYieldPreferences"), m_syncArchive),
      m_pseudoYieldPreferences(AutoVariableString("m_pseudoYieldPreferences"), m_syncArchive),
      m_bestSlotPolicyValues(AutoVariableString("m_bestSlotPolicyValues"), m_syncArchive),
      m_nationalParkSpots(AutoVariableString("m_nationalParkSpots"), m_syncArchive),
      m_numNaturalists(AutoVariableString("m_numNaturalists"), m_syncArchive, 0, false),
      m_mustChangePolicies(AutoVariableString("m_mustChangePolicies"), m_syncArchive,
                           false, false),
      m_greatWorkManager(AutoVariableString("m_greatWorkManager"), m_syncArchive),
      m_threadedCivicAnalyzer(),
      m_threadedPolicyAnalyzer(),
      m_threadedResolutionAnalyzer(),
      m_threadedRockbandAnalyzer(),
      m_changingGovernment(false),
      m_civicAnalyzers(AutoVariableString("m_civicAnalyzers"), m_syncArchive),
      m_policyAnalyzers(AutoVariableString("m_policyAnalyzers"), m_syncArchive),
      m_resolutionAnalyzers(AutoVariableString("m_resolutionAnalyzers"), m_syncArchive),
      m_rockbandAnalyzers(AutoVariableString("m_rockbandAnalyzers"), m_syncArchive),
      m_govtValues(AutoVariableString("m_govtValues"), m_syncArchive),
      m_civicModifiers(),
      m_governmentModifiers(),
      m_policyModifiers() {}

// Linux XP2 RVA 0x202c820
CultureAi::~CultureAi() {
    Uninitialize();
}

// Linux XP2 RVA 0x202cc00
void CultureAi::Uninitialize() {
    m_syncArchive.SetID(UINT32_MAX);
    if (m_player != nullptr) {
        m_player->GetSignals().OnTurnActivate.Unsubscribe(m_turnActivatedSignal);
        m_player->GetSignals().OnStartNewTurn.Unsubscribe(m_startTurnSignal);
        m_player->GetSignals().OnOffTurnProcessing.Unsubscribe(m_offTurnSignal);
        m_player->GetSignals().OnCivicCompleted.Unsubscribe(m_civicCompletedSignal);
        m_player->GetSignals().OnCivicCompleted.Unsubscribe(m_policySlotsChangedSignal);
        m_player->GetSignals().OnReceivedNewContract.Unsubscribe(m_receivedContractSignal);
    }
    m_worldCongressResolutionVote.Unsubscribe();
    m_worldCongressResolutionBid.Unsubscribe();
    m_worldCongressChooseOption.Unsubscribe();
    m_emergencyStarted.Unsubscribe();
    m_emergencyEnded.Unsubscribe();
    m_boostManager.edit().Uninitialize();
    m_congressPseudoYieldPreferences.edit().clear();
    m_pseudoYieldPreferences.edit().clear();
    m_bestSlotPolicyValues.edit().clear();
    m_nationalParkSpots.edit().clear();
    m_civicAnalyzers.edit().clear();
    m_policyAnalyzers.edit().clear();
    m_resolutionAnalyzers.edit().clear();
    m_rockbandAnalyzers.edit().clear();
    m_govtValues.edit().clear();
    m_greatWorkManager.edit().Initialize(nullptr);
    m_player = nullptr;
    m_managedContracts.edit().clear();
}

// Linux XP2 RVA 0x202ce70
void CultureAi::Initialize(GameCore::Player::Instance * player) {
    m_player = player;
    m_managedContracts.edit().clear();
    m_nationalParkSpots.edit().clear();
    m_numNaturalists = 0;
    m_mustChangePolicies = false;
    m_changingGovernment = false;
    m_greatWorkManager.edit().Initialize(player);
    InitArchive();
    InitializeLists();
}

// Linux XP2 RVA 0x20293b0
void CultureAi::InitializeLists() {
    m_turnActivatedSignal = m_player->GetSignals().OnTurnActivate.Subscribe(
        Message::Slot(this, &CultureAi::DoTurnActivate));
    m_startTurnSignal = m_player->GetSignals().OnStartNewTurn.Subscribe(
        // Linux XP2 RVA 0x2032cc0
        [this](Control::ControlPriority const&) -> bool {
            m_threadedCivicAnalyzer.ResetTurn();
            m_threadedPolicyAnalyzer.ResetTurn();
            m_threadedResolutionAnalyzer.ResetTurn();
            m_threadedRockbandAnalyzer.ResetTurn();
            m_greatWorkManager.edit().ResetTurn();
            m_doneOffTurn = false;
            return true;
        });
    m_civicCompletedSignal = m_player->GetSignals().OnCivicCompleted.Subscribe(
        // Linux XP2 RVA 0x2032e00
        [this](GameCore::CivicTypes civic) {
            PurchaseAndSlotPolicies(civic);
            QueueNextCivic(civic);
        });
    m_policySlotsChangedSignal = m_player->GetSignals().OnGovernmentPolicySlotsChanged.Subscribe(
        Message::Slot(this, &CultureAi::PurchaseAndSlotPolicies));
    m_receivedContractSignal = m_player->GetSignals().OnReceivedNewContract.Subscribe(
        Message::Slot(this, &CultureAi::ReceiveContract));

    if (m_player->IsBarbarian()) {
        m_offTurnSignal = m_player->GetSignals().OnOffTurnProcessing.Subscribe(
            // Linux XP2 RVA 0x2032f30
            [this](ShouldContinueFunction shouldContinue) {
                if (m_doneOffTurn.get()) return OffTurnProcessingStatus::NOT_PROCESSED;
                m_doneOffTurn = true;
                return shouldContinue();
            });
    } else {
        m_offTurnSignal = m_player->GetSignals().OnOffTurnProcessing.Subscribe(
            Message::Slot(this, &CultureAi::DoOffTurn));
    }

    m_worldCongressResolutionVote = Game::GetInstance().GetSignals().OnWorldCongressReadyForStage1.Subscribe(
        Message::Slot(this, &CultureAi::VoteForWorldCongressResolution));
    m_worldCongressResolutionBid = Game::GetInstance().GetSignals().OnWorldCongressReadyForStage2.Subscribe(
        Message::Slot(this, &CultureAi::BidOnWorldCongressResolution));
    m_worldCongressChooseOption = Game::GetInstance().GetSignals().OnWorldCongressReadyForStage3.Subscribe(
        Message::Slot(this, &CultureAi::ChooseWorldCongressResolutionOptions));
    m_emergencyStarted = Game::GetInstance().GetSignals().OnEmergencyStarted.Subscribe(
        Message::Slot(this, &CultureAi::OnEmergencyStarts));
    m_emergencyEnded = Game::GetInstance().GetSignals().OnEmergencyEnded.Subscribe(
        Message::Slot(this, &CultureAi::OnEmergencyEnds));

    m_boostManager.edit().Initialize(m_player.edit(), 3);

    m_congressPseudoYieldPreferences.edit().assign(
        Definitions::GetPseudoYieldDefinitions().GetCount(), FixedPoint{0});
    m_pseudoYieldPreferences.edit().assign(
        Definitions::GetPseudoYieldDefinitions().GetCount(), FixedPoint{0});
    m_bestSlotPolicyValues.edit().assign(
        Definitions::GetGovernmentSlotDefinitions().GetCount(), FixedPoint{0});

    m_civicAnalyzers.edit().assign(
        Definitions::GetCivicDefinitions().GetCount(), CivicAnalysis{});
    m_policyAnalyzers.edit().assign(
        Definitions::GetPolicyDefinitions().GetCount(), PolicyAnalysis{});
    m_resolutionAnalyzers.edit().assign(
        Definitions::GetResolutionDefinitions().GetCount(), ResolutionAnalysis{});
    m_govtValues.edit().assign(Definitions::GetGovernmentDefinitions().GetCount(), FixedPoint{0});

    if (GlobalAi::HasAiPersonality(m_player.get())) {
        LeaderTypes type = GlobalAi::GetLeaderType(m_player.get());
        auto& civicListReader = Context::Globals::GetGame()->GetGlobalAi().GetCivicsHandler();
        auto& policyListReader = Context::Globals::GetGame()->GetGlobalAi().GetPoliciesHandler();
        auto& resolutionListReader = Context::Globals::GetGame()->GetGlobalAi().GetResolutionHandler();
        auto& discussionListReader = Context::Globals::GetGame()->GetGlobalAi().GetDiscussionHandler();
        if (type != LeaderTypes{-1}) {
            const auto* leader = Definitions::GetLeaderDefinitions().At(
                static_cast<uint>(type));
            const char* leaderName = leader->GetLeaderType();
            civicListReader.ExecuteLeaderQuery(m_favoredCivics.edit(), leaderName,
                m_player->GetCivilizationType(), m_player->GetHandicap());
            policyListReader.ExecuteLeaderQuery(m_favoredPolicies.edit(), leaderName,
                m_player->GetCivilizationType(), m_player->GetHandicap());
            resolutionListReader.ExecuteLeaderQuery(m_favoredResolutions.edit(), leaderName,
                m_player->GetCivilizationType(), m_player->GetHandicap());
            discussionListReader.ExecuteLeaderQuery(m_favoredDiscussions.edit(), leaderName,
                m_player->GetCivilizationType(), m_player->GetHandicap());
        }
    }

    for (uint i = 0; i < Definitions::GetCivicDefinitions().GetCount(); ++i) {
        m_civicAnalyzers.edit()[i].Initialize(CivicTypes{static_cast<int>(i)}, m_player.get());
    }
    for (uint i = 0; i < Definitions::GetPolicyDefinitions().GetCount(); ++i) {
        m_policyAnalyzers.edit()[i].Initialize(PolicyTypes{static_cast<int>(i)}, m_player.get());
    }
    for (uint i = 0; i < Definitions::GetResolutionDefinitions().GetCount(); ++i) {
        m_resolutionAnalyzers.edit()[i].Initialize(ResolutionTypes{static_cast<int>(i)}, m_player.get());
    }

    auto& effectAnalyzer = Context::Globals::GetGame()->GetGlobalAi().GetEffectAnalyzer();
    auto& databaseUtility = Context::Globals::GetGame()->GetGameEffects()->GetDatabaseUtility();

    m_governmentModifiers.reserve(Definitions::GetGovernmentDefinitions().GetCount());
    const char* govtModQuery = GameEffects::DatabaseUtility::GetGovernmentModifiersSql();
    for (GameCore::Definition::Government *const& government : Definitions::GetGovernmentDefinitions()) {
        GameCore::GovernmentTypes govtType = GameCore::GovernmentTypes(government->GetCollectionIndex());
        const char* governmentTypeName = government->GetGovernmentType();
        auto modifiers = databaseUtility.GetModifierDefinitions(govtModQuery, governmentTypeName);
        m_governmentModifiers.push_back();
        m_governmentModifiers.back().reserve(static_cast<uint>(modifiers.size()));
        for (auto& modifier : modifiers) {
            m_governmentModifiers.back().push_back();
            effectAnalyzer.InitializeModifierAnalysis(modifier, m_governmentModifiers.back().back());
        }
    }

    m_policyModifiers.reserve(Definitions::GetPolicyDefinitions().GetCount());
    const char* policyModQuery = GameEffects::DatabaseUtility::GetPolicyModifiersSql();
    for (GameCore::Definition::Policy *const& policy : Definitions::GetPolicyDefinitions()) {
        GameCore::PolicyTypes policyType = GameCore::PolicyTypes(policy->GetCollectionIndex());
        const char* policyTypeName = policy->GetPolicyType();
        auto modifiers = databaseUtility.GetModifierDefinitions(policyModQuery, policyTypeName);
        m_policyModifiers.push_back();
        m_policyModifiers.back().reserve(static_cast<uint>(modifiers.size()));
        for (auto& modifier : modifiers) {
            m_policyModifiers.back().push_back();
            effectAnalyzer.InitializeModifierAnalysis(modifier, m_policyModifiers.back().back());
        }
    }

    m_civicModifiers.reserve(Definitions::GetCivicDefinitions().GetCount());
    const char* civicModQuery = GameEffects::DatabaseUtility::GetCivicModifiersSql();
    for (GameCore::Definition::Civic *const& civic : Definitions::GetCivicDefinitions()) {
        GameCore::CivicTypes civicType = GameCore::CivicTypes(civic->GetCollectionIndex());
        const char* civicTypeName = civic->GetCivicType();
        auto modifiers = databaseUtility.GetModifierDefinitions(civicModQuery, civicTypeName);
        m_civicModifiers.push_back();
        m_civicModifiers.back().reserve(static_cast<uint>(modifiers.size()));
        for (auto& modifier : modifiers) {
            m_civicModifiers.back().push_back();
            effectAnalyzer.InitializeModifierAnalysis(modifier, m_civicModifiers.back().back());
        }
    }

    m_threadedCivicAnalyzer.Initialize(m_civicAnalyzers.edit());
    m_threadedPolicyAnalyzer.Initialize(m_policyAnalyzers.edit());
    m_threadedResolutionAnalyzer.Initialize(m_resolutionAnalyzers.edit());
    m_threadedRockbandAnalyzer.Initialize(m_rockbandAnalyzers.edit(), m_player->GetID());
}

// Linux XP2 RVA 0x20310b0
void CultureAi::InitializePostLoad() {
    for (auto& handle : m_managedContracts.edit()) handle.InitializePostLoad();
}

// Linux XP2 RVA 0x2036750
const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & CultureAi::GetPolicyAnalyzers() const {
    return m_policyModifiers;
}

// Linux XP2 RVA 0x2036760
const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & CultureAi::GetGovernmentAnalyzers() const {
    return m_governmentModifiers;
}

// Linux XP2 RVA 0x2036770
const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & CultureAi::GetCivicAnalyzers() const {
    return m_civicModifiers;
}

// Linux XP2 RVA 0x203b850
bool CultureAi::HasAnalyzedCivicTree() const {
    return m_threadedCivicAnalyzer.IsUpdated();
}

// Linux XP2 RVA 0x1fe50e0
bool CultureAi::HasAnalyzedPolicyTree() const {
    return m_threadedPolicyAnalyzer.IsUpdated() && m_doneOffTurn.get();
}

// Linux XP2 RVA 0x21d65a0
bool CultureAi::HasNaturalist() const {
    return m_numNaturalists.get() > 0;
}

// Linux XP2 RVA 0x202cf80
int CultureAi::EstimatedTimeToResearch(GameCore::CivicTypes civic) const {
    int numTurns = 0;
    if (civic != GameCore::CivicTypes{-1}) {
        const auto& analyzers = m_civicAnalyzers.get();
        const auto index = static_cast<std::size_t>(civic);
        if (!analyzers[index].IsOwned()) {
            if (analyzers[index].TurnsNeeded() > 0) {
                numTurns = analyzers[index].TurnsNeeded();
            } else {
                numTurns = 500;
            }

            const GameCore::CivicTypes currentResearch{
                m_player.get()->GetCulture().GetProgressingCivic()};
            if (numTurns <= 499
                && analyzers[index].NextCivicNeeded() != currentResearch
                && analyzers[index].GoalCivic() != currentResearch) {
                numTurns += m_player.get()->GetCulture().GetTurnsLeftOnCurrentCivic();
            }
        }
    }
    return numTurns;
}

// Linux XP2 RVA 0x202d150
int CultureAi::GetBestParkSpot() const {
    const auto& spots = m_nationalParkSpots.get();
    if (spots.size() != 0) return spots.at(0);
    return -1;
}

// Linux XP2 RVA 0x202d180
int CultureAi::GetBestParkTourism() const {
    const auto& spots = m_nationalParkSpots.get();
    if (spots.size() == 0) return 0;
    return Game::NationalParks::Get().GetTourismFromParkAt(spots.at(0));
}

// Linux XP2 RVA 0x202d1d0
GameCore::FixedPoint CultureAi::GetGreatWorkValue(GameCore::GreatWorkListIndex gw, bool fromMe) const {
    const GameCore::FixedPoint gwValue = m_greatWorkManager.get().GetGreatWorkValue(gw);
    if (gwValue > GameCore::FixedPoint{5000} && !fromMe) return GameCore::FixedPoint{0};
    return gwValue;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x213d030
const ::Types::Vector<GameCore::AI::RockBandAnalysis, ::Types::LinearAlloc::Default<1, 0> > & GameCore::AI::CultureAi::GetRockBandDestinations() const { return m_rockbandAnalyzers.get(); }

namespace GameCore::AI {

// Linux XP2 RVA 0x2031100
void CultureAi::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& civics = Context::Globals::GetGame()->GetGlobalAi().GetCivicsHandler();
    auto& policies = Context::Globals::GetGame()->GetGlobalAi().GetPoliciesHandler();
    auto& resolutions = Context::Globals::GetGame()->GetGlobalAi().GetResolutionHandler();
    auto& discussions = Context::Globals::GetGame()->GetGlobalAi().GetDiscussionHandler();
    civics.ExecuteAgendaQuery(m_favoredCivics.edit(), agenda, m_player->GetHandicap());
    policies.ExecuteAgendaQuery(m_favoredPolicies.edit(), agenda, m_player->GetHandicap());
    resolutions.ExecuteAgendaQuery(m_favoredResolutions.edit(), agenda, m_player->GetHandicap());
    discussions.ExecuteAgendaQuery(m_favoredDiscussions.edit(), agenda, m_player->GetHandicap());
    m_boostManager.edit().AddPlayerAgenda(agenda);
}

// Linux XP2 RVA 0x20292f0
void CultureAi::InitArchive() {
    m_syncArchive.SetID(m_player->IsParticipant()
        ? Player::ComponentID{m_player->GetID(), 0, Player::ComponentID::AI_CULTURE}.GetBits()
        : UINT32_MAX);

    Context::Globals::GetLogging()->SetLogFileName(
        0xbbf4c665u,
        L"AI_GovtPolicies.csv",
        0,
        "Game Turn, Player, Action, Policy, Score, Turns");
    auto* logging = Context::Globals::GetLogging();
    logging->SetTypeEnabled(
        0xbbf4c665u,
        Context::Globals::GetLogging()->IsEnabled(0x10b39140u));
}

// Linux XP2 RVA 0x202cf40
GameCore::Player::Culture & CultureAi::GetCulture() {
    return m_player->EditCulture();
}

// Linux XP2 RVA 0x202cf60
const GameCore::Player::Culture & CultureAi::GetCulture() const {
    return m_player->GetCulture();
}

// Linux XP2 RVA 0x2036990
bool CultureAi::IsResolutionDisfavored(GameCore::ResolutionTypes res) const {
    return m_favoredResolutions.get().at(static_cast<std::size_t>(res)) < 0;
}

// Linux XP2 RVA 0x2038e30
bool CultureAi::IsDiscussionDisfavored(GameCore::DiscussionTypes res) const {
    return m_favoredDiscussions.get().at(static_cast<std::size_t>(res)) < 0;
}

// Linux XP2 RVA 0x2036970
bool CultureAi::IsResolutionFavored(GameCore::ResolutionTypes res) const {
    return m_favoredResolutions.get().at(static_cast<std::size_t>(res)) > 0;
}

// Linux XP2 RVA 0x2038e10
bool CultureAi::IsDiscussionFavored(GameCore::DiscussionTypes res) const {
    return m_favoredDiscussions.get().at(static_cast<std::size_t>(res)) > 0;
}

// Linux XP2 RVA 0x21d5580
GameCore::FixedPoint CultureAi::GetValueOfGovt(GameCore::GovernmentTypes govt) const {
    return m_govtValues.get()[static_cast<int>(govt)];
}

// Linux XP2 RVA 0x21d5bc0
GameCore::FixedPoint CultureAi::BestPolicyValue(GameCore::GovernmentSlotTypes slotType) const {
    return m_bestSlotPolicyValues.get().at(static_cast<std::size_t>(slotType));
}

// Linux XP2 RVA 0x202d110
GameCore::FixedPoint CultureAi::GetValueOfPolicy(GameCore::PolicyTypes policy) const {
    if (policy != GameCore::PolicyTypes{-1}) {
        return m_policyAnalyzers.get()[static_cast<int>(policy)].Value();
    }
    return GameCore::FixedPoint{0};
}

// Linux XP2 RVA 0x202b230
GameCore::FixedPoint CultureAi::CivicValue(GameCore::CivicTypes civic) const {
    if (civic != GameCore::CivicTypes{-1}) {
        return m_civicAnalyzers.get()[static_cast<int>(civic)].Value();
    }
    return ValueManager::INVALID_PV;
}

// Linux XP2 RVA 0x20307c0
bool CultureAi::ReceiveContract(GameCore::AI::Control::Handle & contract) {
    if (!contract->Validate(*this)) return false;
    m_managedContracts.edit().push_back(contract);
    return true;
}

// Linux XP2 RVA 0x202d070
void CultureAi::IncreasePriority(GameCore::CivicTypes civic, GameCore::FixedPoint amount) {
    if (m_civicAnalyzers.get()[static_cast<int>(civic)].Value() >= GameCore::FixedPoint{0}) {
        m_civicAnalyzers.edit()[static_cast<int>(civic)].Increase(amount);
    }
}

// Linux XP2 RVA 0x2030df0
void CultureAi::OnEmergencyStarts(GameCore::PlayerTypes target,
                                  GameCore::EmergencyTypes emergency,
                                  int startingTurn) {
    const auto & emergencyDefn = Definitions::GetEmergencyAllianceDefinitions().At(
        static_cast<uint>(emergency));
    const auto * emergency_Xp2Defn = Definitions::GetEmergencyAlliance_XP2Definitions().Find(
        emergencyDefn->GetEmergencyTypeHash());
    if (emergency_Xp2Defn != nullptr) {
        for (const auto *const & discussionDef : emergency_Xp2Defn->GetDiscussionCollectionReference()) {
            GameCore::DiscussionTypes discussion{
                static_cast<int>(discussionDef->GetCollectionIndex())};
            if (IsDiscussionFavored(discussion)) {
                for (const auto *const & aiChange : discussionDef->GetAiChangeCollectionReference()) {
                    if (aiChange->GetPseudoYieldReference() != nullptr) {
                        GameCore::FixedPoint value{aiChange->GetValue()};
                        m_congressPseudoYieldPreferences.edit()[static_cast<std::size_t>(
                            aiChange->GetPseudoYieldReference()->GetCollectionIndex())] += value;
                    }
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2030f50
void CultureAi::OnEmergencyEnds(GameCore::PlayerTypes target,
                                GameCore::EmergencyTypes emergency,
                                int startingTurn) {
    const auto & emergencyDefn = Definitions::GetEmergencyAllianceDefinitions().At(
        static_cast<uint>(emergency));
    const auto * emergency_Xp2Defn = Definitions::GetEmergencyAlliance_XP2Definitions().Find(
        emergencyDefn->GetEmergencyTypeHash());
    if (emergency_Xp2Defn != nullptr) {
        for (const auto *const & discussionDef : emergency_Xp2Defn->GetDiscussionCollectionReference()) {
            GameCore::DiscussionTypes discussion{
                static_cast<int>(discussionDef->GetCollectionIndex())};
            if (IsDiscussionFavored(discussion)) {
                for (const auto *const & aiChange : discussionDef->GetAiChangeCollectionReference()) {
                    if (aiChange->GetPseudoYieldReference() != nullptr) {
                        GameCore::FixedPoint value{aiChange->GetValue()};
                        m_congressPseudoYieldPreferences.edit()[static_cast<std::size_t>(
                            aiChange->GetPseudoYieldReference()->GetCollectionIndex())] -= value;
                    }
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2031500
void CultureAi::QueueNextCivic(GameCore::CivicTypes completedCivic) {
    if (m_player->IsHuman() || m_player->IsBarbarian()) return;

    GameCore::Player::Culture & culture = m_player->EditCulture();
    const auto & analyzers = m_civicAnalyzers.get();
    const auto bestCivic = std::max_element(
        analyzers.begin(), analyzers.end(),
        // Linux XP2 RVA 0x2031880
        [completedCivic](const CivicAnalysis & left, const CivicAnalysis & right) {
            if (left.IsOwned() != right.IsOwned()) return left.IsOwned();
            if (left.NextCivicNeeded() == completedCivic) {
                if (left.NextCivicNeeded() != right.NextCivicNeeded()) return true;
            }
            if (right.NextCivicNeeded() == completedCivic) {
                if (left.NextCivicNeeded() != right.NextCivicNeeded()) return false;
            }
            const int turnsProduct = left.TurnsNeeded() * right.TurnsNeeded();
            if (turnsProduct > 0) return left.Value() < right.Value();
            return left.TurnsNeeded() < right.TurnsNeeded();
        });

    if (bestCivic != analyzers.end() && culture.CanProgress(bestCivic->NextCivicNeeded())) {
        culture.EditCivicQueue().PushBack(bestCivic->NextCivicNeeded());
        return;
    }

    const int civicsCount = Definitions::GetCivicDefinitions().GetCount();
    GameCore::Random::RandomNumberDelegate random = fastdelegate::MakeDelegate(
        Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
    GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10> possibleCivics;
    possibleCivics.reserve(static_cast<unsigned int>(civicsCount));
    for (int i = 0; i < civicsCount; ++i) {
        const GameCore::CivicTypes civic{ i };
        if (!culture.HasCivic(civic) && culture.CanProgress(civic))
            possibleCivics.push_back(civic, 1);
    }
    if (possibleCivics.size() > 0) {
        const GameCore::CivicTypes nextCivic =
            possibleCivics.ChooseAtRandom(&random, "Random Civic Choice");
        auto * log = Context::Globals::GetLogging()->GetLogFile(0xbbf4c665u);
        if (log != nullptr && log->IsEnabled() && completedCivic != GameCore::CivicTypes{-1}) {
            const auto & civicDefinitions = Definitions::GetCivicDefinitions();
            const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
            const GameCore::PlayerTypes playerId = m_player->GetID();
            const auto * civic = civicDefinitions.At(
                static_cast<unsigned int>(completedCivic));
            log->Message("%d, %d, RANDOMLY CHOSEN CIVIC, %s", turn,
                         playerId, civic->GetCivicType());
        }
        culture.EditCivicQueue().PushBack(nextCivic);
    }
}

// Linux XP2 RVA 0x2030810
GameCore::AI::OffTurnProcessingStatus CultureAi::DoOffTurn(
    GameCore::AI::ShouldContinueFunction shouldContinue) {
    if (m_doneOffTurn.get() && HasAnalyzedCivicTree() && HasAnalyzedPolicyTree())
        return OffTurnProcessingStatus::NOT_PROCESSED;

    if (!m_player->GetGrandStrategicAI().GetUnitProduction().IsReady())
        return OffTurnProcessingStatus::NOT_PROCESSED;

    GameCore::AI::GlobalAi & globalAi = Context::Globals::GetGame()->GetGlobalAi();
    if (!HasAnalyzedCivicTree() && !HasAnalyzedPolicyTree()) {
        std::fill(m_pseudoYieldPreferences.edit().begin(),
                  m_pseudoYieldPreferences.edit().end(), GameCore::FixedPoint{0});

        for (const GameCore::Unit::Instance & unit : m_player->GetUnits()) {
            if (!unit.GetGreatPerson().IsGreatPerson()) continue;
            if (unit.GetGreatPerson().GetIndividualDefinition()
                    ->GetGreatWorkCollection().GetCount() == 0)
                continue;
            for (const auto * const & greatWork :
                 unit.GetGreatPerson().GetIndividualDefinition()->GetGreatWorkCollection()) {
                if (greatWork == nullptr) continue;
                const auto * objectType = greatWork->GetGreatWorkObjectReference();
                const auto * pseudoYield = objectType->GetPseudoYieldReference();
                const int index = static_cast<int>(pseudoYield->GetCollectionIndex());
                if (m_pseudoYieldPreferences.get().at(static_cast<std::size_t>(index)) ==
                    GameCore::FixedPoint{0})
                    m_pseudoYieldPreferences.edit()[static_cast<std::size_t>(index)] = 0.5f;
            }
        }

        for (const GameCore::City::Instance & city : m_player->GetCities()) {
            const auto & greatWorkBuildings = city.GetBuildings().GetGreatWorkBuildings();
            for (const GameCore::City::GreatWorkBuilding & building : greatWorkBuildings) {
                bool hasEmptySlot = false;
                for (const GameCore::City::GreatWorkSlot & slot : building.m_kSlots) {
                    if (slot.m_eGreatWorkIndex == GameCore::GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM) {
                        hasEmptySlot = true;
                        break;
                    }
                }
                if (!hasEmptySlot) continue;
                for (const GameCore::City::GreatWorkSlot & slot : building.m_kSlots) {
                    if (slot.m_eGreatWorkIndex == GameCore::GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM)
                        continue;
                    const GameCore::GreatWorkTypes greatWork = GameCore::Game::Culture::Get().GetGreatWorks().at(
                        static_cast<unsigned int>(slot.m_eGreatWorkIndex)).m_eType;
                    const auto * definition = Definitions::GetGreatWorkDefinitions().At(
                        static_cast<unsigned int>(greatWork));
                    const auto index = static_cast<std::size_t>(
                        definition->GetGreatWorkObjectReference()->GetCollectionIndex());
                    if (m_pseudoYieldPreferences.get().at(index) == GameCore::FixedPoint{0})
                        m_pseudoYieldPreferences.edit()[index] -= GameCore::FixedPoint{0.5f};
                }
            }
        }
    }

    if (HasAnalyzedCivicTree()) {
        if (m_player->GetResearchAI().HasAnalyzedTechTree()) {
            m_doneOffTurn = true;
            globalAi.SubmitJob(m_threadedPolicyAnalyzer, "Policy Tree Analysis");
        }
    } else {
        globalAi.SubmitJob(m_threadedCivicAnalyzer, "Civic Tree Analysis");
        globalAi.SubmitJob(m_greatWorkManager.edit(), "Great Work Collection Analysis");
        globalAi.SubmitJob(m_threadedRockbandAnalyzer, "Rock band Analysis");
        m_threadedResolutionAnalyzer.Execute(0);
    }
    globalAi.RunJobs();
    return shouldContinue();
}

// Linux XP2 RVA 0x20300c0
void CultureAi::PurchaseAndSlotPolicies(GameCore::CivicTypes completedCivic) {
    if (m_player->IsHuman() || !m_player->IsMajor()) return;

    auto * log = Context::Globals::GetLogging()->GetLogFile(0xbbf4c665u);
    if (log != nullptr && log->IsEnabled() &&
        completedCivic != GameCore::CivicTypes{-1}) {
        const auto & civicDefinitions = Definitions::GetCivicDefinitions();
        const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
        const GameCore::PlayerTypes playerId = m_player->GetID();
        const auto * civic = civicDefinitions.At(static_cast<unsigned int>(completedCivic));
        log->Message("%d, %d, Completed Civic, %s", turn, playerId,
                     civic->GetCivicType());
    }

    if (completedCivic != GameCore::CivicTypes{-1}) {
        const auto & policies = m_policyAnalyzers.get();
        const auto bestPolicy = std::max_element(
            policies.begin(), policies.end(),
            // Linux XP2 RVA 0x2031980
            [](const PolicyAnalysis & left, const PolicyAnalysis & right) {
                return left.Value() < right.Value();
            });
        if (bestPolicy == policies.end() || bestPolicy->Value() < GameCore::FixedPoint{0}) {
            m_mustChangePolicies = true;
            return;
        }
    }

    if (m_changingGovernment) return;
    const auto & allGovts = Definitions::GetGovernmentDefinitions();
    const int numGovernments = allGovts.GetCount();
    GameCore::GovernmentTypes bestGovernment{-1};
    GameCore::FixedPoint bestValue{0};
    const GameCore::FixedPoint discountRate = m_player->GetGrandStrategicAI().GetPlayerDiscount();
    m_changingGovernment = true;
    for (int i = 0; i < numGovernments; ++i) {
        const GameCore::GovernmentTypes govtType{i};
        if (!GetCulture().CanChangeGovernment(govtType) &&
            GetCulture().GetCurrentGovernment() != govtType)
            continue;
        const auto * government = allGovts.At(static_cast<unsigned int>(i));
        const GameCore::FixedPoint govtValue = ValueManager::Value(
            govtType, discountRate, 0,
            Context::Globals::GetGame()->GetGlobalAi().GetHorizon(ValueHorizon::SHORT),
            *m_player,
            &m_governmentModifiers[static_cast<std::size_t>(i)]);
        if (bestGovernment == GameCore::GovernmentTypes{-1} || govtValue > bestValue) {
            bestGovernment = govtType;
            bestValue = govtValue;
        }
    }

    if (bestGovernment != GetCulture().GetCurrentGovernment()) {
        GameCore::Messages::CivicsCommand message(
            m_player->GetID(), GameCore::Messages::CivicsCommand::CHANGE_GOVERNMENT,
            static_cast<int>(bestGovernment), 0);
        message.Execute();
        if (log != nullptr && log->IsEnabled()) {
            const auto & governments = Definitions::GetGovernmentDefinitions();
            const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
            const GameCore::PlayerTypes playerId = m_player->GetID();
            const auto * government = governments.At(
                static_cast<unsigned int>(bestGovernment));
            log->Message("%d, %d, Government Change, %s", turn, playerId,
                         government->GetGovernmentType());
        }
    }

    const int numSlots = GetCulture().GetNumPolicySlots();
    const auto & policyDefinitions = Definitions::GetPolicyDefinitions();
    const int numPolicies = policyDefinitions.GetCount();
    for (int slot = 0; slot < numSlots; ++slot) {
        const GameCore::PolicyTypes originalPolicy = GetCulture().GetSlotPolicy(slot);
        GameCore::PolicyTypes bestPolicy{-1};
        GameCore::FixedPoint bestPolicyScore = originalPolicy == GameCore::PolicyTypes{-1}
            ? GameCore::FixedPoint{-1}
            : m_policyAnalyzers.get()[static_cast<std::size_t>(originalPolicy)].Value();
        if (originalPolicy != GameCore::PolicyTypes{-1}) {
            if (!GetCulture().IsPolicyObsolete(originalPolicy)) {
                bestPolicy = originalPolicy;
            } else {
                bestPolicyScore = -1;
            }
        }

        for (int i = 0; i < numPolicies; ++i) {
            const GameCore::PolicyTypes policy{ i };
            if (m_policyAnalyzers.get()[static_cast<std::size_t>(i)].Value() > bestPolicyScore &&
                GetCulture().CanSlotPolicy(policy, slot) &&
                !GetCulture().IsPolicyObsolete(policy)) {
                bestPolicy = policy;
                bestPolicyScore = m_policyAnalyzers.get()[static_cast<std::size_t>(i)].Value();
            }
        }

        if (bestPolicy == GameCore::PolicyTypes{-1} || bestPolicy == originalPolicy) continue;
        GameCore::Messages::CivicsCommand message(
            m_player->GetID(), GameCore::Messages::CivicsCommand::ENACT_POLICY,
            static_cast<int>(bestPolicy), slot);
        message.Execute();
        if (log != nullptr && log->IsEnabled()) {
            const auto & policies = Definitions::GetPolicyDefinitions();
            const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
            const GameCore::PlayerTypes playerId = m_player->GetID();
            const auto * policy = policies.At(static_cast<unsigned int>(bestPolicy));
            log->Message("%d, %d, Slot Policy, %s, %d", turn, playerId,
                         policy->GetPolicyType(), bestPolicyScore.AsInt());
        }
    }
    m_changingGovernment = false;
}

// Linux XP2 RVA 0x202ef80
void CultureAi::DoTurnActivate(GameCore::AI::Control::ControlPriority priority,
                               bool firstActivation) {
    if (priority != m_priority.get() || !firstActivation) return;

    auto & civics = m_civicAnalyzers.edit();
    for (CivicAnalysis & civic : civics) {
        const bool favored = m_favoredCivics.get()[
            static_cast<std::size_t>(civic.GoalCivic())];
        civic.CalculateFullValue(civics, favored);
    }

    GameCore::AI::GlobalAi & globalAi = Context::Globals::GetGame()->GetGlobalAi();
    const auto & governmentDefinitions = Definitions::GetGovernmentDefinitions();
    for (const GameCore::Definition::Government * const & government : governmentDefinitions) {
        const auto index = static_cast<std::size_t>(government->GetCollectionIndex());
        const GameCore::FixedPoint discountRate =
            m_player->GetGrandStrategicAI().GetPlayerDiscount();
        const int horizon = globalAi.GetHorizon(ValueHorizon::STANDARD);
        m_govtValues.edit()[government->GetCollectionIndex()] = ValueManager::Value(
            GameCore::GovernmentTypes{static_cast<int>(index)}, discountRate, 0, horizon,
            *m_player, &GetGovernmentAnalyzers().at(index));
    }

    for (unsigned int slotIndex = 0;
         slotIndex < Definitions::GetGovernmentSlotDefinitions().GetCount(); ++slotIndex) {
        const auto * slot = Definitions::GetGovernmentSlotDefinitions().At(slotIndex);
        const GameCore::GovernmentSlotTypes slotType{static_cast<int>(slotIndex)};
        const bool allowsAnyPolicy = slot->IsAllowsAnyPolicy();
        const auto & policies = m_policyAnalyzers.get();
        const auto bestPolicy = std::max_element(
            policies.begin(), policies.end(),
            // Linux XP2 RVA 0x20317d0
            [slotType, allowsAnyPolicy](const PolicyAnalysis & left,
                                        const PolicyAnalysis & right) {
                if (allowsAnyPolicy) return left.Value() < right.Value();
                const bool leftMatches = left.SlotType() == slotType;
                const bool rightMatches = right.SlotType() == slotType;
                if (leftMatches) {
                    if (rightMatches) return left.Value() < right.Value();
                    return false;
                }
                if (rightMatches) return true;
                return left.Value() < right.Value();
            });
        if (bestPolicy == policies.end()) {
            m_bestSlotPolicyValues.edit()[slotIndex] = 0;
        } else {
            m_bestSlotPolicyValues.edit()[slotIndex] = bestPolicy->Value();
        }
    }

    m_greatWorkManager.edit().DoTurnActivate();
    if (!m_player->IsHuman()) m_greatWorkManager.edit().ExecuteRequests();

    for (GameCore::AI::Control::Handle & contract : m_managedContracts.edit()) {
        if (contract.get() != nullptr &&
            (contract->GetProgress() ==
                 GameCore::AI::Control::Contract::ContractProgress::CP_IN_PROGRESS ||
             contract->GetProgress() ==
                 GameCore::AI::Control::Contract::ContractProgress::CP_ACCEPTED) &&
            contract->Validate(*this)) {
            contract->Update(*this);
            contract->Execute(*this);
        } else {
            if (contract.get() != nullptr) contract->Update(*this);
            contract.Release();
        }
    }
    auto & contracts = m_managedContracts.edit();
    contracts.erase(std::remove(contracts.begin(), contracts.end(), nullptr), contracts.end());

    if (m_mustChangePolicies.get()) {
        m_mustChangePolicies = false;
        if (!m_player->IsHuman()) PurchaseAndSlotPolicies(GameCore::CivicTypes{-1});
    }
    (void)Context::Globals::GetGame()->GetCurrentGameTurn();
    LogPolicyScores();

    if (!m_player->IsHuman()) {
        GameCore::Emergency::Manager::Get();
        GameCore::Congress::Manager & congressManager = GameCore::Congress::Manager::Edit();
        const GameCore::Player::Congress & playerCongress =
            GameCore::Player::Congress::Get(m_player->GetID());
        ::Types::Vector<GameCore::DiscussionTypes, ::Types::LinearAlloc::Default<1u, 0u>> discussions;
        ::Types::Vector<GameCore::PlayerTypes, ::Types::LinearAlloc::Default<1u, 0u>> targets;
        ::Types::Vector<GameCore::ProposalRestrictionReasons,
                      ::Types::LinearAlloc::Default<1u, 0u>> restrictions;
        congressManager.GetDiscussionsToDecideOn(
            discussions, targets, restrictions, m_player->GetID());
        if (discussions.size() == targets.size() && discussions.size() == restrictions.size()) {
            const GameCore::FixedPoint favorDiscount =
                m_player->GetGrandStrategicAI().GetPlayerDiscount();
            for (std::size_t i = 0; i < discussions.size(); ++i) {
                const auto * discussion = Definitions::GetDiscussionDefinitions().Find(
                    static_cast<unsigned int>(discussions[i]));
                GameCore::FixedPoint emergencyValue{0};
                bool ignoreFavored = false;
                if (discussion != nullptr && discussion->GetEmergencyReference() != nullptr) {
                    emergencyValue = ValueManager::Value(
                        GameCore::EmergencyTypes{static_cast<int>(
                            discussion->GetEmergencyReference()->GetCollectionIndex())},
                        favorDiscount, 0, 30, *m_player, targets[i], ignoreFavored);
                }
                if (restrictions[i] !=
                        GameCore::ProposalRestrictionReasons::NO_RESTRICTION)
                    continue;
                if (playerCongress.GetDiplomaticFavor() <
                    Context::Globals::GetParameters()->FAVOR_COST_FOR_EMERGENCY())
                    continue;
                if (!ignoreFavored && !(emergencyValue > GameCore::FixedPoint{
                        Context::Globals::GetParameters()->FAVOR_COST_FOR_EMERGENCY() * 5}))
                    continue;

                GameCore::Player::Operations::ParameterMap parameters;
                parameters.SetVariant(0xba2f6c9fu, static_cast<int>(targets[i]));
                parameters.SetVariant(0xfb44138cu, static_cast<int>(discussions[i]));
                GameCore::Player::Operations::Request request;
                GameCore::Player::Operations::Manager::MakeRequest(
                    m_player->GetID(),
                    static_cast<GameCore::Player::Operations::Types::TypeHash>(0xe4d75de3u),
                    parameters, &request);
                if (GameCore::Player::Operations::Manager::CanStart(
                        m_player->GetID(), request, false, nullptr)) {
                    GameCore::Messages::PlayerOperation(m_player->GetID(), request).Execute();
                }
            }
        }
    }

    auto & nationalParks = GameCore::Game::NationalParks::Get();
    m_nationalParkSpots = nationalParks.GetPossibleParks(m_player->GetID());
    auto & parkSpots = m_nationalParkSpots.edit();
    ASL::StdLib::Sort::sort(parkSpots.begin(), parkSpots.end(),
        // Linux XP2 RVA 0x20334b0
        [&nationalParks](int left, int right) {
            return nationalParks.GetTourismFromParkAt(left) <
                   nationalParks.GetTourismFromParkAt(right);
        });

    m_numNaturalists = 0;
    for (const GameCore::Unit::Instance & unit : m_player->GetUnits()) {
        if (unit.GetDefinition()->GetParkCharges() > 0) ++m_numNaturalists;
    }

    if (m_player->GetCulture().GetProgressingCivic() == GameCore::CivicTypes{-1})
        QueueNextCivic(GameCore::CivicTypes{-1});

    std::stable_sort(m_civicAnalyzers.edit().begin(), m_civicAnalyzers.edit().end(),
        // Linux XP2 RVA 0x20339d0
        [](const CivicAnalysis & left, const CivicAnalysis & right) {
            return left.SoloValue() > right.SoloValue();
        });

    ::Types::Vector<GameCore::CivicTypes, ::Types::LinearAlloc::Default<1u, 0u>> desiredCivics;
    desiredCivics.reserve(m_civicAnalyzers.get().size());
    for (const CivicAnalysis & civic : m_civicAnalyzers.get()) {
        if (civic.TurnsNeeded() >= 0 && !civic.HasBoost())
            desiredCivics.push_back(civic.GoalCivic());
    }
    m_boostManager.edit().ManageBoosts(desiredCivics, "Seek Civic Boost");

    std::stable_sort(m_civicAnalyzers.edit().begin(), m_civicAnalyzers.edit().end(),
        // Linux XP2 RVA 0x2034810
        [](const CivicAnalysis & left, const CivicAnalysis & right) {
            return left.GoalCivic() < right.GoalCivic();
        });

    for (const GameCore::Unit::Instance & unit : m_player->GetUnits()) {
        if (unit.GetAiController() != -1) continue;
        if (unit.GetArchaeology().GetHomeCityID() == static_cast<GameCore::IDType>(-1))
            continue;
        if (m_player->GetCities().Find(unit.GetArchaeology().GetHomeCityID()) == nullptr)
            continue;

        const GameCore::PlotCoord unitLocation = unit.GetLocation();
        const GameCore::Map::IInstance * map = Context::Globals::GetMap();
        const GameCore::Game::Archaeology & archaeology = GameCore::Game::Archaeology::Get();
        const GameCore::Map::Player::Visibility::Instance & visibility =
            Context::Globals::GetPlayerVisibility(m_player->GetID());
        GameCore::PlotCoord bestRelicLocation;
        int bestDistance = 0;
        for (const GameCore::Game::ArchaeologicalRecord & record :
             archaeology.GetArchaeologyList()) {
            const GameCore::PlotCoord & relicLocation = record.m_kActionPlot;
            if (!visibility.IsRevealed(relicLocation)) continue;
            const auto * plot = map->GetPlot(relicLocation);
            if (plot->GetResourceType() == GameCore::ResourceTypes{-1}) continue;
            const auto owner = plot->GetOwner();
            if (owner != GameCore::PlayerTypes{-1} && owner != m_player->GetID() &&
                m_player->GetDiplomacy().IsPromiseMade(
                    owner, GameCore::PromiseTypes::PROMISE_DONT_DIG_UP_MY_ARTIFACTS,
                    nullptr, nullptr, nullptr))
                continue;
            if (plot->IsWater() && !unit.GetArchaeology().IsCanExtractSeaArtifacts())
                continue;

            const int distance = map->GetPlotDistance(unitLocation, relicLocation);
            if (!bestRelicLocation.IsValid() || distance < bestDistance) {
                bestRelicLocation = relicLocation;
                bestDistance = distance;
            }
        }
        if (!bestRelicLocation.IsValid()) continue;

        GameCore::AI::GameModifierAnalysis trigger;
        trigger.UnitList.push_back(unit.GetID());
        trigger.Plot = map->GetPlot(bestRelicLocation);
        m_player->GetSignals().OnAiUnitEvent.Dispatch(
            GameCore::AI::AI_EVENT_MANAGE_ARCHAEOLOGIST, &trigger);
    }
}

} // namespace GameCore::AI
