#include "GameCore/Message/Functions.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/Player/Operations/Request.hpp"
#include "Types/Vector.inl"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CivicAnalysis.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/Control/Contract.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/AI/PolicyAnalysis.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/ResolutionAnalysis.hpp"
#include "GameCore/AI/RockBandAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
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
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "FixedPointT.inl"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Messages/CivicsCommand.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Utilities/Queue.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameEffects/Instance.hpp"

namespace GameCore::AI {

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

} // namespace GameCore::AI
