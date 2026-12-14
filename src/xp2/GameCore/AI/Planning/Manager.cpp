#include "xp2/GameCore/AI/Planning/Manager.hpp"

namespace xp2::GameCore::AI::Planning {

// XP2 pending 0x21b7600
void Manager::InitializeSignals() {
    /* XP2 assembly
    0x21b7600: push   r15
    0x21b7602: push   r14
    0x21b7604: push   rbx
    0x21b7605: sub    rsp,0x70
    0x21b7609: mov    rbx,rdi
    0x21b760c: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21b7613: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21b7618: lea    r14,[rax+0x1f8]
    0x21b761f: mov    rdx,QWORD PTR [rip+0x1955682]        # 3b0cca8 <GameCore::AI::Planning::Manager::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x1953a28>
    0x21b7626: lea    r15,[rsp+0x40]
    0x21b762b: xor    ecx,ecx
    0x21b762d: mov    rdi,r15
    0x21b7630: mov    rsi,rbx
    0x21b7633: call   1ee9790 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Planning::Manager*, void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x21b7638: mov    rdi,rsp
    0x21b763b: mov    rsi,r14
    0x21b763e: mov    rdx,r15
    0x21b7641: call   1e24950 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>)@plt>
    0x21b7646: lea    rdi,[rbx+0xc0]
    0x21b764d: mov    rsi,rsp
    0x21b7650: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x21b7655: mov    rdi,rsp
    0x21b7658: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21b765d: lea    rdi,[rsp+0x40]
    0x21b7662: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x21b7667: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21b766e: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21b7673: lea    r14,[rax+0x228]
    0x21b767a: mov    rdx,QWORD PTR [rip+0x196a387]        # 3b21a08 <GameCore::AI::Planning::Manager::DoTurnDeactivate(GameCore::AI::Control::ControlPriority)+0x1968608>
    0x21b7681: lea    r15,[rsp+0x10]
    0x21b7686: xor    ecx,ecx
    0x21b7688: mov    rdi,r15
    0x21b768b: mov    rsi,rbx
    0x21b768e: call   1e26bc0 <std::__1::function<void (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Planning::Manager*, void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x21b7693: mov    rdi,rsp
    0x21b7696: mov    rsi,r14
    0x21b7699: mov    rdx,r15
    0x21b769c: call   1e65d60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::AI::Control::ControlPriority)>)@plt>
    0x21b76a1: add    rbx,0xd0
    0x21b76a8: mov    rsi,rsp
    0x21b76ab: mov    rdi,rbx
    0x21b76ae: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x21b76b3: mov    rdi,rsp
    0x21b76b6: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21b76bb: lea    rdi,[rsp+0x10]
    0x21b76c0: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x21b76c5: add    rsp,0x70
    0x21b76c9: pop    rbx
    0x21b76ca: pop    r14
    0x21b76cc: pop    r15
    0x21b76ce: ret
    0x21b76cf: mov    rbx,rax
    0x21b76d2: mov    rdi,rsp
    0x21b76d5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21b76da: jmp    21b76df
    0x21b76dc: mov    rbx,rax
    0x21b76df: lea    rdi,[rsp+0x10]
    0x21b76e4: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x21b76e9: mov    rdi,rbx
    0x21b76ec: call   1f76d40 <_Unwind_Resume@plt>
    0x21b76f1: mov    rbx,rax
    0x21b76f4: mov    rdi,rsp
    0x21b76f7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21b76fc: jmp    21b7701
    0x21b76fe: mov    rbx,rax
    0x21b7701: lea    rdi,[rsp+0x40]
    0x21b7706: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x21b770b: mov    rdi,rbx
    0x21b770e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21b7600);
}

// XP2 pending 0x21b7720
void Manager::InitArchive() {
    /* XP2 assembly
    0x21b7720: push   r14
    0x21b7722: push   rbx
    0x21b7723: push   rax
    0x21b7724: mov    rbx,rdi
    0x21b7727: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21b772e: call   1f76070 <GameCore::Player::Instance::IsParticipant() const@plt>
    0x21b7733: test   al,al
    0x21b7735: je     21b7767
    0x21b7737: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21b773e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21b7743: mov    r14,rsp
    0x21b7746: xor    edx,edx
    0x21b7748: mov    ecx,0x3d
    0x21b774d: mov    rdi,r14
    0x21b7750: mov    esi,eax
    0x21b7752: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x21b7757: mov    rdi,r14
    0x21b775a: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x21b775f: mov    rdi,rbx
    0x21b7762: mov    rsi,rax
    0x21b7765: jmp    21b776f
    0x21b7767: mov    esi,0xffffffff
    0x21b776c: mov    rdi,rbx
    0x21b776f: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x21b7774: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21b7779: mov    rbx,QWORD PTR [rax]
    0x21b777c: lea    rdx,[rip+0xc7a989]        # 2e3210c <typeinfo name for GameCore::AI::Trade::TradeAiRecruiter+0xbc>
    0x21b7783: lea    r8,[rip+0xc7a933]        # 2e320bd <typeinfo name for GameCore::AI::Trade::TradeAiRecruiter+0x6d>
    0x21b778a: mov    esi,0x5a8a30ce
    0x21b778f: xor    ecx,ecx
    0x21b7791: mov    rdi,rax
    0x21b7794: call   QWORD PTR [rbx+0x40]
    0x21b7797: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21b779c: mov    rbx,rax
    0x21b779f: mov    rax,QWORD PTR [rbx]
    0x21b77a2: mov    r14,QWORD PTR [rax+0x28]
    0x21b77a6: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21b77ab: mov    rcx,QWORD PTR [rax]
    0x21b77ae: mov    esi,0x10b39140
    0x21b77b3: mov    rdi,rax
    0x21b77b6: call   QWORD PTR [rcx+0x20]
    0x21b77b9: movzx  edx,al
    0x21b77bc: mov    esi,0x5a8a30ce
    0x21b77c1: mov    rdi,rbx
    0x21b77c4: call   r14
    0x21b77c7: add    rsp,0x8
    0x21b77cb: pop    rbx
    0x21b77cc: pop    r14
    0x21b77ce: ret
    */
    xp2::unimplemented(0x21b7720);
}

// XP2 pending 0x21b8b80
Manager::Manager() {
    /* XP2 assembly
    0x21b8b80: push   r15
    0x21b8b82: push   r14
    0x21b8b84: push   r13
    0x21b8b86: push   r12
    0x21b8b88: push   rbx
    0x21b8b89: sub    rsp,0x30
    0x21b8b8d: mov    rbx,rdi
    0x21b8b90: lea    rsi,[rip+0xc79501]        # 2e32098 <typeinfo name for GameCore::AI::Trade::TradeAiRecruiter+0x48>
    0x21b8b97: lea    rdi,[rsp+0x10]
    0x21b8b9c: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x21b8ba1: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x21b8ba6: lea    rdx,[rsp+0x10]
    0x21b8bab: mov    rdi,rbx
    0x21b8bae: mov    rsi,rbx
    0x21b8bb1: mov    rcx,rax
    0x21b8bb4: call   1f2c6d0 <FAutoArchiveClassContainer<GameCore::AI::Planning::Manager>::FAutoArchiveClassContainer(GameCore::AI::Planning::Manager&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x21b8bb9: lea    rdi,[rsp+0x10]
    0x21b8bbe: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21b8bc3: mov    BYTE PTR [rbx+0x98],0x0
    0x21b8bca: mov    QWORD PTR [rbx+0xa0],0x0
    0x21b8bd5: lea    rsi,[rip+0xc43ce0]        # 2dfc8bc <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0xec>
    0x21b8bdc: lea    rdi,[rsp+0x10]
    0x21b8be1: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x21b8be6: lea    r14,[rbx+0xa8]
    0x21b8bed: mov    DWORD PTR [rsp+0xc],0x3
    0x21b8bf5: lea    rsi,[rsp+0x10]
    0x21b8bfa: lea    rcx,[rsp+0xc]
    0x21b8bff: xor    r8d,r8d
    0x21b8c02: mov    rdi,r14
    0x21b8c05: mov    rdx,rbx
    0x21b8c08: call   1f667a0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Planning::Manager>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::AI::Control::ControlPriority&&, bool)@plt>
    0x21b8c0d: lea    rdi,[rsp+0x10]
    0x21b8c12: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21b8c17: lea    r12,[rbx+0xc0]
    0x21b8c1e: mov    rdi,r12
    0x21b8c21: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x21b8c26: lea    r13,[rbx+0xd0]
    0x21b8c2d: mov    rdi,r13
    0x21b8c30: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x21b8c35: lea    rsi,[rip+0xc79472]        # 2e320ae <typeinfo name for GameCore::AI::Trade::TradeAiRecruiter+0x5e>
    0x21b8c3c: lea    rdi,[rsp+0x10]
    0x21b8c41: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x21b8c46: lea    rdi,[rbx+0xe0]
    0x21b8c4d: lea    rsi,[rsp+0x10]
    0x21b8c52: mov    rdx,rbx
    0x21b8c55: call   1ec1440 <FAutoVariable<Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Planning::Manager>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x21b8c5a: lea    rdi,[rsp+0x10]
    0x21b8c5f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21b8c64: add    rsp,0x30
    0x21b8c68: pop    rbx
    0x21b8c69: pop    r12
    0x21b8c6b: pop    r13
    0x21b8c6d: pop    r14
    0x21b8c6f: pop    r15
    0x21b8c71: ret
    0x21b8c72: mov    r15,rax
    0x21b8c75: lea    rdi,[rsp+0x10]
    0x21b8c7a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21b8c7f: jmp    21b8c84
    0x21b8c81: mov    r15,rax
    0x21b8c84: mov    rdi,r13
    0x21b8c87: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21b8c8c: jmp    21b8c91
    0x21b8c8e: mov    r15,rax
    0x21b8c91: mov    rdi,r12
    0x21b8c94: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21b8c99: jmp    21b8c9e
    0x21b8c9b: mov    r15,rax
    0x21b8c9e: mov    rdi,r14
    0x21b8ca1: call   1fa0be0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Planning::Manager>::~FAutoVariable()@plt>
    0x21b8ca6: jmp    21b8cba
    0x21b8ca8: mov    r15,rax
    0x21b8cab: lea    rdi,[rsp+0x10]
    0x21b8cb0: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21b8cb5: jmp    21b8cba
    0x21b8cb7: mov    r15,rax
    0x21b8cba: mov    rdi,rbx
    0x21b8cbd: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x21b8cc2: mov    rdi,r15
    0x21b8cc5: call   1f76d40 <_Unwind_Resume@plt>
    0x21b8cca: mov    r15,rax
    0x21b8ccd: lea    rdi,[rsp+0x10]
    0x21b8cd2: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21b8cd7: mov    rdi,r15
    0x21b8cda: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21b8b80);
}

// XP2 pending 0x21b8ce0
Manager::~Manager() {
    /* XP2 assembly
    0x21b8ce0: push   rbx
    0x21b8ce1: mov    rbx,rdi
    0x21b8ce4: lea    rdi,[rbx+0xe0]
    0x21b8ceb: call   1f03f30 <FAutoVariable<Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Planning::Manager>::~FAutoVariable()@plt>
    0x21b8cf0: lea    rdi,[rbx+0xd0]
    0x21b8cf7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21b8cfc: lea    rdi,[rbx+0xc0]
    0x21b8d03: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21b8d08: lea    rdi,[rbx+0xa8]
    0x21b8d0f: call   1fa0be0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Planning::Manager>::~FAutoVariable()@plt>
    0x21b8d14: mov    rdi,rbx
    0x21b8d17: pop    rbx
    0x21b8d18: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    xp2::unimplemented(0x21b8ce0);
}

// XP2 pending 0x21b8d20
bool Manager::Initialize(GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x21b8d20: push   rbx
    0x21b8d21: mov    rbx,rdi
    0x21b8d24: cmp    BYTE PTR [rbx+0x98],0x0
    0x21b8d2b: jne    21b8d4b
    0x21b8d2d: mov    QWORD PTR [rbx+0xa0],rsi
    0x21b8d34: mov    rdi,rbx
    0x21b8d37: call   1e0fbd0 <GameCore::AI::Planning::Manager::InitArchive()@plt>
    0x21b8d3c: mov    rdi,rbx
    0x21b8d3f: call   1e906b0 <GameCore::AI::Planning::Manager::InitializeSignals()@plt>
    0x21b8d44: mov    BYTE PTR [rbx+0x98],0x1
    0x21b8d4b: mov    al,0x1
    0x21b8d4d: pop    rbx
    0x21b8d4e: ret
    */
    xp2::unimplemented(0x21b8d20);
}

// XP2 pending 0x21b8d50
bool Manager::IsInitialized() const {
    /* XP2 assembly
    0x21b8d50: mov    al,BYTE PTR [rdi+0x98]
    0x21b8d56: ret
    */
    xp2::unimplemented(0x21b8d50);
}

// XP2 pending 0x21b8d60
void Manager::Uninitialize() {
    /* XP2 assembly
    0x21b8d60: push   rbx
    0x21b8d61: mov    rbx,rdi
    0x21b8d64: cmp    BYTE PTR [rbx+0x98],0x0
    0x21b8d6b: je     21b8ddc
    0x21b8d6d: mov    BYTE PTR [rbx+0x98],0x0
    0x21b8d74: mov    esi,0xffffffff
    0x21b8d79: mov    rdi,rbx
    0x21b8d7c: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x21b8d81: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21b8d88: test   rdi,rdi
    0x21b8d8b: je     21b8dc4
    0x21b8d8d: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21b8d92: lea    rdi,[rax+0x1f8]
    0x21b8d99: lea    rsi,[rbx+0xc0]
    0x21b8da0: call   1e2fe60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x21b8da5: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21b8dac: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21b8db1: lea    rdi,[rax+0x228]
    0x21b8db8: lea    rsi,[rbx+0xd0]
    0x21b8dbf: call   1f10db0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x21b8dc4: add    rbx,0xe0
    0x21b8dcb: mov    rdi,rbx
    0x21b8dce: call   1e296a0 <FAutoVariable<Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Planning::Manager>::edit()@plt>
    0x21b8dd3: mov    rdi,rax
    0x21b8dd6: pop    rbx
    0x21b8dd7: jmp    1e00960 <Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x21b8ddc: pop    rbx
    0x21b8ddd: ret
    */
    xp2::unimplemented(0x21b8d60);
}

// XP2 pending 0x21b8de0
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
    xp2::unimplemented(0x21b8de0);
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

// XP2 pending 0x21b9280
void Manager::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    /* XP2 assembly
    0x21b9280: push   rbp
    0x21b9281: push   r15
    0x21b9283: push   r14
    0x21b9285: push   r13
    0x21b9287: push   r12
    0x21b9289: push   rbx
    0x21b928a: sub    rsp,0x78
    0x21b928e: mov    r14,rdi
    0x21b9291: mov    DWORD PTR [rsp+0xc],esi
    0x21b9295: lea    rdi,[r14+0xa8]
    0x21b929c: lea    rsi,[rsp+0xc]
    0x21b92a1: call   1e6b020 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Planning::Manager>::operator==(GameCore::AI::Control::ControlPriority const&) const@plt>
    0x21b92a6: test   al,al
    0x21b92a8: je     21b93dc
    0x21b92ae: cmp    QWORD PTR [r14+0xa0],0x0
    0x21b92b6: je     21b93dc
    0x21b92bc: lea    rbx,[r14+0xe0]
    0x21b92c3: mov    rdi,rbx
    0x21b92c6: call   1e296a0 <FAutoVariable<Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Planning::Manager>::edit()@plt>
    0x21b92cb: mov    r15,rax
    0x21b92ce: lea    r12,[rsp+0x10]
    0x21b92d3: mov    rdi,r12
    0x21b92d6: call   1ec88a0 <GameCore::AI::Planning::Instance::Instance()@plt>
    0x21b92db: mov    rdi,QWORD PTR [r14+0xa0]
    0x21b92e2: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21b92e7: mov    rdi,rax
    0x21b92ea: call   1f34760 <GameCore::Player::Units::GetList() const@plt>
    0x21b92ef: mov    rdi,rax
    0x21b92f2: call   1e72c70 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::Size() const@plt>
    0x21b92f7: mov    rdi,r15
    0x21b92fa: mov    rsi,r12
    0x21b92fd: mov    edx,eax
    0x21b92ff: call   1eb9bb0 <Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >::push_back_copy(GameCore::AI::Planning::Instance const&, unsigned int)@plt>
    0x21b9304: lea    rdi,[rsp+0x10]
    0x21b9309: call   1e08a10 <GameCore::AI::Planning::Instance::~Instance()@plt>
    0x21b930e: mov    rdi,rbx
    0x21b9311: call   1e296a0 <FAutoVariable<Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Planning::Manager>::edit()@plt>
    0x21b9316: mov    rdi,rax
    0x21b9319: call   1f6ac90 <Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21b931e: mov    rbx,rax
    0x21b9321: mov    rdi,QWORD PTR [r14+0xa0]
    0x21b9328: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x21b932d: mov    r15,rax
    0x21b9330: mov    rdi,r15
    0x21b9333: call   1f84760 <GameCore::Player::Units::Begin()@plt>
    0x21b9338: mov    QWORD PTR [rsp+0x10],rax
    0x21b933d: mov    rdi,r15
    0x21b9340: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x21b9345: mov    QWORD PTR [rsp],rax
    0x21b9349: lea    rdi,[rsp+0x10]
    0x21b934e: mov    rsi,rsp
    0x21b9351: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x21b9356: test   al,al
    0x21b9358: je     21b93d4
    0x21b935a: lea    r12,[rsp+0x10]
    0x21b935f: mov    r13,rsp
    0x21b9362: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21b9370: mov    rdi,r12
    0x21b9373: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x21b9378: mov    rdi,rax
    0x21b937b: mov    rsi,rbx
    0x21b937e: call   1fa5070 <GameCore::Unit::Instance::SetAiPlanner(GameCore::AI::Planning::Instance*)@plt>
    0x21b9383: mov    rdi,r12
    0x21b9386: call   1e522b0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x21b938b: mov    rbp,rax
    0x21b938e: mov    rdi,QWORD PTR [r14+0xa0]
    0x21b9395: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x21b939a: mov    ecx,0x2
    0x21b939f: mov    rdi,rbx
    0x21b93a2: mov    rsi,rbp
    0x21b93a5: mov    rdx,rax
    0x21b93a8: call   1e2fc90 <GameCore::AI::Planning::Instance::Initialize(GameCore::Unit::Instance*, GameCore::AI::Targets const&, int)@plt>
    0x21b93ad: add    rbx,0x68
    0x21b93b1: mov    rdi,r12
    0x21b93b4: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x21b93b9: mov    rdi,r15
    0x21b93bc: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x21b93c1: mov    QWORD PTR [rsp],rax
    0x21b93c5: mov    rdi,r12
    0x21b93c8: mov    rsi,r13
    0x21b93cb: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x21b93d0: test   al,al
    0x21b93d2: jne    21b9370
    0x21b93d4: mov    rdi,r14
    0x21b93d7: call   1e5d630 <GameCore::AI::Planning::Manager::RunPlanningJobs()@plt>
    0x21b93dc: add    rsp,0x78
    0x21b93e0: pop    rbx
    0x21b93e1: pop    r12
    0x21b93e3: pop    r13
    0x21b93e5: pop    r14
    0x21b93e7: pop    r15
    0x21b93e9: pop    rbp
    0x21b93ea: ret
    0x21b93eb: mov    rbx,rax
    0x21b93ee: lea    rdi,[rsp+0x10]
    0x21b93f3: call   1e08a10 <GameCore::AI::Planning::Instance::~Instance()@plt>
    0x21b93f8: mov    rdi,rbx
    0x21b93fb: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21b9280);
}

// XP2 pending 0x21b9400
void Manager::DoTurnDeactivate(GameCore::AI::Control::ControlPriority priority) {
    /* XP2 assembly
    0x21b9400: push   r15
    0x21b9402: push   r14
    0x21b9404: push   rbx
    0x21b9405: sub    rsp,0x10
    0x21b9409: mov    rbx,rdi
    0x21b940c: lea    rdi,[rbx+0xe0]
    0x21b9413: call   1e296a0 <FAutoVariable<Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Planning::Manager>::edit()@plt>
    0x21b9418: mov    rdi,rax
    0x21b941b: call   1e00960 <Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x21b9420: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21b9427: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x21b942c: mov    r14,rax
    0x21b942f: mov    rdi,r14
    0x21b9432: call   1f84760 <GameCore::Player::Units::Begin()@plt>
    0x21b9437: mov    QWORD PTR [rsp+0x8],rax
    0x21b943c: mov    rdi,r14
    0x21b943f: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x21b9444: mov    QWORD PTR [rsp],rax
    0x21b9448: lea    rdi,[rsp+0x8]
    0x21b944d: mov    rsi,rsp
    0x21b9450: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x21b9455: test   al,al
    0x21b9457: je     21b94a5
    0x21b9459: lea    rbx,[rsp+0x8]
    0x21b945e: mov    r15,rsp
    0x21b9461: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21b9470: mov    rdi,rbx
    0x21b9473: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x21b9478: xor    esi,esi
    0x21b947a: mov    rdi,rax
    0x21b947d: call   1fa5070 <GameCore::Unit::Instance::SetAiPlanner(GameCore::AI::Planning::Instance*)@plt>
    0x21b9482: mov    rdi,rbx
    0x21b9485: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x21b948a: mov    rdi,r14
    0x21b948d: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x21b9492: mov    QWORD PTR [rsp],rax
    0x21b9496: mov    rdi,rbx
    0x21b9499: mov    rsi,r15
    0x21b949c: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x21b94a1: test   al,al
    0x21b94a3: jne    21b9470
    0x21b94a5: add    rsp,0x10
    0x21b94a9: pop    rbx
    0x21b94aa: pop    r14
    0x21b94ac: pop    r15
    0x21b94ae: ret
    */
    xp2::unimplemented(0x21b9400);
}

