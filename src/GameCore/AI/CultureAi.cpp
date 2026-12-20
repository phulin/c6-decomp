#include "GameCore/AI/CultureAi.hpp"
#include "Simulation/Components/Context.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Messages/CivicsCommand.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "ASL/StdLib/Sort.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/CongressAiChange.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/EmergencyAlliance_XP2.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Message/Functions.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"
#include "GameCore/Utilities/Queue.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "Serialization/GameStream.hpp"
#include "Simulation/TurnEffects.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include <algorithm>
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Quests/Upkeep.hpp"

namespace GameCore::AI {

const Game::Culture& CultureAi::civicRules() const {
    return AI::civicRules(*m_player);
}

void CultureAi::SubmitPolicyAnalysis(GlobalAi& ai) {
    // CultureAi::DoOffTurn, policy stage at 0x2030d21.
    m_doneOffTurn.edit() = true;
    ai.SubmitJob(m_threadedPolicyAnalyzer, "Policy Tree Analysis");
}

// Linux XP2 RVA 0x1fe50e0
bool CultureAi::HasAnalyzedPolicyTree() const {
    return m_threadedPolicyAnalyzer.IsUpdated() && m_doneOffTurn.m_value;
}

// Linux XP2 RVA 0x20292f0
void CultureAi::InitArchive() {
    m_syncArchive.SetID(m_player->IsParticipant()
        ? Player::ComponentID{GameCore::PlayerTypes(m_player->GetID()), 0, Player::ComponentID::AI_CULTURE}.GetBits()
        : UINT32_MAX);
}

// Linux XP2 RVA 0x20293b0
void CultureAi::InitializeLists() {
    auto* player = m_player.edit();
    const auto& slot = player->game->config.GetPlayerConfiguration(player->GetID());
    const bool barbarian = slot.level == Simulation::Initialization::barbarian;
    if (player->culture_ai == this && !slot.IsHuman() && (slot.IsMinor() || barbarian || player->IsFreeCities(player->game->config))) {
        if (auto* control = player->ai_control) {
            control->owner = player;
            control->players = player->game->player_view.storage;
        }
        if (!player->player_signals) player->player_signals = std::make_unique<Player::Signals>();
        auto& signals = player->GetSignals();
        m_turnActivatedSignal = signals.turn_activate.SubscribeHandle([this](int priority, bool first) {
            DoTurnActivate(Control::ControlPriority{priority}, first);
        });
        // Linux XP2 RVA 0x2032cc0
        m_startTurnSignal = signals.start_new_turn.Subscribe([this](const Control::ControlPriority&) {
            m_threadedCivicAnalyzer.ResetTurn();
            m_threadedPolicyAnalyzer.ResetTurn();
            m_threadedResolutionAnalyzer.ResetTurn();
            m_threadedRockbandAnalyzer.ResetTurn();
            m_greatWorkManager.edit().ResetTurn();
            m_doneOffTurn.edit() = false;
            return true;
        });
        // Linux XP2 RVA 0x2032e00
        m_civicCompletedSignal = signals.civic_completed.SubscribeHandle([this](int civic) {
            PurchaseAndSlotPolicies(CivicTypes{civic});
            QueueNextCivic(CivicTypes{civic});
        });
        m_policySlotsChangedSignal = signals.government_policy_slots_changed.SubscribeHandle([this](int civic) {
            PurchaseAndSlotPolicies(CivicTypes{civic});
        });
        m_receivedContractSignal = signals.received_new_contract.Subscribe(Message::Slot(this, &CultureAi::ReceiveContract));
        if (barbarian) {
            // Linux XP2 RVA 0x2032f30
            m_offTurnSignal = signals.off_turn_processing.Subscribe([this](ShouldContinueFunction shouldContinue) {
                if (m_doneOffTurn.m_value) return OffTurnProcessingStatus::NOT_PROCESSED;
                m_doneOffTurn.edit() = true;
                return shouldContinue();
            });
        } else {
            m_offTurnSignal = signals.off_turn_processing.Subscribe(Message::Slot(this, &CultureAi::DoOffTurn));
        }
        auto* components = player->game->components;
        if (auto* manager = components ? Emergency::Manager::Edit(*components) : nullptr;
            manager && manager->events) {
            auto listen = [this](auto& signal, auto callback) {
                return signal.SubscribeHandle([this, callback](int target, int type, int turn) {
                    (this->*callback)(PlayerTypes{target}, EmergencyTypes{type}, turn);
                });
            };
            m_emergencyStarted = listen(manager->events->started, &CultureAi::OnEmergencyStarts);
            m_emergencyEnded = listen(manager->events->ended, &CultureAi::OnEmergencyEnds);
        }
    }
    m_boostManager.edit().Initialize(player, 3);
    const auto pseudoYields = Definitions::GetPseudoYieldDefinitions().GetCount();
    m_congressPseudoYieldPreferences.edit().assign(pseudoYields, FixedPoint{0});
    m_pseudoYieldPreferences.edit().assign(pseudoYields, FixedPoint{0});
    const auto& civics = Definitions::GetCivicDefinitions();
    m_bestSlotPolicyValues.edit().assign(Definitions::GetGovernmentSlotDefinitions().GetCount(), FixedPoint{0});
    auto& rows = m_civicAnalyzers.edit();
    rows.assign(civics.GetCount(), CivicAnalysis{});
    const auto& policies = Definitions::GetPolicyDefinitions();
    auto& policyRows = m_policyAnalyzers.edit();
    policyRows.assign(policies.GetCount(), PolicyAnalysis{});
    const auto& resolutions = Definitions::GetResolutionDefinitions();
    auto& resolutionRows = m_resolutionAnalyzers.edit();
    resolutionRows.assign(resolutions.GetCount(), ResolutionAnalysis{});
    const auto& governments = Definitions::GetGovernmentDefinitions();
    m_govtValues.edit().assign(governments.GetCount(), FixedPoint{0});
    m_favoredCivics.edit().assign(civics.GetCount(), false);
    m_favoredPolicies.edit().assign(Definitions::GetPolicyDefinitions().GetCount(), false);
    m_favoredResolutions.edit().assign(Definitions::GetResolutionDefinitions().GetCount(), 0);
    m_favoredDiscussions.edit().assign(Definitions::GetDiscussionDefinitions().GetCount(), 0);
    if (GlobalAi::HasAiPersonality(player)) {
        const auto leader = GlobalAi::GetLeaderType(player);
        if (leader != LeaderTypes{-1}) {
            const auto* name = Definitions::GetLeaderDefinitions().At(static_cast<unsigned>(leader))->GetLeaderType();
            auto& global = Context::Globals::GetGame()->GetGlobalAi();
            const CivilizationTypes civ{player->GetCivilizationType(player->game->config)};
            const HandicapTypes handicap{player->difficulty};
            global.GetCivicsHandler().ExecuteLeaderQuery(m_favoredCivics.edit(), name, civ, handicap);
            global.GetPoliciesHandler().ExecuteLeaderQuery(m_favoredPolicies.edit(), name, civ, handicap);
            global.GetResolutionHandler().ExecuteLeaderQuery(m_favoredResolutions.edit(), name, civ, handicap);
            global.GetDiscussionHandler().ExecuteLeaderQuery(m_favoredDiscussions.edit(), name, civ, handicap);
        }
    }
    for (unsigned i = 0; i < civics.GetCount(); ++i)
        rows[i].Initialize(CivicTypes{static_cast<int>(i)}, m_player.get());

    for (unsigned i = 0; i < policies.GetCount(); ++i)
        policyRows[i].Initialize(PolicyTypes{static_cast<int>(i)}, player);

    for (unsigned i = 0; i < resolutions.GetCount(); ++i)
        resolutionRows[i].Initialize(ResolutionTypes{static_cast<int>(i)}, player);

    using GameEffects::DatabaseUtility;
    m_governmentModifiers.clear();
    m_governmentModifiers.reserve(governments.GetCount());
    const auto* govtQuery = DatabaseUtility::GetGovernmentModifiersSql();
    for (const auto& govt : governments)
        Simulation::AICities::AppendTreeModifiers(m_governmentModifiers, govtQuery, govt->GetGovernmentType());
    m_policyModifiers.clear();
    m_policyModifiers.reserve(policies.GetCount());
    const auto* policyQuery = DatabaseUtility::GetPolicyModifiersSql();
    for (const auto& policy : policies)
        Simulation::AICities::AppendTreeModifiers(m_policyModifiers, policyQuery, policy->GetPolicyType());
    m_civicModifiers.clear();
    m_civicModifiers.reserve(civics.GetCount());
    const auto* civicQuery = DatabaseUtility::GetCivicModifiersSql();
    for (const auto& civic : civics)
        Simulation::AICities::AppendTreeModifiers(m_civicModifiers, civicQuery, civic->GetCivicType());
    m_threadedCivicAnalyzer.Initialize(rows);
    m_threadedPolicyAnalyzer.Initialize(policyRows);
    m_threadedResolutionAnalyzer.Initialize(resolutionRows);
    m_threadedRockbandAnalyzer.Initialize(m_rockbandAnalyzers.edit(), PlayerTypes{player->GetID()});
}

// Linux XP2 RVA 0x202b230
FixedPoint CultureAi::CivicValue(CivicTypes civic) const {
    if (civic == CivicTypes{-1}) return FixedPoint::FromRaw(Simulation::AICities::invalid_value);
    return m_civicAnalyzers.m_value[static_cast<int>(civic)].Value();
}

// Linux XP2 RVA 0x202bd40
CultureAi::CultureAi()
    : m_syncArchive(*this, "AI::CultureAi", Simulation::Components::CurrentArchiveSync()),
      m_doneOffTurn("m_doneOffTurn", m_syncArchive, false),
      m_priority("m_priority", m_syncArchive, Control::ControlPriority{2}),
      m_favoredCivics("m_favoredCivics", m_syncArchive),
      m_favoredPolicies("m_favoredPolicies", m_syncArchive),
      m_favoredResolutions("m_favoredResolutions", m_syncArchive),
      m_favoredDiscussions("m_favoredDiscussions", m_syncArchive),
      m_managedContracts("m_managedContracts", m_syncArchive),
      m_boostManager("m_boostManager", m_syncArchive),
      m_congressPseudoYieldPreferences("m_congressPseudoYieldPreferences", m_syncArchive),
      m_pseudoYieldPreferences("m_pseudoYieldPreferences", m_syncArchive),
      m_bestSlotPolicyValues("m_bestSlotPolicyValues", m_syncArchive),
      m_nationalParkSpots("m_nationalParkSpots", m_syncArchive),
      m_numNaturalists("m_numNaturalists", m_syncArchive, 0),
      m_mustChangePolicies("m_mustChangePolicies", m_syncArchive, false),
      m_greatWorkManager("m_greatWorkManager", m_syncArchive),
      m_changingGovernment(false),
      m_civicAnalyzers("m_civicAnalyzers", m_syncArchive),
      m_policyAnalyzers("m_policyAnalyzers", m_syncArchive),
      m_resolutionAnalyzers("m_resolutionAnalyzers", m_syncArchive),
      m_rockbandAnalyzers("m_rockbandAnalyzers", m_syncArchive),
      m_govtValues("m_govtValues", m_syncArchive) {}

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

// Linux XP2 RVA 0x202cf40
GameCore::Player::Culture & CultureAi::GetCulture() {
    return *m_player->EditCulture();
}

// Linux XP2 RVA 0x202cf60
const GameCore::Player::Culture & CultureAi::GetCulture() const {
    return *m_player->GetCulture();
}

// Linux XP2 RVA 0x202cf80
int CultureAi::EstimatedTimeToResearch(GameCore::CivicTypes civic) const {
    if (civic == CivicTypes{-1}) return 0;
    const auto& analysis = m_civicAnalyzers.m_value[static_cast<int>(civic)];
    if (analysis.IsOwned()) return 0;
    const int turns = analysis.TurnsNeeded() > 0 ? analysis.TurnsNeeded() : 500;
    const auto* culture = m_player->GetCulture();
    const CivicTypes current{culture->GetProgressingCivic()};
    if (turns >= 500 || analysis.NextCivicNeeded() == current || analysis.GoalCivic() == current) return turns;
    const auto* upkeep = m_player->active_upkeep();
    if (!upkeep && current != CivicTypes{-1}) throw std::logic_error("missing active civic yield inputs");
    const int delay = upkeep ? culture->GetTurnsLeftOnCurrentCivic(upkeep->civic_rules, upkeep->culture_turn.yield) : -1;
    return static_cast<int>(static_cast<unsigned>(turns) + delay);
}

// Linux XP2 RVA 0x202d070
void CultureAi::IncreasePriority(GameCore::CivicTypes civic, GameCore::FixedPoint amount) {
    auto& row = m_civicAnalyzers.edit()[static_cast<unsigned>(civic)];
    if (row.Value().raw >= 0) row.Increase(amount);
}

// Linux XP2 RVA 0x202d110
GameCore::FixedPoint CultureAi::GetValueOfPolicy(GameCore::PolicyTypes policy) const {
    if (policy == PolicyTypes{-1}) return {};
    return m_policyAnalyzers.m_value[static_cast<unsigned>(policy)].Value();
}

void CultureAi::RefreshParkSpots(const Game::NationalParks& parks) {
    const auto candidates = parks.GetPossibleParks(m_player->GetID());
    auto& spots = m_nationalParkSpots.edit();
    spots.resize(candidates.size());
    std::copy(candidates.begin(), candidates.end(), spots.begin());
    // Linux XP2 RVA 0x20334b0
    const auto less = [&parks](int a, int b) {
        return parks.GetTourismFromParkAt(a) < parks.GetTourismFromParkAt(b);
    };
    Simulation::Detail::AslSort(std::span<int>(spots.data(), spots.size()), spots.size(), less);
}

// Linux XP2 RVA 0x202d150
int CultureAi::GetBestParkSpot() const {
    const auto& spots = m_nationalParkSpots.m_value;
    return spots.empty() ? -1 : spots.at(0);
}

// Linux XP2 RVA 0x202d180
int CultureAi::GetBestParkTourism() const {
    const auto& spots = m_nationalParkSpots.m_value;
    if (spots.empty()) return 0;
    const auto* game = m_player->game;
    const auto* parks = game && game->components ? Game::NationalParks::Get(*game->components) : nullptr;
    if (!parks) throw std::logic_error("park tourism requires NationalParks");
    return parks->GetTourismFromParkAt(spots.at(0));
}

// Linux XP2 RVA 0x202d1d0
FixedPointT<8> CultureAi::GetGreatWorkValue(GameCore::GreatWorkListIndex gw, bool fromMe) const {
    const auto value = m_greatWorkManager.m_value.GetGreatWorkValue(gw);
    if (value.raw > 5000 * 256 && !fromMe) return {};
    return value;
}

// XP2 pending 0x202d250
void CultureAi::VoteForWorldCongressResolution(GameCore::Congress::Manager & congress) {
    /* XP2 assembly
    0x202d250: push   rbp
    0x202d251: push   r15
    0x202d253: push   r14
    0x202d255: push   r13
    0x202d257: push   r12
    0x202d259: push   rbx
    0x202d25a: sub    rsp,0x168
    0x202d261: mov    r14,rsi
    0x202d264: mov    rbp,rdi
    0x202d267: lea    rbx,[rbp+0x98]
    0x202d26e: mov    rdi,rbx
    0x202d271: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d276: mov    rdi,rax
    0x202d279: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x202d27e: test   al,al
    0x202d280: jne    202ddf3
    0x202d286: mov    rdi,rbx
    0x202d289: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d28e: mov    rdi,rax
    0x202d291: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x202d296: test   al,al
    0x202d298: je     202ddf3
    0x202d29e: mov    rdi,rbx
    0x202d2a1: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d2a6: mov    rdi,rax
    0x202d2a9: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x202d2ae: test   al,al
    0x202d2b0: je     202ddf3
    0x202d2b6: lea    rdi,[rsp+0x68]
    0x202d2bb: call   1e61100 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x202d2c0: mov    rdi,rbx
    0x202d2c3: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d2c8: mov    rdi,rax
    0x202d2cb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202d2d0: lea    rsi,[rsp+0x68]
    0x202d2d5: mov    rdi,r14
    0x202d2d8: mov    edx,eax
    0x202d2da: call   1e07730 <GameCore::Congress::Manager::GetResolutionsToVoteOn(Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::PlayerTypes) const@plt>
    0x202d2df: mov    QWORD PTR [rsp+0x18],r14
    0x202d2e4: lea    r14,[rsp+0x68]
    0x202d2e9: mov    rdi,r14
    0x202d2ec: call   1f6d6f0 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202d2f1: mov    r15,rax
    0x202d2f4: mov    rdi,r14
    0x202d2f7: call   1ee5170 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202d2fc: mov    rdi,r15
    0x202d2ff: mov    rsi,rax
    0x202d302: mov    rdx,rbp
    0x202d305: call   202de60 <void ASL::StdLib::Sort::sort<GameCore::ResolutionTypes*, GameCore::AI::CultureAi::VoteForWorldCongressResolution(GameCore::Congress::Manager&)::$_9>(GameCore::ResolutionTypes*, GameCore::ResolutionTypes*, GameCore::AI::CultureAi::VoteForWorldCongressResolution(GameCore::Congress::Manager&)::$_9)>
    0x202d30a: mov    rdi,rbx
    0x202d30d: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d312: mov    rdi,rax
    0x202d315: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202d31a: mov    edi,eax
    0x202d31c: call   1f57ce0 <GameCore::Player::Congress::Get(GameCore::PlayerTypes)@plt>
    0x202d321: mov    rdi,rax
    0x202d324: call   1f83fa0 <GameCore::Player::Congress::GetDiplomaticFavor() const@plt>
    0x202d329: mov    DWORD PTR [rsp+0x2c],eax
    0x202d32d: mov    QWORD PTR [rsp+0x8],rbx
    0x202d332: mov    QWORD PTR [rsp+0x50],rbp
    0x202d337: lea    rdi,[rsp+0x28]
    0x202d33c: xor    r15d,r15d
    0x202d33f: xor    esi,esi
    0x202d341: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202d346: lea    rbx,[rsp+0x68]
    0x202d34b: mov    rdi,rbx
    0x202d34e: call   1f6d6f0 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202d353: mov    r14,rax
    0x202d356: mov    rdi,rbx
    0x202d359: call   1ee5170 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202d35e: mov    QWORD PTR [rsp+0x10],rax
    0x202d363: cmp    r14,rax
    0x202d366: je     202d41f
    0x202d36c: mov    rax,QWORD PTR [rsp+0x50]
    0x202d371: lea    rax,[rax+0x548]
    0x202d378: mov    QWORD PTR [rsp+0x30],rax
    0x202d37d: xor    r15d,r15d
    0x202d380: lea    r12,[rsp+0x88]
    0x202d388: lea    rbp,[rsp+0x40]
    0x202d38d: nop    DWORD PTR [rax]
    0x202d390: movsxd r13,DWORD PTR [r14]
    0x202d393: mov    rdi,QWORD PTR [rsp+0x30]
    0x202d398: mov    rsi,r13
    0x202d39b: call   1f62840 <Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x202d3a0: mov    rdi,r12
    0x202d3a3: mov    rsi,rax
    0x202d3a6: call   1fac230 <GameCore::AI::ResolutionAnalysis::Value() const@plt>
    0x202d3ab: mov    rdi,r12
    0x202d3ae: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x202d3b3: mov    ebx,eax
    0x202d3b5: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x202d3ba: mov    esi,ebx
    0x202d3bc: shr    esi,0x1f
    0x202d3bf: add    esi,ebx
    0x202d3c1: sar    esi,1
    0x202d3c3: mov    rdi,rax
    0x202d3c6: call   1e23e30 <GameCore::Rules::Economic::Instance::GetFavorCostOfVotes(int)@plt>
    0x202d3cb: mov    ebx,eax
    0x202d3cd: mov    rdi,QWORD PTR [rsp+0x30]
    0x202d3d2: mov    rsi,r13
    0x202d3d5: call   1f62840 <Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x202d3da: mov    rdi,r12
    0x202d3dd: mov    rsi,rax
    0x202d3e0: call   1fac230 <GameCore::AI::ResolutionAnalysis::Value() const@plt>
    0x202d3e5: xor    esi,esi
    0x202d3e7: mov    rdi,rbp
    0x202d3ea: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202d3ef: add    r15d,ebx
    0x202d3f2: mov    rdi,r12
    0x202d3f5: mov    rsi,rbp
    0x202d3f8: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x202d3fd: test   al,al
    0x202d3ff: mov    rsi,r12
    0x202d402: cmovne rsi,rbp
    0x202d406: lea    rdi,[rsp+0x28]
    0x202d40b: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x202d410: add    r14,0x4
    0x202d414: cmp    QWORD PTR [rsp+0x10],r14
    0x202d419: jne    202d390
    0x202d41f: lea    rbx,[rsp+0x88]
    0x202d427: mov    r14d,0x1
    0x202d42d: mov    esi,0x1
    0x202d432: mov    rdi,rbx
    0x202d435: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202d43a: test   r15d,r15d
    0x202d43d: cmovg  r14d,r15d
    0x202d441: lea    rbp,[rsp+0x28]
    0x202d446: mov    rdi,rbp
    0x202d449: mov    rsi,rbx
    0x202d44c: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x202d451: test   al,al
    0x202d453: cmove  rbx,rbp
    0x202d457: mov    rdi,rbp
    0x202d45a: mov    rsi,rbx
    0x202d45d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x202d462: imul   esi,DWORD PTR [rsp+0x2c],0x64
    0x202d467: lea    rdi,[rsp+0x58]
    0x202d46c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202d471: lea    rdi,[rsp+0x40]
    0x202d476: lea    rsi,[rsp+0x58]
    0x202d47b: lea    rdx,[rsp+0x28]
    0x202d480: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x202d485: lea    rbx,[rsp+0x68]
    0x202d48a: mov    rdi,rbx
    0x202d48d: call   1f6d6f0 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202d492: mov    rbp,rax
    0x202d495: mov    rdi,rbx
    0x202d498: call   1ee5170 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202d49d: mov    QWORD PTR [rsp+0x80],rax
    0x202d4a5: cmp    rbp,rax
    0x202d4a8: mov    rbx,QWORD PTR [rsp+0x18]
    0x202d4ad: je     202dddc
    0x202d4b3: mov    rax,QWORD PTR [rsp+0x50]
    0x202d4b8: lea    r15,[rax+0x548]
    0x202d4bf: lea    r13,[rsp+0x20]
    0x202d4c4: mov    eax,DWORD PTR [rsp+0x2c]
    0x202d4c8: mov    DWORD PTR [rsp+0x30],eax
    0x202d4cc: mov    DWORD PTR [rsp+0x44],r14d
    0x202d4d1: mov    QWORD PTR [rsp+0x48],r15
    0x202d4d6: movsxd r12,DWORD PTR [rbp+0x0]
    0x202d4da: mov    rdi,r15
    0x202d4dd: mov    rsi,r12
    0x202d4e0: call   1f62840 <Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x202d4e5: mov    rdi,r13
    0x202d4e8: mov    rsi,rax
    0x202d4eb: call   1fac230 <GameCore::AI::ResolutionAnalysis::Value() const@plt>
    0x202d4f0: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x202d4f5: mov    ecx,DWORD PTR [rsp+0x30]
    0x202d4f9: test   ecx,ecx
    0x202d4fb: mov    esi,0x0
    0x202d500: cmovns esi,ecx
    0x202d503: mov    rdi,rax
    0x202d506: call   1eb5cd0 <GameCore::Rules::Economic::Instance::GetMaxVoteswithFavor(int)@plt>
    0x202d50b: mov    ebx,eax
    0x202d50d: test   ebx,ebx
    0x202d50f: mov    eax,0x0
    0x202d514: cmovs  ebx,eax
    0x202d517: mov    DWORD PTR [rsp+0x64],ebx
    0x202d51b: mov    esi,0x2
    0x202d520: lea    r13,[rsp+0x88]
    0x202d528: mov    rdi,r13
    0x202d52b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202d530: lea    rdi,[rsp+0x38]
    0x202d535: lea    rsi,[rsp+0x20]
    0x202d53a: mov    rdx,r13
    0x202d53d: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x202d542: mov    QWORD PTR [rsp+0x10],rbp
    0x202d547: cmp    r14d,DWORD PTR [rsp+0x2c]
    0x202d54c: jle    202d588
    0x202d54e: xor    ecx,ecx
    0x202d550: mov    rdi,r13
    0x202d553: lea    rsi,[rsp+0x20]
    0x202d558: lea    rdx,[rsp+0x40]
    0x202d55d: call   1e7c870 <FixedPointT<8u>::ScaleByPercentage(FixedPointT<8u> const&, bool*) const@plt>
    0x202d562: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x202d567: mov    rbp,rax
    0x202d56a: mov    rdi,r13
    0x202d56d: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x202d572: mov    rdi,rbp
    0x202d575: mov    esi,eax
    0x202d577: call   1eb5cd0 <GameCore::Rules::Economic::Instance::GetMaxVoteswithFavor(int)@plt>
    0x202d57c: lea    rdi,[rsp+0x38]
    0x202d581: mov    esi,eax
    0x202d583: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x202d588: lea    rdi,[rsp+0x38]
    0x202d58d: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x202d592: mov    ebp,eax
    0x202d594: cmp    ebp,ebx
    0x202d596: jl     202d59c
    0x202d598: mov    ebp,DWORD PTR [rsp+0x64]
    0x202d59c: test   ebp,ebp
    0x202d59e: mov    eax,0x1
    0x202d5a3: cmovle ebp,eax
    0x202d5a6: mov    rdi,QWORD PTR [rsp+0x8]
    0x202d5ab: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d5b0: mov    rdi,rax
    0x202d5b3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202d5b8: mov    rbx,QWORD PTR [rsp+0x18]
    0x202d5bd: mov    rdi,rbx
    0x202d5c0: mov    esi,eax
    0x202d5c2: mov    edx,r12d
    0x202d5c5: mov    ecx,ebp
    0x202d5c7: call   1e846b0 <GameCore::Congress::Manager::SubmitResolutionVotes(GameCore::PlayerTypes, GameCore::ResolutionTypes, int)@plt>
    0x202d5cc: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x202d5d1: mov    rdi,rax
    0x202d5d4: mov    esi,ebp
    0x202d5d6: call   1e23e30 <GameCore::Rules::Economic::Instance::GetFavorCostOfVotes(int)@plt>
    0x202d5db: mov    ebp,eax
    0x202d5dd: mov    rdi,r15
    0x202d5e0: mov    rsi,r12
    0x202d5e3: call   1f62840 <Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x202d5e8: mov    rdi,rax
    0x202d5eb: call   1fab060 <GameCore::AI::ResolutionAnalysis::BestOption() const@plt>
    0x202d5f0: mov    rdi,r15
    0x202d5f3: mov    r15d,eax
    0x202d5f6: add    eax,0xffffffff
    0x202d5f9: cmp    eax,0x1
    0x202d5fc: mov    DWORD PTR [rsp+0x60],ebp
    0x202d600: ja     202d9dc
    0x202d606: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x202d60b: mov    rdi,rax
    0x202d60e: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x202d613: mov    rdi,rax
    0x202d616: call   1f58e50 <GameCore::AI::GlobalAi::GetCongressSupport() const@plt>
    0x202d61b: mov    rbp,rax
    0x202d61e: mov    rdi,r13
    0x202d621: call   1eb9b30 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis()@plt>
    0x202d626: call   1e62050 <GameCore::Definitions::GetResolutionDefinitions()@plt>
    0x202d62b: mov    rdi,rax
    0x202d62e: mov    esi,r12d
    0x202d631: call   1ef09f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::At(unsigned int) const@plt>
    0x202d636: mov    rdi,rax
    0x202d639: call   1f7edb0 <GameCore::Definition::Resolution::GetAITargetChooserHash() const@plt>
    0x202d63e: mov    ebx,eax
    0x202d640: mov    rdi,QWORD PTR [rsp+0x8]
    0x202d645: call   1f374d0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator*()@plt>
    0x202d64a: mov    rdi,rbp
    0x202d64d: mov    esi,ebx
    0x202d64f: mov    rbx,QWORD PTR [rsp+0x18]
    0x202d654: mov    rdx,rax
    0x202d657: mov    ecx,r15d
    0x202d65a: mov    r8,r13
    0x202d65d: call   1e9f360 <GameCore::AI::CongressSupport::FindTarget(unsigned int, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&) const@plt>
    0x202d662: cmp    DWORD PTR [rsp+0xa4],0xffffffff
    0x202d66a: je     202d69b
    0x202d66c: mov    rdi,QWORD PTR [rsp+0x8]
    0x202d671: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d676: mov    rdi,rax
    0x202d679: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202d67e: mov    r8d,DWORD PTR [rsp+0xa4]
    0x202d686: mov    rdi,rbx
    0x202d689: mov    esi,eax
    0x202d68b: mov    edx,r12d
    0x202d68e: mov    ecx,r15d
    0x202d691: call   1e23de0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::DistrictTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::DistrictTypes)@plt>
    0x202d696: jmp    202d7e6
    0x202d69b: cmp    DWORD PTR [rsp+0xa8],0xffffffff
    0x202d6a3: je     202d6d4
    0x202d6a5: mov    rdi,QWORD PTR [rsp+0x8]
    0x202d6aa: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d6af: mov    rdi,rax
    0x202d6b2: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202d6b7: mov    r8d,DWORD PTR [rsp+0xa8]
    0x202d6bf: mov    rdi,rbx
    0x202d6c2: mov    esi,eax
    0x202d6c4: mov    edx,r12d
    0x202d6c7: mov    ecx,r15d
    0x202d6ca: call   1fafb30 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::FeatureTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::FeatureTypes)@plt>
    0x202d6cf: jmp    202d7e6
    0x202d6d4: cmp    DWORD PTR [rsp+0xb0],0xffffffff
    0x202d6dc: je     202d70d
    0x202d6de: mov    rdi,QWORD PTR [rsp+0x8]
    0x202d6e3: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d6e8: mov    rdi,rax
    0x202d6eb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202d6f0: mov    r8d,DWORD PTR [rsp+0xb0]
    0x202d6f8: mov    rdi,rbx
    0x202d6fb: mov    esi,eax
    0x202d6fd: mov    edx,r12d
    0x202d700: mov    ecx,r15d
    0x202d703: call   1e16230 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::GovernmentTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::GovernmentTypes)@plt>
    0x202d708: jmp    202d7e6
    0x202d70d: cmp    DWORD PTR [rsp+0xf4],0xffffffff
    0x202d715: je     202d746
    0x202d717: mov    rdi,QWORD PTR [rsp+0x8]
    0x202d71c: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d721: mov    rdi,rax
    0x202d724: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202d729: mov    r8d,DWORD PTR [rsp+0xf4]
    0x202d731: mov    rdi,rbx
    0x202d734: mov    esi,eax
    0x202d736: mov    edx,r12d
    0x202d739: mov    ecx,r15d
    0x202d73c: call   1ec7ac0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::GreatPersonClassTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::GreatPersonClassTypes)@plt>
    0x202d741: jmp    202d7e6
    0x202d746: cmp    DWORD PTR [rsp+0xb8],0xffffffff
    0x202d74e: je     202d77c
    0x202d750: mov    rdi,QWORD PTR [rsp+0x8]
    0x202d755: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d75a: mov    rdi,rax
    0x202d75d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202d762: mov    r8d,DWORD PTR [rsp+0xb8]
    0x202d76a: mov    rdi,rbx
    0x202d76d: mov    esi,eax
    0x202d76f: mov    edx,r12d
    0x202d772: mov    ecx,r15d
    0x202d775: call   1ea02f0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::GreatWorkObjectTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::GreatWorkObjectTypes)@plt>
    0x202d77a: jmp    202d7e6
    0x202d77c: cmp    DWORD PTR [rsp+0xc4],0xffffffff
    0x202d784: je     202d7b2
    0x202d786: mov    rdi,QWORD PTR [rsp+0x8]
    0x202d78b: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d790: mov    rdi,rax
    0x202d793: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202d798: mov    r8d,DWORD PTR [rsp+0xc4]
    0x202d7a0: mov    rdi,rbx
    0x202d7a3: mov    esi,eax
    0x202d7a5: mov    edx,r12d
    0x202d7a8: mov    ecx,r15d
    0x202d7ab: call   1e36950 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::MinorCivBonusTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::MinorCivBonusTypes)@plt>
    0x202d7b0: jmp    202d7e6
    0x202d7b2: cmp    DWORD PTR [rsp+0xc8],0xffffffff
    0x202d7ba: je     202d821
    0x202d7bc: mov    rdi,QWORD PTR [rsp+0x8]
    0x202d7c1: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d7c6: mov    rdi,rax
    0x202d7c9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202d7ce: mov    r8d,DWORD PTR [rsp+0xc8]
    0x202d7d6: mov    rdi,rbx
    0x202d7d9: mov    esi,eax
    0x202d7db: mov    edx,r12d
    0x202d7de: mov    ecx,r15d
    0x202d7e1: call   1f11db0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::PlayerTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::PlayerTypes)@plt>
    0x202d7e6: mov    rdi,r13
    0x202d7e9: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x202d7ee: mov    rbp,QWORD PTR [rsp+0x10]
    0x202d7f3: mov    r14d,DWORD PTR [rsp+0x44]
    0x202d7f8: mov    r15,QWORD PTR [rsp+0x48]
    0x202d7fd: mov    eax,DWORD PTR [rsp+0x60]
    0x202d801: sub    DWORD PTR [rsp+0x30],eax
    0x202d805: add    rbp,0x4
    0x202d809: cmp    QWORD PTR [rsp+0x80],rbp
    0x202d811: lea    r13,[rsp+0x20]
    0x202d816: jne    202d4d6
    0x202d81c: jmp    202dddc
    0x202d821: cmp    DWORD PTR [rsp+0xcc],0xffffffff
    0x202d829: je     202d867
    0x202d82b: mov    rdi,QWORD PTR [rsp+0x8]
    0x202d830: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d835: mov    rdi,rax
    0x202d838: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202d83d: mov    rbx,QWORD PTR [rsp+0x18]
    0x202d842: lea    rbp,[rsp+0x88]
    0x202d84a: mov    r8d,DWORD PTR [rsp+0xcc]
    0x202d852: mov    rdi,rbx
    0x202d855: mov    esi,eax
    0x202d857: mov    edx,r12d
    0x202d85a: mov    ecx,r15d
    0x202d85d: call   1efa7f0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::PolicyTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::PolicyTypes)@plt>
    0x202d862: jmp    202d9bd
    0x202d867: cmp    DWORD PTR [rsp+0xf0],0xffffffff
    0x202d86f: je     202d8ad
    0x202d871: mov    rdi,QWORD PTR [rsp+0x8]
    0x202d876: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d87b: mov    rdi,rax
    0x202d87e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202d883: mov    rbx,QWORD PTR [rsp+0x18]
    0x202d888: lea    rbp,[rsp+0x88]
    0x202d890: mov    r8d,DWORD PTR [rsp+0xf0]
    0x202d898: mov    rdi,rbx
    0x202d89b: mov    esi,eax
    0x202d89d: mov    edx,r12d
    0x202d8a0: mov    ecx,r15d
    0x202d8a3: call   1e7c300 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::ProjectTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::ProjectTypes)@plt>
    0x202d8a8: jmp    202d9bd
    0x202d8ad: cmp    DWORD PTR [rsp+0xd0],0xffffffff
    0x202d8b5: je     202d8f3
    0x202d8b7: mov    rdi,QWORD PTR [rsp+0x8]
    0x202d8bc: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d8c1: mov    rdi,rax
    0x202d8c4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202d8c9: mov    rbx,QWORD PTR [rsp+0x18]
    0x202d8ce: lea    rbp,[rsp+0x88]
    0x202d8d6: mov    r8d,DWORD PTR [rsp+0xd0]
    0x202d8de: mov    rdi,rbx
    0x202d8e1: mov    esi,eax
    0x202d8e3: mov    edx,r12d
    0x202d8e6: mov    ecx,r15d
    0x202d8e9: call   1f0e3b0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::ReligionTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::ReligionTypes)@plt>
    0x202d8ee: jmp    202d9bd
    0x202d8f3: cmp    DWORD PTR [rsp+0xd4],0xffffffff
    0x202d8fb: je     202d939
    0x202d8fd: mov    rdi,QWORD PTR [rsp+0x8]
    0x202d902: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d907: mov    rdi,rax
    0x202d90a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202d90f: mov    rbx,QWORD PTR [rsp+0x18]
    0x202d914: lea    rbp,[rsp+0x88]
    0x202d91c: mov    r8d,DWORD PTR [rsp+0xd4]
    0x202d924: mov    rdi,rbx
    0x202d927: mov    esi,eax
    0x202d929: mov    edx,r12d
    0x202d92c: mov    ecx,r15d
    0x202d92f: call   1e7aab0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::ResourceTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::ResourceTypes)@plt>
    0x202d934: jmp    202d9bd
    0x202d939: cmp    DWORD PTR [rsp+0xec],0xffffffff
    0x202d941: je     202d97c
    0x202d943: mov    rdi,QWORD PTR [rsp+0x8]
    0x202d948: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d94d: mov    rdi,rax
    0x202d950: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202d955: mov    rbx,QWORD PTR [rsp+0x18]
    0x202d95a: lea    rbp,[rsp+0x88]
    0x202d962: mov    r8d,DWORD PTR [rsp+0xec]
    0x202d96a: mov    rdi,rbx
    0x202d96d: mov    esi,eax
    0x202d96f: mov    edx,r12d
    0x202d972: mov    ecx,r15d
    0x202d975: call   1e6b2e0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::YieldTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::YieldTypes)@plt>
    0x202d97a: jmp    202d9bd
    0x202d97c: cmp    DWORD PTR [rsp+0xe0],0xffffffff
    0x202d984: je     202d9c5
    0x202d986: mov    rdi,QWORD PTR [rsp+0x8]
    0x202d98b: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d990: mov    rdi,rax
    0x202d993: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202d998: mov    rbx,QWORD PTR [rsp+0x18]
    0x202d99d: lea    rbp,[rsp+0x88]
    0x202d9a5: mov    r8d,DWORD PTR [rsp+0xe0]
    0x202d9ad: mov    rdi,rbx
    0x202d9b0: mov    esi,eax
    0x202d9b2: mov    edx,r12d
    0x202d9b5: mov    ecx,r15d
    0x202d9b8: call   1e31710 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::UnitPromotionClassTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::UnitPromotionClassTypes)@plt>
    0x202d9bd: mov    rdi,rbp
    0x202d9c0: jmp    202d7e9
    0x202d9c5: lea    rdi,[rsp+0x88]
    0x202d9cd: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x202d9d2: mov    rbx,QWORD PTR [rsp+0x18]
    0x202d9d7: mov    rdi,QWORD PTR [rsp+0x48]
    0x202d9dc: mov    rsi,r12
    0x202d9df: call   1f62840 <Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x202d9e4: mov    rdi,rax
    0x202d9e7: call   1fab060 <GameCore::AI::ResolutionAnalysis::BestOption() const@plt>
    0x202d9ec: call   1e62050 <GameCore::Definitions::GetResolutionDefinitions()@plt>
    0x202d9f1: mov    r14d,DWORD PTR [rsp+0x44]
    0x202d9f6: mov    rdi,rax
    0x202d9f9: mov    esi,r12d
    0x202d9fc: call   1f47b40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::Find(unsigned int) const@plt>
    0x202da01: mov    rdi,rax
    0x202da04: call   1f3c0e0 <GameCore::Definition::Resolution::GetTargetKindHash() const@plt>
    0x202da09: cmp    eax,0xdf6d7482
    0x202da0e: jg     202da6e
    0x202da10: cmp    eax,0xa0ac91eb
    0x202da15: mov    rbp,QWORD PTR [rsp+0x10]
    0x202da1a: jg     202dacc
    0x202da20: cmp    eax,0x9bccf484
    0x202da25: jg     202db68
    0x202da2b: cmp    eax,0x855d97a5
    0x202da30: je     202dc74
    0x202da36: cmp    eax,0x971e421c
    0x202da3b: jne    202d7f8
    0x202da41: mov    rdi,QWORD PTR [rsp+0x8]
    0x202da46: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202da4b: mov    rdi,rax
    0x202da4e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202da53: mov    r8d,0xffffffff
    0x202da59: mov    rdi,rbx
    0x202da5c: mov    esi,eax
    0x202da5e: mov    edx,r12d
    0x202da61: mov    ecx,r15d
    0x202da64: call   1f11db0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::PlayerTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::PlayerTypes)@plt>
    0x202da69: jmp    202d7f8
    0x202da6e: cmp    eax,0x12739663
    0x202da73: mov    rbp,QWORD PTR [rsp+0x10]
    0x202da78: jg     202db1a
    0x202da7e: cmp    eax,0xff7a3d6e
    0x202da83: jg     202dbab
    0x202da89: cmp    eax,0xdf6d7483
    0x202da8e: je     202dca1
    0x202da94: cmp    eax,0xef09d10b
    0x202da99: jne    202d7f8
    0x202da9f: mov    rdi,QWORD PTR [rsp+0x8]
    0x202daa4: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202daa9: mov    rdi,rax
    0x202daac: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202dab1: mov    r8d,0xffffffff
    0x202dab7: mov    rdi,rbx
    0x202daba: mov    esi,eax
    0x202dabc: mov    edx,r12d
    0x202dabf: mov    ecx,r15d
    0x202dac2: call   1e7c300 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::ProjectTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::ProjectTypes)@plt>
    0x202dac7: jmp    202d7f8
    0x202dacc: cmp    eax,0xb1ee7843
    0x202dad1: jg     202dbee
    0x202dad7: cmp    eax,0xa0ac91ec
    0x202dadc: je     202dcce
    0x202dae2: cmp    eax,0xa886d6d0
    0x202dae7: jne    202d7f8
    0x202daed: mov    rdi,QWORD PTR [rsp+0x8]
    0x202daf2: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202daf7: mov    rdi,rax
    0x202dafa: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202daff: mov    r8d,0xffffffff
    0x202db05: mov    rdi,rbx
    0x202db08: mov    esi,eax
    0x202db0a: mov    edx,r12d
    0x202db0d: mov    ecx,r15d
    0x202db10: call   1ef8b10 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::GovernorTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::GovernorTypes)@plt>
    0x202db15: jmp    202d7f8
    0x202db1a: cmp    eax,0x3fb57bda
    0x202db1f: jg     202dc31
    0x202db25: cmp    eax,0x12739664
    0x202db2a: je     202dcfb
    0x202db30: cmp    eax,0x2999974a
    0x202db35: jne    202d7f8
    0x202db3b: mov    rdi,QWORD PTR [rsp+0x8]
    0x202db40: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202db45: mov    rdi,rax
    0x202db48: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202db4d: mov    r8d,0xffffffff
    0x202db53: mov    rdi,rbx
    0x202db56: mov    esi,eax
    0x202db58: mov    edx,r12d
    0x202db5b: mov    ecx,r15d
    0x202db5e: call   1f0e3b0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::ReligionTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::ReligionTypes)@plt>
    0x202db63: jmp    202d7f8
    0x202db68: cmp    eax,0x9bccf485
    0x202db6d: je     202dd28
    0x202db73: cmp    eax,0x9ecbb9d8
    0x202db78: jne    202d7f8
    0x202db7e: mov    rdi,QWORD PTR [rsp+0x8]
    0x202db83: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202db88: mov    rdi,rax
    0x202db8b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202db90: mov    r8d,0xffffffff
    0x202db96: mov    rdi,rbx
    0x202db99: mov    esi,eax
    0x202db9b: mov    edx,r12d
    0x202db9e: mov    ecx,r15d
    0x202dba1: call   1ea02f0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::GreatWorkObjectTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::GreatWorkObjectTypes)@plt>
    0x202dba6: jmp    202d7f8
    0x202dbab: cmp    eax,0xff7a3d6f
    0x202dbb0: je     202dd55
    0x202dbb6: cmp    eax,0x80d3734
    0x202dbbb: jne    202d7f8
    0x202dbc1: mov    rdi,QWORD PTR [rsp+0x8]
    0x202dbc6: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202dbcb: mov    rdi,rax
    0x202dbce: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202dbd3: mov    r8d,0xffffffff
    0x202dbd9: mov    rdi,rbx
    0x202dbdc: mov    esi,eax
    0x202dbde: mov    edx,r12d
    0x202dbe1: mov    ecx,r15d
    0x202dbe4: call   1e23de0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::DistrictTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::DistrictTypes)@plt>
    0x202dbe9: jmp    202d7f8
    0x202dbee: cmp    eax,0xb1ee7844
    0x202dbf3: je     202dd82
    0x202dbf9: cmp    eax,0xd8a30267
    0x202dbfe: jne    202d7f8
    0x202dc04: mov    rdi,QWORD PTR [rsp+0x8]
    0x202dc09: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202dc0e: mov    rdi,rax
    0x202dc11: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202dc16: mov    r8d,0xffffffff
    0x202dc1c: mov    rdi,rbx
    0x202dc1f: mov    esi,eax
    0x202dc21: mov    edx,r12d
    0x202dc24: mov    ecx,r15d
    0x202dc27: call   1e36fd0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::BuildingTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::BuildingTypes)@plt>
    0x202dc2c: jmp    202d7f8
    0x202dc31: cmp    eax,0x3fb57bdb
    0x202dc36: je     202ddaf
    0x202dc3c: cmp    eax,0x5f149060
    0x202dc41: jne    202d7f8
    0x202dc47: mov    rdi,QWORD PTR [rsp+0x8]
    0x202dc4c: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202dc51: mov    rdi,rax
    0x202dc54: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202dc59: mov    r8d,0xffffffff
    0x202dc5f: mov    rdi,rbx
    0x202dc62: mov    esi,eax
    0x202dc64: mov    edx,r12d
    0x202dc67: mov    ecx,r15d
    0x202dc6a: call   1e16230 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::GovernmentTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::GovernmentTypes)@plt>
    0x202dc6f: jmp    202d7f8
    0x202dc74: mov    rdi,QWORD PTR [rsp+0x8]
    0x202dc79: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202dc7e: mov    rdi,rax
    0x202dc81: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202dc86: mov    r8d,0xffffffff
    0x202dc8c: mov    rdi,rbx
    0x202dc8f: mov    esi,eax
    0x202dc91: mov    edx,r12d
    0x202dc94: mov    ecx,r15d
    0x202dc97: call   1e7aab0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::ResourceTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::ResourceTypes)@plt>
    0x202dc9c: jmp    202d7f8
    0x202dca1: mov    rdi,QWORD PTR [rsp+0x8]
    0x202dca6: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202dcab: mov    rdi,rax
    0x202dcae: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202dcb3: mov    r8d,0xffffffff
    0x202dcb9: mov    rdi,rbx
    0x202dcbc: mov    esi,eax
    0x202dcbe: mov    edx,r12d
    0x202dcc1: mov    ecx,r15d
    0x202dcc4: call   1fafb30 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::FeatureTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::FeatureTypes)@plt>
    0x202dcc9: jmp    202d7f8
    0x202dcce: mov    rdi,QWORD PTR [rsp+0x8]
    0x202dcd3: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202dcd8: mov    rdi,rax
    0x202dcdb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202dce0: mov    r8d,0xffffffff
    0x202dce6: mov    rdi,rbx
    0x202dce9: mov    esi,eax
    0x202dceb: mov    edx,r12d
    0x202dcee: mov    ecx,r15d
    0x202dcf1: call   1ec7ac0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::GreatPersonClassTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::GreatPersonClassTypes)@plt>
    0x202dcf6: jmp    202d7f8
    0x202dcfb: mov    rdi,QWORD PTR [rsp+0x8]
    0x202dd00: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202dd05: mov    rdi,rax
    0x202dd08: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202dd0d: mov    r8d,0xffffffff
    0x202dd13: mov    rdi,rbx
    0x202dd16: mov    esi,eax
    0x202dd18: mov    edx,r12d
    0x202dd1b: mov    ecx,r15d
    0x202dd1e: call   1e36950 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::MinorCivBonusTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::MinorCivBonusTypes)@plt>
    0x202dd23: jmp    202d7f8
    0x202dd28: mov    rdi,QWORD PTR [rsp+0x8]
    0x202dd2d: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202dd32: mov    rdi,rax
    0x202dd35: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202dd3a: mov    r8d,0xffffffff
    0x202dd40: mov    rdi,rbx
    0x202dd43: mov    esi,eax
    0x202dd45: mov    edx,r12d
    0x202dd48: mov    ecx,r15d
    0x202dd4b: call   1ea5f40 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::UnitOperationTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::UnitOperationTypes)@plt>
    0x202dd50: jmp    202d7f8
    0x202dd55: mov    rdi,QWORD PTR [rsp+0x8]
    0x202dd5a: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202dd5f: mov    rdi,rax
    0x202dd62: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202dd67: mov    r8d,0xffffffff
    0x202dd6d: mov    rdi,rbx
    0x202dd70: mov    esi,eax
    0x202dd72: mov    edx,r12d
    0x202dd75: mov    ecx,r15d
    0x202dd78: call   1efa7f0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::PolicyTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::PolicyTypes)@plt>
    0x202dd7d: jmp    202d7f8
    0x202dd82: mov    rdi,QWORD PTR [rsp+0x8]
    0x202dd87: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202dd8c: mov    rdi,rax
    0x202dd8f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202dd94: mov    r8d,0xffffffff
    0x202dd9a: mov    rdi,rbx
    0x202dd9d: mov    esi,eax
    0x202dd9f: mov    edx,r12d
    0x202dda2: mov    ecx,r15d
    0x202dda5: call   1e6b2e0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::YieldTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::YieldTypes)@plt>
    0x202ddaa: jmp    202d7f8
    0x202ddaf: mov    rdi,QWORD PTR [rsp+0x8]
    0x202ddb4: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202ddb9: mov    rdi,rax
    0x202ddbc: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202ddc1: mov    r8d,0xffffffff
    0x202ddc7: mov    rdi,rbx
    0x202ddca: mov    esi,eax
    0x202ddcc: mov    edx,r12d
    0x202ddcf: mov    ecx,r15d
    0x202ddd2: call   1e31710 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::UnitPromotionClassTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::UnitPromotionClassTypes)@plt>
    0x202ddd7: jmp    202d7f8
    0x202dddc: mov    rdi,QWORD PTR [rsp+0x50]
    0x202dde1: mov    rsi,rbx
    0x202dde4: call   1fb97a0 <GameCore::AI::CultureAi::BidOnWorldCongressResolution(GameCore::Congress::Manager&)@plt>
    0x202dde9: lea    rdi,[rsp+0x68]
    0x202ddee: call   1ed71a0 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202ddf3: add    rsp,0x168
    0x202ddfa: pop    rbx
    0x202ddfb: pop    r12
    0x202ddfd: pop    r13
    0x202ddff: pop    r14
    0x202de01: pop    r15
    0x202de03: pop    rbp
    0x202de04: ret
    0x202de05: jmp    202de3d
    0x202de07: jmp    202de3d
    0x202de09: jmp    202de3d
    0x202de0b: jmp    202de3d
    0x202de0d: jmp    202de3d
    0x202de0f: jmp    202de3d
    0x202de11: jmp    202de3d
    0x202de13: jmp    202de3d
    0x202de15: jmp    202de3d
    0x202de17: jmp    202de3d
    0x202de19: jmp    202de3d
    0x202de1b: jmp    202de3d
    0x202de1d: jmp    202de3d
    0x202de1f: jmp    202de3d
    0x202de21: mov    rbx,rax
    0x202de24: lea    rdi,[rsp+0x88]
    0x202de2c: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x202de31: jmp    202de40
    0x202de33: jmp    202de3d
    0x202de35: jmp    202de3d
    0x202de37: jmp    202de3d
    0x202de39: jmp    202de3d
    0x202de3b: jmp    202de3d
    0x202de3d: mov    rbx,rax
    0x202de40: lea    rdi,[rsp+0x68]
    0x202de45: call   1ed71a0 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202de4a: mov    rdi,rbx
    0x202de4d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x202d250);
}

// XP2 pending 0x202de80
void CultureAi::BidOnWorldCongressResolution(GameCore::Congress::Manager & congress) {
    /* XP2 assembly
    0x202de80: push   rbp
    0x202de81: push   r15
    0x202de83: push   r14
    0x202de85: push   r13
    0x202de87: push   r12
    0x202de89: push   rbx
    0x202de8a: sub    rsp,0x98
    0x202de91: mov    rbx,rsi
    0x202de94: mov    rbp,rdi
    0x202de97: lea    r12,[rbp+0x98]
    0x202de9e: mov    rdi,r12
    0x202dea1: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202dea6: mov    rdi,rax
    0x202dea9: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x202deae: test   al,al
    0x202deb0: jne    202e4ca
    0x202deb6: mov    rdi,r12
    0x202deb9: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202debe: mov    rdi,rax
    0x202dec1: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x202dec6: test   al,al
    0x202dec8: je     202e4ca
    0x202dece: mov    rdi,r12
    0x202ded1: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202ded6: mov    rdi,rax
    0x202ded9: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x202dede: test   al,al
    0x202dee0: je     202e4ca
    0x202dee6: lea    rdi,[rsp+0x80]
    0x202deee: call   1ea01e0 <Types::Vector<GameCore::Congress::Discussion const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x202def3: lea    rdi,[rsp+0x68]
    0x202def8: call   1e98340 <Types::Vector<GameCore::VotingRestrictionReasons, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x202defd: mov    rdi,r12
    0x202df00: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202df05: mov    rdi,rax
    0x202df08: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202df0d: lea    rsi,[rsp+0x80]
    0x202df15: lea    rdx,[rsp+0x68]
    0x202df1a: mov    rdi,rbx
    0x202df1d: mov    ecx,eax
    0x202df1f: call   1f20d50 <GameCore::Congress::Manager::GetDiscussionsToVoteOn(Types::Vector<GameCore::Congress::Discussion const*, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<GameCore::VotingRestrictionReasons, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::PlayerTypes) const@plt>
    0x202df24: mov    rdi,r12
    0x202df27: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202df2c: mov    rdi,rax
    0x202df2f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202df34: mov    edi,eax
    0x202df36: call   1f57ce0 <GameCore::Player::Congress::Get(GameCore::PlayerTypes)@plt>
    0x202df3b: mov    rdi,rax
    0x202df3e: call   1f83fa0 <GameCore::Player::Congress::GetDiplomaticFavor() const@plt>
    0x202df43: mov    DWORD PTR [rsp+0x14],eax
    0x202df47: mov    QWORD PTR [rsp+0x50],rbp
    0x202df4c: mov    QWORD PTR [rsp+0x30],rbx
    0x202df51: mov    rdi,r12
    0x202df54: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202df59: mov    rdi,rax
    0x202df5c: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x202df61: lea    rdi,[rsp+0x48]
    0x202df66: mov    rsi,rax
    0x202df69: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x202df6e: lea    rbx,[rsp+0x80]
    0x202df76: mov    rdi,rbx
    0x202df79: call   1f2eb90 <Types::Vector<GameCore::Congress::Discussion const*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202df7e: mov    r14,rax
    0x202df81: mov    rdi,rbx
    0x202df84: call   1f489c0 <Types::Vector<GameCore::Congress::Discussion const*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202df89: mov    QWORD PTR [rsp+0x58],rax
    0x202df8e: cmp    r14,rax
    0x202df91: je     202e4b3
    0x202df97: xor    ebp,ebp
    0x202df99: lea    rbx,[rsp+0x8]
    0x202df9e: lea    r15,[rsp+0x10]
    0x202dfa3: lea    r13,[rsp+0x18]
    0x202dfa8: mov    QWORD PTR [rsp+0x40],r12
    0x202dfad: mov    DWORD PTR [rsp+0x2c],ebp
    0x202dfb1: call   1f7a0b0 <GameCore::Definitions::GetDiscussionDefinitions()@plt>
    0x202dfb6: mov    rbp,rax
    0x202dfb9: mov    rdi,QWORD PTR [r14]
    0x202dfbc: call   1e696f0 <GameCore::Congress::Discussion::GetDiscussionType() const@plt>
    0x202dfc1: mov    rdi,rbp
    0x202dfc4: mov    esi,eax
    0x202dfc6: call   1f5d950 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::Find(unsigned int) const@plt>
    0x202dfcb: mov    rbp,rax
    0x202dfce: xor    esi,esi
    0x202dfd0: mov    rdi,rbx
    0x202dfd3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202dfd8: mov    BYTE PTR [rsp+0x7],0x0
    0x202dfdd: test   rbp,rbp
    0x202dfe0: je     202e04f
    0x202dfe2: mov    rdi,rbp
    0x202dfe5: call   1f109b0 <GameCore::Definition::Discussion::GetEmergencyReference() const@plt>
    0x202dfea: test   rax,rax
    0x202dfed: je     202e04f
    0x202dfef: mov    rdi,rax
    0x202dff2: call   1e90320 <GameCore::Definition::EmergencyAlliance::GetCollectionIndex() const@plt>
    0x202dff7: mov    ebp,eax
    0x202dff9: mov    rdi,r15
    0x202dffc: lea    rsi,[rsp+0x48]
    0x202e001: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x202e006: mov    rdi,r12
    0x202e009: call   1f374d0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator*()@plt>
    0x202e00e: mov    rbx,rax
    0x202e011: mov    rdi,QWORD PTR [r14]
    0x202e014: call   1e70310 <GameCore::Congress::Policy::GetTarget() const@plt>
    0x202e019: mov    ecx,0x0
    0x202e01e: mov    r8d,0x1e
    0x202e024: mov    rdi,r13
    0x202e027: mov    esi,ebp
    0x202e029: mov    rdx,r15
    0x202e02c: mov    r9,rbx
    0x202e02f: lea    rbp,[rsp+0x7]
    0x202e034: push   rbp
    0x202e035: push   rax
    0x202e036: call   1e08280 <GameCore::AI::ValueManager::Value(GameCore::EmergencyTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::PlayerTypes, bool&)@plt>
    0x202e03b: add    rsp,0x10
    0x202e03f: lea    rbx,[rsp+0x8]
    0x202e044: mov    rdi,rbx
    0x202e047: mov    rsi,r13
    0x202e04a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x202e04f: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x202e054: mov    ecx,DWORD PTR [rsp+0x14]
    0x202e058: mov    esi,ecx
    0x202e05a: test   ecx,ecx
    0x202e05c: jns    202e060
    0x202e05e: xor    esi,esi
    0x202e060: mov    rdi,rax
    0x202e063: call   1eb5cd0 <GameCore::Rules::Economic::Instance::GetMaxVoteswithFavor(int)@plt>
    0x202e068: mov    r13d,eax
    0x202e06b: test   r13d,r13d
    0x202e06e: jns    202e073
    0x202e070: xor    r13d,r13d
    0x202e073: mov    DWORD PTR [rsp+0x18],r13d
    0x202e078: mov    DWORD PTR [rsp+0x20],0x1
    0x202e080: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x202e085: mov    rbp,rax
    0x202e088: mov    r12,r15
    0x202e08b: lea    r15,[rsp+0x60]
    0x202e090: mov    rdi,r15
    0x202e093: mov    rsi,rbx
    0x202e096: call   1e461b0 <FixedPointT<8u>::Abs() const@plt>
    0x202e09b: mov    rdi,r15
    0x202e09e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x202e0a3: mov    ecx,eax
    0x202e0a5: shr    ecx,0x1f
    0x202e0a8: lea    esi,[rcx+rax*1]
    0x202e0ab: sar    esi,1
    0x202e0ad: mov    rdi,rbp
    0x202e0b0: call   1eb5cd0 <GameCore::Rules::Economic::Instance::GetMaxVoteswithFavor(int)@plt>
    0x202e0b5: mov    ebp,eax
    0x202e0b7: cmp    ebp,r13d
    0x202e0ba: jl     202e0c0
    0x202e0bc: mov    ebp,DWORD PTR [rsp+0x18]
    0x202e0c0: cmp    ebp,0x1
    0x202e0c3: cmovle ebp,DWORD PTR [rsp+0x20]
    0x202e0c8: xor    esi,esi
    0x202e0ca: lea    r15,[rsp+0x20]
    0x202e0cf: mov    rdi,r15
    0x202e0d2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202e0d7: mov    QWORD PTR [rsp+0x38],r14
    0x202e0dc: mov    rdi,rbx
    0x202e0df: mov    rsi,r15
    0x202e0e2: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x202e0e7: mov    r14d,eax
    0x202e0ea: xor    esi,esi
    0x202e0ec: mov    rdi,r15
    0x202e0ef: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202e0f4: mov    rdi,rbx
    0x202e0f7: mov    rsi,r15
    0x202e0fa: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x202e0ff: test   al,al
    0x202e101: mov    r15,rbx
    0x202e104: je     202e13b
    0x202e106: mov    rdi,QWORD PTR [rsp+0x40]
    0x202e10b: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e110: mov    rdi,rax
    0x202e113: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e118: mov    ebx,eax
    0x202e11a: mov    rax,QWORD PTR [rsp+0x38]
    0x202e11f: mov    rdi,QWORD PTR [rax]
    0x202e122: call   1e70310 <GameCore::Congress::Policy::GetTarget() const@plt>
    0x202e127: cmp    ebx,eax
    0x202e129: je     202e136
    0x202e12b: cmp    ebp,0x2
    0x202e12e: mov    eax,0x1
    0x202e133: cmovge ebp,eax
    0x202e136: lea    r15,[rsp+0x8]
    0x202e13b: xor    esi,esi
    0x202e13d: lea    rbx,[rsp+0x20]
    0x202e142: mov    rdi,rbx
    0x202e145: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202e14a: mov    rdi,r15
    0x202e14d: mov    rsi,rbx
    0x202e150: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x202e155: test   al,al
    0x202e157: je     202e1af
    0x202e159: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x202e15e: mov    r15,r12
    0x202e161: mov    esi,0x2
    0x202e166: mov    rdi,rax
    0x202e169: lea    rdx,[rip+0xdd39a7]        # 2e01b17 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x2e7>
    0x202e170: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x202e175: mov    ebp,eax
    0x202e177: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x202e17c: mov    esi,0x3
    0x202e181: mov    rdi,rax
    0x202e184: lea    rdx,[rip+0xdd39b2]        # 2e01b3d <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x30d>
    0x202e18b: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x202e190: movzx  eax,ax
    0x202e193: add    eax,0x1
    0x202e196: cmp    r13d,eax
    0x202e199: jle    202e19e
    0x202e19b: mov    r13d,eax
    0x202e19e: movzx  eax,bp
    0x202e1a1: mov    DWORD PTR [rsp+0x28],eax
    0x202e1a5: mov    ebp,r13d
    0x202e1a8: mov    r14,QWORD PTR [rsp+0x38]
    0x202e1ad: jmp    202e1bf
    0x202e1af: movzx  eax,r14b
    0x202e1b3: mov    DWORD PTR [rsp+0x28],eax
    0x202e1b7: mov    r14,QWORD PTR [rsp+0x38]
    0x202e1bc: mov    r15,r12
    0x202e1bf: mov    r12,QWORD PTR [rsp+0x40]
    0x202e1c4: call   1f7a0b0 <GameCore::Definitions::GetDiscussionDefinitions()@plt>
    0x202e1c9: mov    rbx,rax
    0x202e1cc: lea    r13,[rsp+0x18]
    0x202e1d1: mov    rdi,QWORD PTR [r14]
    0x202e1d4: call   1e696f0 <GameCore::Congress::Discussion::GetDiscussionType() const@plt>
    0x202e1d9: mov    rdi,rbx
    0x202e1dc: mov    esi,eax
    0x202e1de: call   1f5d950 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::Find(unsigned int) const@plt>
    0x202e1e3: test   rax,rax
    0x202e1e6: je     202e200
    0x202e1e8: mov    rdi,rax
    0x202e1eb: call   1ecab70 <GameCore::Definition::Discussion::GetCollectionIndex() const@plt>
    0x202e1f0: mov    r14d,eax
    0x202e1f3: cmp    BYTE PTR [rsp+0x7],0x0
    0x202e1f8: je     202e20e
    0x202e1fa: mov    ebx,DWORD PTR [rsp+0x28]
    0x202e1fe: jmp    202e237
    0x202e200: mov    ebp,DWORD PTR [rsp+0x2c]
    0x202e204: lea    rbx,[rsp+0x8]
    0x202e209: jmp    202e4a4
    0x202e20e: mov    rdi,QWORD PTR [rsp+0x50]
    0x202e213: mov    esi,r14d
    0x202e216: call   1e8e170 <GameCore::AI::CultureAi::IsDiscussionFavored(GameCore::DiscussionTypes) const@plt>
    0x202e21b: mov    ebx,0x1
    0x202e220: test   al,al
    0x202e222: jne    202e237
    0x202e224: mov    rdi,QWORD PTR [rsp+0x50]
    0x202e229: mov    esi,r14d
    0x202e22c: call   1e085e0 <GameCore::AI::CultureAi::IsDiscussionDisfavored(GameCore::DiscussionTypes) const@plt>
    0x202e231: xor    ebx,ebx
    0x202e233: test   al,al
    0x202e235: je     202e1fa
    0x202e237: xor    eax,eax
    0x202e239: test   ebx,ebx
    0x202e23b: setne  al
    0x202e23e: lea    r13d,[rax+rax*1]
    0x202e242: add    r13d,0xffffffff
    0x202e246: imul   r13d,ebp
    0x202e24a: test   r13d,r13d
    0x202e24d: je     202e30c
    0x202e253: call   1f439c0 <GameCore::Definitions::GetVotingBlockerDefinitions()@plt>
    0x202e258: mov    rbp,rax
    0x202e25b: mov    r15,QWORD PTR [rsp+0x38]
    0x202e260: mov    r14d,DWORD PTR [rsp+0x2c]
    0x202e265: movsxd rsi,r14d
    0x202e268: lea    rdi,[rsp+0x68]
    0x202e26d: call   1ee1a40 <Types::Vector<GameCore::VotingRestrictionReasons, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x202e272: mov    esi,DWORD PTR [rax]
    0x202e274: mov    rdi,rbp
    0x202e277: call   1ee2ee0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>::Find(unsigned int) const@plt>
    0x202e27c: mov    rbp,rax
    0x202e27f: test   rbp,rbp
    0x202e282: je     202e324
    0x202e288: test   ebx,ebx
    0x202e28a: je     202e37e
    0x202e290: mov    rdi,rbp
    0x202e293: call   1ee4590 <GameCore::Definition::VotingBlocker::IsNoUpvote() const@plt>
    0x202e298: test   al,al
    0x202e29a: lea    rbx,[rsp+0x8]
    0x202e29f: je     202e3fa
    0x202e2a5: mov    rdi,rbp
    0x202e2a8: call   1e446c0 <GameCore::Definition::VotingBlocker::IsNoDownvote() const@plt>
    0x202e2ad: test   al,al
    0x202e2af: mov    ebp,r14d
    0x202e2b2: mov    r14,r15
    0x202e2b5: lea    r15,[rsp+0x10]
    0x202e2ba: jne    202e49c
    0x202e2c0: mov    rdi,r12
    0x202e2c3: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e2c8: mov    rdi,rax
    0x202e2cb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e2d0: mov    rdi,QWORD PTR [rsp+0x30]
    0x202e2d5: mov    rdx,QWORD PTR [r14]
    0x202e2d8: mov    ecx,0xffffffff
    0x202e2dd: mov    esi,eax
    0x202e2df: call   1eb7a20 <GameCore::Congress::Manager::SubmitVotes(GameCore::PlayerTypes, GameCore::Congress::Policy const&, int)@plt>
    0x202e2e4: mov    rdi,r12
    0x202e2e7: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e2ec: mov    rdi,rax
    0x202e2ef: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e2f4: mov    edi,eax
    0x202e2f6: call   1f57ce0 <GameCore::Player::Congress::Get(GameCore::PlayerTypes)@plt>
    0x202e2fb: mov    rdi,rax
    0x202e2fe: call   1f83fa0 <GameCore::Player::Congress::GetDiplomaticFavor() const@plt>
    0x202e303: mov    DWORD PTR [rsp+0x14],eax
    0x202e307: jmp    202e49c
    0x202e30c: mov    r14,QWORD PTR [rsp+0x38]
    0x202e311: mov    ebp,DWORD PTR [rsp+0x2c]
    0x202e315: lea    rbx,[rsp+0x8]
    0x202e31a: lea    r15,[rsp+0x10]
    0x202e31f: jmp    202e49c
    0x202e324: mov    rdi,r12
    0x202e327: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e32c: mov    rdi,rax
    0x202e32f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e334: mov    rdi,QWORD PTR [rsp+0x30]
    0x202e339: lea    rbx,[rsp+0x8]
    0x202e33e: mov    ebp,r14d
    0x202e341: mov    r14,r15
    0x202e344: lea    r15,[rsp+0x10]
    0x202e349: mov    rdx,QWORD PTR [r14]
    0x202e34c: mov    esi,eax
    0x202e34e: mov    ecx,r13d
    0x202e351: call   1eb7a20 <GameCore::Congress::Manager::SubmitVotes(GameCore::PlayerTypes, GameCore::Congress::Policy const&, int)@plt>
    0x202e356: mov    rdi,r12
    0x202e359: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e35e: mov    rdi,rax
    0x202e361: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e366: mov    edi,eax
    0x202e368: call   1f57ce0 <GameCore::Player::Congress::Get(GameCore::PlayerTypes)@plt>
    0x202e36d: mov    rdi,rax
    0x202e370: call   1f83fa0 <GameCore::Player::Congress::GetDiplomaticFavor() const@plt>
    0x202e375: mov    DWORD PTR [rsp+0x14],eax
    0x202e379: jmp    202e49c
    0x202e37e: mov    rdi,rbp
    0x202e381: call   1e446c0 <GameCore::Definition::VotingBlocker::IsNoDownvote() const@plt>
    0x202e386: test   al,al
    0x202e388: lea    rbx,[rsp+0x8]
    0x202e38d: je     202e44c
    0x202e393: mov    rdi,rbp
    0x202e396: call   1ee4590 <GameCore::Definition::VotingBlocker::IsNoUpvote() const@plt>
    0x202e39b: test   al,al
    0x202e39d: mov    ebp,r14d
    0x202e3a0: mov    r14,r15
    0x202e3a3: lea    r15,[rsp+0x10]
    0x202e3a8: jne    202e49c
    0x202e3ae: mov    rdi,r12
    0x202e3b1: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e3b6: mov    rdi,rax
    0x202e3b9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e3be: mov    rdi,QWORD PTR [rsp+0x30]
    0x202e3c3: mov    rdx,QWORD PTR [r14]
    0x202e3c6: mov    ecx,0x1
    0x202e3cb: mov    esi,eax
    0x202e3cd: call   1eb7a20 <GameCore::Congress::Manager::SubmitVotes(GameCore::PlayerTypes, GameCore::Congress::Policy const&, int)@plt>
    0x202e3d2: mov    rdi,r12
    0x202e3d5: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e3da: mov    rdi,rax
    0x202e3dd: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e3e2: mov    edi,eax
    0x202e3e4: call   1f57ce0 <GameCore::Player::Congress::Get(GameCore::PlayerTypes)@plt>
    0x202e3e9: mov    rdi,rax
    0x202e3ec: call   1f83fa0 <GameCore::Player::Congress::GetDiplomaticFavor() const@plt>
    0x202e3f1: mov    DWORD PTR [rsp+0x14],eax
    0x202e3f5: jmp    202e49c
    0x202e3fa: mov    rdi,r12
    0x202e3fd: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e402: mov    rdi,rax
    0x202e405: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e40a: mov    rdi,QWORD PTR [rsp+0x30]
    0x202e40f: mov    ebp,r14d
    0x202e412: mov    r14,r15
    0x202e415: lea    r15,[rsp+0x10]
    0x202e41a: mov    rdx,QWORD PTR [r14]
    0x202e41d: mov    esi,eax
    0x202e41f: mov    ecx,r13d
    0x202e422: call   1eb7a20 <GameCore::Congress::Manager::SubmitVotes(GameCore::PlayerTypes, GameCore::Congress::Policy const&, int)@plt>
    0x202e427: mov    rdi,r12
    0x202e42a: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e42f: mov    rdi,rax
    0x202e432: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e437: mov    edi,eax
    0x202e439: call   1f57ce0 <GameCore::Player::Congress::Get(GameCore::PlayerTypes)@plt>
    0x202e43e: mov    rdi,rax
    0x202e441: call   1f83fa0 <GameCore::Player::Congress::GetDiplomaticFavor() const@plt>
    0x202e446: mov    DWORD PTR [rsp+0x14],eax
    0x202e44a: jmp    202e49c
    0x202e44c: mov    rdi,r12
    0x202e44f: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e454: mov    rdi,rax
    0x202e457: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e45c: mov    rdi,QWORD PTR [rsp+0x30]
    0x202e461: mov    ebp,r14d
    0x202e464: mov    r14,r15
    0x202e467: lea    r15,[rsp+0x10]
    0x202e46c: mov    rdx,QWORD PTR [r14]
    0x202e46f: mov    esi,eax
    0x202e471: mov    ecx,r13d
    0x202e474: call   1eb7a20 <GameCore::Congress::Manager::SubmitVotes(GameCore::PlayerTypes, GameCore::Congress::Policy const&, int)@plt>
    0x202e479: mov    rdi,r12
    0x202e47c: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e481: mov    rdi,rax
    0x202e484: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e489: mov    edi,eax
    0x202e48b: call   1f57ce0 <GameCore::Player::Congress::Get(GameCore::PlayerTypes)@plt>
    0x202e490: mov    rdi,rax
    0x202e493: call   1f83fa0 <GameCore::Player::Congress::GetDiplomaticFavor() const@plt>
    0x202e498: mov    DWORD PTR [rsp+0x14],eax
    0x202e49c: add    ebp,0x1
    0x202e49f: lea    r13,[rsp+0x18]
    0x202e4a4: add    r14,0x8
    0x202e4a8: cmp    QWORD PTR [rsp+0x58],r14
    0x202e4ad: jne    202dfad
    0x202e4b3: lea    rdi,[rsp+0x68]
    0x202e4b8: call   1e4b9e0 <Types::Vector<GameCore::VotingRestrictionReasons, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202e4bd: lea    rdi,[rsp+0x80]
    0x202e4c5: call   1f0a860 <Types::Vector<GameCore::Congress::Discussion const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202e4ca: add    rsp,0x98
    0x202e4d1: pop    rbx
    0x202e4d2: pop    r12
    0x202e4d4: pop    r13
    0x202e4d6: pop    r14
    0x202e4d8: pop    r15
    0x202e4da: pop    rbp
    0x202e4db: ret
    0x202e4dc: jmp    202e501
    0x202e4de: mov    rbx,rax
    0x202e4e1: jmp    202e50e
    0x202e4e3: jmp    202e501
    0x202e4e5: jmp    202e501
    0x202e4e7: jmp    202e501
    0x202e4e9: jmp    202e501
    0x202e4eb: jmp    202e501
    0x202e4ed: jmp    202e501
    0x202e4ef: jmp    202e501
    0x202e4f1: jmp    202e501
    0x202e4f3: jmp    202e501
    0x202e4f5: jmp    202e501
    0x202e4f7: jmp    202e501
    0x202e4f9: jmp    202e501
    0x202e4fb: jmp    202e501
    0x202e4fd: jmp    202e501
    0x202e4ff: jmp    202e501
    0x202e501: mov    rbx,rax
    0x202e504: lea    rdi,[rsp+0x68]
    0x202e509: call   1e4b9e0 <Types::Vector<GameCore::VotingRestrictionReasons, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202e50e: lea    rdi,[rsp+0x80]
    0x202e516: call   1f0a860 <Types::Vector<GameCore::Congress::Discussion const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202e51b: mov    rdi,rbx
    0x202e51e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x202de80);
}

// XP2 pending 0x202e530
void CultureAi::ChooseWorldCongressResolutionOptions(GameCore::Congress::Manager & congress) {
    /* XP2 assembly
    0x202e530: push   rbp
    0x202e531: push   r15
    0x202e533: push   r14
    0x202e535: push   r13
    0x202e537: push   r12
    0x202e539: push   rbx
    0x202e53a: sub    rsp,0x108
    0x202e541: mov    r14,rsi
    0x202e544: mov    r15,rdi
    0x202e547: lea    r12,[r15+0x98]
    0x202e54e: mov    rdi,r12
    0x202e551: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e556: mov    rdi,rax
    0x202e559: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x202e55e: test   al,al
    0x202e560: jne    202ec4e
    0x202e566: mov    rdi,r12
    0x202e569: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e56e: mov    rdi,rax
    0x202e571: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x202e576: test   al,al
    0x202e578: je     202ec4e
    0x202e57e: mov    rdi,r12
    0x202e581: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e586: mov    rdi,rax
    0x202e589: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x202e58e: test   al,al
    0x202e590: je     202ec4e
    0x202e596: lea    rdi,[rsp+0xf0]
    0x202e59e: call   1e61100 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x202e5a3: mov    rdi,r12
    0x202e5a6: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e5ab: mov    rdi,rax
    0x202e5ae: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e5b3: lea    rsi,[rsp+0xf0]
    0x202e5bb: mov    rdi,r14
    0x202e5be: mov    edx,eax
    0x202e5c0: call   1edb960 <GameCore::Congress::Manager::GetResolutionsToDecideOn(Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::PlayerTypes) const@plt>
    0x202e5c5: lea    rbp,[rsp+0xf0]
    0x202e5cd: mov    rdi,rbp
    0x202e5d0: call   1f6d6f0 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202e5d5: mov    rbx,rax
    0x202e5d8: mov    rdi,rbp
    0x202e5db: call   1ee5170 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202e5e0: mov    r13,rax
    0x202e5e3: cmp    rbx,r13
    0x202e5e6: je     202ec41
    0x202e5ec: add    r15,0x548
    0x202e5f3: mov    QWORD PTR [rsp+0x8],r15
    0x202e5f8: mov    QWORD PTR [rsp],r13
    0x202e5fc: nop    DWORD PTR [rax+0x0]
    0x202e600: movsxd rsi,DWORD PTR [rbx]
    0x202e603: mov    rdi,r15
    0x202e606: call   1f62840 <Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x202e60b: mov    rdi,rax
    0x202e60e: call   1fab060 <GameCore::AI::ResolutionAnalysis::BestOption() const@plt>
    0x202e613: mov    ebp,eax
    0x202e615: lea    eax,[rbp-0x1]
    0x202e618: cmp    eax,0x1
    0x202e61b: ja     202e7c7
    0x202e621: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x202e626: mov    rdi,rax
    0x202e629: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x202e62e: mov    rdi,rax
    0x202e631: call   1f58e50 <GameCore::AI::GlobalAi::GetCongressSupport() const@plt>
    0x202e636: mov    r13,rax
    0x202e639: lea    rdi,[rsp+0x10]
    0x202e63e: call   1eb9b30 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis()@plt>
    0x202e643: call   1e62050 <GameCore::Definitions::GetResolutionDefinitions()@plt>
    0x202e648: mov    esi,DWORD PTR [rbx]
    0x202e64a: mov    rdi,rax
    0x202e64d: call   1ef09f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::At(unsigned int) const@plt>
    0x202e652: mov    rdi,rax
    0x202e655: call   1f7edb0 <GameCore::Definition::Resolution::GetAITargetChooserHash() const@plt>
    0x202e65a: mov    r15,r14
    0x202e65d: mov    r14d,eax
    0x202e660: mov    rdi,r12
    0x202e663: call   1f374d0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator*()@plt>
    0x202e668: mov    rdi,r13
    0x202e66b: mov    esi,r14d
    0x202e66e: mov    r14,r15
    0x202e671: mov    rdx,rax
    0x202e674: mov    ecx,ebp
    0x202e676: lea    r8,[rsp+0x10]
    0x202e67b: call   1e9f360 <GameCore::AI::CongressSupport::FindTarget(unsigned int, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&) const@plt>
    0x202e680: cmp    DWORD PTR [rsp+0x50],0xffffffff
    0x202e685: je     202e6af
    0x202e687: mov    rdi,r12
    0x202e68a: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e68f: mov    rdi,rax
    0x202e692: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e697: mov    edx,DWORD PTR [rbx]
    0x202e699: mov    r8d,DWORD PTR [rsp+0x50]
    0x202e69e: mov    rdi,r14
    0x202e6a1: mov    esi,eax
    0x202e6a3: mov    ecx,ebp
    0x202e6a5: call   1f11db0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::PlayerTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::PlayerTypes)@plt>
    0x202e6aa: jmp    202e78f
    0x202e6af: cmp    DWORD PTR [rsp+0x5c],0xffffffff
    0x202e6b4: je     202e6de
    0x202e6b6: mov    rdi,r12
    0x202e6b9: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e6be: mov    rdi,rax
    0x202e6c1: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e6c6: mov    edx,DWORD PTR [rbx]
    0x202e6c8: mov    r8d,DWORD PTR [rsp+0x5c]
    0x202e6cd: mov    rdi,r14
    0x202e6d0: mov    esi,eax
    0x202e6d2: mov    ecx,ebp
    0x202e6d4: call   1e7aab0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::ResourceTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::ResourceTypes)@plt>
    0x202e6d9: jmp    202e78f
    0x202e6de: cmp    DWORD PTR [rsp+0x58],0xffffffff
    0x202e6e3: je     202e70d
    0x202e6e5: mov    rdi,r12
    0x202e6e8: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e6ed: mov    rdi,rax
    0x202e6f0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e6f5: mov    edx,DWORD PTR [rbx]
    0x202e6f7: mov    r8d,DWORD PTR [rsp+0x58]
    0x202e6fc: mov    rdi,r14
    0x202e6ff: mov    esi,eax
    0x202e701: mov    ecx,ebp
    0x202e703: call   1f0e3b0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::ReligionTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::ReligionTypes)@plt>
    0x202e708: jmp    202e78f
    0x202e70d: cmp    DWORD PTR [rsp+0x40],0xffffffff
    0x202e712: je     202e739
    0x202e714: mov    rdi,r12
    0x202e717: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e71c: mov    rdi,rax
    0x202e71f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e724: mov    edx,DWORD PTR [rbx]
    0x202e726: mov    r8d,DWORD PTR [rsp+0x40]
    0x202e72b: mov    rdi,r14
    0x202e72e: mov    esi,eax
    0x202e730: mov    ecx,ebp
    0x202e732: call   1ea02f0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::GreatWorkObjectTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::GreatWorkObjectTypes)@plt>
    0x202e737: jmp    202e78f
    0x202e739: cmp    DWORD PTR [rsp+0x54],0xffffffff
    0x202e73e: je     202e765
    0x202e740: mov    rdi,r12
    0x202e743: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e748: mov    rdi,rax
    0x202e74b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e750: mov    edx,DWORD PTR [rbx]
    0x202e752: mov    r8d,DWORD PTR [rsp+0x54]
    0x202e757: mov    rdi,r14
    0x202e75a: mov    esi,eax
    0x202e75c: mov    ecx,ebp
    0x202e75e: call   1efa7f0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::PolicyTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::PolicyTypes)@plt>
    0x202e763: jmp    202e78f
    0x202e765: cmp    DWORD PTR [rsp+0x38],0xffffffff
    0x202e76a: je     202e7b4
    0x202e76c: mov    rdi,r12
    0x202e76f: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e774: mov    rdi,rax
    0x202e777: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e77c: mov    edx,DWORD PTR [rbx]
    0x202e77e: mov    r8d,DWORD PTR [rsp+0x38]
    0x202e783: mov    rdi,r14
    0x202e786: mov    esi,eax
    0x202e788: mov    ecx,ebp
    0x202e78a: call   1e16230 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::GovernmentTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::GovernmentTypes)@plt>
    0x202e78f: lea    rdi,[rsp+0x10]
    0x202e794: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x202e799: mov    r15,QWORD PTR [rsp+0x8]
    0x202e79e: mov    r13,QWORD PTR [rsp]
    0x202e7a2: add    rbx,0x4
    0x202e7a6: cmp    r13,rbx
    0x202e7a9: jne    202e600
    0x202e7af: jmp    202ec41
    0x202e7b4: lea    rdi,[rsp+0x10]
    0x202e7b9: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x202e7be: mov    r15,QWORD PTR [rsp+0x8]
    0x202e7c3: mov    r13,QWORD PTR [rsp]
    0x202e7c7: call   1e62050 <GameCore::Definitions::GetResolutionDefinitions()@plt>
    0x202e7cc: mov    esi,DWORD PTR [rbx]
    0x202e7ce: mov    rdi,rax
    0x202e7d1: call   1f47b40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::Find(unsigned int) const@plt>
    0x202e7d6: mov    rdi,rax
    0x202e7d9: call   1f3c0e0 <GameCore::Definition::Resolution::GetTargetKindHash() const@plt>
    0x202e7de: cmp    eax,0xdf6d7482
    0x202e7e3: jle    202e849
    0x202e7e5: cmp    eax,0x12739663
    0x202e7ea: jg     202e8b1
    0x202e7f0: cmp    eax,0xff7a3d6e
    0x202e7f5: jg     202e96b
    0x202e7fb: cmp    eax,0xdf6d7483
    0x202e800: je     202ea61
    0x202e806: cmp    eax,0xef09d10b
    0x202e80b: jne    202e7a2
    0x202e80d: call   1e99cd0 <GameCore::Congress::Manager::Edit()@plt>
    0x202e812: mov    rbp,rax
    0x202e815: mov    rdi,r12
    0x202e818: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e81d: mov    rdi,rax
    0x202e820: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e825: mov    edx,DWORD PTR [rbx]
    0x202e827: mov    DWORD PTR [rsp+0x10],0x0
    0x202e82f: mov    r8d,0x1
    0x202e835: mov    rdi,rbp
    0x202e838: mov    esi,eax
    0x202e83a: lea    rcx,[rsp+0x10]
    0x202e83f: call   1fb4820 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::ProjectTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::ProjectTypes const&, int)@plt>
    0x202e844: jmp    202e7a2
    0x202e849: cmp    eax,0xa0ac91eb
    0x202e84e: jle    202e90e
    0x202e854: cmp    eax,0xb1ee7843
    0x202e859: jg     202e9bd
    0x202e85f: cmp    eax,0xa0ac91ec
    0x202e864: je     202ea9d
    0x202e86a: cmp    eax,0xa886d6d0
    0x202e86f: jne    202e7a2
    0x202e875: call   1e99cd0 <GameCore::Congress::Manager::Edit()@plt>
    0x202e87a: mov    rbp,rax
    0x202e87d: mov    rdi,r12
    0x202e880: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e885: mov    rdi,rax
    0x202e888: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e88d: mov    edx,DWORD PTR [rbx]
    0x202e88f: mov    DWORD PTR [rsp+0x10],0x0
    0x202e897: mov    r8d,0x1
    0x202e89d: mov    rdi,rbp
    0x202e8a0: mov    esi,eax
    0x202e8a2: lea    rcx,[rsp+0x10]
    0x202e8a7: call   1e21d30 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::GovernorTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::GovernorTypes const&, int)@plt>
    0x202e8ac: jmp    202e7a2
    0x202e8b1: cmp    eax,0x3fb57bda
    0x202e8b6: jg     202ea0f
    0x202e8bc: cmp    eax,0x12739664
    0x202e8c1: je     202ead9
    0x202e8c7: cmp    eax,0x2999974a
    0x202e8cc: jne    202e7a2
    0x202e8d2: call   1e99cd0 <GameCore::Congress::Manager::Edit()@plt>
    0x202e8d7: mov    rbp,rax
    0x202e8da: mov    rdi,r12
    0x202e8dd: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e8e2: mov    rdi,rax
    0x202e8e5: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e8ea: mov    edx,DWORD PTR [rbx]
    0x202e8ec: mov    DWORD PTR [rsp+0x10],0x0
    0x202e8f4: mov    r8d,0x1
    0x202e8fa: mov    rdi,rbp
    0x202e8fd: mov    esi,eax
    0x202e8ff: lea    rcx,[rsp+0x10]
    0x202e904: call   1e7dda0 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::ReligionTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::ReligionTypes const&, int)@plt>
    0x202e909: jmp    202e7a2
    0x202e90e: cmp    eax,0x855d97a5
    0x202e913: je     202eb15
    0x202e919: cmp    eax,0x971e421c
    0x202e91e: je     202eb51
    0x202e924: cmp    eax,0x9ecbb9d8
    0x202e929: jne    202e7a2
    0x202e92f: call   1e99cd0 <GameCore::Congress::Manager::Edit()@plt>
    0x202e934: mov    rbp,rax
    0x202e937: mov    rdi,r12
    0x202e93a: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e93f: mov    rdi,rax
    0x202e942: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e947: mov    edx,DWORD PTR [rbx]
    0x202e949: mov    DWORD PTR [rsp+0x10],0x0
    0x202e951: mov    r8d,0x1
    0x202e957: mov    rdi,rbp
    0x202e95a: mov    esi,eax
    0x202e95c: lea    rcx,[rsp+0x10]
    0x202e961: call   1eba790 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::GreatWorkObjectTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::GreatWorkObjectTypes const&, int)@plt>
    0x202e966: jmp    202e7a2
    0x202e96b: cmp    eax,0xff7a3d6f
    0x202e970: je     202eb8d
    0x202e976: cmp    eax,0x80d3734
    0x202e97b: jne    202e7a2
    0x202e981: call   1e99cd0 <GameCore::Congress::Manager::Edit()@plt>
    0x202e986: mov    rbp,rax
    0x202e989: mov    rdi,r12
    0x202e98c: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e991: mov    rdi,rax
    0x202e994: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e999: mov    edx,DWORD PTR [rbx]
    0x202e99b: mov    DWORD PTR [rsp+0x10],0x0
    0x202e9a3: mov    r8d,0x1
    0x202e9a9: mov    rdi,rbp
    0x202e9ac: mov    esi,eax
    0x202e9ae: lea    rcx,[rsp+0x10]
    0x202e9b3: call   1f7a940 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::DistrictTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::DistrictTypes const&, int)@plt>
    0x202e9b8: jmp    202e7a2
    0x202e9bd: cmp    eax,0xb1ee7844
    0x202e9c2: je     202ebc9
    0x202e9c8: cmp    eax,0xd8a30267
    0x202e9cd: jne    202e7a2
    0x202e9d3: call   1e99cd0 <GameCore::Congress::Manager::Edit()@plt>
    0x202e9d8: mov    rbp,rax
    0x202e9db: mov    rdi,r12
    0x202e9de: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e9e3: mov    rdi,rax
    0x202e9e6: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e9eb: mov    edx,DWORD PTR [rbx]
    0x202e9ed: mov    DWORD PTR [rsp+0x10],0x0
    0x202e9f5: mov    r8d,0x1
    0x202e9fb: mov    rdi,rbp
    0x202e9fe: mov    esi,eax
    0x202ea00: lea    rcx,[rsp+0x10]
    0x202ea05: call   1fb73d0 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::BuildingTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::BuildingTypes const&, int)@plt>
    0x202ea0a: jmp    202e7a2
    0x202ea0f: cmp    eax,0x3fb57bdb
    0x202ea14: je     202ec05
    0x202ea1a: cmp    eax,0x5f149060
    0x202ea1f: jne    202e7a2
    0x202ea25: call   1e99cd0 <GameCore::Congress::Manager::Edit()@plt>
    0x202ea2a: mov    rbp,rax
    0x202ea2d: mov    rdi,r12
    0x202ea30: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202ea35: mov    rdi,rax
    0x202ea38: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202ea3d: mov    edx,DWORD PTR [rbx]
    0x202ea3f: mov    DWORD PTR [rsp+0x10],0x0
    0x202ea47: mov    r8d,0x1
    0x202ea4d: mov    rdi,rbp
    0x202ea50: mov    esi,eax
    0x202ea52: lea    rcx,[rsp+0x10]
    0x202ea57: call   1e38640 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::GovernmentTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::GovernmentTypes const&, int)@plt>
    0x202ea5c: jmp    202e7a2
    0x202ea61: call   1e99cd0 <GameCore::Congress::Manager::Edit()@plt>
    0x202ea66: mov    rbp,rax
    0x202ea69: mov    rdi,r12
    0x202ea6c: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202ea71: mov    rdi,rax
    0x202ea74: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202ea79: mov    edx,DWORD PTR [rbx]
    0x202ea7b: mov    DWORD PTR [rsp+0x10],0x0
    0x202ea83: mov    r8d,0x1
    0x202ea89: mov    rdi,rbp
    0x202ea8c: mov    esi,eax
    0x202ea8e: lea    rcx,[rsp+0x10]
    0x202ea93: call   1e46ea0 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::FeatureTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::FeatureTypes const&, int)@plt>
    0x202ea98: jmp    202e7a2
    0x202ea9d: call   1e99cd0 <GameCore::Congress::Manager::Edit()@plt>
    0x202eaa2: mov    rbp,rax
    0x202eaa5: mov    rdi,r12
    0x202eaa8: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202eaad: mov    rdi,rax
    0x202eab0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202eab5: mov    edx,DWORD PTR [rbx]
    0x202eab7: mov    DWORD PTR [rsp+0x10],0x0
    0x202eabf: mov    r8d,0x1
    0x202eac5: mov    rdi,rbp
    0x202eac8: mov    esi,eax
    0x202eaca: lea    rcx,[rsp+0x10]
    0x202eacf: call   1e6ec70 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::GreatPersonClassTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::GreatPersonClassTypes const&, int)@plt>
    0x202ead4: jmp    202e7a2
    0x202ead9: call   1e99cd0 <GameCore::Congress::Manager::Edit()@plt>
    0x202eade: mov    rbp,rax
    0x202eae1: mov    rdi,r12
    0x202eae4: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202eae9: mov    rdi,rax
    0x202eaec: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202eaf1: mov    edx,DWORD PTR [rbx]
    0x202eaf3: mov    DWORD PTR [rsp+0x10],0x0
    0x202eafb: mov    r8d,0x1
    0x202eb01: mov    rdi,rbp
    0x202eb04: mov    esi,eax
    0x202eb06: lea    rcx,[rsp+0x10]
    0x202eb0b: call   1ed7570 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::MinorCivBonusTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::MinorCivBonusTypes const&, int)@plt>
    0x202eb10: jmp    202e7a2
    0x202eb15: call   1e99cd0 <GameCore::Congress::Manager::Edit()@plt>
    0x202eb1a: mov    rbp,rax
    0x202eb1d: mov    rdi,r12
    0x202eb20: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202eb25: mov    rdi,rax
    0x202eb28: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202eb2d: mov    edx,DWORD PTR [rbx]
    0x202eb2f: mov    DWORD PTR [rsp+0x10],0x0
    0x202eb37: mov    r8d,0x1
    0x202eb3d: mov    rdi,rbp
    0x202eb40: mov    esi,eax
    0x202eb42: lea    rcx,[rsp+0x10]
    0x202eb47: call   1f460a0 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::ResourceTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::ResourceTypes const&, int)@plt>
    0x202eb4c: jmp    202e7a2
    0x202eb51: call   1e99cd0 <GameCore::Congress::Manager::Edit()@plt>
    0x202eb56: mov    rbp,rax
    0x202eb59: mov    rdi,r12
    0x202eb5c: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202eb61: mov    rdi,rax
    0x202eb64: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202eb69: mov    edx,DWORD PTR [rbx]
    0x202eb6b: mov    DWORD PTR [rsp+0x10],0x0
    0x202eb73: mov    r8d,0x1
    0x202eb79: mov    rdi,rbp
    0x202eb7c: mov    esi,eax
    0x202eb7e: lea    rcx,[rsp+0x10]
    0x202eb83: call   1e25060 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::PlayerTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::PlayerTypes const&, int)@plt>
    0x202eb88: jmp    202e7a2
    0x202eb8d: call   1e99cd0 <GameCore::Congress::Manager::Edit()@plt>
    0x202eb92: mov    rbp,rax
    0x202eb95: mov    rdi,r12
    0x202eb98: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202eb9d: mov    rdi,rax
    0x202eba0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202eba5: mov    edx,DWORD PTR [rbx]
    0x202eba7: mov    DWORD PTR [rsp+0x10],0x0
    0x202ebaf: mov    r8d,0x1
    0x202ebb5: mov    rdi,rbp
    0x202ebb8: mov    esi,eax
    0x202ebba: lea    rcx,[rsp+0x10]
    0x202ebbf: call   1fa27f0 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::PolicyTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::PolicyTypes const&, int)@plt>
    0x202ebc4: jmp    202e7a2
    0x202ebc9: call   1e99cd0 <GameCore::Congress::Manager::Edit()@plt>
    0x202ebce: mov    rbp,rax
    0x202ebd1: mov    rdi,r12
    0x202ebd4: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202ebd9: mov    rdi,rax
    0x202ebdc: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202ebe1: mov    edx,DWORD PTR [rbx]
    0x202ebe3: mov    DWORD PTR [rsp+0x10],0x0
    0x202ebeb: mov    r8d,0x1
    0x202ebf1: mov    rdi,rbp
    0x202ebf4: mov    esi,eax
    0x202ebf6: lea    rcx,[rsp+0x10]
    0x202ebfb: call   1e56740 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::YieldTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::YieldTypes const&, int)@plt>
    0x202ec00: jmp    202e7a2
    0x202ec05: call   1e99cd0 <GameCore::Congress::Manager::Edit()@plt>
    0x202ec0a: mov    rbp,rax
    0x202ec0d: mov    rdi,r12
    0x202ec10: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202ec15: mov    rdi,rax
    0x202ec18: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202ec1d: mov    edx,DWORD PTR [rbx]
    0x202ec1f: mov    DWORD PTR [rsp+0x10],0x0
    0x202ec27: mov    r8d,0x1
    0x202ec2d: mov    rdi,rbp
    0x202ec30: mov    esi,eax
    0x202ec32: lea    rcx,[rsp+0x10]
    0x202ec37: call   1faa530 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::UnitPromotionClassTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::UnitPromotionClassTypes const&, int)@plt>
    0x202ec3c: jmp    202e7a2
    0x202ec41: lea    rdi,[rsp+0xf0]
    0x202ec49: call   1ed71a0 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202ec4e: add    rsp,0x108
    0x202ec55: pop    rbx
    0x202ec56: pop    r12
    0x202ec58: pop    r13
    0x202ec5a: pop    r14
    0x202ec5c: pop    r15
    0x202ec5e: pop    rbp
    0x202ec5f: ret
    0x202ec60: jmp    202ec86
    0x202ec62: jmp    202ec86
    0x202ec64: jmp    202ec86
    0x202ec66: jmp    202ec86
    0x202ec68: jmp    202ec86
    0x202ec6a: jmp    202ec86
    0x202ec6c: jmp    202ec86
    0x202ec6e: jmp    202ec86
    0x202ec70: jmp    202ec86
    0x202ec72: jmp    202ec86
    0x202ec74: jmp    202ec86
    0x202ec76: jmp    202ec86
    0x202ec78: jmp    202ec86
    0x202ec7a: jmp    202ec86
    0x202ec7c: jmp    202ec86
    0x202ec7e: jmp    202ec86
    0x202ec80: jmp    202ec86
    0x202ec82: jmp    202ec86
    0x202ec84: jmp    202ec86
    0x202ec86: mov    rbx,rax
    0x202ec89: jmp    202ec98
    0x202ec8b: mov    rbx,rax
    0x202ec8e: lea    rdi,[rsp+0x10]
    0x202ec93: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x202ec98: lea    rdi,[rsp+0xf0]
    0x202eca0: call   1ed71a0 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202eca5: mov    rdi,rbx
    0x202eca8: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x202e530);
}

// XP2 pending 0x202ecb0
void CultureAi::GetBestCivicsToResearch(unsigned int numCivics, GameCore::FixedPoint minScore, std::vector<unsigned int> & civics, std::vector<int> & scores) const {
    /* XP2 assembly
    0x202ecb0: push   rbp
    0x202ecb1: push   r15
    0x202ecb3: push   r14
    0x202ecb5: push   r13
    0x202ecb7: push   r12
    0x202ecb9: push   rbx
    0x202ecba: sub    rsp,0x38
    0x202ecbe: mov    r15,r8
    0x202ecc1: mov    r12,rdx
    0x202ecc4: mov    r14d,esi
    0x202ecc7: mov    rbp,rdi
    0x202ecca: mov    QWORD PTR [rsp+0x28],rcx
    0x202eccf: mov    rdi,rcx
    0x202ecd2: call   1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x202ecd7: mov    rdi,r15
    0x202ecda: call   1e730f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x202ecdf: lea    rdi,[rsp+0x8]
    0x202ece4: mov    rsi,r12
    0x202ece7: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x202ecec: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x202ecf1: mov    QWORD PTR [rsp+0x30],rbp
    0x202ecf6: lea    rbp,[rbp+0x4f8]
    0x202ecfd: mov    rdi,rbp
    0x202ed00: call   1e31740 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x202ed05: mov    r13,rax
    0x202ed08: mov    rdi,rbp
    0x202ed0b: call   1e6ae60 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x202ed10: mov    rbx,rax
    0x202ed13: cmp    r13,rbx
    0x202ed16: je     202ef6d
    0x202ed1c: add    QWORD PTR [rsp+0x30],0x98
    0x202ed25: mov    QWORD PTR [rsp+0x18],r12
    0x202ed2a: mov    DWORD PTR [rsp+0x4],r14d
    0x202ed2f: mov    QWORD PTR [rsp+0x10],rbx
    0x202ed34: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x202ed40: mov    rdi,r13
    0x202ed43: call   1f56140 <GameCore::AI::CivicAnalysis::GoalCivic() const@plt>
    0x202ed48: cmp    eax,0xffffffff
    0x202ed4b: je     202ef60
    0x202ed51: mov    rdi,QWORD PTR [rsp+0x30]
    0x202ed56: call   1f00a90 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->() const@plt>
    0x202ed5b: mov    rdi,rax
    0x202ed5e: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x202ed63: mov    rbp,rax
    0x202ed66: mov    rdi,r13
    0x202ed69: call   1f56140 <GameCore::AI::CivicAnalysis::GoalCivic() const@plt>
    0x202ed6e: mov    rdi,rbp
    0x202ed71: mov    esi,eax
    0x202ed73: call   1e04830 <GameCore::Player::Culture::CanProgress(GameCore::CivicTypes) const@plt>
    0x202ed78: test   al,al
    0x202ed7a: je     202ef60
    0x202ed80: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x202ed85: mov    rbp,rax
    0x202ed88: mov    rdi,r13
    0x202ed8b: call   1f56140 <GameCore::AI::CivicAnalysis::GoalCivic() const@plt>
    0x202ed90: mov    rdi,rbp
    0x202ed93: mov    esi,eax
    0x202ed95: call   1ec2e70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::At(unsigned int) const@plt>
    0x202ed9a: mov    rdi,rax
    0x202ed9d: call   1f45e00 <GameCore::Definition::Civic::GetTypeHash() const@plt>
    0x202eda2: mov    DWORD PTR [rsp+0xc],eax
    0x202eda6: mov    rbp,rsp
    0x202eda9: mov    rdi,rbp
    0x202edac: mov    rsi,r13
    0x202edaf: call   1eafeb0 <GameCore::AI::CivicAnalysis::Value() const@plt>
    0x202edb4: mov    rdi,rbp
    0x202edb7: mov    rsi,r12
    0x202edba: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x202edbf: test   al,al
    0x202edc1: lea    rbp,[rsp+0x8]
    0x202edc6: jne    202ef6d
    0x202edcc: mov    rdi,r15
    0x202edcf: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x202edd4: cmp    eax,r14d
    0x202edd7: jb     202edec
    0x202edd9: mov    rdi,rsp
    0x202eddc: mov    rsi,rbp
    0x202eddf: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x202ede4: test   al,al
    0x202ede6: jne    202ef6d
    0x202edec: mov    rdi,r15
    0x202edef: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x202edf4: cmp    eax,r14d
    0x202edf7: jae    202ee5f
    0x202edf9: mov    rbx,r12
    0x202edfc: mov    rdi,r15
    0x202edff: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x202ee04: mov    r12,rsp
    0x202ee07: mov    rsi,r12
    0x202ee0a: test   eax,eax
    0x202ee0c: je     202ee22
    0x202ee0e: mov    rdi,r12
    0x202ee11: mov    rsi,rbp
    0x202ee14: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x202ee19: test   al,al
    0x202ee1b: mov    rsi,rbp
    0x202ee1e: cmovne rsi,r12
    0x202ee22: mov    rdi,rbp
    0x202ee25: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x202ee2a: mov    rdi,QWORD PTR [rsp+0x28]
    0x202ee2f: lea    rsi,[rsp+0xc]
    0x202ee34: call   1edbc90 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int const&)@plt>
    0x202ee39: mov    rdi,r12
    0x202ee3c: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x202ee41: mov    DWORD PTR [rsp+0x24],eax
    0x202ee45: mov    rdi,r15
    0x202ee48: lea    rsi,[rsp+0x24]
    0x202ee4d: call   1e4e1f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::push_back(int&&)@plt>
    0x202ee52: mov    r12,rbx
    0x202ee55: mov    rbx,QWORD PTR [rsp+0x10]
    0x202ee5a: jmp    202ef60
    0x202ee5f: mov    rdi,r15
    0x202ee62: call   1ee5b30 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202ee67: mov    r12,rax
    0x202ee6a: mov    rdi,r15
    0x202ee6d: call   1f0e410 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202ee72: cmp    r12,rax
    0x202ee75: je     202eeac
    0x202ee77: mov    rcx,r12
    0x202ee7a: add    rcx,0x4
    0x202ee7e: cmp    rcx,rax
    0x202ee81: je     202eeac
    0x202ee83: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x202ee90: mov    edx,DWORD PTR [rcx]
    0x202ee92: mov    rbx,rcx
    0x202ee95: cmp    edx,DWORD PTR [r12]
    0x202ee99: jl     202ee9e
    0x202ee9b: mov    rbx,r12
    0x202ee9e: add    rcx,0x4
    0x202eea2: mov    r12,rbx
    0x202eea5: cmp    rax,rcx
    0x202eea8: jne    202ee90
    0x202eeaa: jmp    202eeaf
    0x202eeac: mov    rbx,r12
    0x202eeaf: mov    rdi,r15
    0x202eeb2: call   1ee5b30 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202eeb7: sub    rbx,rax
    0x202eeba: mov    r12d,DWORD PTR [rsp+0xc]
    0x202eebf: shr    rbx,0x2
    0x202eec3: movsxd rbp,ebx
    0x202eec6: mov    rdi,QWORD PTR [rsp+0x28]
    0x202eecb: mov    rsi,rbp
    0x202eece: call   1f2b4b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x202eed3: mov    DWORD PTR [rax],r12d
    0x202eed6: mov    rdi,rsp
    0x202eed9: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x202eede: mov    ebx,eax
    0x202eee0: mov    rdi,r15
    0x202eee3: mov    rsi,rbp
    0x202eee6: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x202eeeb: mov    DWORD PTR [rax],ebx
    0x202eeed: mov    rdi,r15
    0x202eef0: call   1ee5b30 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202eef5: mov    rbp,rax
    0x202eef8: mov    rdi,r15
    0x202eefb: call   1f0e410 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202ef00: cmp    rbp,rax
    0x202ef03: je     202ef3b
    0x202ef05: mov    rcx,rbp
    0x202ef08: add    rcx,0x4
    0x202ef0c: cmp    rcx,rax
    0x202ef0f: je     202ef3b
    0x202ef11: mov    r12,QWORD PTR [rsp+0x18]
    0x202ef16: mov    r14d,DWORD PTR [rsp+0x4]
    0x202ef1b: mov    rbx,QWORD PTR [rsp+0x10]
    0x202ef20: mov    esi,DWORD PTR [rcx]
    0x202ef22: mov    rdx,rcx
    0x202ef25: cmp    esi,DWORD PTR [rbp+0x0]
    0x202ef28: jl     202ef2d
    0x202ef2a: mov    rdx,rbp
    0x202ef2d: add    rcx,0x4
    0x202ef31: mov    rbp,rdx
    0x202ef34: cmp    rax,rcx
    0x202ef37: jne    202ef20
    0x202ef39: jmp    202ef4d
    0x202ef3b: mov    rdx,rbp
    0x202ef3e: mov    r12,QWORD PTR [rsp+0x18]
    0x202ef43: mov    r14d,DWORD PTR [rsp+0x4]
    0x202ef48: mov    rbx,QWORD PTR [rsp+0x10]
    0x202ef4d: mov    esi,DWORD PTR [rdx]
    0x202ef4f: lea    rdi,[rsp+0x8]
    0x202ef54: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x202ef59: nop    DWORD PTR [rax+0x0]
    0x202ef60: add    r13,0x50
    0x202ef64: cmp    r13,rbx
    0x202ef67: jne    202ed40
    0x202ef6d: add    rsp,0x38
    0x202ef71: pop    rbx
    0x202ef72: pop    r12
    0x202ef74: pop    r13
    0x202ef76: pop    r14
    0x202ef78: pop    r15
    0x202ef7a: pop    rbp
    0x202ef7b: ret
    */
    xp2::unimplemented(0x202ecb0);
}

// Linux XP2 RVA 0x202ef80
void CultureAi::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    if (priority != m_priority.m_value || !firstActivation) return;
    auto& rows = m_civicAnalyzers.edit();
    for (auto& row : rows) {
        const unsigned index = static_cast<unsigned>(row.GoalCivic());
        row.CalculateFullValue(rows, index < m_favoredCivics.m_value.size() && m_favoredCivics.m_value[index]);
    }
    // Government values use the previous activation's slot maxima.
    for (const auto& government : Definitions::GetGovernmentDefinitions()) {
        const auto index = government->GetCollectionIndex();
        const auto discount = m_player->GetGrandStrategicAI().GetPlayerDiscount();
        const auto horizon = Context::Globals::GetGame()->GetGlobalAi().GetHorizon(ValueHorizon::STANDARD);
        m_govtValues.edit()[index] = ValueManager::Value(GovernmentTypes{static_cast<int>(index)},
            discount, 0, horizon, *m_player, &GetGovernmentAnalyzers()[index]);
    }
    const auto& slots = Definitions::GetGovernmentSlotDefinitions();
    const auto& policies = m_policyAnalyzers.m_value;
    for (unsigned i = 0; i < slots.GetCount(); ++i) {
        const auto type = GovernmentSlotTypes{static_cast<int>(i)};
        const bool wildcard = slots.At(i)->IsAllowsAnyPolicy();
        // Linux XP2 RVA 0x20317d0
        const auto less = [type, wildcard](const PolicyAnalysis& a, const PolicyAnalysis& b) {
            if (!wildcard && (a.SlotType() == type) != (b.SlotType() == type))
                return b.SlotType() == type;
            return a.Value() < b.Value();
        };
        const auto best = std::max_element(policies.begin(), policies.end(), less);
        m_bestSlotPolicyValues.edit()[i] = best == policies.end() ? FixedPoint{} : best->Value();
    }
    m_greatWorkManager.edit().DoTurnActivate();
    auto* game = m_player->game;
    const bool human = game && game->GetConfiguration(m_player->GetID()).IsHuman();
    if (!human) m_greatWorkManager.edit().ExecuteRequests();
    using Simulation::AICities::Progress;
    auto& contracts = m_managedContracts.edit();
    for (auto& handle : contracts) {
        if (handle.get() && (handle->GetProgress() == Progress::CP_IN_PROGRESS || handle->GetProgress() == Progress::CP_ACCEPTED)
            && handle->Validate(*this)) {
            handle->Update(*this);
            handle->Execute(*this);
        } else {
            if (handle.get()) handle->Update(*this);
            handle.Release();
        }
    }
    auto* tail = std::remove(contracts.begin(), contracts.end(), nullptr);
    while (contracts.end() != tail) contracts.erase(contracts.end() - 1);
    if (m_mustChangePolicies.m_value) {
        m_mustChangePolicies.edit() = false;
        if (!human) PurchaseAndSlotPolicies(CivicTypes{-1});
    }

