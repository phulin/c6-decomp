#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiCongressSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.parts/Discussion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_VotingBlocker.parts/VotingBlocker.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/Resolution.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionBestOption.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Reconstruction/src/GameCore/AI/ResolutionChoice.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAiAnalyzers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.h"
#include "Reconstruction/inc/GameCore/AI/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.parts/Handler.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Discussion.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CongressAiChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.parts/DiscussionEmergency.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAlliance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_VotingBlocker.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CivicsCommand.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerOperations.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.parts/Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.parts/WeightedVector.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "au/GameCore/AI/CultureAi.cpp.h"

#include <algorithm>

// XP2 sees the vector subscript definitions before the civic and government At methods.
template GameCore::Definition::Civic* const& std::vector<GameCore::Definition::Civic*>::operator[](size_type) const;
template GameCore::Definition::Government* const& std::vector<GameCore::Definition::Government*>::operator[](size_type) const;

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

    if (!m_player->IsBarbarian()) {
        m_offTurnSignal = m_player->GetSignals().OnOffTurnProcessing.Subscribe(
            Message::Slot(this, &CultureAi::DoOffTurn));
    } else {
        m_offTurnSignal = m_player->GetSignals().OnOffTurnProcessing.Subscribe(
            // Linux XP2 RVA 0x2032f30
            [this](ShouldContinueFunction shouldContinue) {
                if (m_doneOffTurn.get()) return OffTurnProcessingStatus::NOT_PROCESSED;
                m_doneOffTurn = true;
                return shouldContinue();
            });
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
        if (type != static_cast<LeaderTypes>(-1)) {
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

        for (uint i = 0; i < Definitions::GetCivicDefinitions().GetCount(); ++i) {
            m_civicAnalyzers.edit()[i].Initialize(static_cast<CivicTypes>(static_cast<int>(i)), m_player.get());
        }
        for (uint i = 0; i < Definitions::GetPolicyDefinitions().GetCount(); ++i) {
            m_policyAnalyzers.edit()[i].Initialize(static_cast<PolicyTypes>(static_cast<int>(i)), m_player.get());
        }
        for (uint i = 0; i < Definitions::GetResolutionDefinitions().GetCount(); ++i) {
            m_resolutionAnalyzers.edit()[i].Initialize(static_cast<ResolutionTypes>(static_cast<int>(i)), m_player.get());
        }

        auto& effectAnalyzer = Context::Globals::GetGame()->GetGlobalAi().GetEffectAnalyzer();
        auto& databaseUtility = Context::Globals::GetGame()->GetGameEffects()->GetDatabaseUtility();

        m_governmentModifiers.reserve(Definitions::GetGovernmentDefinitions().GetCount());
        const char* govtModQuery = GameEffects::DatabaseUtility::GetGovernmentModifiersSql();
        for (GameCore::Definition::Government *const& government : Definitions::GetGovernmentDefinitions()) {
            GameCore::GovernmentTypes govtType = GameCore::GovernmentTypes(government->GetCollectionIndex());
            auto modifiers = databaseUtility.GetModifierDefinitions(govtModQuery, government->GetGovernmentType());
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
            auto modifiers = databaseUtility.GetModifierDefinitions(policyModQuery, policy->GetPolicyType());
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
            auto modifiers = databaseUtility.GetModifierDefinitions(civicModQuery, civic->GetCivicType());
            m_civicModifiers.push_back();
            m_civicModifiers.back().reserve(static_cast<uint>(modifiers.size()));
            for (auto& modifier : modifiers) {
                m_civicModifiers.back().push_back();
                effectAnalyzer.InitializeModifierAnalysis(modifier, m_civicModifiers.back().back());
            }
        }
    }

    m_threadedCivicAnalyzer.Initialize(m_civicAnalyzers.edit());
    m_threadedPolicyAnalyzer.Initialize(m_policyAnalyzers.edit());
    m_threadedResolutionAnalyzer.Initialize(m_resolutionAnalyzers.edit());
    m_threadedRockbandAnalyzer.Initialize(m_rockbandAnalyzers.edit(), m_player->GetID());
}

