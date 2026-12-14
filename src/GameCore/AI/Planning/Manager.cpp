#include "GameCore/AI/Planning/Manager.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"

namespace GameCore::AI::Planning {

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
        const Player::ComponentID id{static_cast<short>(m_player->GetID()), 0x3d, 0};
        m_syncArchive.SetID(id.GetBits());
    } else {
        m_syncArchive.SetID(UINT32_MAX);
    }
}

// Linux XP2 RVA 0x21b8b80
Manager::Manager() {
    m_Initialized = false;
    m_player = nullptr;
    m_priority.m_owner = m_unitPlanners.m_owner = &m_syncArchive;
    m_priority.m_value = Control::ControlPriority{3};
    m_syncArchive.Register("m_priority", &m_priority);
    m_syncArchive.Register("m_unitPlanners", &m_unitPlanners);
}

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
        // A reset can interrupt an active turn before the deactivation signal.
        if (storage->view && m_player->EditUnits() && m_unitPlanners.m_value.size())
            DoTurnDeactivate(Control::ControlPriority{-1});
        m_player->unit_planning = nullptr;
    }
    m_syncArchive.variables.at(1).dirty = true;
    m_unitPlanners.m_value.clear();
    m_player = nullptr;
}

// Linux XP2 RVA 0x21b8de0
void Manager::RunPlanningJobs() {
    /* XP2 assembly
    0x21b8de0: push   rbp
    0x21b8de1: push   r15
    0x21b8de3: push   r14
    0x21b8de5: push   r13
    0x21b8de7: push   r12
    0x21b8de9: push   rbx
    0x21b8dea: sub    rsp,0x38
    0x21b8dee: mov    r15,rdi
    0x21b8df1: lea    r12,[r15+0xf0]
    0x21b8df8: mov    rdi,r12
    0x21b8dfb: call   1f48010 <Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21b8e00: mov    ebx,eax
    0x21b8e02: test   ebx,ebx
    0x21b8e04: je     21b8ff6
    0x21b8e0a: lea    r14,[r15+0xe0]
    0x21b8e11: call   1f88190 <GameCore::Game::Instance::Edit()@plt>
    0x21b8e16: mov    rdi,rax
    0x21b8e19: call   1e986e0 <GameCore::Game::Instance::IncrementGameStateLock()@plt>
    0x21b8e1e: call   1f19e30 <GameCore::Formation::Movement::GetInstance()@plt>
    0x21b8e23: mov    rdi,rax
    0x21b8e26: call   1ef3600 <GameCore::Formation::Movement::GetMaxPathFinders() const@plt>
    0x21b8e2b: cmp    eax,ebx
    0x21b8e2d: cmovb  ebx,eax
    0x21b8e30: cmp    ebx,0x1
    0x21b8e33: ja     21b8e76
    0x21b8e35: mov    rdi,r14
    0x21b8e38: call   1e296a0 <FAutoVariable<Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Planning::Manager>::edit()@plt>
    0x21b8e3d: mov    rbp,rax
    0x21b8e40: mov    rdi,rbp
    0x21b8e43: call   1f6ac90 <Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21b8e48: mov    rbx,rax
    0x21b8e4b: mov    rdi,rbp
    0x21b8e4e: call   1f5a510 <Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21b8e53: mov    rbp,rax
    0x21b8e56: cmp    rbx,rbp
    0x21b8e59: je     21b8fa7
    0x21b8e5f: nop
    0x21b8e60: mov    rdi,rbx
    0x21b8e63: call   1eec400 <GameCore::AI::Planning::Instance::Execute()@plt>
    0x21b8e68: add    rbx,0x68
    0x21b8e6c: cmp    rbp,rbx
    0x21b8e6f: jne    21b8e60
    0x21b8e71: jmp    21b8fa7
    0x21b8e76: lea    rbp,[rsp+0x20]
    0x21b8e7b: mov    rdi,rbp
    0x21b8e7e: call   1f73de0 <Types::Vector<long, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21b8e83: mov    rdi,r12
    0x21b8e86: call   1f48010 <Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21b8e8b: mov    QWORD PTR [rsp+0x8],0x0
    0x21b8e94: lea    rdx,[rsp+0x8]
    0x21b8e99: mov    rdi,rbp
    0x21b8e9c: mov    esi,eax
    0x21b8e9e: call   1e31450 <Types::Vector<long, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned int, long const&)@plt>
    0x21b8ea3: lea    rdi,[rsp+0x8]
    0x21b8ea8: call   1f04550 <Types::Vector<GameCore::AI::Planning::UnitPlanningJob, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21b8ead: mov    esi,ebx
    0x21b8eaf: lea    rdi,[rsp+0x8]
    0x21b8eb4: call   1f4b8b0 <Types::Vector<GameCore::AI::Planning::UnitPlanningJob, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x21b8eb9: mov    rdi,r14
    0x21b8ebc: call   1e296a0 <FAutoVariable<Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Planning::Manager>::edit()@plt>
    0x21b8ec1: mov    r12,rax
    0x21b8ec4: lea    rbx,[rsp+0x8]
    0x21b8ec9: mov    rdi,rbx
    0x21b8ecc: call   1fb69d0 <Types::Vector<GameCore::AI::Planning::UnitPlanningJob, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21b8ed1: mov    rbp,rax
    0x21b8ed4: mov    rdi,rbx
    0x21b8ed7: call   1e5b210 <Types::Vector<GameCore::AI::Planning::UnitPlanningJob, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21b8edc: mov    rbx,rax
    0x21b8edf: cmp    rbp,rbx
    0x21b8ee2: je     21b8f07
    0x21b8ee4: lea    r13,[rsp+0x20]
    0x21b8ee9: nop    DWORD PTR [rax+0x0]
    0x21b8ef0: mov    rdi,rbp
    0x21b8ef3: mov    rsi,r12
    0x21b8ef6: mov    rdx,r13
    0x21b8ef9: call   1edc1c0 <GameCore::AI::Planning::UnitPlanningJob::Intialize(Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >*, Types::Vector<long, Types::LinearAlloc::Default<1u, 0u> >*)@plt>
    0x21b8efe: add    rbp,0x38
    0x21b8f02: cmp    rbx,rbp
    0x21b8f05: jne    21b8ef0
    0x21b8f07: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x21b8f0c: mov    rdi,rax
    0x21b8f0f: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21b8f14: mov    r12,rax
    0x21b8f17: lea    rdi,[rsp+0x8]
    0x21b8f1c: call   1f06960 <Types::Vector<GameCore::AI::Planning::UnitPlanningJob, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21b8f21: cmp    eax,0x2
    0x21b8f24: jb     21b8f6c
    0x21b8f26: mov    ebx,0x1
    0x21b8f2b: lea    r13,[rsp+0x8]
    0x21b8f30: lea    rbp,[rip+0xc791b4]        # 2e320eb <typeinfo name for GameCore::AI::Trade::TradeAiRecruiter+0x9b>
    0x21b8f37: nop    WORD PTR [rax+rax*1+0x0]
    0x21b8f40: mov    rdi,r13
    0x21b8f43: mov    rsi,rbx
    0x21b8f46: call   1f9af80 <Types::Vector<GameCore::AI::Planning::UnitPlanningJob, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21b8f4b: mov    rdi,r12
    0x21b8f4e: mov    rsi,rax
    0x21b8f51: mov    rdx,rbp
    0x21b8f54: call   1f5f3f0 <GameCore::AI::GlobalAi::SubmitJob(Platform::Job&, char const*)@plt>
    0x21b8f59: add    rbx,0x1
    0x21b8f5d: mov    rdi,r13
    0x21b8f60: call   1f06960 <Types::Vector<GameCore::AI::Planning::UnitPlanningJob, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21b8f65: mov    eax,eax
    0x21b8f67: cmp    rbx,rax
    0x21b8f6a: jb     21b8f40
    0x21b8f6c: mov    rdi,r12
    0x21b8f6f: call   1f564d0 <GameCore::AI::GlobalAi::RunJobs()@plt>
    0x21b8f74: lea    rdi,[rsp+0x8]
    0x21b8f79: xor    esi,esi
    0x21b8f7b: call   1f9af80 <Types::Vector<GameCore::AI::Planning::UnitPlanningJob, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21b8f80: mov    rcx,QWORD PTR [rax]
    0x21b8f83: xor    esi,esi
    0x21b8f85: mov    rdi,rax
    0x21b8f88: call   QWORD PTR [rcx+0x10]
    0x21b8f8b: mov    rdi,r12
    0x21b8f8e: call   1f4b450 <GameCore::AI::GlobalAi::WaitForJobs()@plt>
    0x21b8f93: lea    rdi,[rsp+0x8]
    0x21b8f98: call   1f2b970 <Types::Vector<GameCore::AI::Planning::UnitPlanningJob, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21b8f9d: lea    rdi,[rsp+0x20]
    0x21b8fa2: call   1f44b80 <Types::Vector<long, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21b8fa7: mov    rdi,r14
    0x21b8faa: call   1e296a0 <FAutoVariable<Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Planning::Manager>::edit()@plt>
    0x21b8faf: mov    rbp,rax
    0x21b8fb2: mov    rdi,rbp
    0x21b8fb5: call   1f6ac90 <Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21b8fba: mov    rbx,rax
    0x21b8fbd: mov    rdi,rbp
    0x21b8fc0: call   1f5a510 <Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21b8fc5: mov    rbp,rax
    0x21b8fc8: cmp    rbx,rbp
    0x21b8fcb: je     21b8fe1
    0x21b8fcd: nop    DWORD PTR [rax]
    0x21b8fd0: mov    rdi,rbx
    0x21b8fd3: call   1e96660 <GameCore::AI::Planning::Instance::DoCombatSimulations()@plt>
    0x21b8fd8: add    rbx,0x68
    0x21b8fdc: cmp    rbp,rbx
    0x21b8fdf: jne    21b8fd0
    0x21b8fe1: call   1f88190 <GameCore::Game::Instance::Edit()@plt>
    0x21b8fe6: mov    rdi,rax
    0x21b8fe9: call   1e3d4f0 <GameCore::Game::Instance::DecrementGameStateLock()@plt>
    0x21b8fee: mov    rdi,r15
    0x21b8ff1: call   1e292f0 <GameCore::AI::Planning::Manager::LogPlanningOutput() const@plt>
    0x21b8ff6: add    rsp,0x38
    0x21b8ffa: pop    rbx
    0x21b8ffb: pop    r12
    0x21b8ffd: pop    r13
    0x21b8fff: pop    r14
    0x21b9001: pop    r15
    0x21b9003: pop    rbp
    0x21b9004: ret
    0x21b9005: jmp    21b9015
    0x21b9007: jmp    21b9015
    0x21b9009: mov    rbx,rax
    0x21b900c: jmp    21b9022
    0x21b900e: mov    rbx,rax
    0x21b9011: jmp    21b9022
    0x21b9013: jmp    21b9015
    0x21b9015: mov    rbx,rax
    0x21b9018: lea    rdi,[rsp+0x8]
    0x21b901d: call   1f2b970 <Types::Vector<GameCore::AI::Planning::UnitPlanningJob, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21b9022: lea    rdi,[rsp+0x20]
    0x21b9027: call   1f44b80 <Types::Vector<long, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21b902c: mov    rdi,rbx
    0x21b902f: call   1f76d40 <_Unwind_Resume@plt>
    */
    auto& planners = m_unitPlanners.m_value;
    if (!planners.size()) return;
    struct GameLock {
        Simulation::Initialization::Initializer& game;
        explicit GameLock(Simulation::Initialization::Initializer& game) : game(game) {
            game.IncrementGameStateLock();
        }
        ~GameLock() { game.DecrementGameStateLock(); }
    } lock(*m_player->game);
    // The single-finder path at 0x21b8e35 finishes all searches before combat.
    for (auto& planner : planners) planner.Execute();
    for (auto& planner : planners) planner.DoCombatSimulations();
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
    auto& planners = m_unitPlanners.m_value;
    m_syncArchive.variables.at(1).dirty = true;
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
    m_syncArchive.variables.at(1).dirty = true;
    m_unitPlanners.m_value.clear();
    auto& units = *m_player->EditUnits();
    for (auto it = units.Begin(); it != units.End(); ++it) it->second.SetAiPlanner(nullptr);
}

// Linux XP2 RVA 0x21b94b0
void Manager::OnWarDeclared() {
    const auto& targets = m_player->GetTargets();
    m_syncArchive.variables.at(1).dirty = true;
    for (auto& planner : m_unitPlanners.m_value) planner.Reinitialize(targets, 2);
    RunPlanningJobs();
}

} // namespace GameCore::AI::Planning