    if (!human && Context::Globals::GetContext()) {
        const auto* world = Context::Globals::GetContext()->GetStream().turns.world;
        if (world && world->congress.manager) {
            std::vector<Simulation::Congress::Hash> types, reasons;
            std::vector<Simulation::Congress::Int> targets;
            world->congress.manager->GetDiscussionsToDecideOn(types, targets, reasons, m_player->GetID(), world->congress);
            if (types.size() != targets.size() || types.size() != reasons.size()) return;
            // Search can close emergencies before checking membership. Only
            // alive majors receive invitations and can reach the proposal loop.
        }
    }
    // NPCs rejoin at 0x202fa52 after the Congress proposal loop, even
    // when there are no discussions. Only mismatched lists exit early.
    if (game && game->components)
        if (const auto* parks = Game::NationalParks::Get(*game->components)) RefreshParkSpots(*parks);
    auto& naturalists = m_numNaturalists.edit();
    naturalists = 0;
    if (const auto* units = m_player->GetUnits()) {
        const auto& definitions = Definitions::GetUnitDefinitions();
        for (const auto& unit : units->GetList().Native()) {
            if (const auto* type = definitions.At(unsigned(unit.type)); type && type->GetParkCharges() > 0)
                ++naturalists;
        }
    }

    if (m_player->GetCulture()->GetProgressingCivic() == -1) QueueNextCivic(CivicTypes{-1});