// Linux XP2 RVA 0x202d250
void CultureAi::VoteForWorldCongressResolution(GameCore::Congress::Manager& congress) {
    if (m_player->IsHuman() || !m_player->IsMajor() || !m_player->IsAlive()) {
        return;
    }
    ::Types::Vector<ResolutionTypes, ::Types::LinearAlloc::Default<1, 0>> resolutions;
    congress.GetResolutionsToVoteOn(resolutions, m_player->GetID());
    const auto compareResolutions = [this](const ResolutionTypes& lhs, const ResolutionTypes& rhs) {
        const auto& favored = m_favoredResolutions.get();
        if (favored.at(static_cast<int>(lhs)) != 0 && favored.at(static_cast<int>(rhs)) == 0) {
            return true;
        }
        if (favored.at(static_cast<int>(lhs)) == 0 && favored.at(static_cast<int>(rhs)) != 0) {
            return false;
        }
        const auto& analyzers = m_resolutionAnalyzers.get();
        return analyzers.at(static_cast<int>(lhs)).Value() > analyzers.at(static_cast<int>(rhs)).Value();
    };
    ASL::StdLib::Sort::sort(resolutions.begin(), resolutions.end(), compareResolutions);

    const int iFavor = Player::Congress::Get(m_player->GetID()).GetDiplomaticFavor();
    int iTotalCost = 0;
    GameCore::FixedPoint xTotalValue(0);
    for (const ResolutionTypes eResolution : resolutions) {
        const int iVotes = m_resolutionAnalyzers.get().at(static_cast<int>(eResolution)).Value().AsInt() / 2;
        iTotalCost += GameCore::Rules::Economic::Get().GetFavorCostOfVotes(iVotes);
        xTotalValue += std::max(m_resolutionAnalyzers.get().at(static_cast<int>(eResolution)).Value(),
                                GameCore::FixedPoint(0));
    }
    {
        const GameCore::FixedPoint xOne(1);
        iTotalCost = std::max(1, iTotalCost);
        xTotalValue = std::max(xTotalValue, xOne);
    }
    int iRemainingFavor = iFavor;
    const GameCore::FixedPoint xFavorPercent = GameCore::FixedPoint(iFavor * 100) / xTotalValue;
    for (const ResolutionTypes eResolution : resolutions) {
        const GameCore::FixedPoint xValue = m_resolutionAnalyzers.get().at(static_cast<int>(eResolution)).Value();
        {
            const int iMaxVotes =
                std::max(GameCore::Rules::Economic::Get().GetMaxVoteswithFavor(std::max(iRemainingFavor, 0)), 0);
            GameCore::FixedPoint xVotes = xValue / 2;
            if (iTotalCost > iFavor) {
                const GameCore::FixedPoint xScaledFavor = xValue.ScaleByPercentage(xFavorPercent, nullptr);
                xVotes = GameCore::Rules::Economic::Get().GetMaxVoteswithFavor(xScaledFavor.AsInt());
            }
            const int iVotes = std::max(std::min(iMaxVotes, xVotes.AsInt()), 1);
            congress.SubmitResolutionVotes(m_player->GetID(), eResolution, iVotes);
            iRemainingFavor -= GameCore::Rules::Economic::Get().GetFavorCostOfVotes(iVotes);

            const int iOption = m_resolutionAnalyzers.get().at(static_cast<int>(eResolution)).BestOption();
            if (iOption == 1 || iOption == 2) {
                const auto& support = Game::GetInstance().GetGlobalAi().GetCongressSupport();
                GameModifierAnalysis analysis;
                support.FindTarget(
                    Definitions::GetResolutionDefinitions().At(static_cast<uint>(eResolution))->GetAITargetChooserHash(),
                    *m_player, iOption, analysis);
                if (analysis.District != static_cast<DistrictTypes>(-1)) {
                    TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.District);
                    continue;
                } else if (analysis.Feature != static_cast<FeatureTypes>(-1)) {
                    TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.Feature);
                    continue;
                } else if (analysis.Government != static_cast<GovernmentTypes>(-1)) {
                    TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.Government);
                    continue;
                } else if (analysis.GreatPersonClass != static_cast<GreatPersonClassTypes>(-1)) {
                    TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.GreatPersonClass);
                    continue;
                } else if (analysis.GreatWorkObject != static_cast<GreatWorkObjectTypes>(-1)) {
                    TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.GreatWorkObject);
                    continue;
                } else if (analysis.MinorCivType != static_cast<MinorCivBonusTypes>(-1)) {
                    TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.MinorCivType);
                    continue;
                } else if (analysis.Opponent != static_cast<PlayerTypes>(-1)) {
                    TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.Opponent);
                    continue;
                } else if (analysis.Policy != static_cast<PolicyTypes>(-1)) {
                    TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.Policy);
                    continue;
                } else if (analysis.Project != static_cast<ProjectTypes>(-1)) {
                    TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.Project);
                    continue;
                } else if (analysis.Religion != static_cast<ReligionTypes>(-1)) {
                    TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.Religion);
                    continue;
                } else if (analysis.Resource != static_cast<ResourceTypes>(-1)) {
                    TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.Resource);
                    continue;
                } else if (analysis.Yield != static_cast<YieldTypes>(-1)) {
                    TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.Yield);
                    continue;
                } else if (analysis.UnitPromotionClass != UnitPromotionClassTypes::NO_PROMOTION_CLASS) {
                    TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.UnitPromotionClass);
                    continue;
                }
            }
            m_resolutionAnalyzers.get().at(static_cast<int>(eResolution)).BestOption();
            const auto* pDefinition = Definitions::GetResolutionDefinitions().Find(static_cast<uint>(eResolution));
            const uint uiTargetKind = pDefinition->GetTargetKindHash();
            switch (uiTargetKind) {
            case 0x971e421cu:
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, static_cast<PlayerTypes>(-1));
                break;
            case 0x855d97a5u:
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, static_cast<ResourceTypes>(-1));
                break;
            case 0xdf6d7483u:
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, static_cast<FeatureTypes>(-1));
                break;
            case 0xa0ac91ecu:
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, static_cast<GreatPersonClassTypes>(-1));
                break;
            case 0x12739664u:
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, static_cast<MinorCivBonusTypes>(-1));
                break;
            case 0xa886d6d0u:
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, static_cast<GovernorTypes>(-1));
                break;
            case 0x2999974au:
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, static_cast<ReligionTypes>(-1));
                break;
            case 0x9ecbb9d8u:
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, static_cast<GreatWorkObjectTypes>(-1));
                break;
            case 0x080d3734u:
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, static_cast<DistrictTypes>(-1));
                break;
            case 0xd8a30267u:
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, static_cast<BuildingTypes>(-1));
                break;
            case 0x5f149060u:
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, static_cast<GovernmentTypes>(-1));
                break;
            case 0xef09d10bu:
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, static_cast<ProjectTypes>(-1));
                break;
            case 0x9bccf485u:
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, static_cast<UnitOperationTypes>(-1));
                break;
            case 0xff7a3d6fu:
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, static_cast<PolicyTypes>(-1));
                break;
            case 0xb1ee7844u:
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, static_cast<YieldTypes>(-1));
                break;
            case 0x3fb57bdbu:
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, UnitPromotionClassTypes::NO_PROMOTION_CLASS);
                break;
            }
        }
        const int iFavorLeft = std::max(iRemainingFavor, 0); // unused, as is the second BestOption call above
    }
    BidOnWorldCongressResolution(congress);
}

