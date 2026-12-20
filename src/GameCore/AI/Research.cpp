#include "GameCore/Context/Globals.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Message/Functions.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include <algorithm>
#include <stdexcept>

namespace GameCore::AI {

FAutoVariable<Research::ContractList, Research> Research::diplomaticContracts(FAutoArchive& archive) {
    return {"m_managedContracts", archive};
}

Research::ContractList& Research::contracts(FAutoVariable<ContractList, Research>& variable) {
    return variable.edit();
}

const Research::ContractList& Research::contracts(const FAutoVariable<ContractList, Research>& variable) {
    return variable.m_value;
}
namespace {
bool autonomousResearch(const Player::Instance& player) {
    const auto& slot = player.game->config.GetPlayerConfiguration(player.GetID());
    return slot.IsMinor() || slot.level == Simulation::Initialization::barbarian ||
           player.IsFreeCities(player.game->config);
}

bool canQueueResearch(const Player::Instance& player) {
    return autonomousResearch(player) && !player.game->config.GetPlayerConfiguration(player.GetID()).IsHuman();
}

Simulation::PlayerUpkeep& researchUpkeep(const Player::Instance& player) {
    if (auto* upkeep = player.active_upkeep()) return *upkeep;
    throw std::logic_error("missing active research inputs");
}

bool workingResearchContract(Control::Handle& handle) {
    using Simulation::AICities::Progress;
    return handle.get() && (handle->GetProgress() == Progress::CP_IN_PROGRESS || handle->GetProgress() == Progress::CP_ACCEPTED);
}
} // namespace

// Linux XP2 RVA 0x1fe50b0
bool Research::HasAnalyzedTechTree() const {
    return m_treeAnalyzer.IsUpdated() && m_doneOffTurn.m_value;
}

// Linux XP2 RVA 0x210ce40
::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>>& Research::EditFavoredTechs() {
    return m_favoredTechs.edit().edit();
}

// Linux XP2 RVA 0x2184a60
Research::Research()
    : m_Initialized(false), m_pPlayer(nullptr),
      m_priority("m_priority", m_syncArchive, Control::ControlPriority{3}),
      m_doneOffTurn("m_doneOffTurn", m_syncArchive, false),
      m_managedContracts("m_managedContracts", m_syncArchive),
      m_boostManager("m_boostManager", m_syncArchive),
      m_treeAnalysis("m_treeAnalysis", m_syncArchive),
      m_turnsToResearchUnit("m_turnsToResearchUnit", m_syncArchive),
      m_researchTarget("m_researchTarget", m_syncArchive, TechTypes{-1}),
      m_favoredTechs("m_favoredTechs", m_syncArchive),
      m_turnsRemainingOnCurrentResearch("m_turnsRemainingOnCurrentResearch", m_syncArchive) {}

// Linux XP2 RVA 0x2184fa0
Research::~Research() = default;

// Linux XP2 RVA 0x2185090
bool Research::Initialize(GameCore::Player::Instance * pPlayer) {
    if (!m_Initialized) {
        m_pPlayer = pPlayer;
        InitArchive();
        InitializeLists(m_pPlayer);
        m_researchTarget.edit() = TechTypes{-1};
        m_turnsRemainingOnCurrentResearch.edit() = 0;
        m_Initialized = true;
    }
    return true;
}

// Linux XP2 RVA 0x2185100
void Research::InitArchive() {
    m_syncArchive.SetID(m_pPlayer->IsParticipant()
        ? Player::ComponentID{GameCore::PlayerTypes(m_pPlayer->GetID()), 0, Player::ComponentID::AI_RESEARCH}.GetBits()
        : UINT32_MAX);
}

// Linux XP2 RVA 0x21851b0
void Research::InitializeLists(const GameCore::Player::Instance * player) {
    m_doneOffTurn.edit() = false;
    const auto& technologies = Definitions::GetTechnologyDefinitions();
    auto& rows = m_treeAnalysis.edit();
    while (rows.size() > technologies.GetCount()) rows.erase(rows.end() - 1);
    rows.reserve(technologies.GetCount());
    while (rows.size() < technologies.GetCount()) rows.emplace_back();
    for (unsigned i = 0; i < technologies.GetCount(); ++i)
        rows[i].Initialize(TechTypes{static_cast<int>(i)}, *player);
    m_treeAnalyzer.Initialize(rows);
    m_boostManager.edit().Initialize(m_pPlayer, 3);
    m_turnsToResearchUnit.edit().assign(Definitions::GetUnitDefinitions().GetCount(), 0);
    if (GlobalAi::HasAiPersonality(player)) {
        const auto leader = GlobalAi::GetLeaderType(player);
        auto& handler = Context::Globals::GetGame()->GetGlobalAi().GetTechsHandler();
        if (leader != LeaderTypes{-1}) {
            const auto* name = Definitions::GetLeaderDefinitions().At(static_cast<unsigned>(leader))->GetLeaderType();
            handler.ExecuteLeaderQuery(EditFavoredTechs(), name,
                CivilizationTypes{player->GetCivilizationType(player->game->config)}, HandicapTypes{player->difficulty});
        } else {
            m_favoredTechs.edit().Initialize(false);
        }
    }
    const bool scheduled = player->research_ai == this && autonomousResearch(*player);
    if (scheduled) {
        if (auto* control = m_pPlayer->ai_control) {
            control->owner = m_pPlayer;
            control->players = player->game->player_view.storage;
        }
        if (!m_pPlayer->player_signals) m_pPlayer->player_signals = std::make_unique<Player::Signals>();
        auto& signals = m_pPlayer->GetSignals();
        m_techAddedSignal = signals.tech_added.SubscribeHandle([this](int tech) {
            OnResearchCompleted(TechTypes{tech});
        });
        m_turnActivatedSignal = signals.turn_activate.SubscribeHandle([this](int priority, bool first) {
            // A detached roster can send diplomacy activation before research
            // inputs are attached. Resolve them on each dispatch.
            if (m_pPlayer->active_upkeep()) DoTurnActivate(Control::ControlPriority{priority}, first);
        });
        m_turnDeactivatedSignal = signals.turn_deactivate.SubscribeHandle([this](int priority) {
            DoTurnDeactivate(Control::ControlPriority{priority});
        });
        // The wrapper at 0x218915a returns true after resetting both flags.
        // Linux XP2 RVA 0x21891a0
        m_startNewTurnSignal = signals.start_new_turn.Subscribe([this](const Control::ControlPriority&) {
            m_treeAnalyzer.ResetTurn();
            m_doneOffTurn.edit() = false;
            return true;
        });
        m_receivedContractSignal = signals.received_new_contract.Subscribe(Message::Slot(this, &Research::ReceiveContract));
        // Linux XP2 RVA 0x21892b0
        m_getEfficiencySignal = signals.needs_unit_efficiency.Subscribe([this](UnitTypes unit) {
            return m_turnsToResearchUnit.m_value.at(static_cast<unsigned>(unit)) != 0;
        });
    }
    m_techModifiers.reserve(technologies.GetCount());
    const auto* query = GameEffects::DatabaseUtility::GetTechModifiersSql();
    for (const auto& tech : technologies)
        Simulation::AICities::AppendTreeModifiers(m_techModifiers, query, tech->GetTechnologyType());
    if (!scheduled) return;
    auto& offTurn = m_pPlayer->GetSignals().off_turn_processing;
    if (player->GetLevel(player->game->config) == Simulation::Initialization::barbarian) {
        // Linux XP2 RVA 0x21893e0
        m_offTurnProcessingSignal = offTurn.Subscribe([this](ShouldContinueFunction shouldContinue) {
            if (m_doneOffTurn.m_value) return OffTurnProcessingStatus::NOT_PROCESSED;
            m_doneOffTurn.edit() = true;
            return shouldContinue();
        });
    } else {
        m_offTurnProcessingSignal = offTurn.Subscribe(Message::Slot(this, &Research::DoOffTurn));
    }
}

// Linux XP2 RVA 0x2185920
bool Research::IsInitialized() const { return m_Initialized; }

bool Research::readyForAgendas(const Player::Instance& player) const {
    return IsInitialized() && m_pPlayer == &player && m_boostManager.m_value.boundTo(player);
}

// Linux XP2 RVA 0x2185930
void Research::Uninitialize() {
    if (!m_Initialized) return;
    m_Initialized = false;
    m_syncArchive.SetID(UINT32_MAX);
    m_managedContracts.edit().clear();
    m_boostManager.edit().Uninitialize();
    if (!m_pPlayer) return;
    m_techAddedSignal.Unsubscribe();
    m_turnActivatedSignal.Unsubscribe();
    m_turnDeactivatedSignal.Unsubscribe();
    m_startNewTurnSignal.Unsubscribe();
    m_offTurnProcessingSignal.Unsubscribe();
    m_receivedContractSignal.Unsubscribe();
    m_getEfficiencySignal.Unsubscribe();
}

// Linux XP2 RVA 0x2185a70
void Research::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    if (priority != m_priority.m_value || !firstActivation) return;
    const auto& upkeep = researchUpkeep(*m_pPlayer);
    const auto* techs = m_pPlayer->GetTechs();
    m_turnsRemainingOnCurrentResearch.edit() = techs->GetTurnsLeft(upkeep.tech_rules, upkeep.science);
    auto& contracts = m_managedContracts.edit();
    for (auto& handle : contracts) {
        if (workingResearchContract(handle) && handle->Validate(*this)) {
            if (handle->Update(*this)) handle->Execute(*this);
        } else {
            if (handle) handle->Update(*this);
            handle.Release();
        }
    }
    auto& rows = m_treeAnalysis.edit();
    for (auto& row : rows) row.CalculateFullValue(rows, IsFavoredTech(row.GoalTech()));
    auto* tail = std::remove(contracts.begin(), contracts.end(), nullptr);
    while (contracts.end() != tail) contracts.erase(contracts.end() - 1);