    // Linux XP2 RVA 0x20339d0
    const auto bySoloScore = [](const CivicAnalysis& a, const CivicAnalysis& b) {
        return a.SoloValue() > b.SoloValue();
    };
    if (rows.size() > 1) std::stable_sort(rows.begin(), rows.end(), bySoloScore);
    ::Types::Vector<CivicTypes, ::Types::LinearAlloc::Default<1, 0>> desired;
    desired.reserve(rows.size());
    for (const auto& row : rows)
        if (row.TurnsNeeded() >= 0 && !row.HasBoost()) desired.push_back(row.GoalCivic());
    m_boostManager.edit().ManageBoosts(desired, "Seek Civic Boost");
    // Linux XP2 RVA 0x2034810
    const auto byGoalCivic = [](const CivicAnalysis& a, const CivicAnalysis& b) {
        return a.GoalCivic() < b.GoalCivic();
    };
    if (rows.size() > 1) std::stable_sort(rows.begin(), rows.end(), byGoalCivic);

    const auto* archaeology = game && game->components ? Game::Archaeology::Get(*game->components) : nullptr;
    const auto* map = game ? game->map_instance : nullptr;
    const auto* units = m_player->GetUnits();
    const auto* cities = m_player->GetCities();
    const int owner = m_player->GetID();
    if (!archaeology || !map || !units || !cities || !map->GetPlayerVisibility().IsValid(owner)) return;
    const auto& sight = map->GetPlayerVisibility(owner);
    const auto& yields = map->GetImprovementYields();
    for (const auto& unit : units->GetList().Native()) {
        if (unit.GetAiController() != UINT32_MAX) continue;
        const auto home = unit.GetArchaeology().GetHomeCityID();
        if (home == UINT32_MAX || !cities->GetList().Slots().Find(home)) continue;
        auto best = PlotCoord::Default();
        int distance = 0;
        for (const auto& record : archaeology->GetArchaeologyList()) {
            if (!sight.IsRevealed(record.location)) continue;
            const auto* plot = map->GetPlot(record.location);
            if (!plot) continue;
            const auto& tile = yields.plots.at(plot->index);
            if (tile.resource == -1) continue;
            const int other = tile.GetOwner();
            if (other != -1 && other != owner) {
                const auto* diplomacy = m_player->GetDiplomacy();
                if (!diplomacy || diplomacy->IsPromiseMade(other, 0x1347b09f)) continue;
            }
            if (tile.IsWater(yields.defs) && !unit.GetArchaeology().IsCanExtractSeaArtifacts()) continue;
            const int steps = map->GetPlotDistance(unit.GetLocation(), record.location);
            if (best.IsValid() && distance <= steps) continue;
            best = record.location;
            distance = steps;
        }
        if (!best.IsValid()) continue;
        GameModifierAnalysis trigger;
        trigger.UnitList.push_back(unit.GetID());
        const auto plot = map->View(map->GetPlot(best)->index);
        trigger.Plot = &plot;
        m_player->GetSignals().unit_event.Emit(GlobalAi::Get().indices.events.AI_EVENT_MANAGE_ARCHAEOLOGIST, &trigger);
    }
}