// Linux XP2 RVA 0x202de80
void CultureAi::BidOnWorldCongressResolution(GameCore::Congress::Manager& congress) {
    if (m_player->IsHuman() || !m_player->IsMajor() || !m_player->IsAlive()) {
        return;
    }
    ::Types::Vector<const Congress::Discussion*, ::Types::LinearAlloc::Default<1, 0>> discussions;
    ::Types::Vector<VotingRestrictionReasons, ::Types::LinearAlloc::Default<1, 0>> restrictions;
    congress.GetDiscussionsToVoteOn(discussions, restrictions, m_player->GetID());
    int iFavor = Player::Congress::Get(m_player->GetID()).GetDiplomaticFavor();
    const GameCore::FixedPoint xDiscount = m_player->GetGrandStrategicAI().GetPlayerDiscount();
    int iDiscussion = 0;
    for (const auto& pDiscussion : discussions) {
        const auto* pDefinition =
            Definitions::GetDiscussionDefinitions().Find(static_cast<uint>(pDiscussion->GetDiscussionType()));
        GameCore::FixedPoint xValue(0);
        bool bIgnoreFavored = false;
        if (pDefinition) {
            if (const auto* pEmergency = pDefinition->GetEmergencyReference()) {
                const EmergencyTypes eEmergency = static_cast<EmergencyTypes>(pEmergency->GetCollectionIndex());
                xValue = ValueManager::Value(eEmergency, xDiscount, 0, 30,
                                             *m_player, static_cast<PlayerTypes>(pDiscussion->GetTarget()), bIgnoreFavored);
            }
        }
        const int iMaxVotes = std::max(0, GameCore::Rules::Economic::Get().GetMaxVoteswithFavor(std::max(0, iFavor)));
        int iVotes = std::max(
            1, std::min(iMaxVotes, GameCore::Rules::Economic::Get().GetMaxVoteswithFavor(xValue.Abs().AsInt() / 2)));
        int iSide = xValue > 0;
        if (xValue < 0 && static_cast<int>(m_player->GetID()) != pDiscussion->GetTarget()) {
            iVotes = std::min(iVotes, 1);
        }
        if (xValue == 0) {
            iSide = Game::GetInstance().GetRandNum(2, "Random World Congress Discussion Side");
            iVotes = Game::GetInstance().GetRandNum(3, "Random World Congress Discussion Votes") + 1;
            iVotes = std::min(iVotes, iMaxVotes);
        }
        const auto* pFavoredDefinition =
            Definitions::GetDiscussionDefinitions().Find(static_cast<uint>(pDiscussion->GetDiscussionType()));
        if (!pFavoredDefinition) {
            continue;
        }
        const DiscussionTypes eDiscussion = static_cast<DiscussionTypes>(pFavoredDefinition->GetCollectionIndex());
        if (!bIgnoreFavored) {
            if (IsDiscussionFavored(eDiscussion)) {
                iSide = 1;
            } else if (IsDiscussionDisfavored(eDiscussion)) {
                iSide = 0;
            }
        }
        const int iSignedVotes = (iSide ? 1 : -1) * iVotes;
        if (iSignedVotes != 0) {
            const auto* pBlocker =
                Definitions::GetVotingBlockerDefinitions().Find(static_cast<uint>(restrictions[iDiscussion]));
            const bool bUpvote = iSide != 0;
            if (!pBlocker) {
                congress.SubmitVotes(m_player->GetID(), *pDiscussion, iSignedVotes);
                iFavor = Player::Congress::Get(m_player->GetID()).GetDiplomaticFavor();
            } else if (!bUpvote) {
                if (!pBlocker->IsNoDownvote()) {
                    congress.SubmitVotes(m_player->GetID(), *pDiscussion, iSignedVotes);
                    iFavor = Player::Congress::Get(m_player->GetID()).GetDiplomaticFavor();
                } else if (!pBlocker->IsNoUpvote()) {
                    congress.SubmitVotes(m_player->GetID(), *pDiscussion, 1);
                    iFavor = Player::Congress::Get(m_player->GetID()).GetDiplomaticFavor();
                }
            } else {
                if (!pBlocker->IsNoUpvote()) {
                    congress.SubmitVotes(m_player->GetID(), *pDiscussion, iSignedVotes);
                    iFavor = Player::Congress::Get(m_player->GetID()).GetDiplomaticFavor();
                } else if (!pBlocker->IsNoDownvote()) {
                    congress.SubmitVotes(m_player->GetID(), *pDiscussion, -1);
                    iFavor = Player::Congress::Get(m_player->GetID()).GetDiplomaticFavor();
                }
            }
        }
        ++iDiscussion;
    }
}