    const auto current = GetCurrentResearch();
    bool choose = current == TechTypes{-1};
    if (!choose) {
        const auto* parameters = Context::Globals::GetParameters();
        if (!parameters) throw std::logic_error("missing AI current task bias");
        const auto bias = parameters->AI_CURRENT_TASK_BIAS();
        const auto target = m_researchTarget.m_value == TechTypes{-1} ? current : m_researchTarget.m_value;
        auto threshold = rows[static_cast<unsigned>(target)].Value();
        threshold += FixedPoint{static_cast<int>(10u * bias)};
        // XP2 tests ownership only on the challenger.
        // Linux XP2 RVA 0x2187280
        const auto replace = [](const TechTreeAnalysis& best, const TechTreeAnalysis& challenger) {
            return best.Value() < challenger.Value() && !challenger.HasTech();
        };
        const auto* best = rows.begin();
        for (auto* row = best + 1; row != rows.end(); ++row)
            if (replace(*best, *row)) best = row;
        if (best->NextTech() != current && threshold < best->Value() &&
            techs->CanResearch(upkeep.tech_rules, static_cast<int>(best->NextTech())) &&
            best->NextTech() == best->GoalTech()) {
            for (auto& handle : contracts) handle->Update(*this);
            choose = true;
        }
    }
    if (choose && canQueueResearch(*m_pPlayer)) QueueNextTech(TechTypes{-1});
    Reporting::Event::Send(Reporting::Event::Type{0x48062f97u}, m_pPlayer->GetID(), -1);
    if (canQueueResearch(*m_pPlayer)) {
        // TechValue indexes the temporarily ranked array until the second sort.
        // Linux XP2 RVA 0x2187620
        std::stable_sort(rows.begin(), rows.end(), [](const auto& a, const auto& b) {
            return b.SoloValue() < a.SoloValue();
        });
        ::Types::Vector<TechTypes, ::Types::LinearAlloc::Default<1, 0>> desired;
        desired.reserve(rows.size());
        for (const auto& row : rows)
            if (row.GetNumTurns() >= 0 && !row.HasBoost()) desired.push_back(row.GoalTech());
        m_boostManager.edit().ManageBoosts(desired, "Seek Tech Boost");
        // Linux XP2 RVA 0x2188460
        std::stable_sort(rows.begin(), rows.end(), [](const auto& a, const auto& b) {
            return a.GoalTech() < b.GoalTech();
        });
    }
}