bool CultureAi::mustChangePolicies() const { return m_mustChangePolicies.m_value; }
void CultureAi::setMustChangePolicies(bool value) { m_mustChangePolicies.edit() = value; }
void CultureAi::clearPolicyAnalyzers() { m_policyAnalyzers.edit().clear(); }

// Linux XP2 RVA 0x20300c0
void CultureAi::PurchaseAndSlotPolicies(GameCore::CivicTypes completedCivic) {
    auto* player = m_player.get();
    if (!player || !player->game) return;
    const auto& config = player->game->config.GetPlayerConfiguration(player->GetID());
    if (config.IsHuman() || !config.IsMajor()) return;

    const auto& policyRows = m_policyAnalyzers.m_value;
    if (completedCivic != CivicTypes{-1}) {
        // Linux XP2 RVA 0x2031980
        const auto byValue = [](const PolicyAnalysis& a, const PolicyAnalysis& b) {
            return a.Value() < b.Value();
        };
        const auto best = std::max_element(policyRows.begin(), policyRows.end(), byValue);
        if (best == policyRows.end() || best->Value() < FixedPoint{0}) {
            m_mustChangePolicies.edit() = true;
            return;
        }
    }

    if (m_changingGovernment) return;
    const auto* upkeep = player->active_upkeep();
    if (!upkeep || !upkeep->culture_turn.policies || !upkeep->culture_turn.context) return;

    auto& policyState = *upkeep->culture_turn.policies;
    auto context = *upkeep->culture_turn.context;
    context.turn = player->game->GetCurrentGameTurn();
    const auto owner = player->GetID();
    if (!player->ai_control || !player->ai_control->timing) return;
    Simulation::CivicsCommands::Player target{context, policyState,
        upkeep->culture_turn.policy_signal, upkeep->culture_turn.report};
    Simulation::CivicsCommands::World world{player->game->processor, *player->ai_control->timing};
    if (static_cast<unsigned>(owner) >= world.players.size()) return;
    world.players[owner] = &target;
    using Simulation::CivicsCommands::Command;

    const int numGovernments = static_cast<int>(Definitions::GetGovernmentDefinitions().GetCount());
    FixedPoint bestGovtValue{0};
    const FixedPoint discount = player->GetGrandStrategicAI().GetPlayerDiscount();
    struct ChangingGuard {
        bool& flag;
        ~ChangingGuard() { flag = false; }
    } guard{m_changingGovernment};
    m_changingGovernment = true;

    GovernmentTypes bestGovt{-1};
    for (int i = 0; i < numGovernments; ++i) {
        if (!policyState.CanChangeGovernment(context, i) && policyState.current != i) continue;
        const int horizon = Context::Globals::GetGame()->GetGlobalAi().GetHorizon(ValueHorizon::SHORT);
        const auto* mods = static_cast<unsigned>(i) < m_governmentModifiers.size()
            ? &m_governmentModifiers[i]
            : nullptr;
        const FixedPoint value = ValueManager::Value(GovernmentTypes{i}, discount, 0, horizon, *player, mods);
        if (bestGovt == GovernmentTypes{-1} || value > bestGovtValue) {
            bestGovtValue = value;
            bestGovt = GovernmentTypes{i};
        }
    }
    if (static_cast<int>(bestGovt) != policyState.current) {
        Messages::CivicsCommand{owner, Command::change_government, static_cast<int>(bestGovt), 0}.Execute(world);
    }

    const int numSlots = policyState.GetNumPolicySlots();
    const int numPolicies = static_cast<int>(Definitions::GetPolicyDefinitions().GetCount());
    for (int slot = 0; slot < numSlots; ++slot) {
        const int currentPolicy = policyState.GetSlotPolicy(slot);
        int bestPolicy = currentPolicy;
        FixedPoint bestValue{-1};
        if (currentPolicy != -1) {
            if (static_cast<unsigned>(currentPolicy) < policyRows.size()) {
                bestValue = policyRows[static_cast<unsigned>(currentPolicy)].Value();
            }
            if (policyState.IsPolicyObsolete(context, currentPolicy)) {
                bestPolicy = -1;
                bestValue = FixedPoint{-1};
            }
        }
        for (int p = 0; p < numPolicies; ++p) {
            if (static_cast<unsigned>(p) >= policyRows.size()) break;
            const FixedPoint value = policyRows[static_cast<unsigned>(p)].Value();
            if (value > bestValue && policyState.CanSlotPolicy(context, p, slot)
                && !policyState.IsPolicyObsolete(context, p)) {
                bestValue = value;
                bestPolicy = p;
            }
        }
        if (bestPolicy != -1 && bestPolicy != currentPolicy) {
            Messages::CivicsCommand{owner, Command::enact_policy, bestPolicy, slot}.Execute(world);
        }
    }
}