// XP2 pending 0x21b94b0
void Manager::OnWarDeclared() {
    /* XP2 assembly
    0x21b94b0: push   r15
    0x21b94b2: push   r14
    0x21b94b4: push   r12
    0x21b94b6: push   rbx
    0x21b94b7: push   rax
    0x21b94b8: mov    r14,rdi
    0x21b94bb: mov    rdi,QWORD PTR [r14+0xa0]
    0x21b94c2: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x21b94c7: mov    r15,rax
    0x21b94ca: lea    rdi,[r14+0xe0]
    0x21b94d1: call   1e296a0 <FAutoVariable<Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Planning::Manager>::edit()@plt>
    0x21b94d6: mov    r12,rax
    0x21b94d9: mov    rdi,r12
    0x21b94dc: call   1f6ac90 <Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21b94e1: mov    rbx,rax
    0x21b94e4: mov    rdi,r12
    0x21b94e7: call   1f5a510 <Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21b94ec: mov    r12,rax
    0x21b94ef: cmp    rbx,r12
    0x21b94f2: je     21b9514
    0x21b94f4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21b9500: mov    rdi,rbx
    0x21b9503: mov    rsi,r15
    0x21b9506: call   1ec56c0 <GameCore::AI::Planning::Instance::Reinitialize(GameCore::AI::Targets const&, int)@plt>
    0x21b950b: add    rbx,0x68
    0x21b950f: cmp    r12,rbx
    0x21b9512: jne    21b9500
    0x21b9514: mov    rdi,r14
    0x21b9517: add    rsp,0x8
    0x21b951b: pop    rbx
    0x21b951c: pop    r12
    0x21b951e: pop    r14
    0x21b9520: pop    r15
    0x21b9522: jmp    1e5d630 <GameCore::AI::Planning::Manager::RunPlanningJobs()@plt>
    */
    xp2::unimplemented(0x21b94b0);
}

} // namespace xp2::GameCore::AI::Planning