// Linux XP2 RVA 0x2186110
void Research::QueueNextTech(GameCore::TechTypes completedTech) {
    if (!canQueueResearch(*m_pPlayer)) return;
    auto& upkeep = researchUpkeep(*m_pPlayer);
    auto* techs = m_pPlayer->EditTechs();
    const auto& rules = upkeep.tech_rules;
    // 0x21872e0 compares challengers in definition order.
    // Linux XP2 RVA 0x21872e0
    const auto replace = [completedTech](const TechTreeAnalysis& a, const TechTreeAnalysis& b) {
        if (a.NextTech() == b.NextTech()) {
            if (static_cast<int>(static_cast<unsigned>(a.GetNumTurns()) * b.GetNumTurns()) <= 0)
                return a.GetNumTurns() < b.GetNumTurns();
        } else {
            if (a.NextTech() == completedTech) return true;
            if (b.NextTech() == completedTech) return false;
        }
        if (a.HasTech() != b.HasTech()) return a.HasTech();
        if (a.IsLeaf() != b.IsLeaf()) {
            if (a.IsLeaf() && a.NextTech() == a.GoalTech() && b.NextTech() != b.GoalTech()) return false;
            if (b.IsLeaf() && b.NextTech() == b.GoalTech() && a.NextTech() != a.GoalTech()) return true;
        }
        return a.Value() < b.Value();
    };
    const TechTreeAnalysis* best = nullptr;
    for (const auto& row : m_treeAnalysis.m_value)
        if (!best || replace(*best, row)) best = &row;
    if (best && best->GetNumTurns() > 0 && techs->CanResearch(rules, static_cast<int>(best->NextTech()))) {
        m_researchTarget.edit() = best->GoalTech();
        techs->SetResearchingTech(rules, static_cast<int>(best->NextTech()),
                                  Simulation::Research::InsertMode::Replace, upkeep.research_effects.report);
        m_turnsRemainingOnCurrentResearch.edit() = techs->GetTurnsLeft(rules, upkeep.science);
        return;
    }
    if (m_researchTarget.m_value != TechTypes{-1} && !HasTech(m_researchTarget.m_value)) return;
    Utilities::WeightedVector<TechTypes, 10> choices;
    const auto count = Definitions::GetTechnologyDefinitions().GetCount();
    for (unsigned i = 0; i < count; ++i) {
        const int index = static_cast<int>(i);
        if (!techs->HasTech(rules, index) && techs->CanResearch(rules, index)) choices.push_back(TechTypes{index}, 1);
    }
    if (choices.size() <= 0) return;
    m_researchTarget.edit() = choices.ChooseAtRandom([this](std::uint16_t bound, const char*) {
        return m_pPlayer->game->GetRandNum(bound);
    }, "BT Research Choice");
    techs->SetResearchingTech(rules, static_cast<int>(m_researchTarget.m_value),
                              Simulation::Research::InsertMode::Replace, upkeep.research_effects.report);
    m_turnsRemainingOnCurrentResearch.edit() = techs->GetTurnsLeft(rules, upkeep.science);
    m_researchTarget.edit() = TechTypes{-1};
}