// Linux XP2 RVA 0x20307c0
bool CultureAi::ReceiveContract(GameCore::AI::Control::Handle & contract) {
    if (!contract || !contract->Validate(*this)) return false;
    m_managedContracts.edit().push_back(contract);
    return true;
}

// Linux XP2 RVA 0x2030810
GameCore::AI::OffTurnProcessingStatus CultureAi::DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue) {
    if (m_doneOffTurn.m_value && HasAnalyzedCivicTree() && HasAnalyzedPolicyTree())
        return OffTurnProcessingStatus::NOT_PROCESSED;
    if (!m_player->grand_strategic_ai || !m_player->GetGrandStrategicAI().GetUnitProduction().IsReady())
        return OffTurnProcessingStatus::NOT_PROCESSED;

    auto& ai = Context::Globals::GetGame()->GetGlobalAi();
    Simulation::JobSubmission submission(ai.m_aiJobList);
    if (!HasAnalyzedCivicTree() && !HasAnalyzedPolicyTree()) {
        auto& preferences = m_pseudoYieldPreferences.edit();
        std::fill(preferences.begin(), preferences.end(), FixedPoint{0});
        if (const auto* units = m_player->GetUnits()) {
            for (const auto& unit : units->GetList().Native()) {
                const auto& person = unit.GetGreatPerson();
                if (!person.IsGreatPerson()) continue;
                const auto* individual = Definitions::GetGreatPersonIndividualDefinitions().At(
                    static_cast<unsigned>(person.GetIndividual()));
                for (const auto* work : individual->GetGreatWorkCollection()) {
                    if (!work) continue;
                    const auto* object = work->GetGreatWorkObjectReference();
                    auto& value = preferences.at(object->GetPseudoYieldReference()->GetCollectionIndex());
                    if (value == FixedPoint{0}) value = 0.5f;
                }
            }
        }
        const auto* works = civicRules().works;
        const auto* cities = m_player->GetCities();
        if (works && cities) {
            for (const auto& [id, city] : cities->GetList()) {
                const auto* production = city.GetBuildQueue().effects.buildings;
                if (!production || !production->great_works) continue;
                for (const auto& building : production->great_works->GetGreatWorkBuildings()) {
                    if (std::ranges::none_of(building.slots, [](const auto& slot) { return slot.work == -1; }))
                        continue;
                    for (const auto& slot : building.slots) {
                        if (slot.work == -1) continue;
                        const auto type = works->works.at(slot.work).type;
                        const auto* work = Definitions::GetGreatWorkDefinitions().At(type);
                        // 0x2030c40 indexes the object itself, unlike the unit pass.
                        auto& value = preferences.at(work->GetGreatWorkObjectReference()->GetCollectionIndex());
                        if (value == FixedPoint{0}) value -= FixedPoint{0.5f};
                    }
                }
            }
        }
    }
    if (!HasAnalyzedCivicTree()) {
        ai.SubmitJob(m_threadedCivicAnalyzer, "Civic Tree Analysis");
        if (civicRules().works) ai.SubmitJob(m_greatWorkManager.edit(), "Great Work Collection Analysis");
        ai.SubmitJob(m_threadedRockbandAnalyzer, "Rock band Analysis");
        m_threadedResolutionAnalyzer.Execute(0);
    } else if (m_player->research_ai && m_player->GetResearchAI().HasAnalyzedTechTree()) {
        SubmitPolicyAnalysis(ai);
    }
    ai.RunJobs();
    return shouldContinue();
}