// Linux XP2 RVA 0x202e530
void CultureAi::ChooseWorldCongressResolutionOptions(GameCore::Congress::Manager& congress) {
    if (m_player->IsHuman() || !m_player->IsMajor() || !m_player->IsAlive()) {
        return;
    }
    ::Types::Vector<ResolutionTypes, ::Types::LinearAlloc::Default<1, 0>> resolutions;
    congress.GetResolutionsToDecideOn(resolutions, m_player->GetID());
    for (const auto& eResolution : resolutions) {
        const int iOption = m_resolutionAnalyzers.get().at(static_cast<int>(eResolution)).BestOption();
        if (iOption == 1 || iOption == 2) {
            const auto& support = Game::GetInstance().GetGlobalAi().GetCongressSupport();
            GameModifierAnalysis analysis;
            support.FindTarget(
                Definitions::GetResolutionDefinitions().At(static_cast<uint>(eResolution))->GetAITargetChooserHash(),
                *m_player, iOption, analysis);
            if (analysis.Opponent != static_cast<PlayerTypes>(-1)) {
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.Opponent);
                continue;
            } else if (analysis.Resource != static_cast<ResourceTypes>(-1)) {
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.Resource);
                continue;
            } else if (analysis.Religion != static_cast<ReligionTypes>(-1)) {
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.Religion);
                continue;
            } else if (analysis.GreatWorkObject != static_cast<GreatWorkObjectTypes>(-1)) {
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.GreatWorkObject);
                continue;
            } else if (analysis.Policy != static_cast<PolicyTypes>(-1)) {
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.Policy);
                continue;
            } else if (analysis.Government != static_cast<GovernmentTypes>(-1)) {
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.Government);
                continue;
            }
        }
        const auto* pDefinition = Definitions::GetResolutionDefinitions().Find(static_cast<uint>(eResolution));
        const uint uiTargetKind = pDefinition->GetTargetKindHash();
        switch (uiTargetKind) {
        case 0x971e421cu:
            Congress::Manager::Edit().SubmitResolutionDecisionFromUi(m_player->GetID(), eResolution, static_cast<PlayerTypes>(0), 1);
            break;
        case 0x855d97a5u:
            Congress::Manager::Edit().SubmitResolutionDecisionFromUi(m_player->GetID(), eResolution, static_cast<ResourceTypes>(0), 1);
            break;
        case 0xdf6d7483u:
            Congress::Manager::Edit().SubmitResolutionDecisionFromUi(m_player->GetID(), eResolution, static_cast<FeatureTypes>(0), 1);
            break;
        case 0xa0ac91ecu:
            Congress::Manager::Edit().SubmitResolutionDecisionFromUi(m_player->GetID(), eResolution, static_cast<GreatPersonClassTypes>(0), 1);
            break;
        case 0x12739664u:
            Congress::Manager::Edit().SubmitResolutionDecisionFromUi(m_player->GetID(), eResolution, static_cast<MinorCivBonusTypes>(0), 1);
            break;
        case 0xa886d6d0u:
            Congress::Manager::Edit().SubmitResolutionDecisionFromUi(m_player->GetID(), eResolution, static_cast<GovernorTypes>(0), 1);
            break;
        case 0x2999974au:
            Congress::Manager::Edit().SubmitResolutionDecisionFromUi(m_player->GetID(), eResolution, static_cast<ReligionTypes>(0), 1);
            break;
        case 0x9ecbb9d8u:
            Congress::Manager::Edit().SubmitResolutionDecisionFromUi(m_player->GetID(), eResolution, static_cast<GreatWorkObjectTypes>(0), 1);
            break;
        case 0x080d3734u:
            Congress::Manager::Edit().SubmitResolutionDecisionFromUi(m_player->GetID(), eResolution, static_cast<DistrictTypes>(0), 1);
            break;
        case 0xd8a30267u:
            Congress::Manager::Edit().SubmitResolutionDecisionFromUi(m_player->GetID(), eResolution, static_cast<BuildingTypes>(0), 1);
            break;
        case 0x5f149060u:
            Congress::Manager::Edit().SubmitResolutionDecisionFromUi(m_player->GetID(), eResolution, static_cast<GovernmentTypes>(0), 1);
            break;
        case 0xef09d10bu:
            Congress::Manager::Edit().SubmitResolutionDecisionFromUi(m_player->GetID(), eResolution, static_cast<ProjectTypes>(0), 1);
            break;
        case 0xff7a3d6fu:
            Congress::Manager::Edit().SubmitResolutionDecisionFromUi(m_player->GetID(), eResolution, static_cast<PolicyTypes>(0), 1);
            break;
        case 0xb1ee7844u:
            Congress::Manager::Edit().SubmitResolutionDecisionFromUi(m_player->GetID(), eResolution, static_cast<YieldTypes>(0), 1);
            break;
        case 0x3fb57bdbu:
            Congress::Manager::Edit().SubmitResolutionDecisionFromUi(m_player->GetID(), eResolution, static_cast<UnitPromotionClassTypes>(0), 1);
            break;
        }
    }
}