// XP2 pending 0x2186410
void Research::LogTechScores() {
    /* XP2 assembly
    0x2186410: push   rbp
    0x2186411: push   r15
    0x2186413: push   r14
    0x2186415: push   r13
    0x2186417: push   r12
    0x2186419: push   rbx
    0x218641a: sub    rsp,0x48
    0x218641e: mov    r14,rdi
    0x2186421: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2186426: mov    rcx,QWORD PTR [rax]
    0x2186429: mov    esi,0xa461f845
    0x218642e: mov    rdi,rax
    0x2186431: call   QWORD PTR [rcx+0x48]
    0x2186434: mov    r15,rax
    0x2186437: test   r15,r15
    0x218643a: je     2186653
    0x2186440: mov    rax,QWORD PTR [r15]
    0x2186443: mov    rdi,r15
    0x2186446: call   QWORD PTR [rax+0x38]
    0x2186449: test   al,al
    0x218644b: je     2186653
    0x2186451: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x2186456: mov    QWORD PTR [rsp+0x28],rax
    0x218645b: mov    rdi,QWORD PTR [r14+0xa0]
    0x2186462: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2186467: mov    rdi,rax
    0x218646a: call   1fb9360 <GameCore::Player::Techs::GetResearchingTech() const@plt>
    0x218646f: mov    DWORD PTR [rsp+0x10],eax
    0x2186473: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2186478: mov    rdi,rax
    0x218647b: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2186480: mov    DWORD PTR [rsp+0x14],eax
    0x2186484: lea    rbx,[r14+0x208]
    0x218648b: mov    rdi,rbx
    0x218648e: call   1ea56c0 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2186493: mov    rbp,rax
    0x2186496: mov    rdi,rbx
    0x2186499: call   1f83550 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x218649e: mov    QWORD PTR [rsp+0x30],rax
    0x21864a3: cmp    rbp,rax
    0x21864a6: je     2186608
    0x21864ac: mov    QWORD PTR [rsp+0x18],r14
    0x21864b1: mov    QWORD PTR [rsp+0x20],r15
    0x21864b6: cs nop WORD PTR [rax+rax*1+0x0]
    0x21864c0: mov    rdi,rbp
    0x21864c3: call   1e01590 <GameCore::AI::TechTreeAnalysis::GetNumTurns() const@plt>
    0x21864c8: test   eax,eax
    0x21864ca: jns    21864dc
    0x21864cc: mov    rdi,rbp
    0x21864cf: call   1e98b20 <GameCore::AI::TechTreeAnalysis::HasTech() const@plt>
    0x21864d4: test   al,al
    0x21864d6: je     21865f9
    0x21864dc: mov    rax,QWORD PTR [r15]
    0x21864df: mov    rbx,QWORD PTR [rax+0x10]
    0x21864e3: mov    rdi,QWORD PTR [r14+0xa0]
    0x21864ea: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21864ef: mov    r15d,eax
    0x21864f2: mov    rdi,rbp
    0x21864f5: call   1f1bdb0 <GameCore::AI::TechTreeAnalysis::GoalTech() const@plt>
    0x21864fa: mov    rdi,QWORD PTR [rsp+0x28]
    0x21864ff: mov    esi,eax
    0x2186501: call   1f14090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::At(unsigned int) const@plt>
    0x2186506: mov    rdi,rax
    0x2186509: call   1fb7a60 <GameCore::Definition::Technology::GetTechnologyType() const@plt>
    0x218650e: mov    r13,rax
    0x2186511: mov    rdi,rbp
    0x2186514: call   1e98b20 <GameCore::AI::TechTreeAnalysis::HasTech() const@plt>
    0x2186519: test   al,al
    0x218651b: je     2186530
    0x218651d: xorps  xmm0,xmm0
    0x2186520: xor    r14d,r14d
    0x2186523: jmp    2186551
    0x2186525: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2186530: mov    r14,rbx
    0x2186533: lea    rbx,[rsp+0x40]
    0x2186538: mov    rdi,rbx
    0x218653b: mov    rsi,rbp
    0x218653e: call   1f0bf10 <GameCore::AI::TechTreeAnalysis::Value() const@plt>
    0x2186543: mov    rdi,rbx
    0x2186546: mov    rbx,r14
    0x2186549: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x218654e: mov    r14b,0x1
    0x2186551: cvtss2sd xmm0,xmm0
    0x2186555: movsd  QWORD PTR [rsp+0x38],xmm0
    0x218655b: mov    rdi,rbp
    0x218655e: call   1e98b20 <GameCore::AI::TechTreeAnalysis::HasTech() const@plt>
    0x2186563: lea    r12,[rip+0xd19df4]        # 2ea035e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xac2e>
    0x218656a: test   al,al
    0x218656c: jne    21865c0
    0x218656e: mov    rdi,rbp
    0x2186571: call   1f1bdb0 <GameCore::AI::TechTreeAnalysis::GoalTech() const@plt>
    0x2186576: lea    r12,[rip+0xca844b]        # 2e2e9c8 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x208>
    0x218657d: cmp    eax,DWORD PTR [rsp+0x10]
    0x2186581: je     21865c0
    0x2186583: mov    rdi,rbp
    0x2186586: call   1f1bdb0 <GameCore::AI::TechTreeAnalysis::GoalTech() const@plt>
    0x218658b: lea    r12,[rip+0xca8442]        # 2e2e9d4 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x214>
    0x2186592: mov    rcx,QWORD PTR [rsp+0x18]
    0x2186597: cmp    eax,DWORD PTR [rcx+0x258]
    0x218659d: je     21865c0
    0x218659f: mov    rdi,rbp
    0x21865a2: call   1e648c0 <GameCore::AI::TechTreeAnalysis::HasBoost() const@plt>
    0x21865a7: test   al,al
    0x21865a9: lea    r12,[rip+0xc767a2]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x21865b0: lea    rax,[rip+0xca8422]        # 2e2e9d9 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x219>
    0x21865b7: cmovne r12,rax
    0x21865bb: nop    DWORD PTR [rax+rax*1+0x0]
    0x21865c0: mov    rdi,rbp
    0x21865c3: call   1e01590 <GameCore::AI::TechTreeAnalysis::GetNumTurns() const@plt>
    0x21865c8: mov    DWORD PTR [rsp],eax
    0x21865cb: mov    al,0x1
    0x21865cd: mov    rdi,QWORD PTR [rsp+0x20]
    0x21865d2: lea    rsi,[rip+0xca83cf]        # 2e2e9a8 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x1e8>
    0x21865d9: mov    r8,r13
    0x21865dc: mov    edx,DWORD PTR [rsp+0x14]
    0x21865e0: mov    ecx,r15d
    0x21865e3: movsd  xmm0,QWORD PTR [rsp+0x38]
    0x21865e9: mov    r9,r12
    0x21865ec: mov    r15,rdi
    0x21865ef: call   rbx
    0x21865f1: test   r14b,r14b
    0x21865f4: mov    r14,QWORD PTR [rsp+0x18]
    0x21865f9: add    rbp,0x50
    0x21865fd: cmp    QWORD PTR [rsp+0x30],rbp
    0x2186602: jne    21864c0
    0x2186608: lea    rbx,[r14+0x190]
    0x218660f: mov    rdi,rbx
    0x2186612: call   1e9d170 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2186617: mov    rbp,rax
    0x218661a: mov    rdi,rbx
    0x218661d: call   1e36600 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2186622: mov    rbx,rax
    0x2186625: cmp    rbp,rbx
    0x2186628: je     2186653
    0x218662a: nop    WORD PTR [rax+rax*1+0x0]
    0x2186630: mov    rdi,rbp
    0x2186633: call   1f11440 <GameCore::AI::Control::Handle::operator->() const@plt>
    0x2186638: mov    rcx,QWORD PTR [rax]
    0x218663b: mov    rdi,rax
    0x218663e: mov    rsi,r15
    0x2186641: mov    rdx,r14
    0x2186644: call   QWORD PTR [rcx+0xb0]
    0x218664a: add    rbp,0x10
    0x218664e: cmp    rbx,rbp
    0x2186651: jne    2186630
    0x2186653: add    rsp,0x48
    0x2186657: pop    rbx
    0x2186658: pop    r12
    0x218665a: pop    r13
    0x218665c: pop    r14
    0x218665e: pop    r15
    0x2186660: pop    rbp
    0x2186661: ret
    */
    xp2::unimplemented(0x2186410);
}

