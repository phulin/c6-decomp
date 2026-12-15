#include "GameCore/AI/Planning/Manager.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/AI/Planning/UnitPlanningJob.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"
#include "Platform/JobSet.hpp"

#include <algorithm>
#include <stdexcept>

#include "Serialization/MessageStream.hpp"
#include "Serialization/Stream.hpp"
#include "Serialization/PlayerID.hpp"
#include "GameCore/Context/Globals.hpp"

namespace GameCore::AI::Planning {

bool Manager::boundTo(const Player::Instance& player) const {
    return m_Initialized && m_player == &player && !players_.expired();
}

// Linux XP2 RVA 0x21b7600
void Manager::InitializeSignals() {
    auto& signals = m_player->GetSignals();
    m_turnActivatedSignal = signals.turn_activate.SubscribeHandle([this](int priority, bool first) {
        DoTurnActivate(Control::ControlPriority{priority}, first);
    });
    m_turnDeactivatedSignal = signals.turn_deactivate.SubscribeHandle([this](int priority) {
        DoTurnDeactivate(Control::ControlPriority{priority});
    });
}

// Linux XP2 RVA 0x21b7720
void Manager::InitArchive() {
    if (m_player->IsParticipant()) {
        const Player::ComponentID id{GameCore::PlayerTypes(m_player->GetID()), 0, Player::ComponentID::AI_UNIT_PLANNING_MANAGER};
        m_syncArchive.SetID(id.GetBits());
    } else {
        m_syncArchive.SetID(UINT32_MAX);
    }
}

// Linux XP2 RVA 0x21b8b80
Manager::Manager()
    : m_Initialized(false), m_player(nullptr),
      m_priority("m_priority", m_syncArchive, Control::ControlPriority{3}),
      m_unitPlanners("m_unitPlanners", m_syncArchive) {}

// Linux XP2 RVA 0x21b8ce0
Manager::~Manager() {
    // Hosts may release the receiver before the player.
    Uninitialize();
}

// Linux XP2 RVA 0x21b8d20
bool Manager::Initialize(GameCore::Player::Instance * player) {
    if (m_Initialized) return true;
    m_player = player;
    players_ = player->game->player_view.storage;
    InitArchive();
    InitializeSignals();
    player->unit_planning = this;
    m_Initialized = true;
    return true;
}

// Linux XP2 RVA 0x21b8d50
bool Manager::IsInitialized() const {
    return m_Initialized;
}

// Linux XP2 RVA 0x21b8d60
void Manager::Uninitialize() {
    if (!m_Initialized) return;
    m_Initialized = false;
    m_syncArchive.SetID(UINT32_MAX);
    auto storage = players_.lock();
    if (storage && m_player && m_player->player_signals) {
        m_turnActivatedSignal.Unsubscribe();
        m_turnDeactivatedSignal.Unsubscribe();
    } else {
        m_turnActivatedSignal.clear();
        m_turnDeactivatedSignal.clear();
    }
    if (storage && m_player && m_player->unit_planning == this) {
        if (storage->view) discardPlanners();
        m_player->unit_planning = nullptr;
    }
    m_unitPlanners.edit().clear();
    m_player = nullptr;
}

void Manager::discardPlanners() {
    if (m_unitPlanners.m_value.empty()) return;
    if (m_player->EditUnits()) DoTurnDeactivate(Control::ControlPriority{-1});
    else m_unitPlanners.edit().clear();
}

// Linux XP2 RVA 0x21b8de0
void Manager::RunPlanningJobs() {
    const auto& planners = m_unitPlanners.m_value;
    if (planners.empty()) return;
    struct GameLock {
        Simulation::Initialization::Initializer& game;
        explicit GameLock(Simulation::Initialization::Initializer& game) : game(game) {
            game.IncrementGameStateLock();
        }
        ~GameLock() { game.DecrementGameStateLock(); }
    } lock(*m_player->game);
    // The host binds the map's movement pool on each searchable planner.
    // Failed placements may precede the first bound unit in the roster.
    const auto* bound = std::find_if(planners.begin(), planners.end(),
        [](const Instance& planner) { return planner.pool_ != nullptr; });
    const auto count = bound == planners.end() ? 1u :
        std::min(planners.size(), bound->pool_->GetMaxPathFinders());
    if (count <= 1) {
        for (auto& planner : m_unitPlanners.edit()) planner.Execute();
    } else {
        PlannerInUseVector claimed;
        claimed.resize(planners.size());
        ::Types::Vector<UnitPlanningJob, ::Types::LinearAlloc::Default<1, 0>> jobs;
        jobs.resize(count);
        auto& work = m_unitPlanners.edit();
        for (auto& job : jobs) job.Intialize(&work, &claimed);

        auto& game = Game::GetInstance();
        if (!game.HasGlobalAi()) throw std::logic_error("parallel unit planning requires global AI");
        auto& ai = game.GetGlobalAi();
        {
            Simulation::JobSubmission submission(ai.m_aiJobList);
            for (unsigned i = 1; i < count; ++i) ai.SubmitJob(jobs[i], "AI Unit Planning");
            ai.RunJobs();
        }
        try {
            jobs[0].Execute(0);
        } catch (...) {
            // A failing host query must not destroy storage still borrowed by workers.
            ai.WaitForJobs();
            throw;
        }
        ai.WaitForJobs();
    }
    // Combat previews run in roster order after all movement jobs have retired.
    for (auto& planner : m_unitPlanners.edit()) planner.DoCombatSimulations();
}

// XP2 pending 0x21b9040
void Manager::LogPlanningOutput() const {
    /* XP2 assembly
    0x21b9040: push   rbp
    0x21b9041: push   r15
    0x21b9043: push   r14
    0x21b9045: push   r13
    0x21b9047: push   r12
    0x21b9049: push   rbx
    0x21b904a: sub    rsp,0x48
    0x21b904e: mov    r14,rdi
    0x21b9051: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21b9056: mov    rcx,QWORD PTR [rax]
    0x21b9059: mov    esi,0x5a8a30ce
    0x21b905e: mov    rdi,rax
    0x21b9061: call   QWORD PTR [rcx+0x48]
    0x21b9064: mov    r15,rax
    0x21b9067: test   r15,r15
    0x21b906a: je     21b9235
    0x21b9070: mov    rax,QWORD PTR [r15]
    0x21b9073: mov    rdi,r15
    0x21b9076: call   QWORD PTR [rax+0x38]
    0x21b9079: test   al,al
    0x21b907b: je     21b9235
    0x21b9081: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21b9086: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21b908b: mov    rdi,rax
    0x21b908e: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x21b9093: mov    r13d,eax
    0x21b9096: lea    rbx,[r14+0xf0]
    0x21b909d: mov    rdi,rbx
    0x21b90a0: call   1f1b910 <Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21b90a5: mov    rbp,rax
    0x21b90a8: mov    rdi,rbx
    0x21b90ab: call   1f102a0 <Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21b90b0: mov    r12,rax
    0x21b90b3: cmp    rbp,r12
    0x21b90b6: je     21b9235
    0x21b90bc: mov    QWORD PTR [rsp+0x30],r14
    0x21b90c1: mov    QWORD PTR [rsp+0x28],r15
    0x21b90c6: mov    DWORD PTR [rsp+0x14],r13d
    0x21b90cb: mov    QWORD PTR [rsp+0x20],r12
    0x21b90d0: mov    rdi,rbp
    0x21b90d3: call   1e77340 <GameCore::AI::Planning::Instance::GetUnit() const@plt>
    0x21b90d8: mov    rbx,rax
    0x21b90db: test   rbx,rbx
    0x21b90de: je     21b9228
    0x21b90e4: lea    rdi,[rsp+0x8]
    0x21b90e9: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x21b90ee: mov    rdi,rsp
    0x21b90f1: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x21b90f6: mov    rdi,rbp
    0x21b90f9: call   1e47e90 <GameCore::AI::Planning::Instance::begin() const@plt>
    0x21b90fe: mov    r13,rax
    0x21b9101: mov    QWORD PTR [rsp+0x38],rbx
    0x21b9106: mov    rdi,rbp
    0x21b9109: call   1eb6950 <GameCore::AI::Planning::Instance::end() const@plt>
    0x21b910e: mov    QWORD PTR [rsp+0x18],rbp
    0x21b9113: cmp    r13,rax
    0x21b9116: mov    r14,rax
    0x21b9119: je     21b9174
    0x21b911b: nop    DWORD PTR [rax+rax*1+0x0]
    0x21b9120: mov    ebx,DWORD PTR [r13+0x0]
    0x21b9124: mov    r12d,DWORD PTR [r13+0x4]
    0x21b9128: mov    r15d,DWORD PTR [r13+0x8]
    0x21b912c: add    r13,0xc
    0x21b9130: mov    rdi,r13
    0x21b9133: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21b9138: mov    ebp,eax
    0x21b913a: xor    eax,eax
    0x21b913c: mov    rdi,rsp
    0x21b913f: lea    rsi,[rip+0xc78fb6]        # 2e320fc <typeinfo name for GameCore::AI::Trade::TradeAiRecruiter+0xac>
    0x21b9146: mov    edx,ebx
    0x21b9148: mov    ecx,r12d
    0x21b914b: mov    r8d,r15d
    0x21b914e: mov    r9d,ebp
    0x21b9151: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x21b9156: mov    rdi,rsp
    0x21b9159: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21b915e: lea    rdi,[rsp+0x8]
    0x21b9163: mov    rsi,rax
    0x21b9166: call   1e9bda0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Append(char const*)@plt>
    0x21b916b: add    r13,0x4
    0x21b916f: cmp    r13,r14
    0x21b9172: jne    21b9120
    0x21b9174: lea    rbp,[rsp+0x40]
    0x21b9179: mov    rdi,rbp
    0x21b917c: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x21b9181: mov    rax,QWORD PTR [rsp+0x30]
    0x21b9186: mov    rdi,QWORD PTR [rax+0xa0]
    0x21b918d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21b9192: mov    r14d,eax
    0x21b9195: mov    r15,QWORD PTR [rsp+0x28]
    0x21b919a: mov    r13d,DWORD PTR [rsp+0x14]
    0x21b919f: mov    rdi,QWORD PTR [rsp+0x38]
    0x21b91a4: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x21b91a9: mov    rdi,rax
    0x21b91ac: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x21b91b1: mov    r12,rax
    0x21b91b4: mov    rdi,QWORD PTR [rsp+0x18]
    0x21b91b9: call   1e506f0 <GameCore::AI::Planning::Instance::size() const@plt>
    0x21b91be: mov    r9,rax
    0x21b91c1: xor    eax,eax
    0x21b91c3: mov    rdi,rbp
    0x21b91c6: lea    rsi,[rip+0xc6e78e]        # 2e2795b <typeinfo name for GameCore::AI::Governors::DoKnapsackAssignments()::$_6+0x14b>
    0x21b91cd: mov    edx,r13d
    0x21b91d0: mov    ecx,r14d
    0x21b91d3: mov    r8,r12
    0x21b91d6: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x21b91db: mov    rdi,rbp
    0x21b91de: lea    rsi,[rsp+0x8]
    0x21b91e3: call   1eb3bd0 <void String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Append<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21b91e8: mov    rax,QWORD PTR [r15]
    0x21b91eb: mov    rbx,QWORD PTR [rax+0x10]
    0x21b91ef: mov    rdi,rbp
    0x21b91f2: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21b91f7: mov    rcx,rax
    0x21b91fa: xor    eax,eax
    0x21b91fc: mov    rdi,r15
    0x21b91ff: mov    rsi,rcx
    0x21b9202: call   rbx
    0x21b9204: mov    rdi,rbp
    0x21b9207: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21b920c: mov    rdi,rsp
    0x21b920f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21b9214: lea    rdi,[rsp+0x8]
    0x21b9219: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21b921e: mov    rbp,QWORD PTR [rsp+0x18]
    0x21b9223: mov    r12,QWORD PTR [rsp+0x20]
    0x21b9228: add    rbp,0x68
    0x21b922c: cmp    rbp,r12
    0x21b922f: jne    21b90d0
    0x21b9235: add    rsp,0x48
    0x21b9239: pop    rbx
    0x21b923a: pop    r12
    0x21b923c: pop    r13
    0x21b923e: pop    r14
    0x21b9240: pop    r15
    0x21b9242: pop    rbp
    0x21b9243: ret
    0x21b9244: jmp    21b925e
    0x21b9246: jmp    21b925e
    0x21b9248: jmp    21b925e
    0x21b924a: mov    rbx,rax
    0x21b924d: jmp    21b9269
    0x21b924f: mov    rbx,rax
    0x21b9252: lea    rdi,[rsp+0x40]
    0x21b9257: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21b925c: jmp    21b9261
    0x21b925e: mov    rbx,rax
    0x21b9261: mov    rdi,rsp
    0x21b9264: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21b9269: lea    rdi,[rsp+0x8]
    0x21b926e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21b9273: mov    rdi,rbx
    0x21b9276: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21b9040);
}

// Linux XP2 RVA 0x21b9280
void Manager::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    if (priority != m_priority.m_value || !m_player) return;
    auto& planners = m_unitPlanners.edit();
    const auto count = m_player->GetUnits()->GetCount();
    planners.reserve(planners.size() + count);
    const Instance empty;
    for (unsigned i = 0; i < count; ++i) planners.push_back(empty);
    auto* planner = planners.begin();
    auto& units = *m_player->EditUnits();
    for (auto it = units.Begin(); it != units.End(); ++it, ++planner) {
        auto& unit = it->second;
        unit.SetAiPlanner(planner);
        bindUnit(*planner, unit);
        planner->Initialize(&unit, m_player->GetTargets(), 2);
    }
    RunPlanningJobs();
}

// Linux XP2 RVA 0x21b9400
void Manager::DoTurnDeactivate(GameCore::AI::Control::ControlPriority priority) {
    m_unitPlanners.edit().clear();
    auto& units = *m_player->EditUnits();
    for (auto it = units.Begin(); it != units.End(); ++it) it->second.SetAiPlanner(nullptr);
}

// Linux XP2 RVA 0x21b94b0
void Manager::OnWarDeclared() {
    const auto& targets = m_player->GetTargets();
    for (auto& planner : m_unitPlanners.edit()) planner.Reinitialize(targets, 2);
    RunPlanningJobs();
}

} // namespace GameCore::AI::Planning

namespace Serialization {

// Linux XP2 RVA 0x21b7560
OStream& operator<<(OStream& stream, const GameCore::AI::Planning::Manager& manager) {
    if (!manager.m_Initialized || manager.players_.expired())
        throw std::logic_error("unbound planning manager");
    Simulation::MessageStream::Write(stream.bytes, 1u);
    Simulation::Initialization::WritePlayerID(stream.bytes, manager.m_player->GetID());
    return stream;
}

// Linux XP2 RVA 0x21b75b0
IStream& operator>>(IStream& stream, GameCore::AI::Planning::Manager& manager) {
    unsigned version;
    Simulation::MessageStream::Read(stream.bytes, version);
    if (version != 1) throw std::invalid_argument("unsupported planning manager version");
    int id;
    Simulation::Initialization::ReadPlayerID(stream.bytes, id);
    if (unsigned(id) >= 64) throw std::invalid_argument("invalid planning player");
    auto& player = GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes{id});
    if (player.GetID() != id || player.unit_planning != &manager ||
        (manager.IsInitialized() && !manager.boundTo(player)))
        throw std::invalid_argument("foreign planning manager");
    // A direct reload keeps the receiver in its original position among
    // priority subscribers. A full player reload detaches before roster load.
    if (manager.IsInitialized()) manager.discardPlanners();
    manager.m_player = &player;
    manager.players_ = player.game->player_view.storage;
    if (!player.player_signals) player.player_signals = std::make_unique<GameCore::Player::Signals>();
    if (!manager.IsInitialized()) manager.InitializeSignals();
    manager.InitArchive();
    manager.m_Initialized = true;
    return stream;
}

} // namespace Serialization