// Linux XP2 RVA 0x202ecb0
void CultureAi::GetBestCivicsToResearch(uint numCivics, GameCore::FixedPoint minScore,
                                        ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>>& civics,
                                        ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>& scores) const {
    civics.clear();
    scores.clear();
    GameCore::FixedPoint xLowest(minScore);
    Context::Globals::GetMap();
    for (const auto& analysis : m_civicAnalyzers.get()) {
        if (analysis.GoalCivic() == static_cast<CivicTypes>(-1) || !m_player->GetCulture().CanProgress(analysis.GoalCivic())) {
            continue;
        }
        const uint uiCivic =
            Definitions::GetCivicDefinitions().At(static_cast<uint>(analysis.GoalCivic()))->GetTypeHash();
        const GameCore::FixedPoint xValue = analysis.Value();
        if (xValue <= minScore || (scores.size() >= numCivics && xValue < xLowest)) {
            break;
        }
        if (scores.size() < numCivics) {
            xLowest = scores.size() == 0 ? xValue : std::min(xLowest, xValue);
            civics.push_back(uiCivic);
            scores.push_back(xValue.AsInt());
        } else {
            const int iLowest = static_cast<uint>(std::min_element(scores.begin(), scores.end()) - scores.begin());
            civics[iLowest] = uiCivic;
            scores[iLowest] = xValue.AsInt();
            xLowest = *std::min_element(scores.begin(), scores.end());
        }
    }
}

// Linux XP2 RVA 0x20310b0
void CultureAi::InitializePostLoad() {
    for (auto& handle : m_managedContracts.edit()) handle.InitializePostLoad();
}

// Linux XP2 RVA 0x2031270
void CultureAi::LogPolicyScores() {
    auto* pLog = Context::Globals::GetLogging()->GetLogFile(0xbbf4c665u);
    if (!pLog || !pLog->IsEnabled()) {
        return;
    }
    const auto& policies = Definitions::GetPolicyDefinitions();
    const auto& civics = Definitions::GetCivicDefinitions();
    policies.GetCount();
    const int iTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    for (const auto& analysis : m_civicAnalyzers.get()) {
        if (analysis.TurnsNeeded() >= 0) {
            pLog->Message("%d, %d, Civic, %s, %3.1f, %d", iTurn, m_player->GetID(),
                          civics.At(static_cast<uint>(analysis.GoalCivic()))->GetCivicType(),
                          analysis.Value().AsFloat(), analysis.TurnsNeeded());
        }
    }
    for (const auto& analysis : m_policyAnalyzers.get()) {
        if (analysis.Value() > 0) {
            pLog->Message("%d, %d, Policies, %s, %3.1f", iTurn, m_player->GetID(),
                          policies.At(static_cast<uint>(analysis.Policy()))->GetPolicyType(),
                          analysis.Value().AsFloat());
        }
    }
}