// Linux XP2 RVA 0x2186670
void Research::DoTurnDeactivate(GameCore::AI::Control::ControlPriority priority) {
    UpdateTreeSearchInfo();
    if (GetCurrentResearch() == TechTypes{-1} && canQueueResearch(*m_pPlayer)) QueueNextTech(TechTypes{-1});
}

// Linux XP2 RVA 0x21866c0
void Research::UpdateTreeSearchInfo() {
    const auto count = Definitions::GetTechnologyDefinitions().GetCount();
    auto& durations = m_turnsToResearchUnit.edit();
    durations.assign(Definitions::GetUnitDefinitions().GetCount(), 0);
    for (unsigned i = 0; i < count; ++i) {
        const auto& row = m_treeAnalysis.m_value[i];
        const int turns = row.GetNumTurns();
        if (turns < 0) continue;
        for (int j = 0; j < row.GetNumUnits(); ++j)
            durations[static_cast<unsigned>(row.GetUnit(j))] = turns;
    }
}

// XP2 pending 0x21867e0
void Research::GetBestTechsToResearch(unsigned int numTechs, GameCore::FixedPoint minScore, std::vector<unsigned int> & techs, std::vector<int> & scores) const {
    /* XP2 assembly
    0x21867e0: push   rbp
    0x21867e1: push   r15
    0x21867e3: push   r14
    0x21867e5: push   r13
    0x21867e7: push   r12
    0x21867e9: push   rbx
    0x21867ea: sub    rsp,0x38
    0x21867ee: mov    r15,r8
    0x21867f1: mov    r12,rdx
    0x21867f4: mov    r14d,esi
    0x21867f7: mov    rbp,rdi
    0x21867fa: mov    QWORD PTR [rsp+0x28],rcx
    0x21867ff: mov    rdi,rcx
    0x2186802: call   1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2186807: mov    rdi,r15
    0x218680a: call   1e730f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x218680f: lea    rdi,[rsp+0x8]
    0x2186814: mov    rsi,r12
    0x2186817: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x218681c: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2186821: mov    QWORD PTR [rsp+0x30],rbp
    0x2186826: lea    rbp,[rbp+0x208]
    0x218682d: mov    rdi,rbp
    0x2186830: call   1ea56c0 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2186835: mov    r13,rax
    0x2186838: mov    rdi,rbp
    0x218683b: call   1f83550 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2186840: mov    rbx,rax
    0x2186843: cmp    r13,rbx
    0x2186846: je     2186a8d
    0x218684c: mov    QWORD PTR [rsp+0x18],r12
    0x2186851: mov    DWORD PTR [rsp+0x4],r14d
    0x2186856: mov    QWORD PTR [rsp+0x10],rbx
    0x218685b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2186860: mov    rdi,r13
    0x2186863: call   1f1bdb0 <GameCore::AI::TechTreeAnalysis::GoalTech() const@plt>
    0x2186868: cmp    eax,0xffffffff
    0x218686b: je     2186a80
    0x2186871: mov    rax,QWORD PTR [rsp+0x30]
    0x2186876: mov    rdi,QWORD PTR [rax+0xa0]
    0x218687d: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2186882: mov    rbp,rax
    0x2186885: mov    rdi,r13
    0x2186888: call   1f1bdb0 <GameCore::AI::TechTreeAnalysis::GoalTech() const@plt>
    0x218688d: mov    rdi,rbp
    0x2186890: mov    esi,eax
    0x2186892: call   1fb8ef0 <GameCore::Player::Techs::CanResearch(GameCore::TechTypes) const@plt>
    0x2186897: test   al,al
    0x2186899: je     2186a80
    0x218689f: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x21868a4: mov    rbp,rax
    0x21868a7: mov    rdi,r13
    0x21868aa: call   1f1bdb0 <GameCore::AI::TechTreeAnalysis::GoalTech() const@plt>
    0x21868af: mov    rdi,rbp
    0x21868b2: mov    esi,eax
    0x21868b4: call   1f14090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::At(unsigned int) const@plt>
    0x21868b9: mov    rdi,rax
    0x21868bc: call   1e196f0 <GameCore::Definition::Technology::GetTypeHash() const@plt>
    0x21868c1: mov    DWORD PTR [rsp+0xc],eax
    0x21868c5: mov    rbp,rsp
    0x21868c8: mov    rdi,rbp
    0x21868cb: mov    rsi,r13
    0x21868ce: call   1f0bf10 <GameCore::AI::TechTreeAnalysis::Value() const@plt>
    0x21868d3: mov    rdi,rbp
    0x21868d6: mov    rsi,r12
    0x21868d9: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x21868de: test   al,al
    0x21868e0: lea    rbp,[rsp+0x8]
    0x21868e5: jne    2186a8d
    0x21868eb: mov    rdi,r15
    0x21868ee: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21868f3: cmp    eax,r14d
    0x21868f6: jb     218690b
    0x21868f8: mov    rdi,rsp
    0x21868fb: mov    rsi,rbp
    0x21868fe: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2186903: test   al,al
    0x2186905: jne    2186a8d
    0x218690b: mov    rdi,r15
    0x218690e: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2186913: cmp    eax,r14d
    0x2186916: jae    218697e
    0x2186918: mov    rbx,r12
    0x218691b: mov    rdi,r15
    0x218691e: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2186923: mov    r12,rsp
    0x2186926: mov    rsi,r12
    0x2186929: test   eax,eax
    0x218692b: je     2186941
    0x218692d: mov    rdi,r12
    0x2186930: mov    rsi,rbp
    0x2186933: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2186938: test   al,al
    0x218693a: mov    rsi,rbp
    0x218693d: cmovne rsi,r12
    0x2186941: mov    rdi,rbp
    0x2186944: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2186949: mov    rdi,QWORD PTR [rsp+0x28]
    0x218694e: lea    rsi,[rsp+0xc]
    0x2186953: call   1edbc90 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int const&)@plt>
    0x2186958: mov    rdi,r12
    0x218695b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2186960: mov    DWORD PTR [rsp+0x24],eax
    0x2186964: mov    rdi,r15
    0x2186967: lea    rsi,[rsp+0x24]
    0x218696c: call   1e4e1f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::push_back(int&&)@plt>
    0x2186971: mov    r12,rbx
    0x2186974: mov    rbx,QWORD PTR [rsp+0x10]
    0x2186979: jmp    2186a80
    0x218697e: mov    rdi,r15
    0x2186981: call   1ee5b30 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2186986: mov    r12,rax
    0x2186989: mov    rdi,r15
    0x218698c: call   1f0e410 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2186991: cmp    r12,rax
    0x2186994: je     21869cc
    0x2186996: mov    rcx,r12
    0x2186999: add    rcx,0x4
    0x218699d: cmp    rcx,rax
    0x21869a0: je     21869cc
    0x21869a2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21869b0: mov    edx,DWORD PTR [rcx]
    0x21869b2: mov    rbx,rcx
    0x21869b5: cmp    edx,DWORD PTR [r12]
    0x21869b9: jl     21869be
    0x21869bb: mov    rbx,r12
    0x21869be: add    rcx,0x4
    0x21869c2: mov    r12,rbx
    0x21869c5: cmp    rax,rcx
    0x21869c8: jne    21869b0
    0x21869ca: jmp    21869cf
    0x21869cc: mov    rbx,r12
    0x21869cf: mov    rdi,r15
    0x21869d2: call   1ee5b30 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21869d7: sub    rbx,rax
    0x21869da: mov    r12d,DWORD PTR [rsp+0xc]
    0x21869df: shr    rbx,0x2
    0x21869e3: movsxd rbp,ebx
    0x21869e6: mov    rdi,QWORD PTR [rsp+0x28]
    0x21869eb: mov    rsi,rbp
    0x21869ee: call   1f2b4b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21869f3: mov    DWORD PTR [rax],r12d
    0x21869f6: mov    rdi,rsp
    0x21869f9: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21869fe: mov    ebx,eax
    0x2186a00: mov    rdi,r15
    0x2186a03: mov    rsi,rbp
    0x2186a06: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2186a0b: mov    DWORD PTR [rax],ebx
    0x2186a0d: mov    rdi,r15
    0x2186a10: call   1ee5b30 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2186a15: mov    rbp,rax
    0x2186a18: mov    rdi,r15
    0x2186a1b: call   1f0e410 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2186a20: cmp    rbp,rax
    0x2186a23: je     2186a5b
    0x2186a25: mov    rcx,rbp
    0x2186a28: add    rcx,0x4
    0x2186a2c: cmp    rcx,rax
    0x2186a2f: je     2186a5b
    0x2186a31: mov    r12,QWORD PTR [rsp+0x18]
    0x2186a36: mov    r14d,DWORD PTR [rsp+0x4]
    0x2186a3b: mov    rbx,QWORD PTR [rsp+0x10]
    0x2186a40: mov    esi,DWORD PTR [rcx]
    0x2186a42: mov    rdx,rcx
    0x2186a45: cmp    esi,DWORD PTR [rbp+0x0]
    0x2186a48: jl     2186a4d
    0x2186a4a: mov    rdx,rbp
    0x2186a4d: add    rcx,0x4
    0x2186a51: mov    rbp,rdx
    0x2186a54: cmp    rax,rcx
    0x2186a57: jne    2186a40
    0x2186a59: jmp    2186a6d
    0x2186a5b: mov    rdx,rbp
    0x2186a5e: mov    r12,QWORD PTR [rsp+0x18]
    0x2186a63: mov    r14d,DWORD PTR [rsp+0x4]
    0x2186a68: mov    rbx,QWORD PTR [rsp+0x10]
    0x2186a6d: mov    esi,DWORD PTR [rdx]
    0x2186a6f: lea    rdi,[rsp+0x8]
    0x2186a74: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2186a79: nop    DWORD PTR [rax+0x0]
    0x2186a80: add    r13,0x50
    0x2186a84: cmp    r13,rbx
    0x2186a87: jne    2186860
    0x2186a8d: add    rsp,0x38
    0x2186a91: pop    rbx
    0x2186a92: pop    r12
    0x2186a94: pop    r13
    0x2186a96: pop    r14
    0x2186a98: pop    r15
    0x2186a9a: pop    rbp
    0x2186a9b: ret
    */
    xp2::unimplemented(0x21867e0);
}