namespace {
void forEachEmergencyPreference(const CultureAi& culture, EmergencyTypes emergency, auto apply) {
    const auto* base = Definitions::GetEmergencyAllianceDefinitions().At(static_cast<unsigned>(emergency));
    const auto* expansion = Definitions::GetEmergencyAlliance_XP2Definitions().Find(base->GetEmergencyTypeHash());
    if (!expansion) return;
    for (const auto* discussion : expansion->GetDiscussionCollectionReference()) {
        if (!culture.IsDiscussionFavored(static_cast<DiscussionTypes>(discussion->GetCollectionIndex()))) continue;
        for (const auto* change : discussion->GetAiChangeCollectionReference()) {
            if (const auto* yield = change->GetPseudoYieldReference())
                apply(yield->GetCollectionIndex(), FixedPoint{change->GetValue()});
        }
    }
}
}

// Linux XP2 RVA 0x2030df0
void CultureAi::OnEmergencyStarts(GameCore::PlayerTypes target, GameCore::EmergencyTypes emergency, int startingTurn) {
    forEachEmergencyPreference(*this, emergency, [this](unsigned index, FixedPoint value) {
        m_congressPseudoYieldPreferences.edit()[index] += value;
    });
}

// Linux XP2 RVA 0x2030f50
void CultureAi::OnEmergencyEnds(GameCore::PlayerTypes target, GameCore::EmergencyTypes emergency, int startingTurn) {
    forEachEmergencyPreference(*this, emergency, [this](unsigned index, FixedPoint value) {
        m_congressPseudoYieldPreferences.edit()[index] -= value;
    });
}