// Linux XP2 RVA 0x202cf80
int CultureAi::EstimatedTimeToResearch(GameCore::CivicTypes civic) const {
    int numTurns = 0;
    if (civic != static_cast<GameCore::CivicTypes>(-1)) {
        const auto& analyzers = m_civicAnalyzers.get();
        const auto index = static_cast<std::size_t>(civic);
        if (!analyzers[index].IsOwned()) {
            if (analyzers[index].TurnsNeeded() > 0) {
                numTurns = analyzers[index].TurnsNeeded();
            } else {
                numTurns = 500;
            }

    auto&& r_ = m_player.get()->GetCulture();
            const GameCore::CivicTypes currentResearch = static_cast<GameCore::CivicTypes>(r_.GetProgressingCivic());
            if (numTurns <= 499
                && analyzers[index].NextCivicNeeded() != currentResearch
                && analyzers[index].GoalCivic() != currentResearch) {
                numTurns += r_.GetTurnsLeftOnCurrentCivic();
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
    if (m_nationalParkSpots.get().size() == 0) return 0;
    return Game::NationalParks::Get().GetTourismFromParkAt(m_nationalParkSpots.get().at(0));
}

// Linux XP2 RVA 0x202d1d0
GameCore::FixedPoint CultureAi::GetGreatWorkValue(GameCore::GreatWorkListIndex gw, bool fromMe) const {
    const GameCore::FixedPoint gwValue = m_greatWorkManager.get().GetGreatWorkValue(gw);
    if (gwValue > GameCore::FixedPoint{5000} && !fromMe) return GameCore::FixedPoint{0};
    return gwValue;
}

} // namespace GameCore::AI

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

// Linux XP2 RVA 0x202cf60
const GameCore::Player::Culture & CultureAi::GetCulture() const {
    return m_player->GetCulture();
}

// Linux XP2 RVA 0x202d110
GameCore::FixedPoint CultureAi::GetValueOfPolicy(GameCore::PolicyTypes policy) const {
    if (policy != static_cast<GameCore::PolicyTypes>(-1)) {
        return m_policyAnalyzers.get()[static_cast<int>(policy)].Value();
    }
    return GameCore::FixedPoint{0};
}

// Linux XP2 RVA 0x202b230
GameCore::FixedPoint CultureAi::CivicValue(GameCore::CivicTypes civic) const {
    if (civic == static_cast<GameCore::CivicTypes>(-1)) return ValueManager::INVALID_PV;
    return m_civicAnalyzers.get()[static_cast<int>(civic)].Value();
}

// Linux XP2 RVA 0x20307c0
bool CultureAi::ReceiveContract(GameCore::AI::Control::Handle & contract) {
    if (contract->Validate(*this)) {
        m_managedContracts.edit().push_back(contract);
        return true;
    }
    return false;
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
            GameCore::DiscussionTypes discussion = static_cast<GameCore::DiscussionTypes>(static_cast<int>(discussionDef->GetCollectionIndex()));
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
            GameCore::DiscussionTypes discussion = static_cast<GameCore::DiscussionTypes>(static_cast<int>(discussionDef->GetCollectionIndex()));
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
    {
        const auto bestCivic = std::max_element(
            m_civicAnalyzers.get().begin(), m_civicAnalyzers.get().end(),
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

        if (bestCivic != m_civicAnalyzers.get().end() && culture.CanProgress(bestCivic->NextCivicNeeded())) {
            culture.EditCivicQueue().PushBack(bestCivic->NextCivicNeeded());
            return;
        }
    }

    const int civicsCount = Definitions::GetCivicDefinitions().GetCount();
    GameCore::Random::RandomNumberDelegate random = fastdelegate::MakeDelegate(
        Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
    GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10> possibleCivics;
    possibleCivics.reserve(static_cast<unsigned int>(civicsCount));
    for (int i = 0; i < civicsCount; ++i) {
        const GameCore::CivicTypes civic = static_cast<GameCore::CivicTypes>(i);
        if (!culture.HasCivic(civic) && culture.CanProgress(civic))
            possibleCivics.push_back(civic, 1);
    }
    if (possibleCivics.size() > 0) {
        const GameCore::CivicTypes nextCivic =
            possibleCivics.ChooseAtRandom(&random, "Random Civic Choice");
        auto * log = Context::Globals::GetLogging()->GetLogFile(0xbbf4c665u);
        if (log != nullptr && log->IsEnabled() && completedCivic != static_cast<GameCore::CivicTypes>(-1)) {
            const auto & civicDefinitions = Definitions::GetCivicDefinitions();
            const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
            log->Message("%d, %d, RANDOMLY CHOSEN CIVIC, %s", turn, m_player->GetID(),
                         civicDefinitions.At(static_cast<unsigned int>(completedCivic))->GetCivicType());
        }
        culture.EditCivicQueue().PushBack(nextCivic);
    }
}

// Linux XP2 RVA 0x2030810
GameCore::AI::OffTurnProcessingStatus CultureAi::DoOffTurn(
    GameCore::AI::ShouldContinueFunction shouldContinue) {
    if ((!m_doneOffTurn.get() || !HasAnalyzedCivicTree() || !HasAnalyzedPolicyTree()) && m_player->GetGrandStrategicAI().GetUnitProduction().IsReady()) {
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
    return OffTurnProcessingStatus::NOT_PROCESSED;
}

// Linux XP2 RVA 0x20300c0
void CultureAi::PurchaseAndSlotPolicies(GameCore::CivicTypes completedCivic) {
    if (m_player->IsHuman() || !m_player->IsMajor()) return;

    auto * log = Context::Globals::GetLogging()->GetLogFile(0xbbf4c665u);
    if (log != nullptr && log->IsEnabled() &&
        completedCivic != static_cast<GameCore::CivicTypes>(-1)) {
        const auto & civicDefinitions = Definitions::GetCivicDefinitions();
        const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
        log->Message("%d, %d, Completed Civic, %s", turn, m_player->GetID(),
                         civicDefinitions.At(static_cast<unsigned int>(completedCivic))->GetCivicType());
    }

    if (completedCivic != static_cast<GameCore::CivicTypes>(-1)) {
        const auto & policies = m_policyAnalyzers.get();
        const auto bestPolicy = std::max_element(
            policies.begin(), policies.end(),
            // Linux XP2 RVA 0x2031980
            [](const PolicyAnalysis & left, const PolicyAnalysis & right) {
                return right.Value() > left.Value();
            });
        if (bestPolicy == policies.end() || bestPolicy->Value() < GameCore::FixedPoint{0}) {
            m_mustChangePolicies = true;
            return;
        }
    }

    if (m_changingGovernment) return;
    const auto & allGovts = Definitions::GetGovernmentDefinitions();
    const int numGovernments = allGovts.GetCount();
    GameCore::GovernmentTypes bestGovernment = static_cast<GameCore::GovernmentTypes>(-1);
    GameCore::FixedPoint bestValue{0};
    const GameCore::FixedPoint discountRate = m_player->GetGrandStrategicAI().GetPlayerDiscount();
    m_changingGovernment = true;
    for (int i = 0; i < numGovernments; ++i) {
        const GameCore::GovernmentTypes govtType = static_cast<GameCore::GovernmentTypes>(i);
        if (!GetCulture().CanChangeGovernment(govtType) &&
            GetCulture().GetCurrentGovernment() != govtType)
            continue;
        const auto * const & government = allGovts.At(static_cast<unsigned int>(i));
        const GameCore::FixedPoint govtValue = ValueManager::Value(
            govtType, discountRate, 0,
            Context::Globals::GetGame()->GetGlobalAi().GetHorizon(ValueHorizon::SHORT),
            *m_player,
            &m_governmentModifiers[static_cast<std::size_t>(i)]);
        if (bestGovernment == static_cast<GameCore::GovernmentTypes>(-1) || govtValue > bestValue) {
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
            log->Message("%d, %d, Government Change, %s", turn, m_player->GetID(),
                         governments.At(static_cast<unsigned int>(bestGovernment))->GetGovernmentType());
        }
    }

    const int numSlots = GetCulture().GetNumPolicySlots();
    const int numPolicies = Definitions::GetPolicyDefinitions().GetCount();
    for (int slot = 0; slot < numSlots; ++slot) {
        GameCore::PolicyTypes bestPolicy = static_cast<GameCore::PolicyTypes>(-1);
        const GameCore::PolicyTypes originalPolicy = GetCulture().GetSlotPolicy(slot);
        GameCore::FixedPoint bestPolicyScore = originalPolicy == static_cast<GameCore::PolicyTypes>(-1)
            ? GameCore::FixedPoint{-1}
            : m_policyAnalyzers.get()[static_cast<std::size_t>(originalPolicy)].Value();
        if (originalPolicy != static_cast<GameCore::PolicyTypes>(-1)) {
            if (!GetCulture().IsPolicyObsolete(originalPolicy)) {
                bestPolicy = originalPolicy;
            } else {
                bestPolicyScore = -1;
            }
        }

        for (int i = 0; i < numPolicies; ++i) {
            const GameCore::PolicyTypes policy = static_cast<GameCore::PolicyTypes>(i);
            if (m_policyAnalyzers.get()[static_cast<std::size_t>(i)].Value() > bestPolicyScore &&
                GetCulture().CanSlotPolicy(policy, slot) &&
                !GetCulture().IsPolicyObsolete(policy)) {
                bestPolicy = policy;
                bestPolicyScore = m_policyAnalyzers.get()[static_cast<std::size_t>(i)].Value();
            }
        }

        if (bestPolicy == static_cast<GameCore::PolicyTypes>(-1)) continue;
        if (bestPolicy != originalPolicy) {
            GameCore::Messages::CivicsCommand message(
                m_player->GetID(), GameCore::Messages::CivicsCommand::ENACT_POLICY,
                static_cast<int>(bestPolicy), slot);
            message.Execute();
        }
        if (log != nullptr && log->IsEnabled()) {
            const auto & policies = Definitions::GetPolicyDefinitions();
            const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
            log->Message("%d, %d, Slot Policy, %s, %d", turn, m_player->GetID(),
                         policies.At(static_cast<unsigned int>(bestPolicy))->GetPolicyType(), bestPolicyScore.AsInt());
        }
    }
    m_changingGovernment = false;
}

// Linux XP2 RVA 0x202ef80
void CultureAi::DoTurnActivate(GameCore::AI::Control::ControlPriority priority,
                               bool firstActivation) {
    if (priority != m_priority.get() || !firstActivation) return;

    for (CivicAnalysis & civic : m_civicAnalyzers.edit()) {
        civic.CalculateFullValue(m_civicAnalyzers.get(),
            m_favoredCivics.get()[static_cast<std::size_t>(civic.GoalCivic())]);
    }

    GameCore::AI::GlobalAi & globalAi = Context::Globals::GetGame()->GetGlobalAi();
    for (const auto & government : Definitions::GetGovernmentDefinitions()) {
        m_govtValues.edit()[government->GetCollectionIndex()] = ValueManager::Value(
            static_cast<GameCore::GovernmentTypes>(static_cast<int>(government->GetCollectionIndex())),
            m_player->GetGrandStrategicAI().GetPlayerDiscount(), 0,
            globalAi.GetHorizon(ValueHorizon::STANDARD), *m_player,
            &GetGovernmentAnalyzers().at(government->GetCollectionIndex()));
    }

    for (unsigned int slotIndex = 0;
         slotIndex < Definitions::GetGovernmentSlotDefinitions().GetCount(); ++slotIndex) {
        const auto * slot = Definitions::GetGovernmentSlotDefinitions().At(slotIndex);
        const GameCore::GovernmentSlotTypes slotType = static_cast<GameCore::GovernmentSlotTypes>(static_cast<int>(slotIndex));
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
    m_managedContracts.edit().erase(
        std::remove(m_managedContracts.edit().begin(), m_managedContracts.edit().end(), nullptr),
        m_managedContracts.edit().end());

    if (m_mustChangePolicies.get()) {
        m_mustChangePolicies = false;
        if (!m_player->IsHuman()) PurchaseAndSlotPolicies(static_cast<GameCore::CivicTypes>(-1));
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
        if (discussions.size() != targets.size() || discussions.size() != restrictions.size())
            return;
        const GameCore::FixedPoint favorDiscount =
            m_player->GetGrandStrategicAI().GetPlayerDiscount();
        for (std::size_t i = 0; i < discussions.size(); ++i) {
            const auto * discussion = Definitions::GetDiscussionDefinitions().Find(
                static_cast<unsigned int>(discussions[i]));
            GameCore::FixedPoint emergencyValue{0};
            bool ignoreFavored = false;
            const auto* emergency = discussion ? discussion->GetEmergencyReference() : nullptr;
            if (emergency) {
                emergencyValue = ValueManager::Value(
                    static_cast<GameCore::EmergencyTypes>(static_cast<int>(
                        emergency->GetCollectionIndex())),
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

            GameCore::Player::Operations::Request request;
            GameCore::Player::Operations::ParameterMap parameters;
            parameters.SetVariant(0xba2f6c9fu, static_cast<int>(targets[i]));
            parameters.SetVariant(0xfb44138cu, static_cast<int>(discussions[i]));
            GameCore::Player::Operations::Manager::MakeRequest(
                m_player->GetID(),
                static_cast<GameCore::Player::Operations::Types::TypeHash>(0xe4d75de3u),
                parameters, &request);
            if (GameCore::Player::Operations::Manager::CanStart(
                    m_player->GetID(), request, false, nullptr)) {
                GameCore::Messages::PlayerOperation discussionOp(m_player->GetID(), request);
                discussionOp.Execute();
            }
        }
    }

    auto & nationalParks = GameCore::Game::NationalParks::Get();
    m_nationalParkSpots = nationalParks.GetPossibleParks(m_player->GetID());
    ASL::StdLib::Sort::sort(m_nationalParkSpots.edit().begin(), m_nationalParkSpots.edit().end(),
        // Linux XP2 RVA 0x20334b0
        [&nationalParks](int left, int right) {
            return nationalParks.GetTourismFromParkAt(left) <
                   nationalParks.GetTourismFromParkAt(right);
        });

    m_numNaturalists = 0;
    for (const GameCore::Unit::Instance & unit : m_player->GetUnits()) {
        if (unit.GetDefinition()->GetParkCharges() > 0) ++m_numNaturalists;
    }

    if (m_player->GetCulture().GetProgressingCivic() == static_cast<GameCore::CivicTypes>(-1))
        QueueNextCivic(static_cast<GameCore::CivicTypes>(-1));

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
        if (unit.GetAiController() != -1 ||
            unit.GetArchaeology().GetHomeCityID() == static_cast<GameCore::IDType>(-1))
            continue;
        const auto* homeCity = m_player->GetCities().Find(unit.GetArchaeology().GetHomeCityID());
        if (!homeCity) continue;

        const GameCore::PlotCoord& unitLocation = unit.GetLocation();
        const GameCore::Map::IInstance * map = Context::Globals::GetMap();
        int bestDistance = 0;
        GameCore::PlotCoord bestRelicLocation;
        const GameCore::Game::Archaeology & archaeology = GameCore::Game::Archaeology::Get();
        const GameCore::Map::Player::Visibility::Instance & visibility =
            Context::Globals::GetPlayerVisibility(m_player->GetID());
        for (const GameCore::Game::ArchaeologicalRecord & record :
             archaeology.GetArchaeologyList()) {
            const GameCore::PlotCoord & relicLocation = record.m_kActionPlot;
            if (!visibility.IsRevealed(relicLocation) ||
                map->GetPlot(relicLocation)->GetResourceType() == static_cast<GameCore::ResourceTypes>(-1))
                continue;
            const auto * plot = map->GetPlot(relicLocation);
            if (plot->GetOwner() != static_cast<GameCore::PlayerTypes>(-1) && plot->GetOwner() != m_player->GetID() &&
                m_player->GetDiplomacy().IsPromiseMade(
                    plot->GetOwner(), GameCore::PromiseTypes::PROMISE_DONT_DIG_UP_MY_ARTIFACTS,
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

#include "Reconstruction/inc/AutoVariableBodies.hpp"