// Linux XP2 RVA 0x2186aa0
GameCore::AI::OffTurnProcessingStatus Research::DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue) {
    if (m_doneOffTurn.m_value) return OffTurnProcessingStatus::NOT_PROCESSED;
    m_doneOffTurn.edit() = true;
    AnalyzeMilitaryTech();
    return shouldContinue();
}

// Linux XP2 RVA 0x2186af0
void Research::AnalyzeMilitaryTech() {
    auto& global = Context::Globals::GetGame()->GetGlobalAi();
    (void)Definitions::GetTechnologyDefinitions().GetCount();
    global.SubmitJob(m_treeAnalyzer, "Tech Tree Analysis");
    global.RunJobs();
}

// Linux XP2 RVA 0x2186b40
GameCore::PlayerTypes Research::GetOwner() const {
    return PlayerTypes{m_pPlayer->GetID()};
}

// Linux XP2 RVA 0x2186b50
void Research::OnResearchCompleted(GameCore::TechTypes completedTech) {
    m_turnsRemainingOnCurrentResearch.edit() = 0;
    auto& rows = m_treeAnalysis.edit();
    for (auto& row : rows) row.CalculateFullValue(rows, IsFavoredTech(row.GoalTech()));
    for (auto& handle : m_managedContracts.edit()) {
        if (workingResearchContract(handle)) {
            handle->Update(*this);
            handle->Execute(*this);
        } else {
            handle.Release();
        }
    }
    for (const auto& route : Definitions::GetRoute_XP2Definitions()) {
        if (!route || !route->GetPrereqTechReference()) continue;
        const auto index = route->GetCollectionIndex();
        const auto tech = route->GetPrereqTechReference()->GetCollectionIndex();
        if (tech != static_cast<unsigned>(completedTech) || index == UINT32_MAX || tech == UINT32_MAX) continue;
        if (!m_pPlayer->GetCityManager()) throw std::logic_error("missing economic AI for unlocked trade route");
        m_pPlayer->GetEconomicAI().UnlockNewTradeRoute(RouteTypes{static_cast<int>(index)});
    }
    QueueNextTech(completedTech);
}