// Linux XP2 RVA 0x20310b0
void CultureAi::InitializePostLoad() {
    for (auto& handle : m_managedContracts.edit()) handle.InitializePostLoad();
}

// Linux XP2 RVA 0x2031100
void CultureAi::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& global = Context::Globals::GetGame()->GetGlobalAi();
    auto& civics = global.GetCivicsHandler();
    auto& policies = global.GetPoliciesHandler();
    auto& resolutions = global.GetResolutionHandler();
    auto& discussions = global.GetDiscussionHandler();
    civics.ExecuteAgendaQuery(m_favoredCivics.edit(), agenda, HandicapTypes{m_player->difficulty});
    policies.ExecuteAgendaQuery(m_favoredPolicies.edit(), agenda, HandicapTypes{m_player->difficulty});
    resolutions.ExecuteAgendaQuery(m_favoredResolutions.edit(), agenda, HandicapTypes{m_player->difficulty});
    discussions.ExecuteAgendaQuery(m_favoredDiscussions.edit(), agenda, HandicapTypes{m_player->difficulty});
    m_boostManager.edit().AddPlayerAgenda(agenda);
}

// XP2 pending 0x2031270
void CultureAi::LogPolicyScores() {
    /* XP2 assembly
    0x2031270: push   rbp
    0x2031271: push   r15
    0x2031273: push   r14
    0x2031275: push   r13
    0x2031277: push   r12
    0x2031279: push   rbx
    0x203127a: sub    rsp,0x48
    0x203127e: mov    QWORD PTR [rsp],rdi
    0x2031282: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2031287: mov    rcx,QWORD PTR [rax]
    0x203128a: mov    esi,0xbbf4c665
    0x203128f: mov    rdi,rax
    0x2031292: call   QWORD PTR [rcx+0x48]
    0x2031295: mov    QWORD PTR [rsp+0x18],rax
    0x203129a: test   rax,rax
    0x203129d: je     20314c5
    0x20312a3: mov    rdi,QWORD PTR [rsp+0x18]
    0x20312a8: mov    rax,QWORD PTR [rdi]
    0x20312ab: call   QWORD PTR [rax+0x38]
    0x20312ae: test   al,al
    0x20312b0: je     20314c5
    0x20312b6: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x20312bb: mov    rbx,rax
    0x20312be: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x20312c3: mov    QWORD PTR [rsp+0x38],rax
    0x20312c8: mov    QWORD PTR [rsp+0x28],rbx
    0x20312cd: mov    rdi,rbx
    0x20312d0: call   1e16a70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::GetCount() const@plt>
    0x20312d5: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20312da: mov    rdi,rax
    0x20312dd: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20312e2: mov    DWORD PTR [rsp+0xc],eax
    0x20312e6: mov    rax,QWORD PTR [rsp]
    0x20312ea: lea    rbx,[rax+0x4f8]
    0x20312f1: mov    rdi,rbx
    0x20312f4: call   1e31740 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20312f9: mov    rbp,rax
    0x20312fc: mov    rdi,rbx
    0x20312ff: call   1e6ae60 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2031304: mov    QWORD PTR [rsp+0x40],rax
    0x2031309: cmp    rbp,rax
    0x203130c: je     20313d9
    0x2031312: mov    rax,QWORD PTR [rsp]
    0x2031316: lea    rax,[rax+0x98]
    0x203131d: mov    QWORD PTR [rsp+0x30],rax
    0x2031322: mov    r12,QWORD PTR [rsp+0x18]
    0x2031327: nop    WORD PTR [rax+rax*1+0x0]
    0x2031330: mov    rdi,rbp
    0x2031333: call   1fa1ec0 <GameCore::AI::CivicAnalysis::TurnsNeeded() const@plt>
    0x2031338: test   eax,eax
    0x203133a: js     20313ca
    0x2031340: mov    rax,QWORD PTR [r12]
    0x2031344: mov    r15,QWORD PTR [rax+0x10]
    0x2031348: mov    rdi,QWORD PTR [rsp+0x30]
    0x203134d: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2031352: mov    rdi,rax
    0x2031355: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x203135a: mov    r13d,eax
    0x203135d: mov    rdi,rbp
    0x2031360: call   1f56140 <GameCore::AI::CivicAnalysis::GoalCivic() const@plt>
    0x2031365: mov    rdi,QWORD PTR [rsp+0x38]
    0x203136a: mov    esi,eax
    0x203136c: call   1ec2e70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::At(unsigned int) const@plt>
    0x2031371: mov    rdi,rax
    0x2031374: call   1e2ccc0 <GameCore::Definition::Civic::GetCivicType() const@plt>
    0x2031379: mov    r14,rax
    0x203137c: lea    rbx,[rsp+0x8]
    0x2031381: mov    rdi,rbx
    0x2031384: mov    rsi,rbp
    0x2031387: call   1eafeb0 <GameCore::AI::CivicAnalysis::Value() const@plt>
    0x203138c: mov    rdi,rbx
    0x203138f: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2031394: cvtss2sd xmm0,xmm0
    0x2031398: movsd  QWORD PTR [rsp+0x10],xmm0
    0x203139e: mov    rdi,rbp
    0x20313a1: call   1fa1ec0 <GameCore::AI::CivicAnalysis::TurnsNeeded() const@plt>
    0x20313a6: mov    ebx,eax
    0x20313a8: mov    al,0x1
    0x20313aa: mov    rdi,r12
    0x20313ad: lea    rsi,[rip+0xdd08d8]        # 2e01c8c <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x45c>
    0x20313b4: mov    r8,r14
    0x20313b7: mov    edx,DWORD PTR [rsp+0xc]
    0x20313bb: mov    ecx,r13d
    0x20313be: movsd  xmm0,QWORD PTR [rsp+0x10]
    0x20313c4: mov    r9d,ebx
    0x20313c7: call   r15
    0x20313ca: add    rbp,0x50
    0x20313ce: cmp    QWORD PTR [rsp+0x40],rbp
    0x20313d3: jne    2031330
    0x20313d9: mov    rax,QWORD PTR [rsp]
    0x20313dd: lea    rbx,[rax+0x520]
    0x20313e4: mov    rdi,rbx
    0x20313e7: call   1f4dba0 <Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20313ec: mov    rbp,rax
    0x20313ef: mov    rdi,rbx
    0x20313f2: call   1e71f60 <Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20313f7: mov    r12,rax
    0x20313fa: cmp    rbp,r12
    0x20313fd: je     20314c5
    0x2031403: add    QWORD PTR [rsp],0x98
    0x203140b: lea    r15,[rsp+0x20]
    0x2031410: mov    rdi,r15
    0x2031413: mov    rsi,rbp
    0x2031416: call   1e9fe30 <GameCore::AI::PolicyAnalysis::Value() const@plt>
    0x203141b: xor    esi,esi
    0x203141d: lea    rbx,[rsp+0x8]
    0x2031422: mov    rdi,rbx
    0x2031425: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x203142a: mov    rdi,r15
    0x203142d: mov    rsi,rbx
    0x2031430: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2031435: test   al,al
    0x2031437: je     20314b8
    0x2031439: mov    r15,QWORD PTR [rsp+0x18]
    0x203143e: mov    rax,QWORD PTR [r15]
    0x2031441: mov    rax,QWORD PTR [rax+0x10]
    0x2031445: mov    QWORD PTR [rsp+0x10],rax
    0x203144a: mov    rdi,QWORD PTR [rsp]
    0x203144e: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2031453: mov    rdi,rax
    0x2031456: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x203145b: mov    r14d,eax
    0x203145e: mov    rdi,rbp
    0x2031461: call   1f88660 <GameCore::AI::PolicyAnalysis::Policy() const@plt>
    0x2031466: mov    rdi,QWORD PTR [rsp+0x28]
    0x203146b: mov    esi,eax
    0x203146d: call   1e36410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::At(unsigned int) const@plt>
    0x2031472: mov    rdi,rax
    0x2031475: call   1ed1190 <GameCore::Definition::Policy::GetPolicyType() const@plt>
    0x203147a: mov    r13,rax
    0x203147d: lea    rbx,[rsp+0x8]
    0x2031482: mov    rdi,rbx
    0x2031485: mov    rsi,rbp
    0x2031488: call   1e9fe30 <GameCore::AI::PolicyAnalysis::Value() const@plt>
    0x203148d: mov    rdi,rbx
    0x2031490: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2031495: cvtss2sd xmm0,xmm0
    0x2031499: mov    al,0x1
    0x203149b: mov    rdi,r15
    0x203149e: lea    r15,[rsp+0x20]
    0x20314a3: lea    rsi,[rip+0xdd07ff]        # 2e01ca9 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x479>
    0x20314aa: mov    edx,DWORD PTR [rsp+0xc]
    0x20314ae: mov    ecx,r14d
    0x20314b1: mov    r8,r13
    0x20314b4: call   QWORD PTR [rsp+0x10]
    0x20314b8: add    rbp,0x50
    0x20314bc: cmp    r12,rbp
    0x20314bf: jne    2031410
    0x20314c5: add    rsp,0x48
    0x20314c9: pop    rbx
    0x20314ca: pop    r12
    0x20314cc: pop    r13
    0x20314ce: pop    r14
    0x20314d0: pop    r15
    0x20314d2: pop    rbp
    0x20314d3: ret
    */
    xp2::unimplemented(0x2031270);
}

