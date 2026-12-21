#include "GameCore/ParentPtr.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CivicAnalysis.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/AI/PolicyAnalysis.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/ResolutionAnalysis.hpp"
#include "GameCore/AI/RockBandAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/CongressAiChange.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/EmergencyAlliance_XP2.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Messages/CivicsCommand.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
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
    if (!m_player.IsNULL()) {
        m_turnActivatedSignal.Unsubscribe();
        m_startTurnSignal.Unsubscribe();
        m_offTurnSignal.Unsubscribe();
        m_civicCompletedSignal.Unsubscribe();
        m_policySlotsChangedSignal.Unsubscribe();
        m_receivedContractSignal.Unsubscribe();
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
    m_doneOffTurn.edit() = false;
    m_managedContracts.edit().clear();
    m_nationalParkSpots.edit().clear();
    m_numNaturalists.edit() = 0;
    m_mustChangePolicies.edit() = false;
    m_changingGovernment = false;
    m_greatWorkManager.edit().Initialize(player);
    InitArchive();
    InitializeLists();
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

// Linux XP2 RVA 0x210e430
::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & CultureAi::EditFavoredResolutions() {
    return m_favoredResolutions.edit();
}

// Linux XP2 RVA 0x210e4c0
::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & CultureAi::EditFavoredDiscussions() {
    return m_favoredDiscussions.edit();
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
}

} // namespace GameCore::AI