// Linux XP2 RVA 0x2186d70
GameCore::TechTypes Research::GetCurrentResearch() const {
    return TechTypes{m_pPlayer->GetTechs()->GetResearchingTech()};
}

// Linux XP2 RVA 0x2186d90
void Research::SetResearchTarget(GameCore::TechTypes tech) {
    m_researchTarget.edit() = tech;
}

// Linux XP2 RVA 0x2186db0
bool Research::HasTech(GameCore::TechTypes tech) const {
    return m_pPlayer->GetTechs()->HasTech(researchUpkeep(*m_pPlayer).tech_rules, static_cast<int>(tech));
}

// XP2 pending 0x2186dd0
GameCore::TechTypes Research::GetBestResearchAgreementTech(GameCore::PlayerTypes partner) const {
    /* XP2 assembly
    0x2186dd0: push   rbp
    0x2186dd1: push   r15
    0x2186dd3: push   r14
    0x2186dd5: push   r13
    0x2186dd7: push   r12
    0x2186dd9: push   rbx
    0x2186dda: sub    rsp,0x18
    0x2186dde: mov    ebp,esi
    0x2186de0: mov    rbx,rdi
    0x2186de3: mov    rdi,rsp
    0x2186de6: xor    esi,esi
    0x2186de8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2186ded: mov    r14d,0xffffffff
    0x2186df3: cmp    ebp,0xffffffff
    0x2186df6: je     2186eed
    0x2186dfc: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2186e01: mov    rdi,rax
    0x2186e04: mov    esi,ebp
    0x2186e06: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2186e0b: mov    rdi,rax
    0x2186e0e: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2186e13: mov    r15,rax
    0x2186e16: add    rbx,0x208
    0x2186e1d: mov    rdi,rbx
    0x2186e20: call   1ea56c0 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2186e25: mov    rbp,rax
    0x2186e28: mov    rdi,rbx
    0x2186e2b: call   1f83550 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2186e30: mov    rbx,rax
    0x2186e33: cmp    rbp,rbx
    0x2186e36: je     2186eed
    0x2186e3c: mov    r14d,0xffffffff
    0x2186e42: lea    r12,[rsp+0x10]
    0x2186e47: mov    r13,rsp
    0x2186e4a: nop    WORD PTR [rax+rax*1+0x0]
    0x2186e50: mov    rdi,rbp
    0x2186e53: call   1e648c0 <GameCore::AI::TechTreeAnalysis::HasBoost() const@plt>
    0x2186e58: test   al,al
    0x2186e5a: jne    2186ee0
    0x2186e60: mov    rdi,rbp
    0x2186e63: call   1e98b20 <GameCore::AI::TechTreeAnalysis::HasTech() const@plt>
    0x2186e68: test   al,al
    0x2186e6a: jne    2186ee0
    0x2186e6c: mov    rdi,r12
    0x2186e6f: mov    rsi,rbp
    0x2186e72: call   1f0bf10 <GameCore::AI::TechTreeAnalysis::Value() const@plt>
    0x2186e77: mov    rdi,r12
    0x2186e7a: mov    rsi,r13
    0x2186e7d: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2186e82: test   al,al
    0x2186e84: je     2186ee0
    0x2186e86: mov    rdi,rbp
    0x2186e89: call   1f1bdb0 <GameCore::AI::TechTreeAnalysis::GoalTech() const@plt>
    0x2186e8e: mov    rdi,r15
    0x2186e91: mov    esi,eax
    0x2186e93: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x2186e98: test   al,al
    0x2186e9a: jne    2186ee0
    0x2186e9c: mov    rdi,rbp
    0x2186e9f: call   1f1bdb0 <GameCore::AI::TechTreeAnalysis::GoalTech() const@plt>
    0x2186ea4: mov    rdi,r15
    0x2186ea7: mov    esi,eax
    0x2186ea9: call   1fb8978 <GameCore::Player::Techs::HasBoostBeenTriggered(GameCore::TechTypes) const@plt>
    0x2186eae: test   al,al
    0x2186eb0: jne    2186ee0
    0x2186eb2: lea    r14,[rsp+0x8]
    0x2186eb7: mov    rdi,r14
    0x2186eba: mov    rsi,rbp
    0x2186ebd: call   1f0bf10 <GameCore::AI::TechTreeAnalysis::Value() const@plt>
    0x2186ec2: mov    rdi,r13
    0x2186ec5: mov    rsi,r14
    0x2186ec8: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2186ecd: mov    rdi,rbp
    0x2186ed0: call   1f1bdb0 <GameCore::AI::TechTreeAnalysis::GoalTech() const@plt>
    0x2186ed5: mov    r14d,eax
    0x2186ed8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2186ee0: add    rbp,0x50
    0x2186ee4: cmp    rbx,rbp
    0x2186ee7: jne    2186e50
    0x2186eed: mov    eax,r14d
    0x2186ef0: add    rsp,0x18
    0x2186ef4: pop    rbx
    0x2186ef5: pop    r12
    0x2186ef7: pop    r13
    0x2186ef9: pop    r14
    0x2186efb: pop    r15
    0x2186efd: pop    rbp
    0x2186efe: ret
    */
    xp2::unimplemented(0x2186dd0);
}