// Linux XP2 RVA 0x2031500
void CultureAi::QueueNextCivic(GameCore::CivicTypes completedCivic) {
    const auto& slot = m_player->game->config.GetPlayerConfiguration(m_player->GetID());
    if (slot.IsHuman() || slot.level == Simulation::Initialization::barbarian) return;
    if (!slot.IsMinor() && !m_player->IsFreeCities(m_player->game->config)) return;
    auto& culture = *m_player->EditCulture();
    const auto& rules = civicRules();
    // Comparator at 0x2031880. Compare the low signed word of the product,
    // even when both durations are negative or multiplication overflows.
    // Linux XP2 RVA 0x2031880
    const auto replace = [completedCivic](const CivicAnalysis& a, const CivicAnalysis& b) {
        if (a.IsOwned() != b.IsOwned()) return a.IsOwned();
        if (a.NextCivicNeeded() != b.NextCivicNeeded()) {
            if (a.NextCivicNeeded() == completedCivic) return true;
            if (b.NextCivicNeeded() == completedCivic) return false;
        }
        if (static_cast<int>(static_cast<unsigned>(a.TurnsNeeded()) * b.TurnsNeeded()) > 0)
            return a.Value() < b.Value();
        return a.TurnsNeeded() < b.TurnsNeeded();
    };
    const CivicAnalysis* best = nullptr;
    for (const auto& row : m_civicAnalyzers.m_value)
        if (!best || replace(*best, row)) best = &row;
    if (best && culture.CanProgress(rules, static_cast<int>(best->NextCivicNeeded()))) {
        Utilities::Queue<int>::PushBack(culture.EditCivicQueue(), static_cast<int>(best->NextCivicNeeded()));
        return;
    }
    Utilities::WeightedVector<CivicTypes, 10> choices;
    const unsigned count = Definitions::GetCivicDefinitions().GetCount();
    choices.reserve(count);
    for (unsigned i = 0; i < count; ++i) {
        const int index = static_cast<int>(i);
        if (!culture.HasCivic(rules, index) && culture.CanProgress(rules, index))
            choices.push_back(CivicTypes{index}, 1);
    }
    if (choices.size() <= 0) return;
    const auto choice = choices.ChooseAtRandom([this](std::uint16_t bound, const char*) {
        return m_player->game->GetRandNum(bound);
    }, "Random Civic Choice");
    Utilities::Queue<int>::PushBack(culture.EditCivicQueue(), static_cast<int>(choice));
}

// Linux XP2 RVA 0x2036750
const TreeModifierLists& CultureAi::GetPolicyAnalyzers() const {
    return m_policyModifiers;
}

// Linux XP2 RVA 0x2036760
const TreeModifierLists& CultureAi::GetGovernmentAnalyzers() const {
    return m_governmentModifiers;
}

// Linux XP2 RVA 0x2036770
const TreeModifierLists& CultureAi::GetCivicAnalyzers() const {
    return m_civicModifiers;
}

// Linux XP2 RVA 0x2036970
bool CultureAi::IsResolutionFavored(GameCore::ResolutionTypes res) const {
    return m_favoredResolutions.m_value.at(static_cast<int>(res)) > 0;
}

// Linux XP2 RVA 0x2036990
bool CultureAi::IsResolutionDisfavored(GameCore::ResolutionTypes res) const {
    return m_favoredResolutions.m_value.at(static_cast<int>(res)) < 0;
}

// Linux XP2 RVA 0x2038e10
bool CultureAi::IsDiscussionFavored(GameCore::DiscussionTypes res) const {
    return m_favoredDiscussions.m_value.at(static_cast<int>(res)) > 0;
}

// Linux XP2 RVA 0x2038e30
bool CultureAi::IsDiscussionDisfavored(GameCore::DiscussionTypes res) const {
    return m_favoredDiscussions.m_value.at(static_cast<int>(res)) < 0;
}

// Linux XP2 RVA 0x203b850
bool CultureAi::HasAnalyzedCivicTree() const {
    return m_threadedCivicAnalyzer.IsUpdated();
}

// Linux XP2 RVA 0x210e430
::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>& CultureAi::EditFavoredResolutions() {
    return m_favoredResolutions.edit();
}

// Linux XP2 RVA 0x210e4c0
::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>& CultureAi::EditFavoredDiscussions() {
    return m_favoredDiscussions.edit();
}

// Linux XP2 RVA 0x213d030
const RockBandAnalysis::Rows & CultureAi::GetRockBandDestinations() const { return m_rockbandAnalyzers.m_value; }

// Linux XP2 RVA 0x21d5580
GameCore::FixedPoint CultureAi::GetValueOfGovt(GameCore::GovernmentTypes govt) const {
    return m_govtValues.m_value[static_cast<int>(govt)];
}

// Linux XP2 RVA 0x21d5bc0
GameCore::FixedPoint CultureAi::BestPolicyValue(GameCore::GovernmentSlotTypes slotType) const {
    const auto index = static_cast<unsigned>(slotType);
    if (index >= m_bestSlotPolicyValues.m_value.size()) throw std::out_of_range("government slot index");
    return m_bestSlotPolicyValues.m_value[index];
}

// Linux XP2 RVA 0x21d65a0
bool CultureAi::HasNaturalist() const {
    return m_numNaturalists.m_value > 0;
}

CultureAi_GreatWorks& CultureAi::greatWorkManager() { return m_greatWorkManager.m_value; }

const ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>>& CultureAi::favoredCivics() const {
    return m_favoredCivics.m_value;
}

const ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>>& CultureAi::favoredPolicies() const {
    return m_favoredPolicies.m_value;
}

bool CultureAi::readyForAgendas(const Player::Instance& player) const {
    return boundTo(player) && m_boostManager.m_value.boundTo(player);
}

bool CultureAi::boundTo(const Player::Instance& player) const { return m_player.get() == &player; }

void CultureAi::BindAnalysis(Player::Instance& player, CivicAnalysis::Rows&& rows) {
    m_player = &player;
    m_civicAnalyzers.edit() = std::move(rows);
}

bool CultureAi::HasAnalysis(CivicTypes civic) const {
    return static_cast<unsigned>(civic) < m_civicAnalyzers.m_value.size();
}

} // namespace GameCore::AI