// Linux XP2 RVA 0x2186f00
bool Research::ReceiveContract(GameCore::AI::Control::Handle & contract) {
    if (!contract || !contract->Validate(*this)) return false;
    m_managedContracts.edit().push_back(contract);
    return true;
}

// Linux XP2 RVA 0x2186f60
int Research::EstimatedTurnsToResearch(GameCore::TechTypes tech) const {
    if (tech == TechTypes{-1}) return 0;
    const auto& analysis = m_treeAnalysis.m_value[static_cast<int>(tech)];
    if (analysis.HasTech()) return 0;
    const int turns = analysis.GetNumTurns() > 0 ? analysis.GetNumTurns() : 500;
    const TechTypes current{m_pPlayer->GetTechs()->GetResearchingTech()};
    if (turns >= 500 || analysis.NextTech() == current || analysis.GoalTech() == current) return turns;
    return static_cast<int>(static_cast<unsigned>(turns) + m_turnsRemainingOnCurrentResearch.m_value);
}

// Linux XP2 RVA 0x2187000
FixedPoint Research::TechValue(TechTypes tech) const {
    if (tech == TechTypes{-1}) return FixedPoint::FromRaw(Simulation::AICities::invalid_value);
    return m_treeAnalysis.m_value[static_cast<int>(tech)].Value();
}

// Linux XP2 RVA 0x2187040
bool Research::HasTechBoostFor(GameCore::TechTypes tech) const {
    return m_pPlayer->GetTechs()->HasBoostBeenTriggered(researchUpkeep(*m_pPlayer).tech_rules, static_cast<int>(tech));
}

// Linux XP2 RVA 0x2187060
void Research::IncreasePriority(GameCore::TechTypes tech, GameCore::FixedPoint amount) {
    auto& row = m_treeAnalysis.edit()[static_cast<unsigned>(tech)];
    if (row.Value().raw >= 0) row.Increase(amount);
}

// Linux XP2 RVA 0x2187100
void Research::AddFavoredTech(GameCore::TechTypes tech, bool favored) {
    if (IsFavoredTech(tech) != favored) m_favoredTechs.edit()[static_cast<int>(tech)] = favored;
}

// Linux XP2 RVA 0x2187200
void Research::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& handler = Context::Globals::GetGame()->GetGlobalAi().GetTechsHandler();
    handler.ExecuteAgendaQuery(m_favoredTechs.edit().edit(), agenda, HandicapTypes{m_pPlayer->difficulty});
    m_boostManager.edit().AddPlayerAgenda(agenda);
}

// Linux XP2 RVA 0x2189660
const TreeModifierLists& Research::GetTechModifierAnalyzers() const {
    return m_techModifiers;
}

// Linux XP2 RVA 0x21d6250
bool Research::IsFavoredTech(GameCore::TechTypes tech) const {
    return m_favoredTechs.m_value[static_cast<int>(tech)];
}

void Research::BindAnalysis(Player::Instance& player, TechTreeAnalysis::Rows&& rows, int remaining) {
    m_pPlayer = &player;
    m_treeAnalysis.edit() = std::move(rows);
    m_turnsRemainingOnCurrentResearch.edit() = remaining;
}

bool Research::HasAnalysis(TechTypes tech) const {
    return static_cast<unsigned>(tech) < m_treeAnalysis.m_value.size();
}

} // namespace GameCore::AI
