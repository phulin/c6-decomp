
#if 0 // XP2 scaffold
// GameCore::AI::Homeland
// XP2 pending 0x2134c00
GameCore::AI::Homeland::Homeland() {
    /* XP2 assembly
    0x2134c00: push   rbp
    0x2134c01: push   r15
    0x2134c03: push   r14
    0x2134c05: push   r13
    0x2134c07: push   r12
    0x2134c09: push   rbx
    0x2134c0a: sub    rsp,0x48
    0x2134c0e: mov    rbx,rdi
    0x2134c11: lea    rsi,[rip+0xcf5688]        # 2e2a2a0 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x80>
    0x2134c18: lea    rdi,[rsp+0x8]
    0x2134c1d: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2134c22: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x2134c27: lea    rdx,[rsp+0x8]
    0x2134c2c: mov    rdi,rbx
    0x2134c2f: mov    rsi,rbx
    0x2134c32: mov    rcx,rax
    0x2134c35: call   1e213e0 <FAutoArchiveClassContainer<GameCore::AI::Homeland>::FAutoArchiveClassContainer(GameCore::AI::Homeland&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x2134c3a: lea    rdi,[rsp+0x8]
    0x2134c3f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2134c44: mov    BYTE PTR [rbx+0x98],0x0
    0x2134c4b: mov    QWORD PTR [rbx+0xa0],0x0
    0x2134c56: lea    rsi,[rip+0xcf5650]        # 2e2a2ad <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x8d>
    0x2134c5d: lea    rdi,[rsp+0x8]
    0x2134c62: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2134c67: lea    r14,[rbx+0xa8]
    0x2134c6e: lea    rcx,[rip+0xcf59fb]        # 2e2a670 <GameCore::INVALID_ID>
    0x2134c75: lea    rsi,[rsp+0x8]
    0x2134c7a: xor    r8d,r8d
    0x2134c7d: mov    rdi,r14
    0x2134c80: mov    rdx,rbx
    0x2134c83: call   1f2d860 <FAutoVariable<unsigned int, GameCore::AI::Homeland>::FAutoVariable(AutoVariableString const&, FAutoArchive&, unsigned int const&, bool)@plt>
    0x2134c88: lea    rdi,[rsp+0x8]
    0x2134c8d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2134c92: lea    rdi,[rbx+0xc0]
    0x2134c99: mov    rsi,rbx
    0x2134c9c: call   1f7b470 <GameCore::AI::HomelandAiControlCallbacks::HomelandAiControlCallbacks(GameCore::AI::Homeland*)@plt>
    0x2134ca1: lea    rsi,[rip+0xcc7c14]        # 2dfc8bc <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0xec>
    0x2134ca8: lea    rdi,[rsp+0x8]
    0x2134cad: mov    QWORD PTR [rsp+0x40],r14
    0x2134cb2: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2134cb7: lea    r15,[rbx+0xd0]
    0x2134cbe: mov    DWORD PTR [rsp+0x4],0x0
    0x2134cc6: lea    rsi,[rsp+0x8]
    0x2134ccb: lea    rcx,[rsp+0x4]
    0x2134cd0: xor    r8d,r8d
    0x2134cd3: mov    rdi,r15
    0x2134cd6: mov    rdx,rbx
    0x2134cd9: call   1ec3b00 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Homeland>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::AI::Control::ControlPriority&&, bool)@plt>
    0x2134cde: lea    rdi,[rsp+0x8]
    0x2134ce3: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2134ce8: lea    rsi,[rip+0xcf55ca]        # 2e2a2b9 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x99>
    0x2134cef: lea    rdi,[rsp+0x8]
    0x2134cf4: mov    QWORD PTR [rsp+0x38],r15
    0x2134cf9: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2134cfe: lea    r12,[rbx+0xe8]
    0x2134d05: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x2134d0d: lea    rsi,[rsp+0x8]
    0x2134d12: lea    rcx,[rsp+0x4]
    0x2134d17: xor    r8d,r8d
    0x2134d1a: mov    rdi,r12
    0x2134d1d: mov    rdx,rbx
    0x2134d20: call   1ec3b00 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Homeland>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::AI::Control::ControlPriority&&, bool)@plt>
    0x2134d25: lea    rdi,[rsp+0x8]
    0x2134d2a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2134d2f: lea    rbp,[rbx+0x100]
    0x2134d36: mov    rdi,rbp
    0x2134d39: mov    QWORD PTR [rsp+0x30],r12
    0x2134d3e: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2134d43: lea    r13,[rbx+0x110]
    0x2134d4a: mov    rdi,r13
    0x2134d4d: mov    QWORD PTR [rsp+0x28],rbp
    0x2134d52: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2134d57: lea    r14,[rbx+0x120]
    0x2134d5e: mov    rdi,r14
    0x2134d61: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2134d66: lea    r15,[rbx+0x130]
    0x2134d6d: mov    rdi,r15
    0x2134d70: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2134d75: lea    r12,[rbx+0x148]
    0x2134d7c: mov    rdi,r12
    0x2134d7f: call   1ed4150 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2134d84: lea    rsi,[rip+0xcf5543]        # 2e2a2ce <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0xae>
    0x2134d8b: lea    rdi,[rsp+0x8]
    0x2134d90: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2134d95: lea    rdi,[rbx+0x160]
    0x2134d9c: lea    rsi,[rsp+0x8]
    0x2134da1: mov    rdx,rbx
    0x2134da4: call   1f350a0 <FAutoVariable<GameCore::AI::MoveList, GameCore::AI::Homeland>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2134da9: lea    rdi,[rsp+0x8]
    0x2134dae: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2134db3: add    rsp,0x48
    0x2134db7: pop    rbx
    0x2134db8: pop    r12
    0x2134dba: pop    r13
    0x2134dbc: pop    r14
    0x2134dbe: pop    r15
    0x2134dc0: pop    rbp
    0x2134dc1: ret
    0x2134dc2: mov    rbp,rax
    0x2134dc5: lea    rdi,[rsp+0x8]
    0x2134dca: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2134dcf: jmp    2134dd4
    0x2134dd1: mov    rbp,rax
    0x2134dd4: mov    rdi,r12
    0x2134dd7: call   1f58820 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2134ddc: jmp    2134de1
    0x2134dde: mov    rbp,rax
    0x2134de1: mov    rdi,r15
    0x2134de4: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2134de9: jmp    2134dee
    0x2134deb: mov    rbp,rax
    0x2134dee: mov    rdi,r14
    0x2134df1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2134df6: jmp    2134dfb
    0x2134df8: mov    rbp,rax
    0x2134dfb: mov    rdi,r13
    0x2134dfe: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2134e03: mov    rdi,QWORD PTR [rsp+0x28]
    0x2134e08: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2134e0d: mov    rdi,QWORD PTR [rsp+0x30]
    0x2134e12: call   1f6af60 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Homeland>::~FAutoVariable()@plt>
    0x2134e17: mov    rdi,QWORD PTR [rsp+0x38]
    0x2134e1c: call   1f6af60 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Homeland>::~FAutoVariable()@plt>
    0x2134e21: mov    rdi,QWORD PTR [rsp+0x40]
    0x2134e26: call   1e15430 <FAutoVariable<unsigned int, GameCore::AI::Homeland>::~FAutoVariable()@plt>
    0x2134e2b: mov    rdi,rbx
    0x2134e2e: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2134e33: mov    rdi,rbp
    0x2134e36: call   1f76d40 <_Unwind_Resume@plt>
    0x2134e3b: mov    rbp,rax
    0x2134e3e: jmp    2134e03
    0x2134e40: mov    rbp,rax
    0x2134e43: jmp    2134e0d
    0x2134e45: mov    rbp,rax
    0x2134e48: lea    rdi,[rsp+0x8]
    0x2134e4d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2134e52: jmp    2134e17
    0x2134e54: mov    rbp,rax
    0x2134e57: jmp    2134e17
    0x2134e59: mov    rbp,rax
    0x2134e5c: lea    rdi,[rsp+0x8]
    0x2134e61: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2134e66: jmp    2134e21
    0x2134e68: mov    rbp,rax
    0x2134e6b: jmp    2134e21
    0x2134e6d: mov    rbp,rax
    0x2134e70: lea    rdi,[rsp+0x8]
    0x2134e75: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2134e7a: jmp    2134e2b
    0x2134e7c: mov    rbp,rax
    0x2134e7f: jmp    2134e2b
    0x2134e81: mov    rbp,rax
    0x2134e84: lea    rdi,[rsp+0x8]
    0x2134e89: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2134e8e: mov    rdi,rbp
    0x2134e91: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2134c00";
}
// XP2 pending 0x2134ea0
GameCore::AI::Homeland::~Homeland() {
    /* XP2 assembly
    0x2134ea0: push   rbx
    0x2134ea1: mov    rbx,rdi
    0x2134ea4: lea    rdi,[rbx+0x160]
    0x2134eab: call   1f215c0 <FAutoVariable<GameCore::AI::MoveList, GameCore::AI::Homeland>::~FAutoVariable()@plt>
    0x2134eb0: lea    rdi,[rbx+0x148]
    0x2134eb7: call   1f58820 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2134ebc: lea    rdi,[rbx+0x130]
    0x2134ec3: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2134ec8: lea    rdi,[rbx+0x120]
    0x2134ecf: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2134ed4: lea    rdi,[rbx+0x110]
    0x2134edb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2134ee0: lea    rdi,[rbx+0x100]
    0x2134ee7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2134eec: lea    rdi,[rbx+0xe8]
    0x2134ef3: call   1f6af60 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Homeland>::~FAutoVariable()@plt>
    0x2134ef8: lea    rdi,[rbx+0xd0]
    0x2134eff: call   1f6af60 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Homeland>::~FAutoVariable()@plt>
    0x2134f04: lea    rdi,[rbx+0xa8]
    0x2134f0b: call   1e15430 <FAutoVariable<unsigned int, GameCore::AI::Homeland>::~FAutoVariable()@plt>
    0x2134f10: mov    rdi,rbx
    0x2134f13: pop    rbx
    0x2134f14: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    throw "TODO: reconstruct 0x2134ea0";
}
// XP2 pending 0x2134f20
bool GameCore::AI::Homeland::Initialize(GameCore::Player::Instance * pPlayer) {
    /* XP2 assembly
    0x2134f20: push   rbp
    0x2134f21: push   r15
    0x2134f23: push   r14
    0x2134f25: push   r12
    0x2134f27: push   rbx
    0x2134f28: sub    rsp,0xa0
    0x2134f2f: mov    r14,rsi
    0x2134f32: mov    r15,rdi
    0x2134f35: cmp    BYTE PTR [r15+0x98],0x0
    0x2134f3d: jne    2135147
    0x2134f43: mov    QWORD PTR [r15+0xa0],r14
    0x2134f4a: mov    rdi,r15
    0x2134f4d: call   1e011e0 <GameCore::AI::Homeland::InitArchive()@plt>
    0x2134f52: mov    rdi,r14
    0x2134f55: call   1f7cfc0 <GameCore::AI::GlobalAi::HasAiPersonality(GameCore::Player::Instance const*)@plt>
    0x2134f5a: test   al,al
    0x2134f5c: je     2134fd1
    0x2134f5e: mov    rdi,r14
    0x2134f61: call   1f82820 <GameCore::AI::GlobalAi::GetLeaderType(GameCore::Player::Instance const*)@plt>
    0x2134f66: mov    ebx,eax
    0x2134f68: cmp    ebx,0xffffffff
    0x2134f6b: je     2134fbd
    0x2134f6d: call   1f50f90 <GameCore::Definitions::GetLeaderDefinitions()@plt>
    0x2134f72: mov    rdi,rax
    0x2134f75: mov    esi,ebx
    0x2134f77: call   1f8e8b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::At(unsigned int) const@plt>
    0x2134f7c: mov    rdi,rax
    0x2134f7f: call   1e61160 <GameCore::Definition::Leader::GetLeaderType() const@plt>
    0x2134f84: mov    r12,rax
    0x2134f87: lea    rdi,[r15+0x160]
    0x2134f8e: call   1e82d00 <FAutoVariable<GameCore::AI::MoveList, GameCore::AI::Homeland>::edit()@plt>
    0x2134f93: mov    rbx,rax
    0x2134f96: mov    rdi,r14
    0x2134f99: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x2134f9e: mov    ebp,eax
    0x2134fa0: mov    rdi,r14
    0x2134fa3: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x2134fa8: mov    ecx,0x1
    0x2134fad: mov    rdi,rbx
    0x2134fb0: mov    rsi,r12
    0x2134fb3: mov    edx,ebp
    0x2134fb5: mov    r8d,eax
    0x2134fb8: call   1e30ec0 <GameCore::AI::MoveList::Initialize(char const*, GameCore::CivilizationTypes, GameCore::AI::MoveListType, GameCore::HandicapTypes)@plt>
    0x2134fbd: lea    rdi,[r15+0x160]
    0x2134fc4: call   1e82d00 <FAutoVariable<GameCore::AI::MoveList, GameCore::AI::Homeland>::edit()@plt>
    0x2134fc9: mov    rdi,rax
    0x2134fcc: call   1f167f0 <GameCore::AI::MoveList::Update()@plt>
    0x2134fd1: mov    rdi,QWORD PTR [r15+0xa0]
    0x2134fd8: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x2134fdd: lea    rsi,[r15+0xc0]
    0x2134fe4: mov    rdi,rax
    0x2134fe7: call   1edf310 <GameCore::AI::Control::Manager::CreateController(GameCore::AI::Control::Callbacks*)@plt>
    0x2134fec: mov    rbx,rax
    0x2134fef: test   rbx,rbx
    0x2134ff2: je     2135018
    0x2134ff4: xor    esi,esi
    0x2134ff6: mov    rdi,rbx
    0x2134ff9: call   1e7d3a0 <GameCore::AI::Control::Instance::SetRunPriority(GameCore::AI::Control::ControlPriority)@plt>
    0x2134ffe: mov    rdi,rbx
    0x2135001: call   1f91f40 <GameCore::AI::Control::Instance::GetID() const@plt>
    0x2135006: mov    DWORD PTR [rsp],eax
    0x2135009: lea    rdi,[r15+0xa8]
    0x2135010: mov    rsi,rsp
    0x2135013: call   1e40800 <FAutoVariable<unsigned int, GameCore::AI::Homeland>::operator=(unsigned int&&)@plt>
    0x2135018: mov    rdi,QWORD PTR [r15+0xa0]
    0x213501f: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2135024: lea    rbx,[rax+0x1f8]
    0x213502b: mov    rdx,QWORD PTR [rip+0x19dffee]        # 3b15020 <GameCore::AI::Homeland::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x19dfdf0>
    0x2135032: lea    rbp,[rsp+0x70]
    0x2135037: xor    ecx,ecx
    0x2135039: mov    rdi,rbp
    0x213503c: mov    rsi,r15
    0x213503f: call   1e60a70 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Homeland, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Homeland*, void (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x2135044: mov    rdi,rsp
    0x2135047: mov    rsi,rbx
    0x213504a: mov    rdx,rbp
    0x213504d: call   1e24950 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>)@plt>
    0x2135052: lea    rdi,[r15+0x100]
    0x2135059: mov    rsi,rsp
    0x213505c: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2135061: mov    rdi,rsp
    0x2135064: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2135069: lea    rdi,[rsp+0x70]
    0x213506e: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x2135073: mov    rdi,QWORD PTR [r15+0xa0]
    0x213507a: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x213507f: lea    rbx,[rax+0x210]
    0x2135086: mov    rdx,QWORD PTR [rip+0x19e227b]        # 3b17308 <GameCore::AI::Homeland::DoTurn(GameCore::AI::Control::ControlPriority)+0x19e1fd8>
    0x213508d: lea    rbp,[rsp+0x40]
    0x2135092: xor    ecx,ecx
    0x2135094: mov    rdi,rbp
    0x2135097: mov    rsi,r15
    0x213509a: call   1e9be70 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Homeland, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::Homeland*, bool (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x213509f: mov    rdi,rsp
    0x21350a2: mov    rsi,rbx
    0x21350a5: mov    rdx,rbp
    0x21350a8: call   1e335a0 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::Subscribe(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>)@plt>
    0x21350ad: lea    rdi,[r15+0x110]
    0x21350b4: mov    rsi,rsp
    0x21350b7: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x21350bc: mov    rdi,rsp
    0x21350bf: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21350c4: lea    rdi,[rsp+0x40]
    0x21350c9: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x21350ce: mov    rdi,QWORD PTR [r15+0xa0]
    0x21350d5: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21350da: lea    rbx,[rax+0x240]
    0x21350e1: mov    rdx,QWORD PTR [rip+0x19ea138]        # 3b1f220 <GameCore::AI::Homeland::DoTurnEnd(GameCore::AI::Control::ControlPriority)+0x19e9e90>
    0x21350e8: lea    rbp,[rsp+0x10]
    0x21350ed: xor    ecx,ecx
    0x21350ef: mov    rdi,rbp
    0x21350f2: mov    rsi,r15
    0x21350f5: call   1f1c9a0 <std::__1::function<void (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Homeland, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Homeland*, void (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x21350fa: mov    rdi,rsp
    0x21350fd: mov    rsi,rbx
    0x2135100: mov    rdx,rbp
    0x2135103: call   1e65d60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::AI::Control::ControlPriority)>)@plt>
    0x2135108: lea    rdi,[r15+0x120]
    0x213510f: mov    rsi,rsp
    0x2135112: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2135117: mov    rdi,rsp
    0x213511a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x213511f: lea    rdi,[rsp+0x10]
    0x2135124: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2135129: mov    DWORD PTR [rsp],0xffffffff
    0x2135130: lea    rdi,[r15+0xe8]
    0x2135137: mov    rsi,rsp
    0x213513a: call   1e009c0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Homeland>::operator=(GameCore::AI::Control::ControlPriority&&)@plt>
    0x213513f: mov    BYTE PTR [r15+0x98],0x1
    0x2135147: mov    al,0x1
    0x2135149: add    rsp,0xa0
    0x2135150: pop    rbx
    0x2135151: pop    r12
    0x2135153: pop    r14
    0x2135155: pop    r15
    0x2135157: pop    rbp
    0x2135158: ret
    0x2135159: mov    rbx,rax
    0x213515c: mov    rdi,rsp
    0x213515f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2135164: jmp    2135169
    0x2135166: mov    rbx,rax
    0x2135169: lea    rdi,[rsp+0x10]
    0x213516e: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2135173: mov    rdi,rbx
    0x2135176: call   1f76d40 <_Unwind_Resume@plt>
    0x213517b: mov    rbx,rax
    0x213517e: mov    rdi,rsp
    0x2135181: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2135186: jmp    213518b
    0x2135188: mov    rbx,rax
    0x213518b: lea    rdi,[rsp+0x40]
    0x2135190: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2135195: mov    rdi,rbx
    0x2135198: call   1f76d40 <_Unwind_Resume@plt>
    0x213519d: mov    rbx,rax
    0x21351a0: mov    rdi,rsp
    0x21351a3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21351a8: jmp    21351ad
    0x21351aa: mov    rbx,rax
    0x21351ad: lea    rdi,[rsp+0x70]
    0x21351b2: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x21351b7: mov    rdi,rbx
    0x21351ba: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2134f20";
}
// XP2 pending 0x2135460
void GameCore::AI::Homeland::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    /* XP2 assembly
    0x2135460: push   rbp
    0x2135461: push   r15
    0x2135463: push   r14
    0x2135465: push   rbx
    0x2135466: push   rax
    0x2135467: mov    r14d,esi
    0x213546a: mov    rbx,rdi
    0x213546d: lea    rbp,[rbx+0x160]
    0x2135474: mov    rdi,rbp
    0x2135477: call   1e82d00 <FAutoVariable<GameCore::AI::MoveList, GameCore::AI::Homeland>::edit()@plt>
    0x213547c: mov    r15,rax
    0x213547f: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2135486: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x213548b: mov    edx,0x1
    0x2135490: mov    rdi,r15
    0x2135493: mov    esi,r14d
    0x2135496: mov    ecx,eax
    0x2135498: call   1f11800 <GameCore::AI::MoveList::Modify(GameCore::AgendaTypes, GameCore::AI::MoveListType, GameCore::HandicapTypes)@plt>
    0x213549d: mov    rdi,rbp
    0x21354a0: call   1e82d00 <FAutoVariable<GameCore::AI::MoveList, GameCore::AI::Homeland>::edit()@plt>
    0x21354a5: mov    rdi,rax
    0x21354a8: add    rsp,0x8
    0x21354ac: pop    rbx
    0x21354ad: pop    r14
    0x21354af: pop    r15
    0x21354b1: pop    rbp
    0x21354b2: jmp    1f167f0 <GameCore::AI::MoveList::Update()@plt>
    */
    throw "TODO: reconstruct 0x2135460";
}
// XP2 pending 0x21354c0
bool GameCore::AI::Homeland::IsInitialized() const {
    /* XP2 assembly
    0x21354c0: mov    al,BYTE PTR [rdi+0x98]
    0x21354c6: ret
    */
    throw "TODO: reconstruct 0x21354c0";
}
// XP2 pending 0x21354d0
void GameCore::AI::Homeland::Uninitialize() {
    /* XP2 assembly
    0x21354d0: push   r14
    0x21354d2: push   rbx
    0x21354d3: push   rax
    0x21354d4: mov    rbx,rdi
    0x21354d7: mov    BYTE PTR [rbx+0x98],0x0
    0x21354de: mov    esi,0xffffffff
    0x21354e3: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x21354e8: lea    r14,[rbx+0xa8]
    0x21354ef: lea    rsi,[rip+0xcf517a]        # 2e2a670 <GameCore::INVALID_ID>
    0x21354f6: mov    rdi,r14
    0x21354f9: call   1f7d340 <FAutoVariable<unsigned int, GameCore::AI::Homeland>::operator!=(unsigned int const&) const@plt>
    0x21354fe: test   al,al
    0x2135500: je     213552b
    0x2135502: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2135509: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x213550e: mov    esi,DWORD PTR [rbx+0xb8]
    0x2135514: mov    rdi,rax
    0x2135517: call   1f11270 <GameCore::AI::Control::Manager::DestroyController(unsigned int)@plt>
    0x213551c: lea    rsi,[rip+0xcf514d]        # 2e2a670 <GameCore::INVALID_ID>
    0x2135523: mov    rdi,r14
    0x2135526: call   1ecd860 <void CopyAssignment<unsigned int, FAutoVariable<unsigned int, GameCore::AI::Homeland> >(FAutoVariable<unsigned int, GameCore::AI::Homeland>&, unsigned int const&)@plt>
    0x213552b: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2135532: test   rdi,rdi
    0x2135535: je     2135590
    0x2135537: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x213553c: lea    rdi,[rax+0x1f8]
    0x2135543: lea    rsi,[rbx+0x100]
    0x213554a: call   1e2fe60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x213554f: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2135556: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x213555b: lea    rdi,[rax+0x210]
    0x2135562: lea    rsi,[rbx+0x110]
    0x2135569: call   1f26440 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x213556e: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2135575: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x213557a: lea    rdi,[rax+0x240]
    0x2135581: add    rbx,0x120
    0x2135588: mov    rsi,rbx
    0x213558b: call   1f10db0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x2135590: add    rsp,0x8
    0x2135594: pop    rbx
    0x2135595: pop    r14
    0x2135597: ret
    */
    throw "TODO: reconstruct 0x21354d0";
}
// XP2 pending 0x2135230
void GameCore::AI::Homeland::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    /* XP2 assembly
    0x2135230: push   r15
    0x2135232: push   r14
    0x2135234: push   r12
    0x2135236: push   rbx
    0x2135237: sub    rsp,0x18
    0x213523b: mov    ebx,edx
    0x213523d: mov    r15,rdi
    0x2135240: mov    DWORD PTR [rsp+0x14],esi
    0x2135244: lea    rdi,[r15+0xd0]
    0x213524b: lea    rsi,[rsp+0x14]
    0x2135250: call   1e27f80 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Homeland>::operator==(GameCore::AI::Control::ControlPriority const&) const@plt>
    0x2135255: test   al,al
    0x2135257: je     2135303
    0x213525d: test   bl,bl
    0x213525f: je     2135303
    0x2135265: mov    rdi,QWORD PTR [r15+0xa0]
    0x213526c: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x2135271: test   al,al
    0x2135273: jne    21352e2
    0x2135275: lea    r14,[r15+0x170]
    0x213527c: mov    rdi,r14
    0x213527f: call   1e47140 <GameCore::AI::MoveList::begin() const@plt>
    0x2135284: mov    rbx,rax
    0x2135287: mov    rdi,r14
    0x213528a: call   1e17af0 <GameCore::AI::MoveList::end() const@plt>
    0x213528f: mov    r12,rax
    0x2135292: cmp    rbx,r12
    0x2135295: je     21352b5
    0x2135297: nop    WORD PTR [rax+rax*1+0x0]
    0x21352a0: mov    rdi,rbx
    0x21352a3: call   213c2a0 <GameCore::AI::Homeland::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)::$_0::operator()(GameCore::AI::Move const&) const>
    0x21352a8: test   al,al
    0x21352aa: jne    21352b5
    0x21352ac: add    rbx,0x8
    0x21352b0: cmp    r12,rbx
    0x21352b3: jne    21352a0
    0x21352b5: mov    rdi,r14
    0x21352b8: call   1e17af0 <GameCore::AI::MoveList::end() const@plt>
    0x21352bd: cmp    rbx,rax
    0x21352c0: je     21352e2
    0x21352c2: mov    rdi,QWORD PTR [r15+0xa0]
    0x21352c9: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21352ce: mov    rdi,rax
    0x21352d1: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x21352d6: mov    rdi,rax
    0x21352d9: call   1f7e3f0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::Size() const@plt>
    0x21352de: test   eax,eax
    0x21352e0: je     213530f
    0x21352e2: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x21352ea: lea    rdi,[r15+0xe8]
    0x21352f1: lea    rsi,[rsp+0xc]
    0x21352f6: call   1e009c0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Homeland>::operator=(GameCore::AI::Control::ControlPriority&&)@plt>
    0x21352fb: mov    rdi,r15
    0x21352fe: call   1f52e50 <GameCore::AI::Homeland::EstablishPriorities()@plt>
    0x2135303: add    rsp,0x18
    0x2135307: pop    rbx
    0x2135308: pop    r12
    0x213530a: pop    r14
    0x213530c: pop    r15
    0x213530e: ret
    0x213530f: mov    DWORD PTR [rsp+0x10],0x3
    0x2135317: lea    rdi,[r15+0xe8]
    0x213531e: lea    rsi,[rsp+0x10]
    0x2135323: jmp    21352f6
    */
    throw "TODO: reconstruct 0x2135230";
}
// XP2 pending 0x2135330
bool GameCore::AI::Homeland::DoTurn(GameCore::AI::Control::ControlPriority priority) {
    /* XP2 assembly
    0x2135330: push   rbx
    0x2135331: sub    rsp,0x10
    0x2135335: mov    rbx,rdi
    0x2135338: mov    DWORD PTR [rsp+0xc],esi
    0x213533c: lea    rdi,[rbx+0xd0]
    0x2135343: lea    rsi,[rsp+0xc]
    0x2135348: call   1e27f80 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Homeland>::operator==(GameCore::AI::Control::ControlPriority const&) const@plt>
    0x213534d: test   al,al
    0x213534f: jne    2135366
    0x2135351: lea    rdi,[rbx+0xe8]
    0x2135358: lea    rsi,[rsp+0xc]
    0x213535d: call   1e27f80 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Homeland>::operator==(GameCore::AI::Control::ControlPriority const&) const@plt>
    0x2135362: test   al,al
    0x2135364: je     2135386
    0x2135366: mov    rdi,QWORD PTR [rbx+0xa0]
    0x213536d: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2135372: test   al,al
    0x2135374: jne    2135386
    0x2135376: mov    rdi,rbx
    0x2135379: call   1e66670 <GameCore::AI::Homeland::RecruitUnits()@plt>
    0x213537e: mov    rdi,rbx
    0x2135381: call   1f36e80 <GameCore::AI::Homeland::AssignMoves()@plt>
    0x2135386: mov    al,0x1
    0x2135388: add    rsp,0x10
    0x213538c: pop    rbx
    0x213538d: ret
    */
    throw "TODO: reconstruct 0x2135330";
}
// XP2 pending 0x2135390
void GameCore::AI::Homeland::DoTurnEnd(GameCore::AI::Control::ControlPriority priority) {
    /* XP2 assembly
    0x2135390: push   r15
    0x2135392: push   r14
    0x2135394: push   rbx
    0x2135395: sub    rsp,0x20
    0x2135399: mov    r14,rdi
    0x213539c: lea    rbx,[rsp+0x8]
    0x21353a1: mov    rdi,rbx
    0x21353a4: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21353a9: mov    rdi,QWORD PTR [r14+0xa0]
    0x21353b0: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x21353b5: mov    esi,DWORD PTR [r14+0xb8]
    0x21353bc: mov    rdi,rax
    0x21353bf: mov    rdx,rbx
    0x21353c2: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x21353c7: lea    r15,[rsp+0x8]
    0x21353cc: mov    rdi,r15
    0x21353cf: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21353d4: mov    rbx,rax
    0x21353d7: mov    rdi,r15
    0x21353da: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21353df: cmp    rbx,rax
    0x21353e2: je     2135429
    0x21353e4: lea    r15,[rsp+0x8]
    0x21353e9: nop    DWORD PTR [rax+0x0]
    0x21353f0: mov    rdi,QWORD PTR [r14+0xa0]
    0x21353f7: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21353fc: mov    esi,DWORD PTR [rbx]
    0x21353fe: mov    rdi,rax
    0x2135401: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2135406: test   rax,rax
    0x2135409: je     2135418
    0x213540b: mov    esi,0xffffffff
    0x2135410: mov    rdi,rax
    0x2135413: call   1e67db0 <GameCore::Unit::Instance::SetAiController(unsigned int)@plt>
    0x2135418: add    rbx,0x4
    0x213541c: mov    rdi,r15
    0x213541f: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2135424: cmp    rbx,rax
    0x2135427: jne    21353f0
    0x2135429: lea    rdi,[rsp+0x8]
    0x213542e: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2135433: add    rsp,0x20
    0x2135437: pop    rbx
    0x2135438: pop    r14
    0x213543a: pop    r15
    0x213543c: ret
    0x213543d: jmp    213543f
    0x213543f: mov    rbx,rax
    0x2135442: lea    rdi,[rsp+0x8]
    0x2135447: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x213544c: mov    rdi,rbx
    0x213544f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2135390";
}
// XP2 pending 0x213a5d0
GameCore::PlotCoord GameCore::AI::Homeland::FindExplorationPoint(const GameCore::Unit::Instance * unit, uint moveFlags, const GameCore::Player::Instance & unitOwner, Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1, 0> > & forbiddenLocations, bool isFirstExploreMove, GameCore::Interfaces::ILogFile1 * log) {
    /* XP2 assembly
    0x213a5d0: push   rbp
    0x213a5d1: push   r15
    0x213a5d3: push   r14
    0x213a5d5: push   r13
    0x213a5d7: push   r12
    0x213a5d9: push   rbx
    0x213a5da: sub    rsp,0xd8
    0x213a5e1: mov    ebp,r9d
    0x213a5e4: mov    QWORD PTR [rsp+0x8],r8
    0x213a5e9: mov    r12,rcx
    0x213a5ec: mov    r14d,edx
    0x213a5ef: mov    rbx,rsi
    0x213a5f2: mov    r15,rdi
    0x213a5f5: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x213a5fa: mov    rdi,r12
    0x213a5fd: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x213a602: mov    QWORD PTR [rsp+0x20],rax
    0x213a607: lea    rdi,[rsp+0x88]
    0x213a60f: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x213a614: test   rbx,rbx
    0x213a617: je     213a6cb
    0x213a61d: mov    DWORD PTR [rsp+0x78],ebp
    0x213a621: lea    rbp,[rsp+0xb8]
    0x213a629: mov    rdi,rbp
    0x213a62c: call   1f8be20 <GameCore::AI::Planning::PlotsOnly::PlotsOnly()@plt>
    0x213a631: xor    edx,edx
    0x213a633: mov    ecx,0x1
    0x213a638: mov    rdi,rbp
    0x213a63b: mov    rsi,rbx
    0x213a63e: call   1f32e00 <GameCore::AI::Planning::PlotsOnly::Initialize(GameCore::Unit::Instance const*, bool, int)@plt>
    0x213a643: mov    rdi,rbx
    0x213a646: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x213a64b: lea    rsi,[rsp+0xb8]
    0x213a653: xor    edx,edx
    0x213a655: mov    ecx,0x1
    0x213a65a: mov    rdi,rax
    0x213a65d: mov    r8d,r14d
    0x213a660: call   1edf2f0 <void GameCore::Formation::Movement::BreadthFirstSearch<GameCore::AI::Planning::PlotsOnly>(GameCore::Formation::Instance const*, GameCore::AI::Planning::PlotsOnly&, bool, int, unsigned int)@plt>
    0x213a665: lea    rdi,[rsp+0x60]
    0x213a66a: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x213a66f: lea    rdi,[rsp+0x68]
    0x213a674: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x213a679: mov    QWORD PTR [rsp+0x18],rbx
    0x213a67e: mov    BYTE PTR [rsp+0x17],0x0
    0x213a683: lea    rdi,[rsp+0xb8]
    0x213a68b: call   1eee250 <GameCore::AI::Planning::PlotsOnly::begin()@plt>
    0x213a690: mov    r14,rax
    0x213a693: mov    QWORD PTR [rsp+0x38],r12
    0x213a698: mov    QWORD PTR [rsp+0x30],r15
    0x213a69d: lea    rdi,[rsp+0xb8]
    0x213a6a5: call   1ebcfc0 <GameCore::AI::Planning::PlotsOnly::end()@plt>
    0x213a6aa: mov    r12,rax
    0x213a6ad: cmp    r14,r12
    0x213a6b0: je     213a893
    0x213a6b6: xor    r15d,r15d
    0x213a6b9: mov    DWORD PTR [rsp+0x40],0x0
    0x213a6c1: mov    DWORD PTR [rsp+0x70],0x0
    0x213a6c9: jmp    213a730
    0x213a6cb: lea    rsi,[rsp+0x88]
    0x213a6d3: mov    rdi,r15
    0x213a6d6: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x213a6db: jmp    213ae8b
    0x213a6e0: cmp    ebp,r15d
    0x213a6e3: jle    213a6f5
    0x213a6e5: mov    rax,QWORD PTR [r14]
    0x213a6e8: mov    QWORD PTR [rsp+0x60],rax
    0x213a6ed: cmp    ebx,DWORD PTR [rsp+0x40]
    0x213a6f1: jle    213a6fe
    0x213a6f3: jmp    213a710
    0x213a6f5: mov    ebp,r15d
    0x213a6f8: cmp    ebx,DWORD PTR [rsp+0x40]
    0x213a6fc: jg     213a710
    0x213a6fe: lea    rdi,[rsp+0x68]
    0x213a703: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x213a708: test   al,al
    0x213a70a: jne    213a883
    0x213a710: mov    rax,QWORD PTR [r14]
    0x213a713: mov    QWORD PTR [rsp+0x68],rax
    0x213a718: mov    DWORD PTR [rsp+0x40],ebx
    0x213a71c: jmp    213a883
    0x213a721: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x213a730: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x213a735: mov    rcx,QWORD PTR [rax]
    0x213a738: mov    rdi,rax
    0x213a73b: mov    rsi,r14
    0x213a73e: call   QWORD PTR [rcx+0x78]
    0x213a741: mov    r13,rax
    0x213a744: test   r13,r13
    0x213a747: je     213a880
    0x213a74d: mov    rdi,r13
    0x213a750: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x213a755: mov    rdi,QWORD PTR [rsp+0x20]
    0x213a75a: mov    esi,eax
    0x213a75c: call   1e13e10 <GameCore::AI::InfluenceMap::GetInfluence(int) const@plt>
    0x213a761: test   eax,eax
    0x213a763: jg     213a880
    0x213a769: mov    rdi,QWORD PTR [rsp+0x8]
    0x213a76e: call   1e08160 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x213a773: mov    rbx,rax
    0x213a776: mov    rdi,QWORD PTR [rsp+0x8]
    0x213a77b: call   1edd650 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x213a780: mov    rbp,rax
    0x213a783: cmp    rbx,rbp
    0x213a786: je     213a7a8
    0x213a788: nop    DWORD PTR [rax+rax*1+0x0]
    0x213a790: mov    rdi,rbx
    0x213a793: mov    rsi,r14
    0x213a796: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x213a79b: test   al,al
    0x213a79d: jne    213a7a8
    0x213a79f: add    rbx,0x8
    0x213a7a3: cmp    rbp,rbx
    0x213a7a6: jne    213a790
    0x213a7a8: mov    rdi,QWORD PTR [rsp+0x8]
    0x213a7ad: call   1edd650 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x213a7b2: cmp    rbx,rax
    0x213a7b5: jne    213a880
    0x213a7bb: mov    rdi,QWORD PTR [rsp+0x18]
    0x213a7c0: mov    rsi,r13
    0x213a7c3: call   1eab1a0 <GameCore::AI::Homeland::IsValidExplorerEndTurnPlot(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*)@plt>
    0x213a7c8: test   al,al
    0x213a7ca: je     213a880
    0x213a7d0: mov    BYTE PTR [rsp+0x48],0x0
    0x213a7d5: mov    rdi,QWORD PTR [rsp+0x38]
    0x213a7da: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x213a7df: mov    ebx,eax
    0x213a7e1: mov    rdi,QWORD PTR [rsp+0x18]
    0x213a7e6: call   1fa5bb0 <GameCore::Unit::Instance::GetSightRange() const@plt>
    0x213a7eb: mov    rdi,r13
    0x213a7ee: mov    esi,ebx
    0x213a7f0: mov    edx,eax
    0x213a7f2: lea    rcx,[rsp+0x17]
    0x213a7f7: lea    r8,[rsp+0x48]
    0x213a7fc: call   1e090e0 <GameCore::AI::Homeland::ExpectedNumRevealedTiles(GameCore::Map::Plot::Instance const*, GameCore::PlayerTypes, int, bool&, bool&)@plt>
    0x213a801: mov    ebp,eax
    0x213a803: mov    rdi,QWORD PTR [rsp+0x38]
    0x213a808: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x213a80d: mov    ebx,eax
    0x213a80f: mov    rdi,QWORD PTR [rsp+0x18]
    0x213a814: call   1fa5bb0 <GameCore::Unit::Instance::GetSightRange() const@plt>
    0x213a819: mov    rdi,r13
    0x213a81c: mov    esi,ebx
    0x213a81e: mov    edx,eax
    0x213a820: call   1e6ed00 <GameCore::AI::Homeland::ExpectedNumUnseenTiles(GameCore::Map::Plot::Instance const*, GameCore::PlayerTypes, int)@plt>
    0x213a825: mov    ebx,eax
    0x213a827: cmp    BYTE PTR [rsp+0x17],0x0
    0x213a82c: je     213a840
    0x213a82e: mov    rdi,QWORD PTR [rsp+0x38]
    0x213a833: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x213a838: test   al,al
    0x213a83a: jne    213b415
    0x213a840: test   BYTE PTR [rsp+0x70],0x1
    0x213a845: jne    213a6e0
    0x213a84b: test   ebp,ebp
    0x213a84d: jle    213a6e0
    0x213a853: mov    al,BYTE PTR [rsp+0x48]
    0x213a857: test   al,al
    0x213a859: je     213a6e0
    0x213a85f: mov    rax,QWORD PTR [r14]
    0x213a862: mov    QWORD PTR [rsp+0x60],rax
    0x213a867: mov    al,0x1
    0x213a869: mov    DWORD PTR [rsp+0x70],eax
    0x213a86d: cmp    ebx,DWORD PTR [rsp+0x40]
    0x213a871: jle    213a6fe
    0x213a877: jmp    213a710
    0x213a87c: nop    DWORD PTR [rax+0x0]
    0x213a880: mov    ebp,r15d
    0x213a883: add    r14,0x8
    0x213a887: mov    r15d,ebp
    0x213a88a: cmp    r14,r12
    0x213a88d: jne    213a730
    0x213a893: mov    rdi,QWORD PTR [rsp+0x18]
    0x213a898: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x213a89d: mov    rdi,QWORD PTR [rsp+0x8]
    0x213a8a2: mov    rsi,rax
    0x213a8a5: call   1e8bc10 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlotCoord const&)@plt>
    0x213a8aa: mov    rbp,QWORD PTR [rsp+0x110]
    0x213a8b2: lea    rdi,[rsp+0x60]
    0x213a8b7: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x213a8bc: test   al,al
    0x213a8be: je     213a978
    0x213a8c4: test   rbp,rbp
    0x213a8c7: je     213a96e
    0x213a8cd: mov    rax,QWORD PTR [rbp+0x0]
    0x213a8d1: mov    rdi,rbp
    0x213a8d4: call   QWORD PTR [rax+0x38]
    0x213a8d7: test   al,al
    0x213a8d9: je     213a96e
    0x213a8df: mov    rax,QWORD PTR [rbp+0x0]
    0x213a8e3: mov    r13,QWORD PTR [rax+0x10]
    0x213a8e7: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x213a8ec: mov    rdi,rax
    0x213a8ef: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x213a8f4: mov    r14d,eax
    0x213a8f7: mov    rdi,QWORD PTR [rsp+0x38]
    0x213a8fc: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x213a901: mov    r15d,eax
    0x213a904: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x213a909: mov    rbx,rax
    0x213a90c: mov    rdi,QWORD PTR [rsp+0x18]
    0x213a911: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x213a916: mov    rdi,rbx
    0x213a919: mov    esi,eax
    0x213a91b: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x213a920: mov    rdi,rax
    0x213a923: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x213a928: mov    r12,rax
    0x213a92b: mov    rdi,QWORD PTR [rsp+0x18]
    0x213a930: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x213a935: mov    r10d,eax
    0x213a938: mov    ebx,DWORD PTR [rsp+0x60]
    0x213a93c: mov    rdi,rbp
    0x213a93f: mov    ebp,DWORD PTR [rsp+0x64]
    0x213a943: sub    rsp,0x8
    0x213a947: lea    rsi,[rip+0xcef9de]        # 2e2a32c <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x10c>
    0x213a94e: lea    r8,[rip+0xcefa88]        # 2e2a3dd <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x1bd>
    0x213a955: mov    eax,0x0
    0x213a95a: mov    edx,r14d
    0x213a95d: mov    ecx,r15d
    0x213a960: mov    r9,r12
    0x213a963: push   rbp
    0x213a964: push   rbx
    0x213a965: push   r10
    0x213a967: call   r13
    0x213a96a: add    rsp,0x20
    0x213a96e: lea    rsi,[rsp+0x60]
    0x213a973: jmp    213ae71
    0x213a978: cmp    BYTE PTR [rsp+0x78],0x0
    0x213a97d: je     213ae69
    0x213a983: mov    rdi,QWORD PTR [rsp+0x18]
    0x213a988: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x213a98d: mov    rdi,rax
    0x213a990: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x213a995: test   al,al
    0x213a997: je     213ae69
    0x213a99d: mov    r13,QWORD PTR [rsp+0x38]
    0x213a9a2: mov    rdi,r13
    0x213a9a5: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x213a9aa: mov    r14,rax
    0x213a9ad: mov    rbp,QWORD PTR [rsp+0x18]
    0x213a9b2: mov    rdi,rbp
    0x213a9b5: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x213a9ba: mov    rdi,rax
    0x213a9bd: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x213a9c2: mov    rbx,rax
    0x213a9c5: test   rbx,rbx
    0x213a9c8: je     213a9d4
    0x213a9ca: mov    rdi,rbx
    0x213a9cd: call   1f82030 <GameCore::Map::Region::Instance::GetID() const@plt>
    0x213a9d2: jmp    213a9d9
    0x213a9d4: mov    eax,0xffffffff
    0x213a9d9: mov    DWORD PTR [rsp+0x74],eax
    0x213a9dd: mov    rdi,r13
    0x213a9e0: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x213a9e5: mov    rdi,rax
    0x213a9e8: call   1f80380 <GameCore::AI::GrandStrategic::GetPrimaryRegions() const@plt>
    0x213a9ed: mov    r15,rax
    0x213a9f0: mov    rdi,r13
    0x213a9f3: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x213a9f8: mov    rdi,rax
    0x213a9fb: call   1eb5b70 <GameCore::AI::GrandStrategic::GetSecondaryRegions() const@plt>
    0x213aa00: mov    QWORD PTR [rsp+0x20],rax
    0x213aa05: mov    rdi,r13
    0x213aa08: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x213aa0d: mov    rdi,rax
    0x213aa10: call   1f555f0 <GameCore::AI::GrandStrategic::GetTertiaryRegions() const@plt>
    0x213aa15: mov    QWORD PTR [rsp+0x78],rax
    0x213aa1a: mov    rdi,rbp
    0x213aa1d: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x213aa22: mov    QWORD PTR [rsp+0x40],rax
    0x213aa27: test   rbx,rbx
    0x213aa2a: je     213ab09
    0x213aa30: mov    rdi,rbx
    0x213aa33: call   1f82030 <GameCore::Map::Region::Instance::GetID() const@plt>
    0x213aa38: mov    rdi,r14
    0x213aa3b: mov    esi,eax
    0x213aa3d: call   1f67df0 <GameCore::AI::Targets::GetRegionPercentRevealed(unsigned int) const@plt>
    0x213aa42: mov    rbp,QWORD PTR [rsp+0x110]
    0x213aa4a: movss  xmm1,DWORD PTR [rip+0xcc021a]        # 2dfac6c <_fini+0xc98>
    0x213aa52: ucomiss xmm1,xmm0
    0x213aa55: mov    r12,QWORD PTR [rsp+0x18]
    0x213aa5a: mov    r13,QWORD PTR [rsp+0x38]
    0x213aa5f: jbe    213abd9
    0x213aa65: lea    rdi,[rsp+0x48]
    0x213aa6a: lea    rdx,[rsp+0x74]
    0x213aa6f: mov    esi,0x1
    0x213aa74: call   1e8cc40 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(unsigned int, unsigned int const&)@plt>
    0x213aa79: mov    rdi,r12
    0x213aa7c: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x213aa81: lea    rsi,[rsp+0x48]
    0x213aa86: mov    rdi,rax
    0x213aa89: mov    rdx,QWORD PTR [rsp+0x18]
    0x213aa8e: call   1f99b30 <GameCore::AI::Homeland::GetClosestUnrevealedPlotInRegions(GameCore::PlotCoord const&, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::Unit::Instance const*)@plt>
    0x213aa93: mov    r14,rax
    0x213aa96: test   r14,r14
    0x213aa99: je     213ab04
    0x213aa9b: mov    rdi,QWORD PTR [rsp+0x8]
    0x213aaa0: call   1e08160 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x213aaa5: mov    rbx,rax
    0x213aaa8: mov    rdi,QWORD PTR [rsp+0x8]
    0x213aaad: call   1edd650 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x213aab2: mov    rbp,rax
    0x213aab5: lea    rdi,[rsp+0x28]
    0x213aaba: mov    rsi,r14
    0x213aabd: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213aac2: cmp    rbx,rbp
    0x213aac5: je     213aae4
    0x213aac7: lea    r13,[rsp+0x28]
    0x213aacc: mov    rdi,rbx
    0x213aacf: mov    rsi,r13
    0x213aad2: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x213aad7: test   al,al
    0x213aad9: jne    213aae4
    0x213aadb: add    rbx,0x8
    0x213aadf: cmp    rbp,rbx
    0x213aae2: jne    213aacc
    0x213aae4: mov    rdi,QWORD PTR [rsp+0x8]
    0x213aae9: call   1edd650 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x213aaee: cmp    rbx,rax
    0x213aaf1: mov    r13,QWORD PTR [rsp+0x38]
    0x213aaf6: je     213b2e9
    0x213aafc: mov    rbp,QWORD PTR [rsp+0x110]
    0x213ab04: jmp    213abca
    0x213ab09: lea    rdi,[rsp+0x48]
    0x213ab0e: lea    rdx,[rsp+0x74]
    0x213ab13: mov    esi,0x1
    0x213ab18: call   1e8cc40 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(unsigned int, unsigned int const&)@plt>
    0x213ab1d: mov    rdi,rbp
    0x213ab20: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x213ab25: mov    rbx,rax
    0x213ab28: mov    rbp,QWORD PTR [rsp+0x110]
    0x213ab30: mov    rdi,QWORD PTR [rsp+0x18]
    0x213ab35: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x213ab3a: mov    rdi,rax
    0x213ab3d: call   1f3a0b0 <GameCore::Map::Plot::Instance::GetArea() const@plt>
    0x213ab42: mov    rdi,rax
    0x213ab45: call   1f7c790 <GameCore::Map::Area::Instance::GetID() const@plt>
    0x213ab4a: mov    rdi,rbx
    0x213ab4d: mov    esi,eax
    0x213ab4f: mov    rdx,QWORD PTR [rsp+0x18]
    0x213ab54: call   1fa7b80 <GameCore::AI::Homeland::GetClosestUnrevealedPlotInArea(GameCore::PlotCoord const&, unsigned int, GameCore::Unit::Instance const*)@plt>
    0x213ab59: mov    r14,rax
    0x213ab5c: test   r14,r14
    0x213ab5f: je     213abca
    0x213ab61: mov    rdi,QWORD PTR [rsp+0x8]
    0x213ab66: call   1e08160 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x213ab6b: mov    rbx,rax
    0x213ab6e: mov    rdi,QWORD PTR [rsp+0x8]
    0x213ab73: call   1edd650 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x213ab78: mov    rbp,rax
    0x213ab7b: lea    rdi,[rsp+0x28]
    0x213ab80: mov    rsi,r14
    0x213ab83: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213ab88: cmp    rbx,rbp
    0x213ab8b: je     213abaa
    0x213ab8d: lea    r13,[rsp+0x28]
    0x213ab92: mov    rdi,rbx
    0x213ab95: mov    rsi,r13
    0x213ab98: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x213ab9d: test   al,al
    0x213ab9f: jne    213abaa
    0x213aba1: add    rbx,0x8
    0x213aba5: cmp    rbp,rbx
    0x213aba8: jne    213ab92
    0x213abaa: mov    rdi,QWORD PTR [rsp+0x8]
    0x213abaf: call   1edd650 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x213abb4: cmp    rbx,rax
    0x213abb7: mov    r13,QWORD PTR [rsp+0x38]
    0x213abbc: je     213b1cc
    0x213abc2: mov    rbp,QWORD PTR [rsp+0x110]
    0x213abca: lea    rdi,[rsp+0x48]
    0x213abcf: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x213abd4: mov    r12,QWORD PTR [rsp+0x18]
    0x213abd9: mov    rdi,r15
    0x213abdc: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x213abe1: test   eax,eax
    0x213abe3: je     213ac6b
    0x213abe9: mov    rdi,r12
    0x213abec: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x213abf1: mov    rdi,rax
    0x213abf4: mov    rsi,r15
    0x213abf7: mov    rdx,r12
    0x213abfa: call   1f99b30 <GameCore::AI::Homeland::GetClosestUnrevealedPlotInRegions(GameCore::PlotCoord const&, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::Unit::Instance const*)@plt>
    0x213abff: mov    r14,rax
    0x213ac02: test   r14,r14
    0x213ac05: je     213ac6b
    0x213ac07: mov    rdi,QWORD PTR [rsp+0x8]
    0x213ac0c: call   1e08160 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x213ac11: mov    rbx,rax
    0x213ac14: mov    rdi,QWORD PTR [rsp+0x8]
    0x213ac19: call   1edd650 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x213ac1e: mov    rbp,rax
    0x213ac21: lea    rdi,[rsp+0x48]
    0x213ac26: mov    rsi,r14
    0x213ac29: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213ac2e: cmp    rbx,rbp
    0x213ac31: je     213ac50
    0x213ac33: lea    r15,[rsp+0x48]
    0x213ac38: mov    rdi,rbx
    0x213ac3b: mov    rsi,r15
    0x213ac3e: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x213ac43: test   al,al
    0x213ac45: jne    213ac50
    0x213ac47: add    rbx,0x8
    0x213ac4b: cmp    rbp,rbx
    0x213ac4e: jne    213ac38
    0x213ac50: mov    rdi,QWORD PTR [rsp+0x8]
    0x213ac55: call   1edd650 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x213ac5a: cmp    rbx,rax
    0x213ac5d: je     213aea0
    0x213ac63: mov    rbp,QWORD PTR [rsp+0x110]
    0x213ac6b: mov    rdi,QWORD PTR [rsp+0x20]
    0x213ac70: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x213ac75: test   eax,eax
    0x213ac77: je     213ad01
    0x213ac7d: mov    rdi,r12
    0x213ac80: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x213ac85: mov    rdi,rax
    0x213ac88: mov    rsi,QWORD PTR [rsp+0x20]
    0x213ac8d: mov    rdx,r12
    0x213ac90: call   1f99b30 <GameCore::AI::Homeland::GetClosestUnrevealedPlotInRegions(GameCore::PlotCoord const&, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::Unit::Instance const*)@plt>
    0x213ac95: mov    r14,rax
    0x213ac98: test   r14,r14
    0x213ac9b: je     213ad01
    0x213ac9d: mov    rdi,QWORD PTR [rsp+0x8]
    0x213aca2: call   1e08160 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x213aca7: mov    rbx,rax
    0x213acaa: mov    rdi,QWORD PTR [rsp+0x8]
    0x213acaf: call   1edd650 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x213acb4: mov    rbp,rax
    0x213acb7: lea    rdi,[rsp+0x48]
    0x213acbc: mov    rsi,r14
    0x213acbf: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213acc4: cmp    rbx,rbp
    0x213acc7: je     213ace6
    0x213acc9: lea    r15,[rsp+0x48]
    0x213acce: mov    rdi,rbx
    0x213acd1: mov    rsi,r15
    0x213acd4: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x213acd9: test   al,al
    0x213acdb: jne    213ace6
    0x213acdd: add    rbx,0x8
    0x213ace1: cmp    rbp,rbx
    0x213ace4: jne    213acce
    0x213ace6: mov    rdi,QWORD PTR [rsp+0x8]
    0x213aceb: call   1edd650 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x213acf0: cmp    rbx,rax
    0x213acf3: je     213afad
    0x213acf9: mov    rbp,QWORD PTR [rsp+0x110]
    0x213ad01: mov    rdi,QWORD PTR [rsp+0x78]
    0x213ad06: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x213ad0b: test   eax,eax
    0x213ad0d: je     213ad97
    0x213ad13: mov    rdi,r12
    0x213ad16: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x213ad1b: mov    rdi,rax
    0x213ad1e: mov    rsi,QWORD PTR [rsp+0x78]
    0x213ad23: mov    rdx,r12
    0x213ad26: call   1f99b30 <GameCore::AI::Homeland::GetClosestUnrevealedPlotInRegions(GameCore::PlotCoord const&, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::Unit::Instance const*)@plt>
    0x213ad2b: mov    r14,rax
    0x213ad2e: test   r14,r14
    0x213ad31: je     213ad97
    0x213ad33: mov    rdi,QWORD PTR [rsp+0x8]
    0x213ad38: call   1e08160 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x213ad3d: mov    rbx,rax
    0x213ad40: mov    rdi,QWORD PTR [rsp+0x8]
    0x213ad45: call   1edd650 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x213ad4a: mov    rbp,rax
    0x213ad4d: lea    rdi,[rsp+0x48]
    0x213ad52: mov    rsi,r14
    0x213ad55: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213ad5a: cmp    rbx,rbp
    0x213ad5d: je     213ad7c
    0x213ad5f: lea    r15,[rsp+0x48]
    0x213ad64: mov    rdi,rbx
    0x213ad67: mov    rsi,r15
    0x213ad6a: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x213ad6f: test   al,al
    0x213ad71: jne    213ad7c
    0x213ad73: add    rbx,0x8
    0x213ad77: cmp    rbp,rbx
    0x213ad7a: jne    213ad64
    0x213ad7c: mov    rdi,QWORD PTR [rsp+0x8]
    0x213ad81: call   1edd650 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x213ad86: cmp    rbx,rax
    0x213ad89: je     213b0ba
    0x213ad8f: mov    rbp,QWORD PTR [rsp+0x110]
    0x213ad97: lea    rdi,[rsp+0x68]
    0x213ad9c: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x213ada1: test   al,al
    0x213ada3: je     213ae69
    0x213ada9: test   rbp,rbp
    0x213adac: je     213ae53
    0x213adb2: mov    rax,QWORD PTR [rbp+0x0]
    0x213adb6: mov    rdi,rbp
    0x213adb9: call   QWORD PTR [rax+0x38]
    0x213adbc: test   al,al
    0x213adbe: je     213ae53
    0x213adc4: mov    rax,QWORD PTR [rbp+0x0]
    0x213adc8: mov    r13,QWORD PTR [rax+0x10]
    0x213adcc: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x213add1: mov    rdi,rax
    0x213add4: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x213add9: mov    r14d,eax
    0x213addc: mov    rdi,QWORD PTR [rsp+0x38]
    0x213ade1: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x213ade6: mov    r15d,eax
    0x213ade9: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x213adee: mov    rbx,rax
    0x213adf1: mov    rdi,QWORD PTR [rsp+0x18]
    0x213adf6: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x213adfb: mov    rdi,rbx
    0x213adfe: mov    esi,eax
    0x213ae00: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x213ae05: mov    rdi,rax
    0x213ae08: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x213ae0d: mov    r12,rax
    0x213ae10: mov    rdi,QWORD PTR [rsp+0x18]
    0x213ae15: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x213ae1a: mov    r10d,eax
    0x213ae1d: mov    ebx,DWORD PTR [rsp+0x68]
    0x213ae21: mov    rdi,rbp
    0x213ae24: mov    ebp,DWORD PTR [rsp+0x6c]
    0x213ae28: sub    rsp,0x8
    0x213ae2c: lea    rsi,[rip+0xcef4f9]        # 2e2a32c <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x10c>
    0x213ae33: lea    r8,[rip+0xcef632]        # 2e2a46c <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x24c>
    0x213ae3a: mov    eax,0x0
    0x213ae3f: mov    edx,r14d
    0x213ae42: mov    ecx,r15d
    0x213ae45: mov    r9,r12
    0x213ae48: push   rbp
    0x213ae49: push   rbx
    0x213ae4a: push   r10
    0x213ae4c: call   r13
    0x213ae4f: add    rsp,0x20
    0x213ae53: lea    rsi,[rsp+0x68]
    0x213ae58: mov    rdi,QWORD PTR [rsp+0x30]
    0x213ae5d: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x213ae62: mov    r15,QWORD PTR [rsp+0x30]
    0x213ae67: jmp    213ae7e
    0x213ae69: lea    rsi,[rsp+0x88]
    0x213ae71: mov    r15,QWORD PTR [rsp+0x30]
    0x213ae76: mov    rdi,r15
    0x213ae79: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x213ae7e: lea    rdi,[rsp+0xb8]
    0x213ae86: call   1e8a760 <GameCore::AI::Planning::PlotsOnly::~PlotsOnly()@plt>
    0x213ae8b: mov    rax,r15
    0x213ae8e: add    rsp,0xd8
    0x213ae95: pop    rbx
    0x213ae96: pop    r12
    0x213ae98: pop    r13
    0x213ae9a: pop    r14
    0x213ae9c: pop    r15
    0x213ae9e: pop    rbp
    0x213ae9f: ret
    0x213aea0: lea    rdi,[rsp+0xa0]
    0x213aea8: mov    rsi,r14
    0x213aeab: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213aeb0: lea    rsi,[rsp+0xa0]
    0x213aeb8: xor    edx,edx
    0x213aeba: mov    rdi,QWORD PTR [rsp+0x40]
    0x213aebf: call   1f23110 <GameCore::Formation::Movement::TestMoveTo(GameCore::Formation::Instance const*, GameCore::PlotCoord, unsigned int)@plt>
    0x213aec4: test   eax,eax
    0x213aec6: mov    rbp,QWORD PTR [rsp+0x110]
    0x213aece: je     213ac6b
    0x213aed4: test   rbp,rbp
    0x213aed7: je     213af9b
    0x213aedd: mov    rax,QWORD PTR [rbp+0x0]
    0x213aee1: mov    rdi,rbp
    0x213aee4: call   QWORD PTR [rax+0x38]
    0x213aee7: test   al,al
    0x213aee9: je     213af9b
    0x213aeef: mov    rax,QWORD PTR [rbp+0x0]
    0x213aef3: mov    r15,QWORD PTR [rax+0x10]
    0x213aef7: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x213aefc: mov    rdi,rax
    0x213aeff: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x213af04: mov    DWORD PTR [rsp+0x8],eax
    0x213af08: mov    rdi,r13
    0x213af0b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x213af10: mov    DWORD PTR [rsp+0x20],eax
    0x213af14: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x213af19: mov    rbx,rax
    0x213af1c: mov    rdi,r12
    0x213af1f: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x213af24: mov    rdi,rbx
    0x213af27: mov    esi,eax
    0x213af29: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x213af2e: mov    rdi,rax
    0x213af31: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x213af36: mov    r13,rax
    0x213af39: mov    rdi,r12
    0x213af3c: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x213af41: mov    r12d,eax
    0x213af44: lea    rdi,[rsp+0x48]
    0x213af49: mov    rsi,r14
    0x213af4c: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213af51: mov    ebp,DWORD PTR [rsp+0x48]
    0x213af55: lea    rdi,[rsp+0x28]
    0x213af5a: mov    rsi,r14
    0x213af5d: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213af62: mov    ebx,DWORD PTR [rsp+0x2c]
    0x213af66: sub    rsp,0x8
    0x213af6a: lea    rsi,[rip+0xcef3bb]        # 2e2a32c <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x10c>
    0x213af71: lea    r8,[rip+0xcef49d]        # 2e2a415 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x1f5>
    0x213af78: mov    eax,0x0
    0x213af7d: mov    rdi,QWORD PTR [rsp+0x118]
    0x213af85: mov    edx,DWORD PTR [rsp+0x10]
    0x213af89: mov    ecx,DWORD PTR [rsp+0x28]
    0x213af8d: mov    r9,r13
    0x213af90: push   rbx
    0x213af91: push   rbp
    0x213af92: push   r12
    0x213af94: call   r15
    0x213af97: add    rsp,0x20
    0x213af9b: mov    rdi,QWORD PTR [rsp+0x30]
    0x213afa0: mov    rsi,r14
    0x213afa3: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213afa8: jmp    213b1c2
    0x213afad: lea    rdi,[rsp+0x98]
    0x213afb5: mov    rsi,r14
    0x213afb8: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213afbd: lea    rsi,[rsp+0x98]
    0x213afc5: xor    edx,edx
    0x213afc7: mov    rdi,QWORD PTR [rsp+0x40]
    0x213afcc: call   1f23110 <GameCore::Formation::Movement::TestMoveTo(GameCore::Formation::Instance const*, GameCore::PlotCoord, unsigned int)@plt>
    0x213afd1: test   eax,eax
    0x213afd3: mov    rbp,QWORD PTR [rsp+0x110]
    0x213afdb: je     213ad01
    0x213afe1: test   rbp,rbp
    0x213afe4: je     213b0a8
    0x213afea: mov    rax,QWORD PTR [rbp+0x0]
    0x213afee: mov    rdi,rbp
    0x213aff1: call   QWORD PTR [rax+0x38]
    0x213aff4: test   al,al
    0x213aff6: je     213b0a8
    0x213affc: mov    rax,QWORD PTR [rbp+0x0]
    0x213b000: mov    r15,QWORD PTR [rax+0x10]
    0x213b004: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x213b009: mov    rdi,rax
    0x213b00c: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x213b011: mov    DWORD PTR [rsp+0x8],eax
    0x213b015: mov    rdi,r13
    0x213b018: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x213b01d: mov    DWORD PTR [rsp+0x20],eax
    0x213b021: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x213b026: mov    rbx,rax
    0x213b029: mov    rdi,r12
    0x213b02c: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x213b031: mov    rdi,rbx
    0x213b034: mov    esi,eax
    0x213b036: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x213b03b: mov    rdi,rax
    0x213b03e: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x213b043: mov    r13,rax
    0x213b046: mov    rdi,r12
    0x213b049: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x213b04e: mov    r12d,eax
    0x213b051: lea    rdi,[rsp+0x48]
    0x213b056: mov    rsi,r14
    0x213b059: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213b05e: mov    ebp,DWORD PTR [rsp+0x48]
    0x213b062: lea    rdi,[rsp+0x28]
    0x213b067: mov    rsi,r14
    0x213b06a: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213b06f: mov    ebx,DWORD PTR [rsp+0x2c]
    0x213b073: sub    rsp,0x8
    0x213b077: lea    rsi,[rip+0xcef2ae]        # 2e2a32c <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x10c>
    0x213b07e: lea    r8,[rip+0xcef3ac]        # 2e2a431 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x211>
    0x213b085: mov    eax,0x0
    0x213b08a: mov    rdi,QWORD PTR [rsp+0x118]
    0x213b092: mov    edx,DWORD PTR [rsp+0x10]
    0x213b096: mov    ecx,DWORD PTR [rsp+0x28]
    0x213b09a: mov    r9,r13
    0x213b09d: push   rbx
    0x213b09e: push   rbp
    0x213b09f: push   r12
    0x213b0a1: call   r15
    0x213b0a4: add    rsp,0x20
    0x213b0a8: mov    rdi,QWORD PTR [rsp+0x30]
    0x213b0ad: mov    rsi,r14
    0x213b0b0: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213b0b5: jmp    213b1c2
    0x213b0ba: lea    rdi,[rsp+0x90]
    0x213b0c2: mov    rsi,r14
    0x213b0c5: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213b0ca: lea    rsi,[rsp+0x90]
    0x213b0d2: xor    edx,edx
    0x213b0d4: mov    rdi,QWORD PTR [rsp+0x40]
    0x213b0d9: call   1f23110 <GameCore::Formation::Movement::TestMoveTo(GameCore::Formation::Instance const*, GameCore::PlotCoord, unsigned int)@plt>
    0x213b0de: test   eax,eax
    0x213b0e0: mov    rbp,QWORD PTR [rsp+0x110]
    0x213b0e8: je     213ad97
    0x213b0ee: test   rbp,rbp
    0x213b0f1: je     213b1b5
    0x213b0f7: mov    rax,QWORD PTR [rbp+0x0]
    0x213b0fb: mov    rdi,rbp
    0x213b0fe: call   QWORD PTR [rax+0x38]
    0x213b101: test   al,al
    0x213b103: je     213b1b5
    0x213b109: mov    rax,QWORD PTR [rbp+0x0]
    0x213b10d: mov    r15,QWORD PTR [rax+0x10]
    0x213b111: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x213b116: mov    rdi,rax
    0x213b119: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x213b11e: mov    DWORD PTR [rsp+0x8],eax
    0x213b122: mov    rdi,r13
    0x213b125: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x213b12a: mov    DWORD PTR [rsp+0x20],eax
    0x213b12e: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x213b133: mov    rbx,rax
    0x213b136: mov    rdi,r12
    0x213b139: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x213b13e: mov    rdi,rbx
    0x213b141: mov    esi,eax
    0x213b143: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x213b148: mov    rdi,rax
    0x213b14b: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x213b150: mov    r13,rax
    0x213b153: mov    rdi,r12
    0x213b156: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x213b15b: mov    r12d,eax
    0x213b15e: lea    rdi,[rsp+0x48]
    0x213b163: mov    rsi,r14
    0x213b166: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213b16b: mov    ebp,DWORD PTR [rsp+0x48]
    0x213b16f: lea    rdi,[rsp+0x28]
    0x213b174: mov    rsi,r14
    0x213b177: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213b17c: mov    ebx,DWORD PTR [rsp+0x2c]
    0x213b180: sub    rsp,0x8
    0x213b184: lea    rsi,[rip+0xcef1a1]        # 2e2a32c <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x10c>
    0x213b18b: lea    r8,[rip+0xcef2bd]        # 2e2a44f <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x22f>
    0x213b192: mov    eax,0x0
    0x213b197: mov    rdi,QWORD PTR [rsp+0x118]
    0x213b19f: mov    edx,DWORD PTR [rsp+0x10]
    0x213b1a3: mov    ecx,DWORD PTR [rsp+0x28]
    0x213b1a7: mov    r9,r13
    0x213b1aa: push   rbx
    0x213b1ab: push   rbp
    0x213b1ac: push   r12
    0x213b1ae: call   r15
    0x213b1b1: add    rsp,0x20
    0x213b1b5: mov    rdi,QWORD PTR [rsp+0x30]
    0x213b1ba: mov    rsi,r14
    0x213b1bd: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213b1c2: mov    r15,QWORD PTR [rsp+0x30]
    0x213b1c7: jmp    213ae7e
    0x213b1cc: lea    rdi,[rsp+0xa8]
    0x213b1d4: mov    rsi,r14
    0x213b1d7: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213b1dc: lea    rsi,[rsp+0xa8]
    0x213b1e4: xor    edx,edx
    0x213b1e6: mov    rdi,QWORD PTR [rsp+0x40]
    0x213b1eb: call   1f23110 <GameCore::Formation::Movement::TestMoveTo(GameCore::Formation::Instance const*, GameCore::PlotCoord, unsigned int)@plt>
    0x213b1f0: test   eax,eax
    0x213b1f2: mov    rbp,QWORD PTR [rsp+0x110]
    0x213b1fa: je     213abca
    0x213b200: test   rbp,rbp
    0x213b203: je     213b2d7
    0x213b209: mov    rax,QWORD PTR [rbp+0x0]
    0x213b20d: mov    rdi,rbp
    0x213b210: call   QWORD PTR [rax+0x38]
    0x213b213: test   al,al
    0x213b215: je     213b2d7
    0x213b21b: mov    rax,QWORD PTR [rbp+0x0]
    0x213b21f: mov    r15,QWORD PTR [rax+0x10]
    0x213b223: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x213b228: mov    rdi,rax
    0x213b22b: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x213b230: mov    ebp,eax
    0x213b232: mov    rdi,r13
    0x213b235: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x213b23a: mov    DWORD PTR [rsp+0x8],eax
    0x213b23e: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x213b243: mov    rbx,rax
    0x213b246: mov    rdi,QWORD PTR [rsp+0x18]
    0x213b24b: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x213b250: mov    rdi,rbx
    0x213b253: mov    esi,eax
    0x213b255: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x213b25a: mov    rdi,rax
    0x213b25d: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x213b262: mov    r12,rax
    0x213b265: mov    r13d,ebp
    0x213b268: mov    QWORD PTR [rsp+0x20],r15
    0x213b26d: mov    rdi,QWORD PTR [rsp+0x18]
    0x213b272: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x213b277: mov    ebp,eax
    0x213b279: lea    rdi,[rsp+0x28]
    0x213b27e: mov    rsi,r14
    0x213b281: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213b286: mov    r15d,DWORD PTR [rsp+0x28]
    0x213b28b: lea    rdi,[rsp+0x80]
    0x213b293: mov    rsi,r14
    0x213b296: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213b29b: mov    ebx,DWORD PTR [rsp+0x84]
    0x213b2a2: sub    rsp,0x8
    0x213b2a6: lea    rsi,[rip+0xcef07f]        # 2e2a32c <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x10c>
    0x213b2ad: lea    r8,[rip+0xcef14c]        # 2e2a400 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x1e0>
    0x213b2b4: mov    eax,0x0
    0x213b2b9: mov    rdi,QWORD PTR [rsp+0x118]
    0x213b2c1: mov    edx,r13d
    0x213b2c4: mov    ecx,DWORD PTR [rsp+0x10]
    0x213b2c8: mov    r9,r12
    0x213b2cb: push   rbx
    0x213b2cc: push   r15
    0x213b2ce: push   rbp
    0x213b2cf: call   QWORD PTR [rsp+0x40]
    0x213b2d3: add    rsp,0x20
    0x213b2d7: mov    rdi,QWORD PTR [rsp+0x30]
    0x213b2dc: mov    rsi,r14
    0x213b2df: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213b2e4: jmp    213b401
    0x213b2e9: lea    rdi,[rsp+0xb0]
    0x213b2f1: mov    rsi,r14
    0x213b2f4: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213b2f9: lea    rsi,[rsp+0xb0]
    0x213b301: xor    edx,edx
    0x213b303: mov    rdi,QWORD PTR [rsp+0x40]
    0x213b308: call   1f23110 <GameCore::Formation::Movement::TestMoveTo(GameCore::Formation::Instance const*, GameCore::PlotCoord, unsigned int)@plt>
    0x213b30d: test   eax,eax
    0x213b30f: mov    rbp,QWORD PTR [rsp+0x110]
    0x213b317: je     213ab04
    0x213b31d: test   rbp,rbp
    0x213b320: je     213b3f4
    0x213b326: mov    rax,QWORD PTR [rbp+0x0]
    0x213b32a: mov    rdi,rbp
    0x213b32d: call   QWORD PTR [rax+0x38]
    0x213b330: test   al,al
    0x213b332: je     213b3f4
    0x213b338: mov    rax,QWORD PTR [rbp+0x0]
    0x213b33c: mov    r15,QWORD PTR [rax+0x10]
    0x213b340: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x213b345: mov    rdi,rax
    0x213b348: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x213b34d: mov    ebp,eax
    0x213b34f: mov    rdi,r13
    0x213b352: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x213b357: mov    DWORD PTR [rsp+0x8],eax
    0x213b35b: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x213b360: mov    rbx,rax
    0x213b363: mov    rdi,QWORD PTR [rsp+0x18]
    0x213b368: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x213b36d: mov    rdi,rbx
    0x213b370: mov    esi,eax
    0x213b372: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x213b377: mov    rdi,rax
    0x213b37a: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x213b37f: mov    r12,rax
    0x213b382: mov    r13d,ebp
    0x213b385: mov    QWORD PTR [rsp+0x20],r15
    0x213b38a: mov    rdi,QWORD PTR [rsp+0x18]
    0x213b38f: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x213b394: mov    ebp,eax
    0x213b396: lea    rdi,[rsp+0x28]
    0x213b39b: mov    rsi,r14
    0x213b39e: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213b3a3: mov    r15d,DWORD PTR [rsp+0x28]
    0x213b3a8: lea    rdi,[rsp+0x80]
    0x213b3b0: mov    rsi,r14
    0x213b3b3: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213b3b8: mov    ebx,DWORD PTR [rsp+0x84]
    0x213b3bf: sub    rsp,0x8
    0x213b3c3: lea    rsi,[rip+0xceef62]        # 2e2a32c <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x10c>
    0x213b3ca: lea    r8,[rip+0xcef018]        # 2e2a3e9 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x1c9>
    0x213b3d1: mov    eax,0x0
    0x213b3d6: mov    rdi,QWORD PTR [rsp+0x118]
    0x213b3de: mov    edx,r13d
    0x213b3e1: mov    ecx,DWORD PTR [rsp+0x10]
    0x213b3e5: mov    r9,r12
    0x213b3e8: push   rbx
    0x213b3e9: push   r15
    0x213b3eb: push   rbp
    0x213b3ec: call   QWORD PTR [rsp+0x40]
    0x213b3f0: add    rsp,0x20
    0x213b3f4: mov    rdi,QWORD PTR [rsp+0x30]
    0x213b3f9: mov    rsi,r14
    0x213b3fc: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213b401: lea    rdi,[rsp+0x48]
    0x213b406: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x213b40b: mov    r15,QWORD PTR [rsp+0x30]
    0x213b410: jmp    213ae7e
    0x213b415: mov    rax,QWORD PTR [r14]
    0x213b418: mov    QWORD PTR [rsp+0x60],rax
    0x213b41d: jmp    213a893
    0x213b422: jmp    213b444
    0x213b424: jmp    213b44f
    0x213b426: jmp    213b474
    0x213b428: jmp    213b474
    0x213b42a: jmp    213b474
    0x213b42c: jmp    213b444
    0x213b42e: jmp    213b44f
    0x213b430: jmp    213b474
    0x213b432: jmp    213b474
    0x213b434: jmp    213b474
    0x213b436: jmp    213b474
    0x213b438: jmp    213b444
    0x213b43a: jmp    213b474
    0x213b43c: jmp    213b44f
    0x213b43e: jmp    213b474
    0x213b440: jmp    213b474
    0x213b442: jmp    213b474
    0x213b444: mov    rbx,rax
    0x213b447: jmp    213b452
    0x213b449: jmp    213b474
    0x213b44b: jmp    213b474
    0x213b44d: jmp    213b474
    0x213b44f: mov    rbx,rax
    0x213b452: lea    rdi,[rsp+0x48]
    0x213b457: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x213b45c: jmp    213b477
    0x213b45e: jmp    213b474
    0x213b460: jmp    213b474
    0x213b462: jmp    213b474
    0x213b464: jmp    213b474
    0x213b466: jmp    213b474
    0x213b468: jmp    213b474
    0x213b46a: jmp    213b474
    0x213b46c: jmp    213b474
    0x213b46e: jmp    213b474
    0x213b470: jmp    213b474
    0x213b472: jmp    213b474
    0x213b474: mov    rbx,rax
    0x213b477: lea    rdi,[rsp+0xb8]
    0x213b47f: call   1e8a760 <GameCore::AI::Planning::PlotsOnly::~PlotsOnly()@plt>
    0x213b484: mov    rdi,rbx
    0x213b487: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x213a5d0";
}
// XP2 pending 0x21351c0
void GameCore::AI::Homeland::InitArchive() {
    /* XP2 assembly
    0x21351c0: push   r14
    0x21351c2: push   rbx
    0x21351c3: push   rax
    0x21351c4: mov    rbx,rdi
    0x21351c7: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21351ce: call   1f76070 <GameCore::Player::Instance::IsParticipant() const@plt>
    0x21351d3: test   al,al
    0x21351d5: je     2135212
    0x21351d7: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21351de: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21351e3: mov    r14,rsp
    0x21351e6: xor    edx,edx
    0x21351e8: mov    ecx,0x36
    0x21351ed: mov    rdi,r14
    0x21351f0: mov    esi,eax
    0x21351f2: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x21351f7: mov    rdi,r14
    0x21351fa: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x21351ff: mov    rdi,rbx
    0x2135202: mov    rsi,rax
    0x2135205: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x213520a: add    rsp,0x8
    0x213520e: pop    rbx
    0x213520f: pop    r14
    0x2135211: ret
    0x2135212: mov    esi,0xffffffff
    0x2135217: mov    rdi,rbx
    0x213521a: add    rsp,0x8
    0x213521e: pop    rbx
    0x213521f: pop    r14
    0x2135221: jmp    1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x21351c0";
}
// XP2 pending 0x2134910
void GameCore::AI::Homeland::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2134910: push   r15
    0x2134912: push   r14
    0x2134914: push   rbx
    0x2134915: sub    rsp,0xb0
    0x213491c: mov    rbx,rsi
    0x213491f: mov    r14,rdi
    0x2134922: lea    rsi,[rsp+0x1c]
    0x2134927: mov    rdi,rbx
    0x213492a: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x213492f: lea    rsi,[rsp+0x18]
    0x2134934: mov    rdi,rbx
    0x2134937: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x213493c: mov    edi,DWORD PTR [rsp+0x18]
    0x2134940: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2134945: mov    QWORD PTR [r14+0xa0],rax
    0x213494c: lea    r15,[r14+0xa8]
    0x2134953: mov    rdi,rbx
    0x2134956: mov    rsi,r15
    0x2134959: call   1e61340 <Serialization::IStream& operator>><unsigned int, GameCore::AI::Homeland>(Serialization::IStream&, FAutoVariable<unsigned int, GameCore::AI::Homeland>&)@plt>
    0x213495e: lea    rdi,[r14+0xe8]
    0x2134965: call   1ec3cd0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Homeland>::edit()@plt>
    0x213496a: mov    rdi,rbx
    0x213496d: mov    rsi,rax
    0x2134970: call   1fb0a10 <void Serialization::EnumFromStream<GameCore::AI::Control::ControlPriority>(Serialization::IStream&, GameCore::AI::Control::ControlPriority&)@plt>
    0x2134975: lea    rsi,[r14+0x160]
    0x213497c: mov    rdi,rbx
    0x213497f: call   1e7e700 <Serialization::IStream& operator>><GameCore::AI::MoveList, GameCore::AI::Homeland>(Serialization::IStream&, FAutoVariable<GameCore::AI::MoveList, GameCore::AI::Homeland>&)@plt>
    0x2134984: lea    rsi,[rip+0xcf5ce5]        # 2e2a670 <GameCore::INVALID_ID>
    0x213498b: mov    rdi,r15
    0x213498e: call   1f7d340 <FAutoVariable<unsigned int, GameCore::AI::Homeland>::operator!=(unsigned int const&) const@plt>
    0x2134993: test   al,al
    0x2134995: je     21349c8
    0x2134997: mov    rdi,QWORD PTR [r14+0xa0]
    0x213499e: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x21349a3: mov    esi,DWORD PTR [r14+0xb8]
    0x21349aa: mov    rdi,rax
    0x21349ad: call   1e870d0 <GameCore::AI::Control::Manager::Find(unsigned int)@plt>
    0x21349b2: mov    esi,DWORD PTR [r14+0xb8]
    0x21349b9: lea    rdx,[r14+0xc0]
    0x21349c0: mov    rdi,rax
    0x21349c3: call   1e8be50 <GameCore::AI::Control::Instance::Initialize(unsigned int, GameCore::AI::Control::Callbacks*)@plt>
    0x21349c8: mov    rdi,QWORD PTR [r14+0xa0]
    0x21349cf: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21349d4: lea    rbx,[rax+0x1f8]
    0x21349db: mov    rdx,QWORD PTR [rip+0x19e063e]        # 3b15020 <GameCore::AI::Homeland::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x19dfdf0>
    0x21349e2: lea    r15,[rsp+0x80]
    0x21349ea: xor    ecx,ecx
    0x21349ec: mov    rdi,r15
    0x21349ef: mov    rsi,r14
    0x21349f2: call   1e60a70 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Homeland, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Homeland*, void (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x21349f7: lea    rdi,[rsp+0x8]
    0x21349fc: mov    rsi,rbx
    0x21349ff: mov    rdx,r15
    0x2134a02: call   1e24950 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>)@plt>
    0x2134a07: lea    rdi,[r14+0x100]
    0x2134a0e: lea    rsi,[rsp+0x8]
    0x2134a13: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2134a18: lea    rdi,[rsp+0x8]
    0x2134a1d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2134a22: lea    rdi,[rsp+0x80]
    0x2134a2a: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x2134a2f: mov    rdi,QWORD PTR [r14+0xa0]
    0x2134a36: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2134a3b: lea    rbx,[rax+0x210]
    0x2134a42: mov    rdx,QWORD PTR [rip+0x19e28bf]        # 3b17308 <GameCore::AI::Homeland::DoTurn(GameCore::AI::Control::ControlPriority)+0x19e1fd8>
    0x2134a49: lea    r15,[rsp+0x50]
    0x2134a4e: xor    ecx,ecx
    0x2134a50: mov    rdi,r15
    0x2134a53: mov    rsi,r14
    0x2134a56: call   1e9be70 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Homeland, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::Homeland*, bool (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x2134a5b: lea    rdi,[rsp+0x8]
    0x2134a60: mov    rsi,rbx
    0x2134a63: mov    rdx,r15
    0x2134a66: call   1e335a0 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::Subscribe(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>)@plt>
    0x2134a6b: lea    rdi,[r14+0x110]
    0x2134a72: lea    rsi,[rsp+0x8]
    0x2134a77: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2134a7c: lea    rdi,[rsp+0x8]
    0x2134a81: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2134a86: lea    rdi,[rsp+0x50]
    0x2134a8b: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2134a90: mov    rdi,QWORD PTR [r14+0xa0]
    0x2134a97: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2134a9c: lea    rbx,[rax+0x240]
    0x2134aa3: mov    rdx,QWORD PTR [rip+0x19ea776]        # 3b1f220 <GameCore::AI::Homeland::DoTurnEnd(GameCore::AI::Control::ControlPriority)+0x19e9e90>
    0x2134aaa: lea    r15,[rsp+0x20]
    0x2134aaf: xor    ecx,ecx
    0x2134ab1: mov    rdi,r15
    0x2134ab4: mov    rsi,r14
    0x2134ab7: call   1f1c9a0 <std::__1::function<void (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Homeland, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Homeland*, void (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x2134abc: lea    rdi,[rsp+0x8]
    0x2134ac1: mov    rsi,rbx
    0x2134ac4: mov    rdx,r15
    0x2134ac7: call   1e65d60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::AI::Control::ControlPriority)>)@plt>
    0x2134acc: lea    rdi,[r14+0x120]
    0x2134ad3: lea    rsi,[rsp+0x8]
    0x2134ad8: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2134add: lea    rdi,[rsp+0x8]
    0x2134ae2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2134ae7: lea    rdi,[rsp+0x20]
    0x2134aec: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2134af1: mov    rdi,r14
    0x2134af4: call   1e011e0 <GameCore::AI::Homeland::InitArchive()@plt>
    0x2134af9: add    rsp,0xb0
    0x2134b00: pop    rbx
    0x2134b01: pop    r14
    0x2134b03: pop    r15
    0x2134b05: ret
    0x2134b06: mov    rbx,rax
    0x2134b09: lea    rdi,[rsp+0x8]
    0x2134b0e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2134b13: jmp    2134b18
    0x2134b15: mov    rbx,rax
    0x2134b18: lea    rdi,[rsp+0x20]
    0x2134b1d: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2134b22: mov    rdi,rbx
    0x2134b25: call   1f76d40 <_Unwind_Resume@plt>
    0x2134b2a: mov    rbx,rax
    0x2134b2d: lea    rdi,[rsp+0x8]
    0x2134b32: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2134b37: jmp    2134b3c
    0x2134b39: mov    rbx,rax
    0x2134b3c: lea    rdi,[rsp+0x50]
    0x2134b41: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2134b46: mov    rdi,rbx
    0x2134b49: call   1f76d40 <_Unwind_Resume@plt>
    0x2134b4e: mov    rbx,rax
    0x2134b51: lea    rdi,[rsp+0x8]
    0x2134b56: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2134b5b: jmp    2134b60
    0x2134b5d: mov    rbx,rax
    0x2134b60: lea    rdi,[rsp+0x80]
    0x2134b68: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x2134b6d: mov    rdi,rbx
    0x2134b70: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2134910";
}
// XP2 pending 0x2134880
void GameCore::AI::Homeland::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x2134880: push   r14
    0x2134882: push   rbx
    0x2134883: push   rax
    0x2134884: mov    rbx,rsi
    0x2134887: mov    r14,rdi
    0x213488a: mov    DWORD PTR [rsp+0x4],0x1
    0x2134892: lea    rsi,[rsp+0x4]
    0x2134897: mov    rdi,rbx
    0x213489a: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x213489f: mov    rdi,QWORD PTR [r14+0xa0]
    0x21348a6: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21348ab: mov    DWORD PTR [rsp],eax
    0x21348ae: mov    rsi,rsp
    0x21348b1: mov    rdi,rbx
    0x21348b4: call   1e8d360 <Serialization::operator<<(Serialization::OStream&, GameCore::PlayerTypes const&)@plt>
    0x21348b9: lea    rsi,[r14+0xa8]
    0x21348c0: mov    rdi,rbx
    0x21348c3: call   1e742a0 <Serialization::OStream& operator<< <unsigned int, GameCore::AI::Homeland>(Serialization::OStream&, FAutoVariable<unsigned int, GameCore::AI::Homeland> const&)@plt>
    0x21348c8: lea    rsi,[r14+0xf8]
    0x21348cf: mov    rdi,rbx
    0x21348d2: call   1e0db50 <void Serialization::EnumToStream<GameCore::AI::Control::ControlPriority>(Serialization::OStream&, GameCore::AI::Control::ControlPriority const&)@plt>
    0x21348d7: lea    rsi,[r14+0x160]
    0x21348de: mov    rdi,rbx
    0x21348e1: call   1e8e510 <Serialization::OStream& operator<< <GameCore::AI::MoveList, GameCore::AI::Homeland>(Serialization::OStream&, FAutoVariable<GameCore::AI::MoveList, GameCore::AI::Homeland> const&)@plt>
    0x21348e6: add    rsp,0x8
    0x21348ea: pop    rbx
    0x21348eb: pop    r14
    0x21348ed: ret
    */
    throw "TODO: reconstruct 0x2134880";
}
// XP2 pending 0x21355c0
void GameCore::AI::Homeland::RecruitUnits() {
    /* XP2 assembly
    0x21355c0: push   r15
    0x21355c2: push   r14
    0x21355c4: push   rbx
    0x21355c5: sub    rsp,0x10
    0x21355c9: mov    rbx,rdi
    0x21355cc: lea    r14,[rbx+0x130]
    0x21355d3: mov    rdi,r14
    0x21355d6: call   1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x21355db: lea    r15,[rsp+0x8]
    0x21355e0: mov    rdi,r15
    0x21355e3: call   1f434d0 <GameCore::AI::HomelandAiRecruiter::HomelandAiRecruiter()@plt>
    0x21355e8: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21355ef: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x21355f4: mov    edx,DWORD PTR [rbx+0xb8]
    0x21355fa: mov    esi,0x3
    0x21355ff: xor    r8d,r8d
    0x2135602: xor    r9d,r9d
    0x2135605: mov    rdi,rax
    0x2135608: mov    rcx,r15
    0x213560b: call   1e4f5a0 <GameCore::AI::Control::Manager::RecruitUnits(GameCore::AI::Control::ControlPriority, unsigned int, GameCore::AI::Control::UnitEvaluator*, int, bool) const@plt>
    0x2135610: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2135617: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x213561c: mov    esi,DWORD PTR [rbx+0xb8]
    0x2135622: mov    rdi,rax
    0x2135625: mov    rdx,r14
    0x2135628: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x213562d: add    rsp,0x10
    0x2135631: pop    rbx
    0x2135632: pop    r14
    0x2135634: pop    r15
    0x2135636: ret
    */
    throw "TODO: reconstruct 0x21355c0";
}
// XP2 pending 0x21355a0
void GameCore::AI::Homeland::EstablishPriorities() {
    /* XP2 assembly
    0x21355a0: push   rax
    0x21355a1: add    rdi,0x160
    0x21355a8: call   1e82d00 <FAutoVariable<GameCore::AI::MoveList, GameCore::AI::Homeland>::edit()@plt>
    0x21355ad: mov    rdi,rax
    0x21355b0: pop    rax
    0x21355b1: jmp    1f167f0 <GameCore::AI::MoveList::Update()@plt>
    */
    throw "TODO: reconstruct 0x21355a0";
}
// XP2 pending 0x2135640
void GameCore::AI::Homeland::AssignMoves() {
    /* XP2 assembly
    0x2135640: push   rbp
    0x2135641: push   r15
    0x2135643: push   r14
    0x2135645: push   r13
    0x2135647: push   r12
    0x2135649: push   rbx
    0x213564a: push   rax
    0x213564b: mov    r12,rdi
    0x213564e: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2135653: mov    rdi,rax
    0x2135656: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x213565b: mov    DWORD PTR [rsp+0x4],eax
    0x213565f: mov    rdi,QWORD PTR [r12+0xa0]
    0x2135667: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x213566c: mov    rdi,rax
    0x213566f: call   1f5c490 <GameCore::AI::Targets::GetReleaseTurn() const@plt>
    0x2135674: mov    r15d,eax
    0x2135677: lea    rbp,[r12+0x170]
    0x213567f: mov    rdi,rbp
    0x2135682: call   1e47140 <GameCore::AI::MoveList::begin() const@plt>
    0x2135687: mov    rbx,rax
    0x213568a: mov    rdi,rbp
    0x213568d: call   1e17af0 <GameCore::AI::MoveList::end() const@plt>
    0x2135692: cmp    rbx,rax
    0x2135695: je     2135885
    0x213569b: lea    r13,[r12+0x148]
    0x21356a3: mov    r14,QWORD PTR [rip+0x19ea8f6]        # 3b1ffa0 <GameCore::AI::MOVE_ATTACK_CIVILIANS-0xe086c>
    0x21356aa: nop    WORD PTR [rax+rax*1+0x0]
    0x21356b0: mov    rdi,r13
    0x21356b3: call   1e83840 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x21356b8: mov    rdi,rbx
    0x21356bb: call   1f04c30 <GameCore::AI::Move::GetType() const@plt>
    0x21356c0: cmp    eax,DWORD PTR [r14]
    0x21356c3: jne    21356e0
    0x21356c5: mov    rdi,r12
    0x21356c8: call   1f5a690 <GameCore::AI::Homeland::PlotUnescortedCivilianAttackMoves()@plt>
    0x21356cd: jmp    2135870
    0x21356d2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21356e0: mov    rcx,QWORD PTR [rip+0x19e3c31]        # 3b19318 <GameCore::AI::MOVE_EXPLORE-0xe74e0>
    0x21356e7: cmp    eax,DWORD PTR [rcx]
    0x21356e9: jne    2135710
    0x21356eb: xor    esi,esi
    0x21356ed: cmp    DWORD PTR [rsp+0x4],r15d
    0x21356f2: setge  sil
    0x21356f6: mov    rdi,r12
    0x21356f9: call   1f73070 <GameCore::AI::Homeland::PlotExplorerMoves(bool)@plt>
    0x21356fe: jmp    2135870
    0x2135703: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2135710: mov    rcx,QWORD PTR [rip+0x19e0989]        # 3b160a0 <GameCore::AI::MOVE_END_TURN-0xea75c>
    0x2135717: cmp    eax,DWORD PTR [rcx]
    0x2135719: jne    2135728
    0x213571b: mov    rdi,r12
    0x213571e: call   1f47d50 <GameCore::AI::Homeland::PlotEndTurnMoves()@plt>
    0x2135723: jmp    2135870
    0x2135728: mov    rcx,QWORD PTR [rip+0x19d8059]        # 3b0d788 <GameCore::AI::MOVE_FIRST_TURN_SETTLER-0xf3068>
    0x213572f: cmp    eax,DWORD PTR [rcx]
    0x2135731: jne    2135740
    0x2135733: mov    rdi,r12
    0x2135736: call   1ebfab0 <GameCore::AI::Homeland::PlotFirstTurnSettlerMoves()@plt>
    0x213573b: jmp    2135870
    0x2135740: mov    rcx,QWORD PTR [rip+0x19d7969]        # 3b0d0b0 <GameCore::AI::MOVE_GREAT_PERSON-0xf3798>
    0x2135747: cmp    eax,DWORD PTR [rcx]
    0x2135749: jne    2135758
    0x213574b: mov    rdi,r12
    0x213574e: call   1e580e0 <GameCore::AI::Homeland::PlotGreatPersonMoves()@plt>
    0x2135753: jmp    2135870
    0x2135758: mov    rcx,QWORD PTR [rip+0x19e20a9]        # 3b17808 <GameCore::AI::MOVE_GATHER_GOODY_HUT-0xe903c>
    0x213575f: cmp    eax,DWORD PTR [rcx]
    0x2135761: jne    2135770
    0x2135763: mov    rdi,r12
    0x2135766: call   1ee4cf0 <GameCore::AI::Homeland::PlotGoodyHutMoves()@plt>
    0x213576b: jmp    2135870
    0x2135770: mov    rcx,QWORD PTR [rip+0x19dbaf1]        # 3b11268 <GameCore::AI::MOVE_MISSIONARIES-0xef5ec>
    0x2135777: cmp    eax,DWORD PTR [rcx]
    0x2135779: jne    2135788
    0x213577b: mov    rdi,r12
    0x213577e: call   1f315d0 <GameCore::AI::Homeland::PlotMissionaryMoves()@plt>
    0x2135783: jmp    2135870
    0x2135788: mov    rcx,QWORD PTR [rip+0x19d5939]        # 3b0b0c8 <GameCore::AI::MOVE_PLUNDER_TRADER-0xf5778>
    0x213578f: cmp    eax,DWORD PTR [rcx]
    0x2135791: jne    21357a0
    0x2135793: mov    rdi,r12
    0x2135796: call   1e1b0a0 <GameCore::AI::Homeland::PlotPlunderTraderMoves()@plt>
    0x213579b: jmp    2135870
    0x21357a0: mov    rcx,QWORD PTR [rip+0x19dd069]        # 3b12810 <GameCore::AI::MOVE_PROMOTE_UNIT-0xee03c>
    0x21357a7: cmp    eax,DWORD PTR [rcx]
    0x21357a9: jne    21357b8
    0x21357ab: mov    rdi,r12
    0x21357ae: call   1f8aef0 <GameCore::AI::Homeland::PlotPromotionMoves()@plt>
    0x21357b3: jmp    2135870
    0x21357b8: mov    rcx,QWORD PTR [rip+0x19d56e9]        # 3b0aea8 <GameCore::AI::MOVE_RELIGIOUS_COMBAT-0xf59b4>
    0x21357bf: cmp    eax,DWORD PTR [rcx]
    0x21357c1: jne    21357d0
    0x21357c3: mov    rdi,r12
    0x21357c6: call   1e32fd0 <GameCore::AI::Homeland::PlotReligiousCombatMoves()@plt>
    0x21357cb: jmp    2135870
    0x21357d0: mov    rcx,QWORD PTR [rip+0x19df3b9]        # 3b14b90 <GameCore::AI::MOVE_RELIGIOUS_HEAL-0xebcd0>
    0x21357d7: cmp    eax,DWORD PTR [rcx]
    0x21357d9: jne    21357e8
    0x21357db: mov    rdi,r12
    0x21357de: call   1f68390 <GameCore::AI::Homeland::PlotReligiousHealMoves()@plt>
    0x21357e3: jmp    2135870
    0x21357e8: mov    rcx,QWORD PTR [rip+0x19d2c49]        # 3b08438 <GameCore::AI::MOVE_ROCKBAND-0xf8418>
    0x21357ef: cmp    eax,DWORD PTR [rcx]
    0x21357f1: jne    21357fd
    0x21357f3: mov    rdi,r12
    0x21357f6: call   1e34a70 <GameCore::AI::Homeland::PlotRockbandMoves()@plt>
    0x21357fb: jmp    2135870
    0x21357fd: mov    rcx,QWORD PTR [rip+0x19e30cc]        # 3b188d0 <GameCore::AI::MOVE_TO_SAFETY-0xe7f24>
    0x2135804: cmp    eax,DWORD PTR [rcx]
    0x2135806: jne    2135812
    0x2135808: mov    rdi,r12
    0x213580b: call   1ea1660 <GameCore::AI::Homeland::PlotMoveToSafety()@plt>
    0x2135810: jmp    2135870
    0x2135812: mov    rcx,QWORD PTR [rip+0x19e835f]        # 3b1db78 <GameCore::AI::MOVE_FOUND_NATIONAL_PARK-0xe2cf4>
    0x2135819: cmp    eax,DWORD PTR [rcx]
    0x213581b: jne    2135827
    0x213581d: mov    rdi,r12
    0x2135820: call   1e60460 <GameCore::AI::Homeland::PlotFoundNationalPark()@plt>
    0x2135825: jmp    2135870
    0x2135827: mov    rcx,QWORD PTR [rip+0x19d84fa]        # 3b0dd28 <GameCore::AI::MOVE_WANDER-0xf2b0c>
    0x213582e: cmp    eax,DWORD PTR [rcx]
    0x2135830: jne    213583c
    0x2135832: mov    rdi,r12
    0x2135835: call   1e5f900 <GameCore::AI::Homeland::PlotWanderMoves()@plt>
    0x213583a: jmp    2135870
    0x213583c: mov    rcx,QWORD PTR [rip+0x19eb01d]        # 3b20860 <GameCore::AI::MOVE_ATTACK_SUPPORT_FORMATION-0xdffb8>
    0x2135843: cmp    eax,DWORD PTR [rcx]
    0x2135845: jne    2135851
    0x2135847: mov    rdi,r12
    0x213584a: call   1fb72c0 <GameCore::AI::Homeland::PlotSupportFormationMoves()@plt>
    0x213584f: jmp    2135870
    0x2135851: mov    rcx,QWORD PTR [rip+0x19d1040]        # 3b06898 <GameCore::AI::MOVE_BUILDER_OUTSIDE_RING-0xf9f84>
    0x2135858: cmp    eax,DWORD PTR [rcx]
    0x213585a: jne    2135870
    0x213585c: mov    rdi,r12
    0x213585f: call   1e92fd0 <GameCore::AI::Homeland::PlotBuilderResourceGrab()@plt>
    0x2135864: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2135870: add    rbx,0x8
    0x2135874: mov    rdi,rbp
    0x2135877: call   1e17af0 <GameCore::AI::MoveList::end() const@plt>
    0x213587c: cmp    rbx,rax
    0x213587f: jne    21356b0
    0x2135885: add    rsp,0x8
    0x2135889: pop    rbx
    0x213588a: pop    r12
    0x213588c: pop    r13
    0x213588e: pop    r14
    0x2135890: pop    r15
    0x2135892: pop    rbp
    0x2135893: ret
    */
    throw "TODO: reconstruct 0x2135640";
}
// XP2 pending 0x2139dd0
void GameCore::AI::Homeland::PlotBuilderResourceGrab() {
    /* XP2 assembly
    0x2139dd0: push   rbp
    0x2139dd1: push   r15
    0x2139dd3: push   r14
    0x2139dd5: push   r13
    0x2139dd7: push   r12
    0x2139dd9: push   rbx
    0x2139dda: sub    rsp,0x148
    0x2139de1: mov    r12,rdi
    0x2139de4: lea    rdi,[rsp+0x90]
    0x2139dec: call   1e7f520 <GameCore::AI::HomelandUnit::HomelandUnit()@plt>
    0x2139df1: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2139df6: mov    rcx,QWORD PTR [rax]
    0x2139df9: mov    esi,0xa5819a7c
    0x2139dfe: mov    rdi,rax
    0x2139e01: call   QWORD PTR [rcx+0x48]
    0x2139e04: mov    QWORD PTR [rsp+0x8],rax
    0x2139e09: lea    r15,[r12+0x130]
    0x2139e11: mov    rdi,r15
    0x2139e14: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2139e19: mov    rbx,rax
    0x2139e1c: mov    rdi,r15
    0x2139e1f: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2139e24: cmp    rbx,rax
    0x2139e27: je     213a325
    0x2139e2d: lea    rax,[r12+0x148]
    0x2139e35: mov    QWORD PTR [rsp+0x28],rax
    0x2139e3a: nop    WORD PTR [rax+rax*1+0x0]
    0x2139e40: mov    rdi,QWORD PTR [r12+0xa0]
    0x2139e48: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2139e4d: mov    esi,DWORD PTR [rbx]
    0x2139e4f: mov    rdi,rax
    0x2139e52: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2139e57: mov    rbp,rax
    0x2139e5a: test   rbp,rbp
    0x2139e5d: je     213a310
    0x2139e63: mov    rdi,rbp
    0x2139e66: call   1e07700 <GameCore::Unit::IInstance::HasProcessedTurn() const@plt>
    0x2139e6b: test   al,al
    0x2139e6d: jne    213a310
    0x2139e73: mov    rdi,rbp
    0x2139e76: call   1f52500 <GameCore::Unit::Instance::GetBuildCharges() const@plt>
    0x2139e7b: test   eax,eax
    0x2139e7d: je     213a310
    0x2139e83: mov    rdi,rbp
    0x2139e86: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2139e8b: test   rax,rax
    0x2139e8e: je     213a310
    0x2139e94: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2139e99: mov    r14,rax
    0x2139e9c: mov    DWORD PTR [rsp+0x1c],0xb
    0x2139ea4: mov    rdi,rsp
    0x2139ea7: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2139eac: lea    rdi,[rsp+0x20]
    0x2139eb1: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2139eb6: mov    rdi,QWORD PTR [r12+0xa0]
    0x2139ebe: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2139ec3: mov    r13d,eax
    0x2139ec6: mov    rdi,rbp
    0x2139ec9: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2139ece: mov    QWORD PTR [rsp+0x30],r15
    0x2139ed3: mov    DWORD PTR [rsp+0x58],r13d
    0x2139ed8: mov    QWORD PTR [rsp+0x60],r12
    0x2139edd: mov    QWORD PTR [rsp+0x68],r14
    0x2139ee2: lea    rdi,[rsp+0x70]
    0x2139ee7: mov    rsi,rax
    0x2139eea: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2139eef: lea    rax,[rsp+0x1c]
    0x2139ef4: mov    QWORD PTR [rsp+0x78],rax
    0x2139ef9: mov    rax,rsp
    0x2139efc: mov    QWORD PTR [rsp+0x80],rax
    0x2139f04: lea    rax,[rsp+0x20]
    0x2139f09: mov    QWORD PTR [rsp+0x88],rax
    0x2139f11: mov    rdi,rbp
    0x2139f14: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2139f19: mov    r15,rax
    0x2139f1c: mov    QWORD PTR [rsp+0x10],r14
    0x2139f21: mov    r14d,r13d
    0x2139f24: mov    r13,r12
    0x2139f27: lea    r12,[rsp+0x110]
    0x2139f2f: mov    rdi,r12
    0x2139f32: lea    rsi,[rsp+0x58]
    0x2139f37: call   213be10 <GameCore::AI::Homeland::PlotBuilderResourceGrab()::$_1::$_1($_1 const&)>
    0x2139f3c: lea    rdi,[rsp+0xe0]
    0x2139f44: mov    rsi,r12
    0x2139f47: mov    r12,r13
    0x2139f4a: mov    r13d,r14d
    0x2139f4d: mov    r14,QWORD PTR [rsp+0x10]
    0x2139f52: call   213be50 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::Homeland::PlotBuilderResourceGrab()::$_1, void>(GameCore::AI::Homeland::PlotBuilderResourceGrab()::$_1)>
    0x2139f57: mov    edx,0xa
    0x2139f5c: mov    rdi,r14
    0x2139f5f: mov    rsi,r15
    0x2139f62: lea    r15,[rsp+0xe0]
    0x2139f6a: mov    rcx,r15
    0x2139f6d: call   1f7fbd0 <GameCore::Map::IInstance::IterateNeighbors(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x2139f72: mov    rdi,r15
    0x2139f75: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2139f7a: mov    rdi,rsp
    0x2139f7d: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2139f82: test   al,al
    0x2139f84: je     213a0a5
    0x2139f8a: mov    esi,DWORD PTR [rbx]
    0x2139f8c: lea    r15,[rsp+0x90]
    0x2139f94: mov    rdi,r15
    0x2139f97: call   1e5ee30 <GameCore::AI::HomelandUnit::SetID(unsigned int)@plt>
    0x2139f9c: mov    esi,0x1
    0x2139fa1: mov    rdi,r15
    0x2139fa4: call   1e6a110 <GameCore::AI::HomelandUnit::SetMarkComplete(bool)@plt>
    0x2139fa9: mov    rdi,rbp
    0x2139fac: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2139fb1: mov    rdi,rax
    0x2139fb4: mov    rsi,rsp
    0x2139fb7: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x2139fbc: test   al,al
    0x2139fbe: je     213a1d9
    0x2139fc4: mov    esi,DWORD PTR [rsp]
    0x2139fc7: mov    edx,DWORD PTR [rsp+0x4]
    0x2139fcb: mov    ecx,0x8
    0x2139fd0: lea    r14,[rsp+0x38]
    0x2139fd5: mov    rdi,r14
    0x2139fd8: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x2139fdd: lea    rdi,[rsp+0x90]
    0x2139fe5: mov    rsi,r14
    0x2139fe8: call   1f35bd0 <GameCore::AI::HomelandUnit::SetUnitOrder(GameCore::Unit::Operations::Request const&)@plt>
    0x2139fed: mov    rdi,r14
    0x2139ff0: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x2139ff5: cmp    QWORD PTR [rsp+0x8],0x0
    0x2139ffb: je     213a2f0
    0x213a001: mov    rdi,QWORD PTR [rsp+0x8]
    0x213a006: mov    rax,QWORD PTR [rdi]
    0x213a009: call   QWORD PTR [rax+0x38]
    0x213a00c: test   al,al
    0x213a00e: je     213a2f0
    0x213a014: mov    rax,QWORD PTR [rsp+0x8]
    0x213a019: mov    rax,QWORD PTR [rax]
    0x213a01c: mov    rax,QWORD PTR [rax+0x10]
    0x213a020: mov    QWORD PTR [rsp+0x10],rax
    0x213a025: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x213a02a: mov    rdi,rax
    0x213a02d: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x213a032: mov    r14d,eax
    0x213a035: mov    rdi,QWORD PTR [r12+0xa0]
    0x213a03d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x213a042: mov    r13d,eax
    0x213a045: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x213a04a: mov    r15,rax
    0x213a04d: mov    rdi,rbp
    0x213a050: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x213a055: mov    rdi,r15
    0x213a058: mov    esi,eax
    0x213a05a: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x213a05f: mov    rdi,rax
    0x213a062: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x213a067: mov    rbp,rax
    0x213a06a: mov    r10d,DWORD PTR [rsp]
    0x213a06e: mov    r11d,DWORD PTR [rsp+0x4]
    0x213a073: mov    eax,0x0
    0x213a078: mov    rdi,QWORD PTR [rsp+0x8]
    0x213a07d: lea    rsi,[rip+0xcf03fd]        # 2e2a481 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x261>
    0x213a084: mov    edx,r14d
    0x213a087: mov    ecx,r13d
    0x213a08a: lea    r8,[rip+0xcf040f]        # 2e2a4a0 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x280>
    0x213a091: mov    r9,rbp
    0x213a094: push   r11
    0x213a096: push   r10
    0x213a098: call   QWORD PTR [rsp+0x20]
    0x213a09c: add    rsp,0x10
    0x213a0a0: jmp    213a2f0
    0x213a0a5: lea    rdi,[rsp+0x20]
    0x213a0aa: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x213a0af: test   al,al
    0x213a0b1: je     213a302
    0x213a0b7: mov    rdi,rbp
    0x213a0ba: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x213a0bf: mov    rdi,rax
    0x213a0c2: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x213a0c7: cmp    eax,r13d
    0x213a0ca: je     213a302
    0x213a0d0: mov    esi,DWORD PTR [rbx]
    0x213a0d2: lea    r14,[rsp+0x90]
    0x213a0da: mov    rdi,r14
    0x213a0dd: call   1e5ee30 <GameCore::AI::HomelandUnit::SetID(unsigned int)@plt>
    0x213a0e2: mov    esi,0x1
    0x213a0e7: mov    rdi,r14
    0x213a0ea: call   1e6a110 <GameCore::AI::HomelandUnit::SetMarkComplete(bool)@plt>
    0x213a0ef: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x213a0f4: mov    rcx,QWORD PTR [rax]
    0x213a0f7: mov    esi,0xa5819a7c
    0x213a0fc: mov    rdi,rax
    0x213a0ff: call   QWORD PTR [rcx+0x48]
    0x213a102: mov    r14,rax
    0x213a105: mov    esi,DWORD PTR [rsp]
    0x213a108: mov    edx,DWORD PTR [rsp+0x4]
    0x213a10c: xor    ecx,ecx
    0x213a10e: lea    r15,[rsp+0x38]
    0x213a113: mov    rdi,r15
    0x213a116: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x213a11b: lea    rdi,[rsp+0x90]
    0x213a123: mov    rsi,r15
    0x213a126: call   1f35bd0 <GameCore::AI::HomelandUnit::SetUnitOrder(GameCore::Unit::Operations::Request const&)@plt>
    0x213a12b: mov    rdi,r15
    0x213a12e: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x213a133: test   r14,r14
    0x213a136: je     213a302
    0x213a13c: mov    rax,QWORD PTR [r14]
    0x213a13f: mov    rdi,r14
    0x213a142: call   QWORD PTR [rax+0x38]
    0x213a145: test   al,al
    0x213a147: je     213a302
    0x213a14d: mov    rax,QWORD PTR [r14]
    0x213a150: mov    rax,QWORD PTR [rax+0x10]
    0x213a154: mov    QWORD PTR [rsp+0x10],rax
    0x213a159: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x213a15e: mov    rdi,rax
    0x213a161: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x213a166: mov    DWORD PTR [rsp+0x18],eax
    0x213a16a: mov    rdi,QWORD PTR [r12+0xa0]
    0x213a172: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x213a177: mov    r13d,eax
    0x213a17a: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x213a17f: mov    r15,rax
    0x213a182: mov    rdi,rbp
    0x213a185: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x213a18a: mov    rdi,r15
    0x213a18d: mov    esi,eax
    0x213a18f: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x213a194: mov    rdi,rax
    0x213a197: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x213a19c: mov    rbp,rax
    0x213a19f: mov    r10d,DWORD PTR [rsp]
    0x213a1a3: mov    r11d,DWORD PTR [rsp+0x4]
    0x213a1a8: mov    eax,0x0
    0x213a1ad: mov    rdi,r14
    0x213a1b0: lea    rsi,[rip+0xcf02ca]        # 2e2a481 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x261>
    0x213a1b7: mov    edx,DWORD PTR [rsp+0x18]
    0x213a1bb: mov    ecx,r13d
    0x213a1be: lea    r8,[rip+0xcf02db]        # 2e2a4a0 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x280>
    0x213a1c5: mov    r9,rbp
    0x213a1c8: push   r11
    0x213a1ca: push   r10
    0x213a1cc: call   QWORD PTR [rsp+0x20]
    0x213a1d0: add    rsp,0x10
    0x213a1d4: jmp    213a302
    0x213a1d9: lea    rdi,[rsp+0x38]
    0x213a1de: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x213a1e3: mov    rax,QWORD PTR [r14]
    0x213a1e6: mov    rdi,r14
    0x213a1e9: mov    rsi,rsp
    0x213a1ec: call   QWORD PTR [rax+0x78]
    0x213a1ef: mov    rdi,rax
    0x213a1f2: mov    rsi,rbp
    0x213a1f5: mov    edx,r13d
    0x213a1f8: call   1ec54f0 <GameCore::Unit::Operations::BuildImprovement::GetBestValidImprovement(GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::PlayerTypes)@plt>
    0x213a1fd: mov    r14d,eax
    0x213a200: cmp    r14d,0xffffffff
    0x213a204: je     213a2e6
    0x213a20a: mov    edi,r14d
    0x213a20d: lea    rsi,[rsp+0x38]
    0x213a212: call   1f8a5c0 <GameCore::Unit::Operations::BuildImprovement::MakeRequest(GameCore::ImprovementTypes, GameCore::Unit::Operations::Request*)@plt>
    0x213a217: lea    rdi,[rsp+0x90]
    0x213a21f: lea    rsi,[rsp+0x38]
    0x213a224: call   1f35bd0 <GameCore::AI::HomelandUnit::SetUnitOrder(GameCore::Unit::Operations::Request const&)@plt>
    0x213a229: cmp    QWORD PTR [rsp+0x8],0x0
    0x213a22f: je     213a2e6
    0x213a235: mov    rdi,QWORD PTR [rsp+0x8]
    0x213a23a: mov    rax,QWORD PTR [rdi]
    0x213a23d: call   QWORD PTR [rax+0x38]
    0x213a240: test   al,al
    0x213a242: je     213a2e6
    0x213a248: mov    rax,QWORD PTR [rsp+0x8]
    0x213a24d: mov    rax,QWORD PTR [rax]
    0x213a250: mov    rax,QWORD PTR [rax+0x10]
    0x213a254: mov    QWORD PTR [rsp+0x10],rax
    0x213a259: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x213a25e: mov    rdi,rax
    0x213a261: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x213a266: mov    DWORD PTR [rsp+0x18],eax
    0x213a26a: mov    rdi,QWORD PTR [r12+0xa0]
    0x213a272: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x213a277: mov    r13d,eax
    0x213a27a: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x213a27f: mov    r15,rax
    0x213a282: mov    rdi,rbp
    0x213a285: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x213a28a: mov    rdi,r15
    0x213a28d: mov    esi,eax
    0x213a28f: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x213a294: mov    rdi,rax
    0x213a297: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x213a29c: mov    r15,rax
    0x213a29f: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x213a2a4: mov    rdi,rax
    0x213a2a7: mov    esi,r14d
    0x213a2aa: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x213a2af: mov    rdi,rax
    0x213a2b2: call   1e05ac0 <GameCore::Definition::Improvement::GetImprovementType() const@plt>
    0x213a2b7: mov    rbp,rax
    0x213a2ba: sub    rsp,0x8
    0x213a2be: xor    eax,eax
    0x213a2c0: mov    rdi,QWORD PTR [rsp+0x10]
    0x213a2c5: lea    rsi,[rip+0xcf01ea]        # 2e2a4b6 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x296>
    0x213a2cc: mov    edx,DWORD PTR [rsp+0x20]
    0x213a2d0: mov    ecx,r13d
    0x213a2d3: lea    r8,[rip+0xcf01c6]        # 2e2a4a0 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x280>
    0x213a2da: mov    r9,r15
    0x213a2dd: push   rbp
    0x213a2de: call   QWORD PTR [rsp+0x20]
    0x213a2e2: add    rsp,0x10
    0x213a2e6: lea    rdi,[rsp+0x38]
    0x213a2eb: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x213a2f0: mov    rdi,QWORD PTR [rsp+0x28]
    0x213a2f5: lea    rsi,[rsp+0x90]
    0x213a2fd: call   1e03430 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::HomelandUnit const&)@plt>
    0x213a302: mov    r15,QWORD PTR [rsp+0x30]
    0x213a307: nop    WORD PTR [rax+rax*1+0x0]
    0x213a310: add    rbx,0x4
    0x213a314: mov    rdi,r15
    0x213a317: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x213a31c: cmp    rbx,rax
    0x213a31f: jne    2139e40
    0x213a325: mov    rdi,r12
    0x213a328: call   1f7a950 <GameCore::AI::Homeland::ExecuteCurrentMoves()@plt>
    0x213a32d: lea    rdi,[rsp+0x90]
    0x213a335: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x213a33a: add    rsp,0x148
    0x213a341: pop    rbx
    0x213a342: pop    r12
    0x213a344: pop    r13
    0x213a346: pop    r14
    0x213a348: pop    r15
    0x213a34a: pop    rbp
    0x213a34b: ret
    0x213a34c: jmp    213a383
    0x213a34e: jmp    213a383
    0x213a350: jmp    213a383
    0x213a352: jmp    213a383
    0x213a354: jmp    213a383
    0x213a356: mov    rbx,rax
    0x213a359: lea    rdi,[rsp+0xe0]
    0x213a361: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x213a366: jmp    213a386
    0x213a368: mov    rbx,rax
    0x213a36b: lea    rdi,[rsp+0x38]
    0x213a370: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x213a375: jmp    213a386
    0x213a377: jmp    213a383
    0x213a379: jmp    213a383
    0x213a37b: jmp    213a383
    0x213a37d: jmp    213a383
    0x213a37f: jmp    213a383
    0x213a381: jmp    213a383
    0x213a383: mov    rbx,rax
    0x213a386: lea    rdi,[rsp+0x90]
    0x213a38e: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x213a393: mov    rdi,rbx
    0x213a396: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2139dd0";
}
// XP2 pending 0x2135f40
void GameCore::AI::Homeland::PlotEndTurnMoves() {
    /* XP2 assembly
    0x2135f40: push   rbp
    0x2135f41: push   r15
    0x2135f43: push   r14
    0x2135f45: push   r13
    0x2135f47: push   r12
    0x2135f49: push   rbx
    0x2135f4a: sub    rsp,0x98
    0x2135f51: mov    r12,rdi
    0x2135f54: lea    rdi,[rsp+0x28]
    0x2135f59: call   1e7f520 <GameCore::AI::HomelandUnit::HomelandUnit()@plt>
    0x2135f5e: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2135f63: mov    rcx,QWORD PTR [rax]
    0x2135f66: mov    esi,0xa5819a7c
    0x2135f6b: mov    rdi,rax
    0x2135f6e: call   QWORD PTR [rcx+0x48]
    0x2135f71: mov    r15,rax
    0x2135f74: lea    rbp,[r12+0x130]
    0x2135f7c: mov    rdi,rbp
    0x2135f7f: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2135f84: mov    rbx,rax
    0x2135f87: mov    rdi,rbp
    0x2135f8a: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2135f8f: cmp    rbx,rax
    0x2135f92: je     2136105
    0x2135f98: lea    rax,[r12+0x148]
    0x2135fa0: mov    QWORD PTR [rsp+0x20],rax
    0x2135fa5: mov    QWORD PTR [rsp+0x18],r12
    0x2135faa: nop    WORD PTR [rax+rax*1+0x0]
    0x2135fb0: mov    rdi,QWORD PTR [r12+0xa0]
    0x2135fb8: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2135fbd: mov    esi,DWORD PTR [rbx]
    0x2135fbf: mov    rdi,rax
    0x2135fc2: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2135fc7: mov    r13,rax
    0x2135fca: test   r13,r13
    0x2135fcd: je     21360f0
    0x2135fd3: mov    rdi,r13
    0x2135fd6: call   1e07700 <GameCore::Unit::IInstance::HasProcessedTurn() const@plt>
    0x2135fdb: test   al,al
    0x2135fdd: jne    21360f0
    0x2135fe3: mov    rdi,r13
    0x2135fe6: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2135feb: test   al,al
    0x2135fed: jne    21360f0
    0x2135ff3: mov    r12,rbp
    0x2135ff6: mov    esi,DWORD PTR [rbx]
    0x2135ff8: lea    rbp,[rsp+0x28]
    0x2135ffd: mov    rdi,rbp
    0x2136000: call   1e5ee30 <GameCore::AI::HomelandUnit::SetID(unsigned int)@plt>
    0x2136005: mov    esi,0x1
    0x213600a: mov    rdi,rbp
    0x213600d: call   1e6a110 <GameCore::AI::HomelandUnit::SetMarkComplete(bool)@plt>
    0x2136012: lea    r14,[rsp+0x78]
    0x2136017: mov    rdi,r14
    0x213601a: call   1e0b5b0 <GameCore::Unit::Operations::SkipTurn::MakeRequest()@plt>
    0x213601f: mov    rdi,rbp
    0x2136022: mov    rsi,r14
    0x2136025: call   1f35bd0 <GameCore::AI::HomelandUnit::SetUnitOrder(GameCore::Unit::Operations::Request const&)@plt>
    0x213602a: mov    rdi,r14
    0x213602d: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x2136032: mov    rdi,QWORD PTR [rsp+0x20]
    0x2136037: mov    rsi,rbp
    0x213603a: call   1e03430 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::HomelandUnit const&)@plt>
    0x213603f: mov    rbp,r12
    0x2136042: mov    r12,QWORD PTR [rsp+0x18]
    0x2136047: test   r15,r15
    0x213604a: je     21360f0
    0x2136050: mov    rax,QWORD PTR [r15]
    0x2136053: mov    rdi,r15
    0x2136056: call   QWORD PTR [rax+0x38]
    0x2136059: test   al,al
    0x213605b: je     21360f0
    0x2136061: mov    rax,QWORD PTR [r15]
    0x2136064: mov    rax,QWORD PTR [rax+0x10]
    0x2136068: mov    QWORD PTR [rsp+0x10],rax
    0x213606d: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2136072: mov    rdi,rax
    0x2136075: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x213607a: mov    DWORD PTR [rsp+0xc],eax
    0x213607e: mov    rdi,QWORD PTR [r12+0xa0]
    0x2136086: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x213608b: mov    DWORD PTR [rsp+0x8],eax
    0x213608f: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2136094: mov    r14,rax
    0x2136097: mov    rdi,r13
    0x213609a: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x213609f: mov    rdi,r14
    0x21360a2: mov    esi,eax
    0x21360a4: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x21360a9: mov    rdi,rax
    0x21360ac: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x21360b1: mov    r14,rax
    0x21360b4: mov    rdi,r13
    0x21360b7: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x21360bc: mov    DWORD PTR [rsp],eax
    0x21360bf: xor    eax,eax
    0x21360c1: mov    rdi,r15
    0x21360c4: lea    rsi,[rip+0xcf4216]        # 2e2a2e1 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0xc1>
    0x21360cb: mov    edx,DWORD PTR [rsp+0xc]
    0x21360cf: mov    ecx,DWORD PTR [rsp+0x8]
    0x21360d3: lea    r8,[rip+0xcf43ff]        # 2e2a4d9 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x2b9>
    0x21360da: mov    r9,r14
    0x21360dd: call   QWORD PTR [rsp+0x10]
    0x21360e1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21360f0: add    rbx,0x4
    0x21360f4: mov    rdi,rbp
    0x21360f7: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21360fc: cmp    rbx,rax
    0x21360ff: jne    2135fb0
    0x2136105: mov    rdi,r12
    0x2136108: call   1f7a950 <GameCore::AI::Homeland::ExecuteCurrentMoves()@plt>
    0x213610d: lea    rdi,[rsp+0x28]
    0x2136112: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x2136117: add    rsp,0x98
    0x213611e: pop    rbx
    0x213611f: pop    r12
    0x2136121: pop    r13
    0x2136123: pop    r14
    0x2136125: pop    r15
    0x2136127: pop    rbp
    0x2136128: ret
    0x2136129: jmp    213612d
    0x213612b: jmp    213612d
    0x213612d: mov    rbx,rax
    0x2136130: lea    rdi,[rsp+0x28]
    0x2136135: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x213613a: mov    rdi,rbx
    0x213613d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2135f40";
}
// XP2 pending 0x2135c60
void GameCore::AI::Homeland::PlotExplorerMoves(bool hasBeenReleased) {
    /* XP2 assembly
    0x2135c60: push   rbp
    0x2135c61: push   r15
    0x2135c63: push   r14
    0x2135c65: push   r13
    0x2135c67: push   r12
    0x2135c69: push   rbx
    0x2135c6a: sub    rsp,0xd8
    0x2135c71: mov    ebp,esi
    0x2135c73: mov    rbx,rdi
    0x2135c76: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2135c7b: mov    rdi,rax
    0x2135c7e: call   1e4f730 <GameCore::Game::Instance::GetMap()@plt>
    0x2135c83: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2135c8a: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2135c8f: mov    r14,rax
    0x2135c92: mov    QWORD PTR [rsp+0x20],rbx
    0x2135c97: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2135c9e: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x2135ca3: lea    rdi,[rsp+0x88]
    0x2135cab: call   1e7f520 <GameCore::AI::HomelandUnit::HomelandUnit()@plt>
    0x2135cb0: lea    rdi,[rsp+0x50]
    0x2135cb5: call   1f42af0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2135cba: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2135cbf: mov    rcx,QWORD PTR [rax]
    0x2135cc2: mov    esi,0xa5819a7c
    0x2135cc7: mov    rdi,rax
    0x2135cca: call   QWORD PTR [rcx+0x48]
    0x2135ccd: mov    QWORD PTR [rsp+0x40],rax
    0x2135cd2: xor    bpl,0x1
    0x2135cd6: movzx  eax,bpl
    0x2135cda: lea    eax,[rax+rax*1]
    0x2135cdd: add    eax,0x40
    0x2135ce0: mov    DWORD PTR [rsp+0x18],eax
    0x2135ce4: mov    rax,QWORD PTR [rsp+0x20]
    0x2135ce9: lea    rcx,[rax+0x130]
    0x2135cf0: mov    QWORD PTR [rsp+0x48],rcx
    0x2135cf5: lea    rax,[rax+0x148]
    0x2135cfc: mov    QWORD PTR [rsp+0x38],rax
    0x2135d01: mov    DWORD PTR [rsp+0x1c],0x0
    0x2135d09: xor    ebx,ebx
    0x2135d0b: mov    rbp,QWORD PTR [rsp+0x48]
    0x2135d10: mov    rdi,rbp
    0x2135d13: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2135d18: mov    r12,rax
    0x2135d1b: mov    rdi,rbp
    0x2135d1e: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2135d23: mov    r13,rax
    0x2135d26: cmp    r12,r13
    0x2135d29: je     2135eb0
    0x2135d2f: mov    DWORD PTR [rsp+0x14],0x0
    0x2135d37: nop    WORD PTR [rax+rax*1+0x0]
    0x2135d40: mov    esi,DWORD PTR [r12]
    0x2135d44: mov    rdi,r14
    0x2135d47: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2135d4c: mov    r15,rax
    0x2135d4f: test   r15,r15
    0x2135d52: je     2135ea0
    0x2135d58: mov    rdi,r15
    0x2135d5b: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2135d60: test   al,al
    0x2135d62: jne    2135ea0
    0x2135d68: test   BYTE PTR [rsp+0x1c],0x1
    0x2135d6d: je     2135d87
    0x2135d6f: mov    rdi,r15
    0x2135d72: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x2135d77: mov    rdi,rax
    0x2135d7a: call   1f534f0 <GameCore::Formation::Movement::IsInZOC(GameCore::Formation::Instance const*)@plt>
    0x2135d7f: test   al,al
    0x2135d81: jne    2135ea0
    0x2135d87: lea    rdi,[rsp+0x28]
    0x2135d8c: mov    rsi,r15
    0x2135d8f: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x2135d94: xor    esi,esi
    0x2135d96: lea    rdi,[rsp+0x68]
    0x2135d9b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2135da0: lea    rdi,[rsp+0x28]
    0x2135da5: lea    rsi,[rsp+0x68]
    0x2135daa: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x2135daf: test   al,al
    0x2135db1: jne    2135ea0
    0x2135db7: mov    rdi,r15
    0x2135dba: call   1f73000 <GameCore::Unit::IInstance::GetAIType() const@plt>
    0x2135dbf: cmp    eax,0x2
    0x2135dc2: jne    2135ea0
    0x2135dc8: mov    rdi,r15
    0x2135dcb: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x2135dd0: mov    ebp,eax
    0x2135dd2: mov    rdi,r15
    0x2135dd5: call   1f5a5b0 <GameCore::Unit::Instance::GetMaxDamage() const@plt>
    0x2135dda: sar    eax,1
    0x2135ddc: cmp    ebp,eax
    0x2135dde: jg     2135ea0
    0x2135de4: xor    r9d,r9d
    0x2135de7: test   ebx,ebx
    0x2135de9: sete   r9b
    0x2135ded: mov    rax,QWORD PTR [rsp+0x20]
    0x2135df2: mov    rcx,QWORD PTR [rax+0xa0]
    0x2135df9: mov    rax,QWORD PTR [rsp+0x40]
    0x2135dfe: mov    QWORD PTR [rsp],rax
    0x2135e02: lea    rbp,[rsp+0x30]
    0x2135e07: mov    rdi,rbp
    0x2135e0a: mov    rsi,r15
    0x2135e0d: mov    edx,DWORD PTR [rsp+0x18]
    0x2135e11: lea    r8,[rsp+0x50]
    0x2135e16: call   1faaa10 <GameCore::AI::Homeland::FindExplorationPoint(GameCore::Unit::Instance const*, unsigned int, GameCore::Player::Instance const&, Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >&, bool, GameCore::Interfaces::ILogFile1*)@plt>
    0x2135e1b: mov    rdi,rbp
    0x2135e1e: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2135e23: test   al,al
    0x2135e25: je     2135ea0
    0x2135e27: lea    rdi,[rsp+0x50]
    0x2135e2c: mov    rsi,rbp
    0x2135e2f: call   1e8bc10 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlotCoord const&)@plt>
    0x2135e34: mov    rdi,r15
    0x2135e37: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2135e3c: lea    r15,[rsp+0x88]
    0x2135e44: mov    rdi,r15
    0x2135e47: mov    esi,eax
    0x2135e49: call   1e5ee30 <GameCore::AI::HomelandUnit::SetID(unsigned int)@plt>
    0x2135e4e: xor    esi,esi
    0x2135e50: mov    rdi,r15
    0x2135e53: call   1e6a110 <GameCore::AI::HomelandUnit::SetMarkComplete(bool)@plt>
    0x2135e58: mov    esi,DWORD PTR [rsp+0x30]
    0x2135e5c: mov    edx,DWORD PTR [rsp+0x34]
    0x2135e60: lea    rbp,[rsp+0x68]
    0x2135e65: mov    rdi,rbp
    0x2135e68: mov    ecx,DWORD PTR [rsp+0x18]
    0x2135e6c: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x2135e71: mov    rdi,r15
    0x2135e74: mov    rsi,rbp
    0x2135e77: call   1f35bd0 <GameCore::AI::HomelandUnit::SetUnitOrder(GameCore::Unit::Operations::Request const&)@plt>
    0x2135e7c: mov    rdi,rbp
    0x2135e7f: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x2135e84: mov    al,0x1
    0x2135e86: mov    DWORD PTR [rsp+0x14],eax
    0x2135e8a: mov    rdi,QWORD PTR [rsp+0x38]
    0x2135e8f: mov    rsi,r15
    0x2135e92: call   1e03430 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::HomelandUnit const&)@plt>
    0x2135e97: nop    WORD PTR [rax+rax*1+0x0]
    0x2135ea0: add    r12,0x4
    0x2135ea4: cmp    r13,r12
    0x2135ea7: jne    2135d40
    0x2135ead: jmp    2135eb8
    0x2135eaf: nop
    0x2135eb0: mov    DWORD PTR [rsp+0x14],0x0
    0x2135eb8: mov    rdi,QWORD PTR [rsp+0x20]
    0x2135ebd: call   1f7a950 <GameCore::AI::Homeland::ExecuteCurrentMoves()@plt>
    0x2135ec2: add    ebx,0x1
    0x2135ec5: cmp    ebx,0x2
    0x2135ec8: ja     2135edc
    0x2135eca: mov    al,0x1
    0x2135ecc: mov    DWORD PTR [rsp+0x1c],eax
    0x2135ed0: mov    eax,DWORD PTR [rsp+0x14]
    0x2135ed4: and    al,0x1
    0x2135ed6: jne    2135d0b
    0x2135edc: lea    rdi,[rsp+0x50]
    0x2135ee1: call   1f47f30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2135ee6: lea    rdi,[rsp+0x88]
    0x2135eee: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x2135ef3: add    rsp,0xd8
    0x2135efa: pop    rbx
    0x2135efb: pop    r12
    0x2135efd: pop    r13
    0x2135eff: pop    r14
    0x2135f01: pop    r15
    0x2135f03: pop    rbp
    0x2135f04: ret
    0x2135f05: jmp    2135f14
    0x2135f07: mov    rbx,rax
    0x2135f0a: jmp    2135f21
    0x2135f0c: jmp    2135f14
    0x2135f0e: jmp    2135f14
    0x2135f10: jmp    2135f14
    0x2135f12: jmp    2135f14
    0x2135f14: mov    rbx,rax
    0x2135f17: lea    rdi,[rsp+0x50]
    0x2135f1c: call   1f47f30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2135f21: lea    rdi,[rsp+0x88]
    0x2135f29: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x2135f2e: mov    rdi,rbx
    0x2135f31: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2135c60";
}
// XP2 pending 0x2136150
void GameCore::AI::Homeland::PlotFirstTurnSettlerMoves() {
    /* XP2 assembly
    0x2136150: push   rbp
    0x2136151: push   r15
    0x2136153: push   r14
    0x2136155: push   r13
    0x2136157: push   r12
    0x2136159: push   rbx
    0x213615a: sub    rsp,0x158
    0x2136161: mov    r14,rdi
    0x2136164: lea    rdi,[rsp+0xd0]
    0x213616c: call   1e7f520 <GameCore::AI::HomelandUnit::HomelandUnit()@plt>
    0x2136171: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2136176: mov    r15,rax
    0x2136179: mov    rdi,QWORD PTR [r14+0xa0]
    0x2136180: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2136185: mov    rdi,rax
    0x2136188: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x213618d: mov    rdi,rax
    0x2136190: call   1f7e3f0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::Size() const@plt>
    0x2136195: test   eax,eax
    0x2136197: je     21361d6
    0x2136199: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x213619e: mov    QWORD PTR [rsp],rax
    0x21361a2: lea    r15,[r14+0x130]
    0x21361a9: mov    rdi,r15
    0x21361ac: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21361b1: mov    rbx,rax
    0x21361b4: mov    rdi,r15
    0x21361b7: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21361bc: cmp    rbx,rax
    0x21361bf: je     2136a15
    0x21361c5: lea    rbp,[r14+0x148]
    0x21361cc: lea    r13,[rsp+0x50]
    0x21361d1: jmp    2136420
    0x21361d6: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21361db: mov    rcx,QWORD PTR [rax]
    0x21361de: mov    esi,0xa5819a7c
    0x21361e3: mov    rdi,rax
    0x21361e6: call   QWORD PTR [rcx+0x48]
    0x21361e9: mov    QWORD PTR [rsp],rax
    0x21361ed: lea    rbp,[r14+0x130]
    0x21361f4: mov    rdi,rbp
    0x21361f7: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21361fc: mov    rbx,rax
    0x21361ff: mov    rdi,rbp
    0x2136202: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2136207: cmp    rbx,rax
    0x213620a: je     2136a15
    0x2136210: lea    rax,[r14+0x148]
    0x2136217: mov    QWORD PTR [rsp+0x18],rax
    0x213621c: jmp    21366e0
    0x2136221: lea    rdi,[rsp+0x88]
    0x2136229: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x213622e: mov    QWORD PTR [rsp+0x40],rbp
    0x2136233: mov    rdi,QWORD PTR [r14+0xa0]
    0x213623a: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x213623f: mov    rbp,rax
    0x2136242: mov    rdi,rbp
    0x2136245: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x213624a: mov    QWORD PTR [rsp+0x50],rax
    0x213624f: mov    rdi,rbp
    0x2136252: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x2136257: mov    QWORD PTR [rsp+0x38],r15
    0x213625c: mov    QWORD PTR [rsp+0x28],r14
    0x2136261: mov    QWORD PTR [rsp+0xb8],rax
    0x2136269: mov    rdi,r13
    0x213626c: lea    rsi,[rsp+0xb8]
    0x2136274: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2136279: mov    BYTE PTR [rsp+0x18],0x1
    0x213627e: test   al,al
    0x2136280: je     2136397
    0x2136286: mov    DWORD PTR [rsp+0x8],0x0
    0x213628e: mov    BYTE PTR [rsp+0x18],0x1
    0x2136293: mov    rdi,r13
    0x2136296: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x213629b: mov    r14,rax
    0x213629e: mov    rdi,r12
    0x21362a1: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x21362a6: mov    rbp,rax
    0x21362a9: mov    rdi,r14
    0x21362ac: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x21362b1: mov    rdi,QWORD PTR [rsp]
    0x21362b5: mov    rsi,rbp
    0x21362b8: mov    rdx,rax
    0x21362bb: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x21362c0: mov    ebp,eax
    0x21362c2: mov    rdi,r14
    0x21362c5: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x21362ca: mov    DWORD PTR [rsp+0x10],ebp
    0x21362ce: mov    r15,r13
    0x21362d1: mov    QWORD PTR [rsp+0x140],0x0
    0x21362dd: mov    edx,0x3
    0x21362e2: xor    ecx,ecx
    0x21362e4: mov    rdi,r12
    0x21362e7: mov    rsi,rax
    0x21362ea: lea    rbp,[rsp+0x120]
    0x21362f2: mov    r8,rbp
    0x21362f5: call   1fa2940 <GameCore::Unit::Placement::FindAlternateLocation(GameCore::Unit::Instance const*, GameCore::PlotCoord const&, int, bool, std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>)@plt>
    0x21362fa: mov    r13,rax
    0x21362fd: mov    rdi,rbp
    0x2136300: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x2136305: test   r13,r13
    0x2136308: je     2136374
    0x213630a: mov    rdi,r14
    0x213630d: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2136312: mov    rbp,rax
    0x2136315: lea    r14,[rsp+0x20]
    0x213631a: mov    rdi,r14
    0x213631d: mov    rsi,r13
    0x2136320: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2136325: mov    rdi,QWORD PTR [rsp]
    0x2136329: mov    rsi,rbp
    0x213632c: mov    rdx,r14
    0x213632f: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2136334: mov    ebp,eax
    0x2136336: lea    rdi,[rsp+0x88]
    0x213633e: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2136343: cmp    ebp,DWORD PTR [rsp+0x8]
    0x2136347: jl     213634d
    0x2136349: test   al,al
    0x213634b: jne    2136374
    0x213634d: lea    rdi,[rsp+0x20]
    0x2136352: mov    rsi,r13
    0x2136355: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213635a: mov    rax,QWORD PTR [rsp+0x20]
    0x213635f: mov    QWORD PTR [rsp+0x88],rax
    0x2136367: cmp    ebp,DWORD PTR [rsp+0x10]
    0x213636b: setl   BYTE PTR [rsp+0x18]
    0x2136370: mov    DWORD PTR [rsp+0x8],ebp
    0x2136374: mov    r13,r15
    0x2136377: mov    rdi,r13
    0x213637a: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x213637f: mov    rdi,r13
    0x2136382: lea    rsi,[rsp+0xb8]
    0x213638a: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x213638f: test   al,al
    0x2136391: jne    2136293
    0x2136397: lea    rdi,[rsp+0x88]
    0x213639f: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x21363a4: test   BYTE PTR [rsp+0x18],0x1
    0x21363a9: mov    r14,QWORD PTR [rsp+0x28]
    0x21363ae: mov    r15,QWORD PTR [rsp+0x38]
    0x21363b3: mov    rbp,QWORD PTR [rsp+0x40]
    0x21363b8: je     213645a
    0x21363be: test   al,al
    0x21363c0: je     213645a
    0x21363c6: mov    esi,DWORD PTR [rbx]
    0x21363c8: lea    r12,[rsp+0xd0]
    0x21363d0: mov    rdi,r12
    0x21363d3: call   1e5ee30 <GameCore::AI::HomelandUnit::SetID(unsigned int)@plt>
    0x21363d8: xor    esi,esi
    0x21363da: mov    rdi,r12
    0x21363dd: call   1e6a110 <GameCore::AI::HomelandUnit::SetMarkComplete(bool)@plt>
    0x21363e2: mov    esi,DWORD PTR [rsp+0x88]
    0x21363e9: mov    edx,DWORD PTR [rsp+0x8c]
    0x21363f0: mov    ecx,0x1000
    0x21363f5: mov    rdi,r13
    0x21363f8: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x21363fd: mov    rdi,r12
    0x2136400: mov    rsi,r13
    0x2136403: call   1f35bd0 <GameCore::AI::HomelandUnit::SetUnitOrder(GameCore::Unit::Operations::Request const&)@plt>
    0x2136408: mov    rdi,rbp
    0x213640b: mov    rsi,r12
    0x213640e: call   1e03430 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::HomelandUnit const&)@plt>
    0x2136413: mov    rdi,r13
    0x2136416: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x213641b: jmp    213645a
    0x213641d: nop    DWORD PTR [rax]
    0x2136420: mov    rdi,QWORD PTR [r14+0xa0]
    0x2136427: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x213642c: mov    esi,DWORD PTR [rbx]
    0x213642e: mov    rdi,rax
    0x2136431: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2136436: mov    r12,rax
    0x2136439: test   r12,r12
    0x213643c: je     213645a
    0x213643e: mov    rdi,r12
    0x2136441: call   1fa4020 <GameCore::Unit::IInstance::IsHuman() const@plt>
    0x2136446: test   al,al
    0x2136448: jne    213645a
    0x213644a: mov    rdi,r12
    0x213644d: call   1f73000 <GameCore::Unit::IInstance::GetAIType() const@plt>
    0x2136452: test   eax,eax
    0x2136454: je     2136221
    0x213645a: add    rbx,0x4
    0x213645e: mov    rdi,r15
    0x2136461: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2136466: cmp    rbx,rax
    0x2136469: jne    2136420
    0x213646b: jmp    2136a15
    0x2136470: mov    rdi,r15
    0x2136473: call   1edf780 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedVector()@plt>
    0x2136478: mov    esi,0x24
    0x213647d: mov    rdi,r15
    0x2136480: call   1ea10e0 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::reserve(unsigned int)@plt>
    0x2136485: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x213648a: mov    QWORD PTR [rsp+0x8],rax
    0x213648f: mov    rbp,QWORD PTR [rsp+0x10]
    0x2136494: mov    rdi,rbp
    0x2136497: call   1e47e90 <GameCore::AI::Planning::Instance::begin() const@plt>
    0x213649c: mov    r15,rax
    0x213649f: mov    rdi,rbp
    0x21364a2: call   1eb6950 <GameCore::AI::Planning::Instance::end() const@plt>
    0x21364a7: mov    r14,rax
    0x21364aa: cmp    r15,r14
    0x21364ad: je     2136562
    0x21364b3: mov    DWORD PTR [rsp+0x10],0x0
    0x21364bb: cmp    DWORD PTR [r15+0x8],0x1
    0x21364c0: ja     213650e
    0x21364c2: mov    rdi,QWORD PTR [rsp+0x8]
    0x21364c7: mov    rax,QWORD PTR [rdi]
    0x21364ca: mov    rsi,r15
    0x21364cd: call   QWORD PTR [rax+0x78]
    0x21364d0: mov    r13,rax
    0x21364d3: mov    rdi,r12
    0x21364d6: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x21364db: mov    rdi,QWORD PTR [rsp+0x8]
    0x21364e0: mov    rsi,r15
    0x21364e3: mov    rdx,rax
    0x21364e6: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x21364eb: mov    ebp,eax
    0x21364ed: mov    rdi,r13
    0x21364f0: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x21364f5: cmp    eax,0xffffffff
    0x21364f8: lea    edx,[rbp+rbp*4+0x0]
    0x21364fc: cmovne edx,ebp
    0x21364ff: lea    rdi,[rsp+0x50]
    0x2136504: mov    rsi,r15
    0x2136507: call   1edb3f0 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::push_back(GameCore::PlotCoord const&, int)@plt>
    0x213650c: jmp    2136555
    0x213650e: mov    rdi,r12
    0x2136511: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2136516: mov    edi,eax
    0x2136518: mov    rsi,r15
    0x213651b: call   1ec0cc0 <GameCore::City::Placement::IsValidFoundLocation(GameCore::PlayerTypes, GameCore::PlotCoord const&)@plt>
    0x2136520: test   eax,eax
    0x2136522: je     2136555
    0x2136524: test   BYTE PTR [rsp+0x10],0x1
    0x2136529: jne    213653b
    0x213652b: mov    al,0x1
    0x213652d: mov    DWORD PTR [rsp+0x10],eax
    0x2136531: lea    rdi,[rsp+0x50]
    0x2136536: call   1f85c50 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::clear()@plt>
    0x213653b: mov    eax,0x64
    0x2136540: xor    edx,edx
    0x2136542: div    DWORD PTR [r15+0x8]
    0x2136546: lea    rdi,[rsp+0x50]
    0x213654b: mov    rsi,r15
    0x213654e: mov    edx,eax
    0x2136550: call   1edb3f0 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::push_back(GameCore::PlotCoord const&, int)@plt>
    0x2136555: add    r15,0x10
    0x2136559: cmp    r14,r15
    0x213655c: jne    21364bb
    0x2136562: lea    rbp,[rsp+0x50]
    0x2136567: mov    rdi,rbp
    0x213656a: call   1fab6c0 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::size() const@plt>
    0x213656f: test   eax,eax
    0x2136571: jle    21366ca
    0x2136577: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x213657c: xor    ecx,ecx
    0x213657e: lea    r14,[rsp+0xb8]
    0x2136586: mov    rdi,r14
    0x2136589: mov    rsi,rax
    0x213658c: mov    rdx,QWORD PTR [rip+0x19e60b5]        # 3b1c648 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)+0x1b37408>
    0x2136593: call   1f03f80 <fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short> fastdelegate::MakeDelegate<GameCore::Game::Instance, GameCore::Game::Instance, unsigned short, char const*, unsigned short>(GameCore::Game::Instance*, unsigned short (GameCore::Game::Instance::*)(unsigned short, char const*))@plt>
    0x2136598: lea    rdi,[rsp+0x48]
    0x213659d: mov    rsi,rbp
    0x21365a0: mov    rdx,r14
    0x21365a3: lea    rcx,[rip+0xcf3d66]        # 2e2a310 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0xf0>
    0x21365aa: call   1ec6300 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::ChooseByWeight(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)@plt>
    0x21365af: mov    esi,DWORD PTR [rbx]
    0x21365b1: lea    r14,[rsp+0xd0]
    0x21365b9: mov    rdi,r14
    0x21365bc: call   1e5ee30 <GameCore::AI::HomelandUnit::SetID(unsigned int)@plt>
    0x21365c1: mov    esi,0x1
    0x21365c6: mov    rdi,r14
    0x21365c9: call   1e6a110 <GameCore::AI::HomelandUnit::SetMarkComplete(bool)@plt>
    0x21365ce: mov    esi,DWORD PTR [rsp+0x48]
    0x21365d2: mov    edx,DWORD PTR [rsp+0x4c]
    0x21365d6: xor    ecx,ecx
    0x21365d8: lea    rbp,[rsp+0x88]
    0x21365e0: mov    rdi,rbp
    0x21365e3: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x21365e8: mov    rdi,r14
    0x21365eb: mov    rsi,rbp
    0x21365ee: call   1f35bd0 <GameCore::AI::HomelandUnit::SetUnitOrder(GameCore::Unit::Operations::Request const&)@plt>
    0x21365f3: mov    rdi,QWORD PTR [rsp+0x18]
    0x21365f8: mov    rsi,r14
    0x21365fb: call   1e03430 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::HomelandUnit const&)@plt>
    0x2136600: cmp    QWORD PTR [rsp],0x0
    0x2136605: je     21366b8
    0x213660b: mov    rdi,QWORD PTR [rsp]
    0x213660f: mov    rax,QWORD PTR [rdi]
    0x2136612: call   QWORD PTR [rax+0x38]
    0x2136615: test   al,al
    0x2136617: je     21366b8
    0x213661d: mov    rax,QWORD PTR [rsp]
    0x2136621: mov    rax,QWORD PTR [rax]
    0x2136624: mov    r13,QWORD PTR [rax+0x10]
    0x2136628: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x213662d: mov    rdi,rax
    0x2136630: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2136635: mov    r14d,eax
    0x2136638: mov    rax,QWORD PTR [rsp+0x28]
    0x213663d: mov    rdi,QWORD PTR [rax+0xa0]
    0x2136644: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2136649: mov    r15d,eax
    0x213664c: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2136651: mov    rbp,rax
    0x2136654: mov    rdi,r12
    0x2136657: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x213665c: mov    rdi,rbp
    0x213665f: mov    esi,eax
    0x2136661: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2136666: mov    rdi,rax
    0x2136669: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x213666e: mov    rbp,rax
    0x2136671: mov    rdi,r12
    0x2136674: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2136679: mov    r10d,eax
    0x213667c: mov    r11d,DWORD PTR [rsp+0x48]
    0x2136681: mov    r12d,DWORD PTR [rsp+0x4c]
    0x2136686: sub    rsp,0x8
    0x213668a: mov    eax,0x0
    0x213668f: mov    rdi,QWORD PTR [rsp+0x8]
    0x2136694: lea    rsi,[rip+0xcf3c91]        # 2e2a32c <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x10c>
    0x213669b: mov    edx,r14d
    0x213669e: mov    ecx,r15d
    0x21366a1: lea    r8,[rip+0xcf3c68]        # 2e2a310 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0xf0>
    0x21366a8: mov    r9,rbp
    0x21366ab: push   r12
    0x21366ad: push   r11
    0x21366af: push   r10
    0x21366b1: call   r13
    0x21366b4: add    rsp,0x20
    0x21366b8: lea    rdi,[rsp+0x88]
    0x21366c0: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x21366c5: lea    rbp,[rsp+0x50]
    0x21366ca: mov    rdi,rbp
    0x21366cd: call   1e8e1f0 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::~WeightedVector()@plt>
    0x21366d2: jmp    21369e7
    0x21366d7: nop    WORD PTR [rax+rax*1+0x0]
    0x21366e0: mov    rdi,QWORD PTR [r14+0xa0]
    0x21366e7: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21366ec: mov    esi,DWORD PTR [rbx]
    0x21366ee: mov    rdi,rax
    0x21366f1: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x21366f6: mov    r12,rax
    0x21366f9: test   r12,r12
    0x21366fc: je     2136a00
    0x2136702: mov    rdi,r12
    0x2136705: call   1fa4020 <GameCore::Unit::IInstance::IsHuman() const@plt>
    0x213670a: test   al,al
    0x213670c: jne    2136a00
    0x2136712: mov    rdi,r12
    0x2136715: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x213671a: mov    rdi,r15
    0x213671d: mov    esi,eax
    0x213671f: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2136724: mov    rdi,rax
    0x2136727: call   1f7c3a0 <GameCore::Definition::Unit::IsFoundCity() const@plt>
    0x213672c: test   al,al
    0x213672e: je     2136a00
    0x2136734: mov    rdi,QWORD PTR [r14+0xa0]
    0x213673b: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x2136740: mov    r13,rax
    0x2136743: mov    rdi,r12
    0x2136746: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x213674b: mov    QWORD PTR [rsp+0x10],rax
    0x2136750: lea    rdi,[rsp+0x20]
    0x2136755: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x213675a: xor    esi,esi
    0x213675c: lea    rdi,[rsp+0x30]
    0x2136761: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2136766: mov    rdi,r12
    0x2136769: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x213676e: mov    QWORD PTR [rsp+0x38],rbp
    0x2136773: mov    QWORD PTR [rsp+0x40],r15
    0x2136778: mov    QWORD PTR [rsp+0x28],r14
    0x213677d: test   rax,rax
    0x2136780: je     2136790
    0x2136782: mov    rdi,rax
    0x2136785: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x213678a: mov    DWORD PTR [rsp+0x8],eax
    0x213678e: jmp    2136798
    0x2136790: mov    DWORD PTR [rsp+0x8],0x0
    0x2136798: mov    rbp,QWORD PTR [rsp+0x10]
    0x213679d: mov    rdi,rbp
    0x21367a0: call   1e47e90 <GameCore::AI::Planning::Instance::begin() const@plt>
    0x21367a5: mov    r14,rax
    0x21367a8: mov    rdi,rbp
    0x21367ab: call   1eb6950 <GameCore::AI::Planning::Instance::end() const@plt>
    0x21367b0: mov    rbp,rax
    0x21367b3: cmp    r14,rbp
    0x21367b6: je     213680b
    0x21367b8: nop    DWORD PTR [rax+rax*1+0x0]
    0x21367c0: cmp    DWORD PTR [r14+0x8],0x1
    0x21367c5: ja     2136802
    0x21367c7: lea    r15,[rsp+0x50]
    0x21367cc: mov    rdi,r15
    0x21367cf: mov    rsi,r13
    0x21367d2: mov    rdx,r14
    0x21367d5: call   1ebf090 <GameCore::AI::GrandStrategic::GetSettleScoreFor(GameCore::PlotCoord const&) const@plt>
    0x21367da: mov    rdi,r15
    0x21367dd: lea    rsi,[rsp+0x30]
    0x21367e2: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21367e7: test   al,al
    0x21367e9: je     2136802
    0x21367eb: lea    rdi,[rsp+0x30]
    0x21367f0: lea    rsi,[rsp+0x50]
    0x21367f5: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21367fa: mov    rax,QWORD PTR [r14]
    0x21367fd: mov    QWORD PTR [rsp+0x20],rax
    0x2136802: add    r14,0x10
    0x2136806: cmp    rbp,r14
    0x2136809: jne    21367c0
    0x213680b: cmp    BYTE PTR [rsp+0x8],0x0
    0x2136810: lea    r14,[rsp+0x20]
    0x2136815: je     2136837
    0x2136817: lea    rdi,[rsp+0xb0]
    0x213681f: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2136824: mov    rdi,r13
    0x2136827: mov    rsi,r14
    0x213682a: lea    rdx,[rsp+0xb0]
    0x2136832: call   1e7dbc0 <GameCore::AI::GrandStrategic::GetBestSettleLocation(GameCore::PlotCoord&, GameCore::PlotCoord) const@plt>
    0x2136837: mov    rdi,r14
    0x213683a: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x213683f: test   al,al
    0x2136841: lea    rbp,[rsp+0xd0]
    0x2136849: lea    r15,[rsp+0x50]
    0x213684e: je     2136896
    0x2136850: mov    esi,DWORD PTR [rbx]
    0x2136852: mov    rdi,rbp
    0x2136855: call   1e5ee30 <GameCore::AI::HomelandUnit::SetID(unsigned int)@plt>
    0x213685a: xor    esi,esi
    0x213685c: mov    rdi,rbp
    0x213685f: call   1e6a110 <GameCore::AI::HomelandUnit::SetMarkComplete(bool)@plt>
    0x2136864: mov    esi,DWORD PTR [rsp+0x20]
    0x2136868: mov    edx,DWORD PTR [rsp+0x24]
    0x213686c: xor    ecx,ecx
    0x213686e: mov    rdi,r15
    0x2136871: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x2136876: mov    rdi,rbp
    0x2136879: mov    rsi,r15
    0x213687c: call   1f35bd0 <GameCore::AI::HomelandUnit::SetUnitOrder(GameCore::Unit::Operations::Request const&)@plt>
    0x2136881: mov    rdi,QWORD PTR [rsp+0x18]
    0x2136886: mov    rsi,rbp
    0x2136889: call   1e03430 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::HomelandUnit const&)@plt>
    0x213688e: mov    rdi,r15
    0x2136891: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x2136896: mov    rdi,r14
    0x2136899: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x213689e: test   al,al
    0x21368a0: jne    21368d3
    0x21368a2: mov    rdi,r12
    0x21368a5: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x21368aa: mov    ebp,eax
    0x21368ac: mov    rdi,r12
    0x21368af: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x21368b4: mov    edi,ebp
    0x21368b6: mov    rsi,rax
    0x21368b9: call   1ec0cc0 <GameCore::City::Placement::IsValidFoundLocation(GameCore::PlayerTypes, GameCore::PlotCoord const&)@plt>
    0x21368be: test   eax,eax
    0x21368c0: lea    rbp,[rsp+0xd0]
    0x21368c8: lea    r15,[rsp+0x50]
    0x21368cd: je     2136470
    0x21368d3: mov    esi,DWORD PTR [rbx]
    0x21368d5: mov    rdi,rbp
    0x21368d8: call   1e5ee30 <GameCore::AI::HomelandUnit::SetID(unsigned int)@plt>
    0x21368dd: mov    esi,0x1
    0x21368e2: mov    rdi,rbp
    0x21368e5: call   1e6a110 <GameCore::AI::HomelandUnit::SetMarkComplete(bool)@plt>
    0x21368ea: mov    rdi,r15
    0x21368ed: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x21368f2: lea    rdi,[rsp+0xa8]
    0x21368fa: mov    rsi,r12
    0x21368fd: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2136902: lea    rdi,[rsp+0xa8]
    0x213690a: lea    rsi,[rsp+0x50]
    0x213690f: call   1ee1e60 <GameCore::Unit::Operations::FoundCity::MakeRequest(GameCore::Player::UnitID, GameCore::Unit::Operations::Request*)@plt>
    0x2136914: lea    rbp,[rsp+0xd0]
    0x213691c: mov    rdi,rbp
    0x213691f: lea    rsi,[rsp+0x50]
    0x2136924: call   1f35bd0 <GameCore::AI::HomelandUnit::SetUnitOrder(GameCore::Unit::Operations::Request const&)@plt>
    0x2136929: mov    rdi,QWORD PTR [rsp+0x18]
    0x213692e: mov    rsi,rbp
    0x2136931: call   1e03430 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::HomelandUnit const&)@plt>
    0x2136936: cmp    QWORD PTR [rsp],0x0
    0x213693b: je     21369dd
    0x2136941: mov    rdi,QWORD PTR [rsp]
    0x2136945: mov    rax,QWORD PTR [rdi]
    0x2136948: call   QWORD PTR [rax+0x38]
    0x213694b: test   al,al
    0x213694d: je     21369dd
    0x2136953: mov    rax,QWORD PTR [rsp]
    0x2136957: mov    rax,QWORD PTR [rax]
    0x213695a: mov    r13,QWORD PTR [rax+0x10]
    0x213695e: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2136963: mov    rdi,rax
    0x2136966: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x213696b: mov    r14d,eax
    0x213696e: mov    rax,QWORD PTR [rsp+0x28]
    0x2136973: mov    rdi,QWORD PTR [rax+0xa0]
    0x213697a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x213697f: mov    r15d,eax
    0x2136982: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2136987: mov    rbp,rax
    0x213698a: mov    rdi,r12
    0x213698d: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2136992: mov    rdi,rbp
    0x2136995: mov    esi,eax
    0x2136997: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x213699c: mov    rdi,rax
    0x213699f: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x21369a4: mov    rbp,rax
    0x21369a7: mov    rdi,r12
    0x21369aa: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x21369af: mov    r10d,eax
    0x21369b2: sub    rsp,0x8
    0x21369b6: xor    eax,eax
    0x21369b8: mov    rdi,QWORD PTR [rsp+0x8]
    0x21369bd: lea    rsi,[rip+0xcf391d]        # 2e2a2e1 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0xc1>
    0x21369c4: mov    edx,r14d
    0x21369c7: mov    ecx,r15d
    0x21369ca: lea    r8,[rip+0xcf3928]        # 2e2a2f9 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0xd9>
    0x21369d1: mov    r9,rbp
    0x21369d4: push   r10
    0x21369d6: call   r13
    0x21369d9: add    rsp,0x10
    0x21369dd: lea    rdi,[rsp+0x50]
    0x21369e2: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x21369e7: mov    r14,QWORD PTR [rsp+0x28]
    0x21369ec: mov    r15,QWORD PTR [rsp+0x40]
    0x21369f1: mov    rbp,QWORD PTR [rsp+0x38]
    0x21369f6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2136a00: add    rbx,0x4
    0x2136a04: mov    rdi,rbp
    0x2136a07: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2136a0c: cmp    rbx,rax
    0x2136a0f: jne    21366e0
    0x2136a15: mov    rdi,r14
    0x2136a18: call   1f7a950 <GameCore::AI::Homeland::ExecuteCurrentMoves()@plt>
    0x2136a1d: lea    rdi,[rsp+0xd0]
    0x2136a25: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x2136a2a: add    rsp,0x158
    0x2136a31: pop    rbx
    0x2136a32: pop    r12
    0x2136a34: pop    r13
    0x2136a36: pop    r14
    0x2136a38: pop    r15
    0x2136a3a: pop    rbp
    0x2136a3b: ret
    0x2136a3c: jmp    2136ad3
    0x2136a41: jmp    2136ad3
    0x2136a46: jmp    2136ad3
    0x2136a4b: jmp    2136a83
    0x2136a4d: jmp    2136a83
    0x2136a4f: jmp    2136a83
    0x2136a51: jmp    2136a83
    0x2136a53: mov    rbx,rax
    0x2136a56: lea    rdi,[rsp+0x88]
    0x2136a5e: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x2136a63: jmp    2136a86
    0x2136a65: jmp    2136a83
    0x2136a67: jmp    2136a83
    0x2136a69: jmp    2136a83
    0x2136a6b: jmp    2136a83
    0x2136a6d: jmp    2136ad3
    0x2136a6f: jmp    2136a83
    0x2136a71: mov    rbx,rax
    0x2136a74: jmp    2136aab
    0x2136a76: jmp    2136ad3
    0x2136a78: mov    rbx,rax
    0x2136a7b: jmp    2136aab
    0x2136a7d: jmp    2136ad3
    0x2136a7f: jmp    2136ad3
    0x2136a81: jmp    2136a83
    0x2136a83: mov    rbx,rax
    0x2136a86: lea    rdi,[rsp+0x50]
    0x2136a8b: call   1e8e1f0 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::~WeightedVector()@plt>
    0x2136a90: jmp    2136ad6
    0x2136a92: jmp    2136ad3
    0x2136a94: jmp    2136ad3
    0x2136a96: jmp    2136ad3
    0x2136a98: jmp    2136ad3
    0x2136a9a: jmp    2136ad3
    0x2136a9c: jmp    2136ad3
    0x2136a9e: jmp    2136ad3
    0x2136aa0: jmp    2136ad3
    0x2136aa2: jmp    2136ad3
    0x2136aa4: jmp    2136ad3
    0x2136aa6: jmp    2136ad3
    0x2136aa8: mov    rbx,rax
    0x2136aab: lea    rdi,[rsp+0x50]
    0x2136ab0: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x2136ab5: jmp    2136ad6
    0x2136ab7: mov    rbx,rax
    0x2136aba: lea    rdi,[rsp+0x120]
    0x2136ac2: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x2136ac7: jmp    2136ad6
    0x2136ac9: jmp    2136ad3
    0x2136acb: jmp    2136ad3
    0x2136acd: jmp    2136ad3
    0x2136acf: jmp    2136ad3
    0x2136ad1: jmp    2136ad3
    0x2136ad3: mov    rbx,rax
    0x2136ad6: lea    rdi,[rsp+0xd0]
    0x2136ade: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x2136ae3: mov    rdi,rbx
    0x2136ae6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2136150";
}
// XP2 pending 0x21391d0
void GameCore::AI::Homeland::PlotFoundNationalPark() {
    /* XP2 assembly
    0x21391d0: push   rbp
    0x21391d1: push   r15
    0x21391d3: push   r14
    0x21391d5: push   r13
    0x21391d7: push   r12
    0x21391d9: push   rbx
    0x21391da: sub    rsp,0xb8
    0x21391e1: mov    r15,rdi
    0x21391e4: lea    rdi,[rsp+0x68]
    0x21391e9: call   1e7f520 <GameCore::AI::HomelandUnit::HomelandUnit()@plt>
    0x21391ee: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x21391f3: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21391f8: mov    r14,rax
    0x21391fb: lea    rbp,[r15+0x130]
    0x2139202: mov    rdi,rbp
    0x2139205: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x213920a: mov    rbx,rax
    0x213920d: mov    rdi,rbp
    0x2139210: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2139215: mov    r12,rax
    0x2139218: cmp    rbx,r12
    0x213921b: je     213946d
    0x2139221: lea    rax,[r15+0x148]
    0x2139228: mov    QWORD PTR [rsp+0x20],rax
    0x213922d: nop    DWORD PTR [rax]
    0x2139230: mov    r13d,DWORD PTR [rbx]
    0x2139233: mov    rdi,QWORD PTR [r15+0xa0]
    0x213923a: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x213923f: mov    rdi,rax
    0x2139242: mov    esi,r13d
    0x2139245: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x213924a: mov    rbp,rax
    0x213924d: test   rbp,rbp
    0x2139250: je     2139460
    0x2139256: mov    rdi,rbp
    0x2139259: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x213925e: test   al,al
    0x2139260: jne    2139460
    0x2139266: mov    rdi,rbp
    0x2139269: call   1fa4020 <GameCore::Unit::IInstance::IsHuman() const@plt>
    0x213926e: test   al,al
    0x2139270: jne    2139460
    0x2139276: mov    rdi,rbp
    0x2139279: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x213927e: mov    rdi,rax
    0x2139281: call   1ed3200 <GameCore::Definition::Unit::GetParkCharges() const@plt>
    0x2139286: test   eax,eax
    0x2139288: jle    2139460
    0x213928e: mov    rdi,QWORD PTR [r15+0xa0]
    0x2139295: call   1f0a220 <GameCore::Player::Instance::GetCultureAI()@plt>
    0x213929a: mov    rdi,rax
    0x213929d: call   1e179e0 <GameCore::AI::CultureAi::GetBestParkSpot() const@plt>
    0x21392a2: test   eax,eax
    0x21392a4: js     2139460
    0x21392aa: mov    rcx,QWORD PTR [r14]
    0x21392ad: mov    rdi,r14
    0x21392b0: mov    esi,eax
    0x21392b2: call   QWORD PTR [rcx+0x48]
    0x21392b5: mov    QWORD PTR [rsp+0x8],r12
    0x21392ba: mov    QWORD PTR [rsp+0x18],r14
    0x21392bf: mov    rdi,rax
    0x21392c2: mov    r12,rax
    0x21392c5: call   1fb9140 <GameCore::Map::Plot::Instance::IsImpassable() const@plt>
    0x21392ca: test   al,al
    0x21392cc: je     2139358
    0x21392d2: lea    r14,[rsp+0x28]
    0x21392d7: mov    rdi,r14
    0x21392da: mov    QWORD PTR [rsp+0x10],r12
    0x21392df: mov    rsi,r12
    0x21392e2: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x21392e7: xor    edx,edx
    0x21392e9: mov    rdi,QWORD PTR [rsp+0x18]
    0x21392ee: mov    rsi,r14
    0x21392f1: call   1e57500 <GameCore::Map::IInstance::GetAdjacentPlot(GameCore::PlotCoord const&, GameCore::DirectionTypes) const@plt>
    0x21392f6: mov    r14,rax
    0x21392f9: test   r14,r14
    0x21392fc: mov    r12,QWORD PTR [rsp+0x8]
    0x2139301: je     213930f
    0x2139303: mov    rdi,r14
    0x2139306: call   1fb9140 <GameCore::Map::Plot::Instance::IsImpassable() const@plt>
    0x213930b: test   al,al
    0x213930d: je     2139360
    0x213930f: lea    r14,[rsp+0x28]
    0x2139314: mov    rdi,r14
    0x2139317: mov    rsi,QWORD PTR [rsp+0x10]
    0x213931c: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2139321: mov    edx,0x5
    0x2139326: mov    rdi,QWORD PTR [rsp+0x18]
    0x213932b: mov    rsi,r14
    0x213932e: call   1e57500 <GameCore::Map::IInstance::GetAdjacentPlot(GameCore::PlotCoord const&, GameCore::DirectionTypes) const@plt>
    0x2139333: mov    r14,QWORD PTR [rsp+0x10]
    0x2139338: test   rax,rax
    0x213933b: je     2139360
    0x213933d: mov    rdi,rax
    0x2139340: mov    r14,rax
    0x2139343: call   1fb9140 <GameCore::Map::Plot::Instance::IsImpassable() const@plt>
    0x2139348: test   al,al
    0x213934a: mov    rax,QWORD PTR [rsp+0x10]
    0x213934f: cmove  rax,r14
    0x2139353: mov    r14,rax
    0x2139356: jmp    2139360
    0x2139358: mov    r14,r12
    0x213935b: mov    r12,QWORD PTR [rsp+0x8]
    0x2139360: mov    rdi,rsp
    0x2139363: mov    rsi,r14
    0x2139366: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213936b: mov    rdi,rbp
    0x213936e: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x2139373: test   rax,rax
    0x2139376: je     213939d
    0x2139378: mov    edx,0x1
    0x213937d: mov    ecx,0x1
    0x2139382: xor    r8d,r8d
    0x2139385: xor    r9d,r9d
    0x2139388: mov    rdi,rax
    0x213938b: mov    rsi,rsp
    0x213938e: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x2139393: mov    r14d,eax
    0x2139396: lea    rbp,[rsp+0x68]
    0x213939b: jmp    21393a5
    0x213939d: xor    r14d,r14d
    0x21393a0: lea    rbp,[rsp+0x68]
    0x21393a5: mov    rdi,rbp
    0x21393a8: mov    esi,r13d
    0x21393ab: call   1e5ee30 <GameCore::AI::HomelandUnit::SetID(unsigned int)@plt>
    0x21393b0: mov    DWORD PTR [rsp+0x8],r14d
    0x21393b5: mov    eax,r14d
    0x21393b8: xor    al,0x1
    0x21393ba: movzx  esi,al
    0x21393bd: mov    rdi,rbp
    0x21393c0: call   1e6a110 <GameCore::AI::HomelandUnit::SetMarkComplete(bool)@plt>
    0x21393c5: mov    esi,DWORD PTR [rsp]
    0x21393c8: mov    edx,DWORD PTR [rsp+0x4]
    0x21393cc: xor    ecx,ecx
    0x21393ce: lea    r14,[rsp+0x28]
    0x21393d3: mov    rdi,r14
    0x21393d6: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x21393db: mov    rdi,rbp
    0x21393de: mov    rsi,r14
    0x21393e1: call   1f35bd0 <GameCore::AI::HomelandUnit::SetUnitOrder(GameCore::Unit::Operations::Request const&)@plt>
    0x21393e6: mov    rdi,QWORD PTR [rsp+0x20]
    0x21393eb: mov    rsi,rbp
    0x21393ee: call   1e03430 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::HomelandUnit const&)@plt>
    0x21393f3: cmp    BYTE PTR [rsp+0x8],0x0
    0x21393f8: lea    r14,[rsp+0x48]
    0x21393fd: je     2139446
    0x21393ff: mov    rdi,rbp
    0x2139402: mov    esi,r13d
    0x2139405: call   1e5ee30 <GameCore::AI::HomelandUnit::SetID(unsigned int)@plt>
    0x213940a: mov    esi,0x1
    0x213940f: mov    rdi,rbp
    0x2139412: call   1e6a110 <GameCore::AI::HomelandUnit::SetMarkComplete(bool)@plt>
    0x2139417: mov    esi,DWORD PTR [rsp]
    0x213941a: mov    edx,DWORD PTR [rsp+0x4]
    0x213941e: mov    rdi,r14
    0x2139421: call   1e75a30 <GameCore::Unit::Operations::DesignatePark::MakeRequest(int, int)@plt>
    0x2139426: mov    rdi,rbp
    0x2139429: mov    rsi,r14
    0x213942c: call   1f35bd0 <GameCore::AI::HomelandUnit::SetUnitOrder(GameCore::Unit::Operations::Request const&)@plt>
    0x2139431: mov    rdi,QWORD PTR [rsp+0x20]
    0x2139436: mov    rsi,rbp
    0x2139439: call   1e03430 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::HomelandUnit const&)@plt>
    0x213943e: mov    rdi,r14
    0x2139441: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x2139446: lea    rdi,[rsp+0x28]
    0x213944b: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x2139450: mov    r14,QWORD PTR [rsp+0x18]
    0x2139455: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2139460: add    rbx,0x4
    0x2139464: cmp    r12,rbx
    0x2139467: jne    2139230
    0x213946d: mov    rdi,r15
    0x2139470: call   1f7a950 <GameCore::AI::Homeland::ExecuteCurrentMoves()@plt>
    0x2139475: lea    rdi,[rsp+0x68]
    0x213947a: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x213947f: add    rsp,0xb8
    0x2139486: pop    rbx
    0x2139487: pop    r12
    0x2139489: pop    r13
    0x213948b: pop    r14
    0x213948d: pop    r15
    0x213948f: pop    rbp
    0x2139490: ret
    0x2139491: jmp    21394c3
    0x2139493: jmp    21394c3
    0x2139495: mov    rbx,rax
    0x2139498: lea    rdi,[rsp+0x48]
    0x213949d: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x21394a2: jmp    21394ad
    0x21394a4: jmp    21394aa
    0x21394a6: jmp    21394c3
    0x21394a8: jmp    21394c3
    0x21394aa: mov    rbx,rax
    0x21394ad: lea    rdi,[rsp+0x28]
    0x21394b2: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x21394b7: jmp    21394c6
    0x21394b9: jmp    21394c3
    0x21394bb: jmp    21394c3
    0x21394bd: jmp    21394c3
    0x21394bf: jmp    21394c3
    0x21394c1: jmp    21394c3
    0x21394c3: mov    rbx,rax
    0x21394c6: lea    rdi,[rsp+0x68]
    0x21394cb: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x21394d0: mov    rdi,rbx
    0x21394d3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21391d0";
}
// XP2 pending 0x2136de0
void GameCore::AI::Homeland::PlotGoodyHutMoves() {
    /* XP2 assembly
    0x2136de0: push   rbp
    0x2136de1: push   r15
    0x2136de3: push   r14
    0x2136de5: push   r13
    0x2136de7: push   r12
    0x2136de9: push   rbx
    0x2136dea: sub    rsp,0xb8
    0x2136df1: mov    r13,rdi
    0x2136df4: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2136df9: mov    QWORD PTR [rsp+0x38],rax
    0x2136dfe: mov    rdi,QWORD PTR [r13+0xa0]
    0x2136e05: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2136e0a: mov    rdi,rax
    0x2136e0d: call   1f0e640 <GameCore::AI::Targets::begin() const@plt>
    0x2136e12: mov    rbp,rax
    0x2136e15: mov    rdi,QWORD PTR [r13+0xa0]
    0x2136e1c: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2136e21: mov    rdi,rax
    0x2136e24: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x2136e29: cmp    rbp,rax
    0x2136e2c: je     21370c6
    0x2136e32: lea    rax,[r13+0x130]
    0x2136e39: mov    QWORD PTR [rsp+0x30],rax
    0x2136e3e: lea    rax,[r13+0x148]
    0x2136e45: mov    QWORD PTR [rsp+0x20],rax
    0x2136e4a: nop    WORD PTR [rax+rax*1+0x0]
    0x2136e50: mov    QWORD PTR [rsp+0x10],rbp
    0x2136e55: mov    eax,DWORD PTR [rbp+0x0]
    0x2136e58: mov    rcx,QWORD PTR [rip+0x19d6879]        # 3b0d6d8 <GameCore::AI::TARGET_GOODY_HUT-0xf31f8>
    0x2136e5f: cmp    eax,DWORD PTR [rcx]
    0x2136e61: jne    21370a0
    0x2136e67: mov    rbp,QWORD PTR [rsp+0x30]
    0x2136e6c: mov    rdi,rbp
    0x2136e6f: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2136e74: mov    r12,rax
    0x2136e77: mov    rdi,rbp
    0x2136e7a: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2136e7f: mov    rbx,rax
    0x2136e82: cmp    r12,rbx
    0x2136e85: je     21370a0
    0x2136e8b: mov    rax,QWORD PTR [rsp+0x10]
    0x2136e90: lea    rax,[rax+0x4]
    0x2136e94: mov    QWORD PTR [rsp+0x28],rax
    0x2136e99: mov    DWORD PTR [rsp+0xc],0x0
    0x2136ea1: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x2136ea9: mov    DWORD PTR [rsp+0x8],0x0
    0x2136eb1: mov    QWORD PTR [rsp+0x18],rbx
    0x2136eb6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2136ec0: mov    ebp,DWORD PTR [r12]
    0x2136ec4: mov    rdi,QWORD PTR [r13+0xa0]
    0x2136ecb: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2136ed0: mov    rdi,rax
    0x2136ed3: mov    esi,ebp
    0x2136ed5: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2136eda: mov    r14,rax
    0x2136edd: test   r14,r14
    0x2136ee0: je     213700c
    0x2136ee6: mov    rdi,r14
    0x2136ee9: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2136eee: test   al,al
    0x2136ef0: jne    213700c
    0x2136ef6: lea    rbx,[rsp+0x40]
    0x2136efb: mov    rdi,rbx
    0x2136efe: mov    rsi,r14
    0x2136f01: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x2136f06: xor    esi,esi
    0x2136f08: lea    r15,[rsp+0x68]
    0x2136f0d: mov    rdi,r15
    0x2136f10: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2136f15: mov    rdi,rbx
    0x2136f18: mov    rsi,r15
    0x2136f1b: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2136f20: test   al,al
    0x2136f22: je     2137007
    0x2136f28: mov    rdi,r14
    0x2136f2b: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x2136f30: test   rax,rax
    0x2136f33: je     2136fca
    0x2136f39: mov    rdi,r14
    0x2136f3c: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x2136f41: mov    edx,0x2
    0x2136f46: xor    ecx,ecx
    0x2136f48: xor    r8d,r8d
    0x2136f4b: xor    r9d,r9d
    0x2136f4e: mov    rdi,rax
    0x2136f51: mov    rsi,QWORD PTR [rsp+0x28]
    0x2136f56: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x2136f5b: test   al,al
    0x2136f5d: je     2136fca
    0x2136f5f: lea    r14,[rsp+0x68]
    0x2136f64: mov    rdi,r14
    0x2136f67: call   1e7f520 <GameCore::AI::HomelandUnit::HomelandUnit()@plt>
    0x2136f6c: mov    rdi,r14
    0x2136f6f: mov    esi,ebp
    0x2136f71: call   1e5ee30 <GameCore::AI::HomelandUnit::SetID(unsigned int)@plt>
    0x2136f76: xor    esi,esi
    0x2136f78: mov    rdi,r14
    0x2136f7b: call   1e6a110 <GameCore::AI::HomelandUnit::SetMarkComplete(bool)@plt>
    0x2136f80: mov    rax,QWORD PTR [rsp+0x10]
    0x2136f85: mov    esi,DWORD PTR [rax+0x4]
    0x2136f88: mov    edx,DWORD PTR [rax+0x8]
    0x2136f8b: xor    ecx,ecx
    0x2136f8d: lea    rbp,[rsp+0x48]
    0x2136f92: mov    rdi,rbp
    0x2136f95: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x2136f9a: mov    rdi,r14
    0x2136f9d: mov    rsi,rbp
    0x2136fa0: call   1f35bd0 <GameCore::AI::HomelandUnit::SetUnitOrder(GameCore::Unit::Operations::Request const&)@plt>
    0x2136fa5: mov    rdi,QWORD PTR [rsp+0x20]
    0x2136faa: mov    rsi,r14
    0x2136fad: call   1e03430 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::HomelandUnit const&)@plt>
    0x2136fb2: mov    rdi,rbp
    0x2136fb5: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x2136fba: mov    rdi,r14
    0x2136fbd: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x2136fc2: mov    al,0x1
    0x2136fc4: mov    DWORD PTR [rsp+0x8],eax
    0x2136fc8: jmp    2137007
    0x2136fca: mov    rdi,r14
    0x2136fcd: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2136fd2: mov    rdi,QWORD PTR [rsp+0x38]
    0x2136fd7: mov    rsi,rax
    0x2136fda: mov    rdx,QWORD PTR [rsp+0x28]
    0x2136fdf: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2136fe4: mov    esi,DWORD PTR [rsp+0x4]
    0x2136fe8: cmp    esi,0xffffffff
    0x2136feb: sete   cl
    0x2136fee: mov    edi,DWORD PTR [rsp+0xc]
    0x2136ff2: cmp    eax,edi
    0x2136ff4: setl   dl
    0x2136ff7: or     dl,cl
    0x2136ff9: cmovne edi,eax
    0x2136ffc: mov    DWORD PTR [rsp+0xc],edi
    0x2137000: cmovne esi,ebp
    0x2137003: mov    DWORD PTR [rsp+0x4],esi
    0x2137007: mov    rbx,QWORD PTR [rsp+0x18]
    0x213700c: add    r12,0x4
    0x2137010: cmp    rbx,r12
    0x2137013: jne    2136ec0
    0x2137019: test   BYTE PTR [rsp+0x8],0x1
    0x213701e: mov    r15d,DWORD PTR [rsp+0x4]
    0x2137023: jne    21370a0
    0x2137025: cmp    r15d,0xffffffff
    0x2137029: je     21370a0
    0x213702b: lea    r14,[rsp+0x68]
    0x2137030: mov    rdi,r14
    0x2137033: call   1e7f520 <GameCore::AI::HomelandUnit::HomelandUnit()@plt>
    0x2137038: mov    rdi,r14
    0x213703b: mov    esi,r15d
    0x213703e: call   1e5ee30 <GameCore::AI::HomelandUnit::SetID(unsigned int)@plt>
    0x2137043: mov    esi,0x1
    0x2137048: mov    rdi,r14
    0x213704b: call   1e6a110 <GameCore::AI::HomelandUnit::SetMarkComplete(bool)@plt>
    0x2137050: mov    rax,QWORD PTR [rsp+0x10]
    0x2137055: mov    esi,DWORD PTR [rax+0x4]
    0x2137058: mov    edx,DWORD PTR [rax+0x8]
    0x213705b: xor    ecx,ecx
    0x213705d: lea    rbp,[rsp+0x48]
    0x2137062: mov    rdi,rbp
    0x2137065: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x213706a: mov    rdi,r14
    0x213706d: mov    rsi,rbp
    0x2137070: call   1f35bd0 <GameCore::AI::HomelandUnit::SetUnitOrder(GameCore::Unit::Operations::Request const&)@plt>
    0x2137075: mov    rdi,QWORD PTR [rsp+0x20]
    0x213707a: mov    rsi,r14
    0x213707d: call   1e03430 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::HomelandUnit const&)@plt>
    0x2137082: mov    rdi,rbp
    0x2137085: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x213708a: mov    rdi,r14
    0x213708d: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x2137092: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21370a0: mov    rbp,QWORD PTR [rsp+0x10]
    0x21370a5: add    rbp,0x28
    0x21370a9: mov    rdi,QWORD PTR [r13+0xa0]
    0x21370b0: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x21370b5: mov    rdi,rax
    0x21370b8: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x21370bd: cmp    rbp,rax
    0x21370c0: jne    2136e50
    0x21370c6: mov    rdi,r13
    0x21370c9: call   1f7a950 <GameCore::AI::Homeland::ExecuteCurrentMoves()@plt>
    0x21370ce: add    rsp,0xb8
    0x21370d5: pop    rbx
    0x21370d6: pop    r12
    0x21370d8: pop    r13
    0x21370da: pop    r14
    0x21370dc: pop    r15
    0x21370de: pop    rbp
    0x21370df: ret
    0x21370e0: jmp    21370e4
    0x21370e2: jmp    21370f3
    0x21370e4: mov    rbx,rax
    0x21370e7: lea    rdi,[rsp+0x48]
    0x21370ec: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x21370f1: jmp    21370f6
    0x21370f3: mov    rbx,rax
    0x21370f6: lea    rdi,[rsp+0x68]
    0x21370fb: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x2137100: mov    rdi,rbx
    0x2137103: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2136de0";
}
// XP2 pending 0x2136af0
void GameCore::AI::Homeland::PlotGreatPersonMoves() {
    /* XP2 assembly
    0x2136af0: push   rbp
    0x2136af1: push   r15
    0x2136af3: push   r14
    0x2136af5: push   r13
    0x2136af7: push   r12
    0x2136af9: push   rbx
    0x2136afa: sub    rsp,0x68
    0x2136afe: mov    r15,rdi
    0x2136b01: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2136b06: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2136b0b: mov    rcx,QWORD PTR [rax]
    0x2136b0e: mov    esi,0xa5819a7c
    0x2136b13: mov    rdi,rax
    0x2136b16: call   QWORD PTR [rcx+0x48]
    0x2136b19: mov    QWORD PTR [rsp+0x10],rax
    0x2136b1e: lea    rbp,[r15+0x130]
    0x2136b25: mov    rdi,rbp
    0x2136b28: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2136b2d: mov    rbx,rax
    0x2136b30: mov    rdi,rbp
    0x2136b33: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2136b38: mov    r12,rax
    0x2136b3b: cmp    rbx,r12
    0x2136b3e: je     2136d9d
    0x2136b44: lea    r14,[rsp+0x48]
    0x2136b49: nop    DWORD PTR [rax+0x0]
    0x2136b50: mov    ebp,DWORD PTR [rbx]
    0x2136b52: mov    rdi,QWORD PTR [r15+0xa0]
    0x2136b59: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2136b5e: mov    rdi,rax
    0x2136b61: mov    esi,ebp
    0x2136b63: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2136b68: mov    rbp,rax
    0x2136b6b: test   rbp,rbp
    0x2136b6e: je     2136d90
    0x2136b74: mov    rdi,rbp
    0x2136b77: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2136b7c: test   al,al
    0x2136b7e: jne    2136d90
    0x2136b84: mov    rdi,rbp
    0x2136b87: call   1fa4020 <GameCore::Unit::IInstance::IsHuman() const@plt>
    0x2136b8c: test   al,al
    0x2136b8e: jne    2136d90
    0x2136b94: mov    rdi,rbp
    0x2136b97: call   1f06700 <GameCore::Unit::Instance::IsGreatPerson() const@plt>
    0x2136b9c: test   al,al
    0x2136b9e: je     2136d90
    0x2136ba4: lea    rdi,[rsp+0x28]
    0x2136ba9: call   1e918f0 <GameCore::Unit::Commands::ActivateGreatPerson::MakeRequest()@plt>
    0x2136bae: mov    rdi,r14
    0x2136bb1: call   1f82650 <GameCore::Unit::Operations::FoundReligion::MakeRequest()@plt>
    0x2136bb6: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x2136bbb: mov    r9,QWORD PTR [rax]
    0x2136bbe: xor    ecx,ecx
    0x2136bc0: xor    r8d,r8d
    0x2136bc3: mov    rdi,rax
    0x2136bc6: mov    rsi,rbp
    0x2136bc9: lea    rdx,[rsp+0x28]
    0x2136bce: call   QWORD PTR [r9+0x50]
    0x2136bd2: test   al,al
    0x2136bd4: je     2136c9a
    0x2136bda: cmp    QWORD PTR [rsp+0x10],0x0
    0x2136be0: je     2136c7f
    0x2136be6: mov    rdi,QWORD PTR [rsp+0x10]
    0x2136beb: mov    rax,QWORD PTR [rdi]
    0x2136bee: call   QWORD PTR [rax+0x38]
    0x2136bf1: test   al,al
    0x2136bf3: je     2136c7f
    0x2136bf9: mov    rax,QWORD PTR [rsp+0x10]
    0x2136bfe: mov    rax,QWORD PTR [rax]
    0x2136c01: mov    rax,QWORD PTR [rax+0x10]
    0x2136c05: mov    QWORD PTR [rsp+0x20],rax
    0x2136c0a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2136c0f: mov    rdi,rax
    0x2136c12: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2136c17: mov    DWORD PTR [rsp+0x1c],eax
    0x2136c1b: mov    rdi,QWORD PTR [r15+0xa0]
    0x2136c22: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2136c27: mov    DWORD PTR [rsp+0x18],eax
    0x2136c2b: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2136c30: mov    r13,rax
    0x2136c33: mov    rdi,rbp
    0x2136c36: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2136c3b: mov    rdi,r13
    0x2136c3e: mov    esi,eax
    0x2136c40: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2136c45: mov    rdi,rax
    0x2136c48: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x2136c4d: mov    r13,rax
    0x2136c50: mov    rdi,rbp
    0x2136c53: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2136c58: mov    DWORD PTR [rsp],eax
    0x2136c5b: xor    eax,eax
    0x2136c5d: mov    rdi,QWORD PTR [rsp+0x10]
    0x2136c62: lea    rsi,[rip+0xcf3678]        # 2e2a2e1 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0xc1>
    0x2136c69: mov    edx,DWORD PTR [rsp+0x1c]
    0x2136c6d: mov    ecx,DWORD PTR [rsp+0x18]
    0x2136c71: lea    r8,[rip+0xcf36dc]        # 2e2a354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x134>
    0x2136c78: mov    r9,r13
    0x2136c7b: call   QWORD PTR [rsp+0x20]
    0x2136c7f: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x2136c84: mov    rcx,QWORD PTR [rax]
    0x2136c87: mov    rdi,rax
    0x2136c8a: mov    rsi,rbp
    0x2136c8d: lea    rdx,[rsp+0x28]
    0x2136c92: call   QWORD PTR [rcx+0x60]
    0x2136c95: jmp    2136d7b
    0x2136c9a: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2136c9f: mov    r10,QWORD PTR [rax]
    0x2136ca2: xor    ecx,ecx
    0x2136ca4: xor    r8d,r8d
    0x2136ca7: xor    r9d,r9d
    0x2136caa: mov    rdi,rax
    0x2136cad: mov    rsi,rbp
    0x2136cb0: mov    rdx,r14
    0x2136cb3: call   QWORD PTR [r10+0x50]
    0x2136cb7: test   al,al
    0x2136cb9: je     2136d7b
    0x2136cbf: cmp    QWORD PTR [rsp+0x10],0x0
    0x2136cc5: je     2136d64
    0x2136ccb: mov    rdi,QWORD PTR [rsp+0x10]
    0x2136cd0: mov    rax,QWORD PTR [rdi]
    0x2136cd3: call   QWORD PTR [rax+0x38]
    0x2136cd6: test   al,al
    0x2136cd8: je     2136d64
    0x2136cde: mov    rax,QWORD PTR [rsp+0x10]
    0x2136ce3: mov    rax,QWORD PTR [rax]
    0x2136ce6: mov    rax,QWORD PTR [rax+0x10]
    0x2136cea: mov    QWORD PTR [rsp+0x20],rax
    0x2136cef: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2136cf4: mov    rdi,rax
    0x2136cf7: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2136cfc: mov    DWORD PTR [rsp+0x1c],eax
    0x2136d00: mov    rdi,QWORD PTR [r15+0xa0]
    0x2136d07: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2136d0c: mov    DWORD PTR [rsp+0x18],eax
    0x2136d10: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2136d15: mov    r13,rax
    0x2136d18: mov    rdi,rbp
    0x2136d1b: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2136d20: mov    rdi,r13
    0x2136d23: mov    esi,eax
    0x2136d25: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2136d2a: mov    rdi,rax
    0x2136d2d: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x2136d32: mov    r13,rax
    0x2136d35: mov    rdi,rbp
    0x2136d38: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2136d3d: mov    DWORD PTR [rsp],eax
    0x2136d40: xor    eax,eax
    0x2136d42: mov    rdi,QWORD PTR [rsp+0x10]
    0x2136d47: lea    rsi,[rip+0xcf3593]        # 2e2a2e1 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0xc1>
    0x2136d4e: mov    edx,DWORD PTR [rsp+0x1c]
    0x2136d52: mov    ecx,DWORD PTR [rsp+0x18]
    0x2136d56: lea    r8,[rip+0xcf360c]        # 2e2a369 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x149>
    0x2136d5d: mov    r9,r13
    0x2136d60: call   QWORD PTR [rsp+0x20]
    0x2136d64: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x2136d69: mov    r8,QWORD PTR [rax]
    0x2136d6c: xor    ecx,ecx
    0x2136d6e: mov    rdi,rax
    0x2136d71: mov    rsi,rbp
    0x2136d74: mov    rdx,r14
    0x2136d77: call   QWORD PTR [r8+0x68]
    0x2136d7b: mov    rdi,r14
    0x2136d7e: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x2136d83: lea    rdi,[rsp+0x28]
    0x2136d88: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x2136d8d: nop    DWORD PTR [rax]
    0x2136d90: add    rbx,0x4
    0x2136d94: cmp    r12,rbx
    0x2136d97: jne    2136b50
    0x2136d9d: mov    rdi,r15
    0x2136da0: call   1f7a950 <GameCore::AI::Homeland::ExecuteCurrentMoves()@plt>
    0x2136da5: add    rsp,0x68
    0x2136da9: pop    rbx
    0x2136daa: pop    r12
    0x2136dac: pop    r13
    0x2136dae: pop    r14
    0x2136db0: pop    r15
    0x2136db2: pop    rbp
    0x2136db3: ret
    0x2136db4: mov    rbx,rax
    0x2136db7: jmp    2136dc6
    0x2136db9: mov    rbx,rax
    0x2136dbc: lea    rdi,[rsp+0x48]
    0x2136dc1: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x2136dc6: lea    rdi,[rsp+0x28]
    0x2136dcb: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x2136dd0: mov    rdi,rbx
    0x2136dd3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2136af0";
}
// XP2 pending 0x2137110
void GameCore::AI::Homeland::PlotMissionaryMoves() {
    /* XP2 assembly
    0x2137110: push   rbp
    0x2137111: push   r15
    0x2137113: push   r14
    0x2137115: push   r13
    0x2137117: push   r12
    0x2137119: push   rbx
    0x213711a: sub    rsp,0x128
    0x2137121: mov    r13,rdi
    0x2137124: lea    rdi,[rsp+0xa0]
    0x213712c: call   1e7f520 <GameCore::AI::HomelandUnit::HomelandUnit()@plt>
    0x2137131: mov    rdi,QWORD PTR [r13+0xa0]
    0x2137138: call   1e21140 <GameCore::Player::Instance::GetReligiousAI()@plt>
    0x213713d: mov    QWORD PTR [rsp+0x98],rax
    0x2137145: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x213714a: mov    QWORD PTR [rsp+0x38],rax
    0x213714f: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2137154: mov    rcx,QWORD PTR [rax]
    0x2137157: mov    esi,0xa5819a7c
    0x213715c: mov    rdi,rax
    0x213715f: call   QWORD PTR [rcx+0x48]
    0x2137162: mov    QWORD PTR [rsp+0x10],rax
    0x2137167: lea    rbp,[r13+0x130]
    0x213716e: mov    rdi,rbp
    0x2137171: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2137176: mov    rbx,rax
    0x2137179: mov    rdi,rbp
    0x213717c: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2137181: mov    r12,rax
    0x2137184: cmp    rbx,r12
    0x2137187: je     213774d
    0x213718d: lea    rax,[r13+0x148]
    0x2137194: mov    QWORD PTR [rsp+0x30],rax
    0x2137199: lea    rbp,[rsp+0xa0]
    0x21371a1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21371b0: mov    r14d,DWORD PTR [rbx]
    0x21371b3: mov    rdi,QWORD PTR [r13+0xa0]
    0x21371ba: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21371bf: mov    rdi,rax
    0x21371c2: mov    esi,r14d
    0x21371c5: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x21371ca: mov    r15,rax
    0x21371cd: test   r15,r15
    0x21371d0: je     2137740
    0x21371d6: mov    rdi,r15
    0x21371d9: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x21371de: test   al,al
    0x21371e0: jne    2137740
    0x21371e6: mov    rdi,r15
    0x21371e9: call   1fa4020 <GameCore::Unit::IInstance::IsHuman() const@plt>
    0x21371ee: test   al,al
    0x21371f0: jne    2137740
    0x21371f6: mov    rdi,r15
    0x21371f9: call   1f0a840 <GameCore::Unit::Instance::GetReligion() const@plt>
    0x21371fe: mov    rdi,rax
    0x2137201: call   1fb8cd0 <GameCore::Unit::Religion::GetSpreadCharges() const@plt>
    0x2137206: test   eax,eax
    0x2137208: jg     213721a
    0x213720a: mov    rdi,r15
    0x213720d: call   1f2d4d0 <GameCore::Unit::Instance::GetActionCharges() const@plt>
    0x2137212: test   eax,eax
    0x2137214: jle    2137740
    0x213721a: mov    rdi,r15
    0x213721d: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x2137222: mov    rdi,rax
    0x2137225: call   1f40a60 <GameCore::Definition::Unit::IsEvangelizeBelief() const@plt>
    0x213722a: test   al,al
    0x213722c: je     2137361
    0x2137232: call   1f16d70 <GameCore::Unit::Operations::EvangelizeBelief::GetOperationType()@plt>
    0x2137237: lea    rdi,[rsp+0x48]
    0x213723c: mov    esi,eax
    0x213723e: call   1f80d90 <GameCore::Unit::Operations::Request::Request(GameCore::UnitOperationTypes)@plt>
    0x2137243: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2137248: mov    rbp,QWORD PTR [rax]
    0x213724b: xor    ecx,ecx
    0x213724d: xor    r8d,r8d
    0x2137250: xor    r9d,r9d
    0x2137253: mov    rdi,rax
    0x2137256: mov    rsi,r15
    0x2137259: lea    rdx,[rsp+0x48]
    0x213725e: call   QWORD PTR [rbp+0x50]
    0x2137261: lea    rbp,[rsp+0xa0]
    0x2137269: test   al,al
    0x213726b: je     2137357
    0x2137271: mov    rdi,rbp
    0x2137274: mov    esi,r14d
    0x2137277: call   1e5ee30 <GameCore::AI::HomelandUnit::SetID(unsigned int)@plt>
    0x213727c: mov    esi,0x1
    0x2137281: mov    rdi,rbp
    0x2137284: call   1e6a110 <GameCore::AI::HomelandUnit::SetMarkComplete(bool)@plt>
    0x2137289: mov    rdi,rbp
    0x213728c: lea    rsi,[rsp+0x48]
    0x2137291: call   1f35bd0 <GameCore::AI::HomelandUnit::SetUnitOrder(GameCore::Unit::Operations::Request const&)@plt>
    0x2137296: mov    rdi,QWORD PTR [rsp+0x30]
    0x213729b: mov    rsi,rbp
    0x213729e: call   1e03430 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::HomelandUnit const&)@plt>
    0x21372a3: mov    rdi,QWORD PTR [rsp+0x10]
    0x21372a8: test   rdi,rdi
    0x21372ab: je     2137582
    0x21372b1: mov    rax,QWORD PTR [rdi]
    0x21372b4: call   QWORD PTR [rax+0x38]
    0x21372b7: test   al,al
    0x21372b9: je     2137584
    0x21372bf: mov    rax,QWORD PTR [rsp+0x10]
    0x21372c4: mov    rax,QWORD PTR [rax]
    0x21372c7: mov    rbp,QWORD PTR [rax+0x10]
    0x21372cb: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21372d0: mov    rdi,rax
    0x21372d3: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x21372d8: mov    DWORD PTR [rsp+0x28],eax
    0x21372dc: mov    rdi,QWORD PTR [r13+0xa0]
    0x21372e3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21372e8: mov    DWORD PTR [rsp+0x1c],eax
    0x21372ec: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x21372f1: mov    r14,rax
    0x21372f4: mov    rdi,r15
    0x21372f7: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x21372fc: mov    rdi,r14
    0x21372ff: mov    esi,eax
    0x2137301: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2137306: mov    rdi,rax
    0x2137309: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x213730e: mov    r14,rax
    0x2137311: mov    rdi,r15
    0x2137314: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2137319: mov    r10,rbp
    0x213731c: mov    ebp,eax
    0x213731e: sub    rsp,0x8
    0x2137322: xor    eax,eax
    0x2137324: mov    rdi,QWORD PTR [rsp+0x18]
    0x2137329: lea    rsi,[rip+0xcf2fb1]        # 2e2a2e1 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0xc1>
    0x2137330: mov    edx,DWORD PTR [rsp+0x30]
    0x2137334: mov    ecx,DWORD PTR [rsp+0x24]
    0x2137338: lea    r8,[rip+0xcf303d]        # 2e2a37c <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x15c>
    0x213733f: mov    r9,r14
    0x2137342: push   rbp
    0x2137343: lea    rbp,[rsp+0xb0]
    0x213734b: call   r10
    0x213734e: add    rsp,0x10
    0x2137352: jmp    2137584
    0x2137357: lea    rdi,[rsp+0x48]
    0x213735c: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x2137361: lea    rdi,[rsp+0x8]
    0x2137366: mov    rsi,QWORD PTR [rsp+0x98]
    0x213736e: mov    rdx,r15
    0x2137371: call   1e14100 <GameCore::AI::Religious::GetBestCityForMissionary(GameCore::Unit::Instance const*) const@plt>
    0x2137376: lea    rdi,[rsp+0x8]
    0x213737b: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2137380: test   al,al
    0x2137382: je     2137740
    0x2137388: mov    rdi,rbp
    0x213738b: mov    esi,r14d
    0x213738e: call   1e5ee30 <GameCore::AI::HomelandUnit::SetID(unsigned int)@plt>
    0x2137393: mov    esi,0x1
    0x2137398: mov    rdi,rbp
    0x213739b: call   1e6a110 <GameCore::AI::HomelandUnit::SetMarkComplete(bool)@plt>
    0x21373a0: mov    rdi,r15
    0x21373a3: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x21373a8: mov    rdi,QWORD PTR [rsp+0x38]
    0x21373ad: mov    rsi,rax
    0x21373b0: lea    rdx,[rsp+0x8]
    0x21373b5: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x21373ba: cmp    eax,0x1
    0x21373bd: jg     21373f3
    0x21373bf: mov    r14,r12
    0x21373c2: mov    r12,rbp
    0x21373c5: lea    rbp,[rsp+0x48]
    0x21373ca: mov    rdi,rbp
    0x21373cd: call   1e31e60 <GameCore::Unit::Operations::SpreadReligion::MakeRequest()@plt>
    0x21373d2: mov    rsi,rbp
    0x21373d5: mov    rbp,r12
    0x21373d8: mov    rdi,rbp
    0x21373db: mov    r12,rsi
    0x21373de: call   1f35bd0 <GameCore::AI::HomelandUnit::SetUnitOrder(GameCore::Unit::Operations::Request const&)@plt>
    0x21373e3: mov    rdi,r12
    0x21373e6: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x21373eb: mov    r12,r14
    0x21373ee: jmp    21375f5
    0x21373f3: lea    rdi,[rsp+0x20]
    0x21373f8: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x21373fd: mov    rdi,r15
    0x2137400: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x2137405: test   rax,rax
    0x2137408: je     2137435
    0x213740a: mov    rdi,r15
    0x213740d: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x2137412: mov    edx,0x2
    0x2137417: xor    ecx,ecx
    0x2137419: mov    r8d,0x1
    0x213741f: mov    rdi,rax
    0x2137422: lea    rsi,[rsp+0x8]
    0x2137427: lea    r9,[rsp+0x20]
    0x213742c: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x2137431: test   al,al
    0x2137433: jne    2137477
    0x2137435: mov    QWORD PTR [rsp+0x110],0x0
    0x2137441: mov    edx,0x10
    0x2137446: mov    r8d,0x2
    0x213744c: mov    rdi,r15
    0x213744f: lea    rsi,[rsp+0x8]
    0x2137454: lea    rcx,[rsp+0x20]
    0x2137459: lea    r14,[rsp+0xf0]
    0x2137461: mov    r9,r14
    0x2137464: call   1edde60 <GameCore::Unit::Placement::IsValidLocation(GameCore::Unit::Instance const*, GameCore::PlotCoord const&, unsigned int, GameCore::PlotCoord*, int, std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>)@plt>
    0x2137469: mov    ebp,eax
    0x213746b: mov    rdi,r14
    0x213746e: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x2137473: test   ebp,ebp
    0x2137475: je     2137481
    0x2137477: mov    rax,QWORD PTR [rsp+0x20]
    0x213747c: mov    QWORD PTR [rsp+0x8],rax
    0x2137481: mov    esi,DWORD PTR [rsp+0x8]
    0x2137485: mov    edx,DWORD PTR [rsp+0xc]
    0x2137489: mov    ecx,0x1008
    0x213748e: lea    r14,[rsp+0x48]
    0x2137493: mov    rdi,r14
    0x2137496: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x213749b: lea    rbp,[rsp+0xa0]
    0x21374a3: mov    rdi,rbp
    0x21374a6: mov    rsi,r14
    0x21374a9: call   1f35bd0 <GameCore::AI::HomelandUnit::SetUnitOrder(GameCore::Unit::Operations::Request const&)@plt>
    0x21374ae: mov    rdi,r14
    0x21374b1: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x21374b6: mov    rdi,r15
    0x21374b9: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x21374be: test   rax,rax
    0x21374c1: je     21375f5
    0x21374c7: mov    rdi,r15
    0x21374ca: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x21374cf: mov    edx,0x1
    0x21374d4: mov    ecx,0x1
    0x21374d9: xor    r8d,r8d
    0x21374dc: xor    r9d,r9d
    0x21374df: mov    rdi,rax
    0x21374e2: lea    rsi,[rsp+0x8]
    0x21374e7: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x21374ec: test   al,al
    0x21374ee: je     21375f5
    0x21374f4: mov    rdi,QWORD PTR [rsp+0x30]
    0x21374f9: mov    rsi,rbp
    0x21374fc: call   1e03430 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::HomelandUnit const&)@plt>
    0x2137501: mov    rdi,r15
    0x2137504: call   1f0a840 <GameCore::Unit::Instance::GetReligion() const@plt>
    0x2137509: mov    rdi,rax
    0x213750c: call   1fb8cd0 <GameCore::Unit::Religion::GetSpreadCharges() const@plt>
    0x2137511: test   eax,eax
    0x2137513: jle    21375bc
    0x2137519: mov    rdi,r15
    0x213751c: call   1f0a840 <GameCore::Unit::Instance::GetReligion() const@plt>
    0x2137521: mov    rdi,rax
    0x2137524: call   1fb8ae8 <GameCore::Unit::Religion::GetEvictPercent() const@plt>
    0x2137529: test   eax,eax
    0x213752b: jle    2137593
    0x213752d: mov    rdi,QWORD PTR [rsp+0x38]
    0x2137532: mov    rax,QWORD PTR [rdi]
    0x2137535: lea    rsi,[rsp+0x8]
    0x213753a: call   QWORD PTR [rax+0x78]
    0x213753d: mov    rdi,rax
    0x2137540: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2137545: mov    r14d,eax
    0x2137548: mov    rdi,QWORD PTR [r13+0xa0]
    0x213754f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2137554: cmp    r14d,eax
    0x2137557: jne    2137593
    0x2137559: mov    r14,r12
    0x213755c: mov    r12,rbp
    0x213755f: lea    rbp,[rsp+0x48]
    0x2137564: mov    rdi,rbp
    0x2137567: call   1f1ef10 <GameCore::Unit::Operations::RemoveHeresy::MakeRequest()@plt>
    0x213756c: mov    rsi,rbp
    0x213756f: mov    rbp,r12
    0x2137572: mov    rdi,rbp
    0x2137575: mov    r12,rsi
    0x2137578: call   1f35bd0 <GameCore::AI::HomelandUnit::SetUnitOrder(GameCore::Unit::Operations::Request const&)@plt>
    0x213757d: jmp    21373e3
    0x2137582: jmp    2137584
    0x2137584: lea    rdi,[rsp+0x48]
    0x2137589: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x213758e: jmp    2137740
    0x2137593: mov    r14,r12
    0x2137596: mov    r12,rbp
    0x2137599: lea    rbp,[rsp+0x48]
    0x213759e: mov    rdi,rbp
    0x21375a1: call   1e31e60 <GameCore::Unit::Operations::SpreadReligion::MakeRequest()@plt>
    0x21375a6: mov    rsi,rbp
    0x21375a9: mov    rbp,r12
    0x21375ac: mov    rdi,rbp
    0x21375af: mov    r12,rsi
    0x21375b2: call   1f35bd0 <GameCore::AI::HomelandUnit::SetUnitOrder(GameCore::Unit::Operations::Request const&)@plt>
    0x21375b7: jmp    21373e3
    0x21375bc: mov    rdi,r15
    0x21375bf: call   1f2d4d0 <GameCore::Unit::Instance::GetActionCharges() const@plt>
    0x21375c4: test   eax,eax
    0x21375c6: jle    21375f5
    0x21375c8: lea    r14,[rsp+0x48]
    0x21375cd: mov    rdi,r14
    0x21375d0: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x21375d5: lea    rdi,[rsp+0x8]
    0x21375da: mov    rsi,r14
    0x21375dd: call   1eb7440 <GameCore::Unit::Commands::SpreadDissent::MakeRequests(GameCore::PlotCoord const&, GameCore::Unit::Commands::Request*)@plt>
    0x21375e2: mov    rdi,rbp
    0x21375e5: mov    rsi,r14
    0x21375e8: call   1f49d90 <GameCore::AI::HomelandUnit::SetUnitCommand(GameCore::Unit::Commands::Request const&)@plt>
    0x21375ed: mov    rdi,r14
    0x21375f0: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x21375f5: mov    rdi,QWORD PTR [rsp+0x30]
    0x21375fa: mov    rsi,rbp
    0x21375fd: call   1e03430 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::HomelandUnit const&)@plt>
    0x2137602: cmp    QWORD PTR [rsp+0x10],0x0
    0x2137608: je     2137740
    0x213760e: mov    rdi,QWORD PTR [rsp+0x10]
    0x2137613: mov    rax,QWORD PTR [rdi]
    0x2137616: call   QWORD PTR [rax+0x38]
    0x2137619: test   al,al
    0x213761b: je     2137740
    0x2137621: mov    rax,QWORD PTR [rsp+0x10]
    0x2137626: mov    rax,QWORD PTR [rax]
    0x2137629: mov    rax,QWORD PTR [rax+0x10]
    0x213762d: mov    QWORD PTR [rsp+0x28],rax
    0x2137632: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2137637: mov    rdi,rax
    0x213763a: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x213763f: mov    DWORD PTR [rsp+0x1c],eax
    0x2137643: mov    rdi,QWORD PTR [r13+0xa0]
    0x213764a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x213764f: mov    DWORD PTR [rsp+0x44],eax
    0x2137653: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2137658: mov    r14,rax
    0x213765b: mov    rdi,r15
    0x213765e: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2137663: mov    rdi,r14
    0x2137666: mov    esi,eax
    0x2137668: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x213766d: mov    rdi,rax
    0x2137670: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x2137675: mov    QWORD PTR [rsp+0x90],rax
    0x213767d: mov    rdi,r15
    0x2137680: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2137685: mov    QWORD PTR [rsp+0x88],rax
    0x213768d: mov    rdi,r15
    0x2137690: call   1ee4260 <GameCore::Unit::IInstance::GetX() const@plt>
    0x2137695: mov    QWORD PTR [rsp+0x80],rax
    0x213769d: mov    rdi,r15
    0x21376a0: call   1f16440 <GameCore::Unit::IInstance::GetY() const@plt>
    0x21376a5: mov    QWORD PTR [rsp+0x78],rax
    0x21376aa: mov    eax,DWORD PTR [rsp+0x8]
    0x21376ae: mov    QWORD PTR [rsp+0x70],rax
    0x21376b3: mov    eax,DWORD PTR [rsp+0xc]
    0x21376b7: mov    QWORD PTR [rsp+0x68],rax
    0x21376bc: mov    rdi,r15
    0x21376bf: call   1ee4260 <GameCore::Unit::IInstance::GetX() const@plt>
    0x21376c4: mov    r14,rbp
    0x21376c7: mov    ebp,eax
    0x21376c9: mov    rdi,r15
    0x21376cc: call   1f16440 <GameCore::Unit::IInstance::GetY() const@plt>
    0x21376d1: mov    ecx,DWORD PTR [rsp+0x8]
    0x21376d5: mov    r8d,DWORD PTR [rsp+0xc]
    0x21376da: mov    rdi,QWORD PTR [rsp+0x38]
    0x21376df: mov    esi,ebp
    0x21376e1: mov    rbp,r14
    0x21376e4: mov    edx,eax
    0x21376e6: call   1eb8a80 <GameCore::Map::IInstance::GetPlotDistance(int, int, int, int) const@plt>
    0x21376eb: mov    r10d,eax
    0x21376ee: mov    eax,0x0
    0x21376f3: mov    rdi,QWORD PTR [rsp+0x10]
    0x21376f8: lea    rsi,[rip+0xcf2c93]        # 2e2a392 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x172>
    0x21376ff: mov    edx,DWORD PTR [rsp+0x1c]
    0x2137703: mov    ecx,DWORD PTR [rsp+0x44]
    0x2137707: lea    r8,[rip+0xcf2cbb]        # 2e2a3c9 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x1a9>
    0x213770e: mov    r9,QWORD PTR [rsp+0x90]
    0x2137716: push   r10
    0x2137718: push   QWORD PTR [rsp+0x70]
    0x213771c: push   QWORD PTR [rsp+0x80]
    0x2137723: push   QWORD PTR [rsp+0x90]
    0x213772a: push   QWORD PTR [rsp+0xa0]
    0x2137731: push   QWORD PTR [rsp+0xb0]
    0x2137738: call   QWORD PTR [rsp+0x58]
    0x213773c: add    rsp,0x30
    0x2137740: add    rbx,0x4
    0x2137744: cmp    r12,rbx
    0x2137747: jne    21371b0
    0x213774d: mov    rdi,r13
    0x2137750: call   1f7a950 <GameCore::AI::Homeland::ExecuteCurrentMoves()@plt>
    0x2137755: lea    rdi,[rsp+0xa0]
    0x213775d: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x2137762: add    rsp,0x128
    0x2137769: pop    rbx
    0x213776a: pop    r12
    0x213776c: pop    r13
    0x213776e: pop    r14
    0x2137770: pop    r15
    0x2137772: pop    rbp
    0x2137773: ret
    0x2137774: jmp    21377ba
    0x2137776: jmp    21377ba
    0x2137778: jmp    21377ba
    0x213777a: jmp    21377ba
    0x213777c: mov    rbx,rax
    0x213777f: lea    rdi,[rsp+0x48]
    0x2137784: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x2137789: jmp    21377bd
    0x213778b: jmp    21377ba
    0x213778d: jmp    21377ba
    0x213778f: mov    rbx,rax
    0x2137792: lea    rdi,[rsp+0xf0]
    0x213779a: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x213779f: jmp    21377bd
    0x21377a1: jmp    21377ba
    0x21377a3: jmp    21377ba
    0x21377a5: jmp    21377ba
    0x21377a7: jmp    21377ba
    0x21377a9: mov    rbx,rax
    0x21377ac: lea    rdi,[rsp+0x48]
    0x21377b1: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x21377b6: jmp    21377bd
    0x21377b8: jmp    21377ba
    0x21377ba: mov    rbx,rax
    0x21377bd: lea    rdi,[rsp+0xa0]
    0x21377c5: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x21377ca: mov    rdi,rbx
    0x21377cd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2137110";
}
// XP2 pending 0x2138f60
void GameCore::AI::Homeland::PlotMoveToSafety() {
    /* XP2 assembly
    0x2138f60: push   rbp
    0x2138f61: push   r15
    0x2138f63: push   r14
    0x2138f65: push   r13
    0x2138f67: push   r12
    0x2138f69: push   rbx
    0x2138f6a: sub    rsp,0x28
    0x2138f6e: mov    r14,rdi
    0x2138f71: lea    rbx,[rsp+0x10]
    0x2138f76: mov    rdi,rbx
    0x2138f79: call   1f42af0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2138f7e: lea    r15,[r14+0x130]
    0x2138f85: mov    rdi,r15
    0x2138f88: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2138f8d: mov    esi,eax
    0x2138f8f: mov    rdi,rbx
    0x2138f92: call   1f616d0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2138f97: mov    rdi,r15
    0x2138f9a: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2138f9f: mov    rbx,rax
    0x2138fa2: mov    rdi,r15
    0x2138fa5: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2138faa: cmp    rbx,rax
    0x2138fad: je     2139185
    0x2138fb3: lea    r12,[rsp+0x10]
    0x2138fb8: jmp    21390d0
    0x2138fbd: mov    rdi,r13
    0x2138fc0: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x2138fc5: test   eax,eax
    0x2138fc7: jle    2139007
    0x2138fc9: mov    rdi,r13
    0x2138fcc: call   1f58620 <GameCore::Unit::Instance::IsBarbarian() const@plt>
    0x2138fd1: test   al,al
    0x2138fd3: je     2138fe5
    0x2138fd5: mov    rdi,r13
    0x2138fd8: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2138fdd: test   eax,eax
    0x2138fdf: je     2139162
    0x2138fe5: mov    rdi,r13
    0x2138fe8: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x2138fed: mov    ebp,eax
    0x2138fef: mov    rdi,r13
    0x2138ff2: call   1f5a5b0 <GameCore::Unit::Instance::GetMaxDamage() const@plt>
    0x2138ff7: shl    ebp,0x2
    0x2138ffa: cmp    ebp,eax
    0x2138ffc: jge    2139162
    0x2139002: jmp    2139170
    0x2139007: mov    rdi,r13
    0x213900a: call   1f58620 <GameCore::Unit::Instance::IsBarbarian() const@plt>
    0x213900f: test   al,al
    0x2139011: jne    2139170
    0x2139017: mov    rdi,r13
    0x213901a: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x213901f: test   eax,eax
    0x2139021: jle    2139062
    0x2139023: xor    esi,esi
    0x2139025: mov    rdi,r13
    0x2139028: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x213902d: mov    DWORD PTR [rsp+0xc],eax
    0x2139031: mov    rdi,r13
    0x2139034: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x2139039: mov    r12d,eax
    0x213903c: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2139041: mov    rdi,rax
    0x2139044: call   1e06630 <GameCore::Game::GlobalParameters::COMBAT_BOMBARD_VS_UNIT_STRENGTH_MODIFIER() const@plt>
    0x2139049: sub    r12d,eax
    0x213904c: cmp    DWORD PTR [rsp+0xc],r12d
    0x2139051: jle    213908b
    0x2139053: xor    esi,esi
    0x2139055: mov    rdi,r13
    0x2139058: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x213905d: mov    r12d,eax
    0x2139060: jmp    21390b3
    0x2139062: xor    esi,esi
    0x2139064: mov    rdi,r13
    0x2139067: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x213906c: mov    r12d,eax
    0x213906f: mov    rdi,r13
    0x2139072: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x2139077: cmp    r12d,eax
    0x213907a: jle    21390a8
    0x213907c: xor    esi,esi
    0x213907e: mov    rdi,r13
    0x2139081: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x2139086: mov    r12d,eax
    0x2139089: jmp    21390b3
    0x213908b: mov    rdi,r13
    0x213908e: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x2139093: mov    r12d,eax
    0x2139096: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x213909b: mov    rdi,rax
    0x213909e: call   1e06630 <GameCore::Game::GlobalParameters::COMBAT_BOMBARD_VS_UNIT_STRENGTH_MODIFIER() const@plt>
    0x21390a3: sub    r12d,eax
    0x21390a6: jmp    21390b3
    0x21390a8: mov    rdi,r13
    0x21390ab: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x21390b0: mov    r12d,eax
    0x21390b3: add    r12d,0xf
    0x21390b7: cmp    ebp,r12d
    0x21390ba: lea    r12,[rsp+0x10]
    0x21390bf: jg     2139162
    0x21390c5: jmp    2139170
    0x21390ca: nop    WORD PTR [rax+rax*1+0x0]
    0x21390d0: mov    rdi,QWORD PTR [r14+0xa0]
    0x21390d7: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21390dc: mov    esi,DWORD PTR [rbx]
    0x21390de: mov    rdi,rax
    0x21390e1: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x21390e6: mov    r13,rax
    0x21390e9: test   r13,r13
    0x21390ec: je     2139170
    0x21390f2: mov    rdi,r13
    0x21390f5: call   1e07700 <GameCore::Unit::IInstance::HasProcessedTurn() const@plt>
    0x21390fa: test   al,al
    0x21390fc: jne    2139170
    0x21390fe: mov    rdi,r13
    0x2139101: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2139106: test   al,al
    0x2139108: jne    2139170
    0x213910a: mov    rdi,r13
    0x213910d: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2139112: test   rax,rax
    0x2139115: je     2139170
    0x2139117: mov    rdi,QWORD PTR [r14+0xa0]
    0x213911e: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x2139123: mov    rbp,rax
    0x2139126: mov    rdi,r13
    0x2139129: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x213912e: mov    rdi,rax
    0x2139131: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2139136: mov    rdi,rbp
    0x2139139: mov    esi,eax
    0x213913b: call   1e13e10 <GameCore::AI::InfluenceMap::GetInfluence(int) const@plt>
    0x2139140: mov    ebp,eax
    0x2139142: test   ebp,ebp
    0x2139144: jle    2139170
    0x2139146: mov    rdi,r13
    0x2139149: call   1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x213914e: test   al,al
    0x2139150: je     2139162
    0x2139152: mov    rdi,r13
    0x2139155: call   1e0c1a0 <GameCore::Unit::CInstance::IsEmbarked() const@plt>
    0x213915a: test   al,al
    0x213915c: je     2138fbd
    0x2139162: mov    rdi,r14
    0x2139165: mov    rsi,r13
    0x2139168: mov    rdx,r12
    0x213916b: call   1eed030 <GameCore::AI::Homeland::MoveToSafestPoint(GameCore::Unit::Instance*, Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x2139170: add    rbx,0x4
    0x2139174: mov    rdi,r15
    0x2139177: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x213917c: cmp    rbx,rax
    0x213917f: jne    21390d0
    0x2139185: mov    rdi,r14
    0x2139188: call   1f7a950 <GameCore::AI::Homeland::ExecuteCurrentMoves()@plt>
    0x213918d: lea    rdi,[rsp+0x10]
    0x2139192: call   1f47f30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2139197: add    rsp,0x28
    0x213919b: pop    rbx
    0x213919c: pop    r12
    0x213919e: pop    r13
    0x21391a0: pop    r14
    0x21391a2: pop    r15
    0x21391a4: pop    rbp
    0x21391a5: ret
    0x21391a6: jmp    21391ae
    0x21391a8: jmp    21391ae
    0x21391aa: jmp    21391ae
    0x21391ac: jmp    21391ae
    0x21391ae: mov    rbx,rax
    0x21391b1: lea    rdi,[rsp+0x10]
    0x21391b6: call   1f47f30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21391bb: mov    rdi,rbx
    0x21391be: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2138f60";
}
// XP2 pending 0x21377e0
void GameCore::AI::Homeland::PlotPlunderTraderMoves() {
    /* XP2 assembly
    0x21377e0: push   rbp
    0x21377e1: push   r15
    0x21377e3: push   r14
    0x21377e5: push   r13
    0x21377e7: push   r12
    0x21377e9: push   rbx
    0x21377ea: sub    rsp,0xd8
    0x21377f1: mov    rbx,rdi
    0x21377f4: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21377f9: mov    QWORD PTR [rsp+0x38],rax
    0x21377fe: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2137803: mov    rcx,QWORD PTR [rax]
    0x2137806: mov    esi,0xa5819a7c
    0x213780b: mov    rdi,rax
    0x213780e: call   QWORD PTR [rcx+0x48]
    0x2137811: mov    QWORD PTR [rsp],rax
    0x2137815: lea    rdi,[rsp+0x88]
    0x213781d: call   1e7f520 <GameCore::AI::HomelandUnit::HomelandUnit()@plt>
    0x2137822: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2137829: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x213782e: mov    rdi,rax
    0x2137831: call   1f0e640 <GameCore::AI::Targets::begin() const@plt>
    0x2137836: mov    rbp,rax
    0x2137839: lea    rax,[rbx+0x130]
    0x2137840: mov    QWORD PTR [rsp+0x30],rax
    0x2137845: lea    r14,[rbx+0x148]
    0x213784c: lea    r15,[rsp+0x48]
    0x2137851: mov    QWORD PTR [rsp+0x8],rbx
    0x2137856: jmp    213786e
    0x2137858: nop    DWORD PTR [rax+rax*1+0x0]
    0x2137860: mov    rbp,QWORD PTR [rsp+0x20]
    0x2137865: add    rbp,0x28
    0x2137869: mov    rbx,QWORD PTR [rsp+0x8]
    0x213786e: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2137875: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x213787a: mov    rdi,rax
    0x213787d: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x2137882: cmp    rbp,rax
    0x2137885: je     2137b09
    0x213788b: mov    QWORD PTR [rsp+0x20],rbp
    0x2137890: mov    eax,DWORD PTR [rbp+0x0]
    0x2137893: mov    rcx,QWORD PTR [rip+0x19d69b6]        # 3b0e250 <GameCore::AI::TARGET_TRADER-0xf2664>
    0x213789a: cmp    eax,DWORD PTR [rcx]
    0x213789c: jne    2137860
    0x213789e: mov    rax,QWORD PTR [rsp+0x20]
    0x21378a3: lea    rsi,[rax+0x4]
    0x21378a7: mov    rdi,QWORD PTR [rsp+0x38]
    0x21378ac: mov    rax,QWORD PTR [rdi]
    0x21378af: mov    QWORD PTR [rsp+0x18],rsi
    0x21378b4: call   QWORD PTR [rax+0x78]
    0x21378b7: mov    rbx,QWORD PTR [rsp+0x30]
    0x21378bc: mov    rdi,rbx
    0x21378bf: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21378c4: mov    r13,rax
    0x21378c7: mov    rdi,rbx
    0x21378ca: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21378cf: mov    QWORD PTR [rsp+0x40],rax
    0x21378d4: cmp    r13,rax
    0x21378d7: jne    2137aa0
    0x21378dd: jmp    2137860
    0x21378df: nop
    0x21378e0: mov    rax,QWORD PTR [rsp+0x8]
    0x21378e5: mov    rdi,QWORD PTR [rax+0xa0]
    0x21378ec: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21378f1: mov    esi,DWORD PTR [r13+0x0]
    0x21378f5: mov    rdi,rax
    0x21378f8: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x21378fd: mov    r12,rax
    0x2137900: test   r12,r12
    0x2137903: je     2137af9
    0x2137909: mov    rdi,r12
    0x213790c: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2137911: test   al,al
    0x2137913: jne    2137af9
    0x2137919: mov    rdi,r12
    0x213791c: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x2137921: test   rax,rax
    0x2137924: je     2137af9
    0x213792a: mov    rdi,r12
    0x213792d: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x2137932: mov    edx,0x1
    0x2137937: xor    ecx,ecx
    0x2137939: xor    r8d,r8d
    0x213793c: xor    r9d,r9d
    0x213793f: mov    rdi,rax
    0x2137942: mov    rsi,QWORD PTR [rsp+0x18]
    0x2137947: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x213794c: test   al,al
    0x213794e: je     2137af9
    0x2137954: cmp    QWORD PTR [rsp],0x0
    0x2137959: je     2137a1c
    0x213795f: mov    rdi,QWORD PTR [rsp]
    0x2137963: mov    rax,QWORD PTR [rdi]
    0x2137966: call   QWORD PTR [rax+0x38]
    0x2137969: test   al,al
    0x213796b: je     2137a1c
    0x2137971: mov    rax,QWORD PTR [rsp]
    0x2137975: mov    rax,QWORD PTR [rax]
    0x2137978: mov    rbp,QWORD PTR [rax+0x10]
    0x213797c: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2137981: mov    rdi,rax
    0x2137984: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2137989: mov    DWORD PTR [rsp+0x14],eax
    0x213798d: mov    rax,QWORD PTR [rsp+0x8]
    0x2137992: mov    rdi,QWORD PTR [rax+0xa0]
    0x2137999: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x213799e: mov    DWORD PTR [rsp+0x10],eax
    0x21379a2: mov    rdi,QWORD PTR [rip+0x19d68a7]        # 3b0e250 <GameCore::AI::TARGET_TRADER-0xf2664>
    0x21379a9: call   1e02a70 <GameCore::AI::Targets::TargetName(GameCore::AI::AiTargetType const&)@plt>
    0x21379ae: mov    QWORD PTR [rsp+0x28],rax
    0x21379b3: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x21379b8: mov    rbx,rax
    0x21379bb: mov    rdi,r12
    0x21379be: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x21379c3: mov    rdi,rbx
    0x21379c6: mov    esi,eax
    0x21379c8: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x21379cd: mov    rdi,rax
    0x21379d0: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x21379d5: mov    rbx,rax
    0x21379d8: mov    rdi,r12
    0x21379db: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x21379e0: mov    r10,rbp
    0x21379e3: mov    ebp,eax
    0x21379e5: mov    eax,0x0
    0x21379ea: mov    rdi,QWORD PTR [rsp]
    0x21379ee: lea    rsi,[rip+0xcf2af1]        # 2e2a4e6 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x2c6>
    0x21379f5: mov    edx,DWORD PTR [rsp+0x14]
    0x21379f9: mov    ecx,DWORD PTR [rsp+0x10]
    0x21379fd: lea    r8,[rip+0xcc2f1f]        # 2dfa923 <_fini+0x94f>
    0x2137a04: mov    r9,QWORD PTR [rsp+0x28]
    0x2137a09: push   0x1
    0x2137a0b: push   rbp
    0x2137a0c: push   rbx
    0x2137a0d: lea    rbp,[rip+0xe53f43]        # 2f8b957 <typeinfo name for GameCore::WorldBuilder::Map::PlotFeatureHandler+0x407>
    0x2137a14: push   rbp
    0x2137a15: call   r10
    0x2137a18: add    rsp,0x20
    0x2137a1c: mov    rdi,r15
    0x2137a1f: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x2137a24: mov    rdi,QWORD PTR [rsp+0x18]
    0x2137a29: mov    rsi,r15
    0x2137a2c: call   1e574e0 <GameCore::Unit::Operations::MoveTo::MakeRequest(GameCore::PlotCoord const&, GameCore::Unit::Operations::Request*)@plt>
    0x2137a31: mov    esi,DWORD PTR [r13+0x0]
    0x2137a35: lea    rbx,[rsp+0x88]
    0x2137a3d: mov    rdi,rbx
    0x2137a40: call   1e5ee30 <GameCore::AI::HomelandUnit::SetID(unsigned int)@plt>
    0x2137a45: mov    esi,0x1
    0x2137a4a: mov    rdi,rbx
    0x2137a4d: call   1e6a110 <GameCore::AI::HomelandUnit::SetMarkComplete(bool)@plt>
    0x2137a52: mov    rdi,rbx
    0x2137a55: mov    rsi,r15
    0x2137a58: call   1f35bd0 <GameCore::AI::HomelandUnit::SetUnitOrder(GameCore::Unit::Operations::Request const&)@plt>
    0x2137a5d: lea    rbp,[rsp+0x68]
    0x2137a62: mov    rdi,rbp
    0x2137a65: call   1e1c280 <GameCore::Unit::Commands::PlunderTradeRoute::MakeRequest()@plt>
    0x2137a6a: mov    rdi,rbx
    0x2137a6d: mov    rsi,rbp
    0x2137a70: call   1f49d90 <GameCore::AI::HomelandUnit::SetUnitCommand(GameCore::Unit::Commands::Request const&)@plt>
    0x2137a75: mov    rdi,r14
    0x2137a78: mov    rsi,rbx
    0x2137a7b: call   1e03430 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::HomelandUnit const&)@plt>
    0x2137a80: mov    rdi,rbp
    0x2137a83: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x2137a88: mov    rdi,r15
    0x2137a8b: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x2137a90: jmp    2137af9
    0x2137a92: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2137aa0: mov    rdi,r14
    0x2137aa3: call   1eef5b0 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2137aa8: mov    rbx,rax
    0x2137aab: mov    rdi,r14
    0x2137aae: call   1e0eb50 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2137ab3: mov    rbp,rax
    0x2137ab6: mov    eax,DWORD PTR [r13+0x0]
    0x2137aba: mov    DWORD PTR [rsp+0x48],eax
    0x2137abe: cmp    rbx,rbp
    0x2137ac1: je     2137ae8
    0x2137ac3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2137ad0: mov    rdi,r15
    0x2137ad3: mov    rsi,rbx
    0x2137ad6: call   213c550 <GameCore::AI::Homeland::PlotPlunderTraderMoves()::$_2::operator()(GameCore::AI::HomelandUnit const&) const>
    0x2137adb: test   al,al
    0x2137add: jne    2137ae8
    0x2137adf: add    rbx,0x50
    0x2137ae3: cmp    rbp,rbx
    0x2137ae6: jne    2137ad0
    0x2137ae8: mov    rdi,r14
    0x2137aeb: call   1e0eb50 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2137af0: cmp    rbx,rax
    0x2137af3: je     21378e0
    0x2137af9: add    r13,0x4
    0x2137afd: cmp    r13,QWORD PTR [rsp+0x40]
    0x2137b02: jne    2137aa0
    0x2137b04: jmp    2137860
    0x2137b09: mov    rdi,rbx
    0x2137b0c: call   1f7a950 <GameCore::AI::Homeland::ExecuteCurrentMoves()@plt>
    0x2137b11: lea    rdi,[rsp+0x88]
    0x2137b19: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x2137b1e: add    rsp,0xd8
    0x2137b25: pop    rbx
    0x2137b26: pop    r12
    0x2137b28: pop    r13
    0x2137b2a: pop    r14
    0x2137b2c: pop    r15
    0x2137b2e: pop    rbp
    0x2137b2f: ret
    0x2137b30: jmp    2137b5a
    0x2137b32: jmp    2137b5a
    0x2137b34: mov    rbx,rax
    0x2137b37: lea    rdi,[rsp+0x68]
    0x2137b3c: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x2137b41: jmp    2137b48
    0x2137b43: jmp    2137b45
    0x2137b45: mov    rbx,rax
    0x2137b48: lea    rdi,[rsp+0x48]
    0x2137b4d: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x2137b52: jmp    2137b5d
    0x2137b54: jmp    2137b5a
    0x2137b56: jmp    2137b5a
    0x2137b58: jmp    2137b5a
    0x2137b5a: mov    rbx,rax
    0x2137b5d: lea    rdi,[rsp+0x88]
    0x2137b65: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x2137b6a: mov    rdi,rbx
    0x2137b6d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21377e0";
}
// XP2 pending 0x2137b80
void GameCore::AI::Homeland::PlotPromotionMoves() {
    /* XP2 assembly
    0x2137b80: push   rbp
    0x2137b81: push   r15
    0x2137b83: push   r14
    0x2137b85: push   r13
    0x2137b87: push   r12
    0x2137b89: push   rbx
    0x2137b8a: sub    rsp,0xf8
    0x2137b91: mov    rbp,rdi
    0x2137b94: lea    rdi,[rsp+0xa8]
    0x2137b9c: call   1e7f520 <GameCore::AI::HomelandUnit::HomelandUnit()@plt>
    0x2137ba1: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2137ba6: mov    rcx,QWORD PTR [rax]
    0x2137ba9: mov    esi,0xa5819a7c
    0x2137bae: mov    rdi,rax
    0x2137bb1: call   QWORD PTR [rcx+0x48]
    0x2137bb4: mov    QWORD PTR [rsp+0x18],rax
    0x2137bb9: lea    rbx,[rbp+0x130]
    0x2137bc0: mov    rdi,rbx
    0x2137bc3: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2137bc8: mov    r14,rax
    0x2137bcb: mov    QWORD PTR [rsp+0x80],rbx
    0x2137bd3: mov    rdi,rbx
    0x2137bd6: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2137bdb: cmp    r14,rax
    0x2137bde: je     2137f7f
    0x2137be4: lea    rax,[rbp+0x148]
    0x2137beb: mov    QWORD PTR [rsp+0x68],rax
    0x2137bf0: lea    rbx,[rip+0xcf2920]        # 2e2a517 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x2f7>
    0x2137bf7: mov    QWORD PTR [rsp+0x20],rbp
    0x2137bfc: nop    DWORD PTR [rax+0x0]
    0x2137c00: mov    rdi,QWORD PTR [rbp+0xa0]
    0x2137c07: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2137c0c: mov    esi,DWORD PTR [r14]
    0x2137c0f: mov    rdi,rax
    0x2137c12: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2137c17: mov    r13,rax
    0x2137c1a: test   r13,r13
    0x2137c1d: je     2137f60
    0x2137c23: mov    rdi,r13
    0x2137c26: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2137c2b: test   al,al
    0x2137c2d: jne    2137f60
    0x2137c33: mov    rdi,r13
    0x2137c36: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x2137c3b: mov    rdi,rax
    0x2137c3e: call   1fb9768 <GameCore::Unit::Experience::CanPromote() const@plt>
    0x2137c43: test   al,al
    0x2137c45: je     2137f60
    0x2137c4b: cmp    QWORD PTR [rsp+0x18],0x0
    0x2137c51: je     2137ced
    0x2137c57: mov    rdi,QWORD PTR [rsp+0x18]
    0x2137c5c: mov    rax,QWORD PTR [rdi]
    0x2137c5f: call   QWORD PTR [rax+0x38]
    0x2137c62: test   al,al
    0x2137c64: je     2137ced
    0x2137c6a: mov    rax,QWORD PTR [rsp+0x18]
    0x2137c6f: mov    rax,QWORD PTR [rax]
    0x2137c72: mov    rax,QWORD PTR [rax+0x10]
    0x2137c76: mov    QWORD PTR [rsp+0x8],rax
    0x2137c7b: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2137c80: mov    rdi,rax
    0x2137c83: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2137c88: mov    r12d,eax
    0x2137c8b: mov    rax,QWORD PTR [rsp+0x20]
    0x2137c90: mov    rdi,QWORD PTR [rax+0xa0]
    0x2137c97: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2137c9c: mov    r15d,eax
    0x2137c9f: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2137ca4: mov    rbp,rax
    0x2137ca7: mov    rdi,r13
    0x2137caa: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2137caf: mov    rdi,rbp
    0x2137cb2: mov    esi,eax
    0x2137cb4: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2137cb9: mov    rdi,rax
    0x2137cbc: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x2137cc1: mov    rbp,rax
    0x2137cc4: mov    rdi,r13
    0x2137cc7: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2137ccc: mov    DWORD PTR [rsp],eax
    0x2137ccf: xor    eax,eax
    0x2137cd1: mov    rdi,QWORD PTR [rsp+0x18]
    0x2137cd6: mov    rsi,rbx
    0x2137cd9: mov    edx,r12d
    0x2137cdc: mov    ecx,r15d
    0x2137cdf: lea    r8,[rip+0xdce6f6]        # 2f063dc <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x2fc>
    0x2137ce6: mov    r9,rbp
    0x2137ce9: call   QWORD PTR [rsp+0x8]
    0x2137ced: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2137cf2: mov    rdi,rax
    0x2137cf5: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x2137cfa: mov    rdi,rax
    0x2137cfd: call   1e02540 <GameEffects::Instance::GetDatabaseUtility()@plt>
    0x2137d02: mov    r15,rax
    0x2137d05: call   1ef89c0 <GameEffects::DatabaseUtility::GetUnitPromotionModifiersSql()@plt>
    0x2137d0a: mov    r12,rax
    0x2137d0d: mov    rdi,r13
    0x2137d10: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x2137d15: mov    QWORD PTR [rsp+0x78],rax
    0x2137d1a: xor    esi,esi
    0x2137d1c: lea    rdi,[rsp+0x10]
    0x2137d21: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2137d26: mov    rax,QWORD PTR [rsp+0x20]
    0x2137d2b: mov    rdi,QWORD PTR [rax+0xa0]
    0x2137d32: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x2137d37: lea    rdi,[rsp+0x30]
    0x2137d3c: mov    rsi,rax
    0x2137d3f: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2137d44: call   1e0f950 <GameCore::Definitions::GetUnitPromotionDefinitions()@plt>
    0x2137d49: mov    rbp,rax
    0x2137d4c: mov    rdi,rbp
    0x2137d4f: call   1f851e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::begin() const@plt>
    0x2137d54: mov    rbx,rax
    0x2137d57: mov    rdi,rbp
    0x2137d5a: call   1ea5950 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::end() const@plt>
    0x2137d5f: mov    rcx,rbx
    0x2137d62: mov    QWORD PTR [rsp+0x70],rax
    0x2137d67: cmp    rcx,rax
    0x2137d6a: je     2137f54
    0x2137d70: mov    DWORD PTR [rsp+0x14],0xffffffff
    0x2137d78: lea    rbp,[rsp+0x38]
    0x2137d7d: lea    rbx,[rsp+0x90]
    0x2137d85: mov    QWORD PTR [rsp+0x60],r15
    0x2137d8a: mov    QWORD PTR [rsp+0x58],r12
    0x2137d8f: mov    QWORD PTR [rsp+0x8],rcx
    0x2137d94: mov    rdi,QWORD PTR [rcx]
    0x2137d97: call   1efdff0 <GameCore::Definition::UnitPromotion::GetCollectionIndex() const@plt>
    0x2137d9c: xor    edx,edx
    0x2137d9e: mov    rdi,QWORD PTR [rsp+0x78]
    0x2137da3: mov    DWORD PTR [rsp+0x34],eax
    0x2137da7: mov    esi,eax
    0x2137da9: call   1e0ec10 <GameCore::Unit::Experience::CanEarnPromotion(GameCore::UnitPromotionTypes, bool) const@plt>
    0x2137dae: test   al,al
    0x2137db0: je     2137edd
    0x2137db6: mov    rax,QWORD PTR [rsp+0x8]
    0x2137dbb: mov    rdi,QWORD PTR [rax]
    0x2137dbe: call   1fa20c0 <GameCore::Definition::UnitPromotion::GetUnitPromotionType() const@plt>
    0x2137dc3: mov    rdi,rbp
    0x2137dc6: mov    rsi,r15
    0x2137dc9: mov    rdx,r12
    0x2137dcc: mov    rcx,rax
    0x2137dcf: call   1f18110 <GameEffects::DatabaseUtility::GetModifierDefinitions(char const*, char const*) const@plt>
    0x2137dd4: mov    rdi,rbx
    0x2137dd7: call   1f8eb50 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2137ddc: mov    rax,QWORD PTR [rsp+0x40]
    0x2137de1: sub    rax,QWORD PTR [rsp+0x38]
    0x2137de6: shr    rax,0x4
    0x2137dea: mov    esi,eax
    0x2137dec: mov    rdi,rbx
    0x2137def: call   1e45170 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2137df4: mov    r15,QWORD PTR [rsp+0x38]
    0x2137df9: mov    rbp,QWORD PTR [rsp+0x40]
    0x2137dfe: cmp    r15,rbp
    0x2137e01: je     2137e4f
    0x2137e03: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2137e10: mov    rdi,rbx
    0x2137e13: call   1ec7930 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x2137e18: mov    r12,rax
    0x2137e1b: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2137e20: mov    rdi,rax
    0x2137e23: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2137e28: mov    rdi,rax
    0x2137e2b: call   1f8b130 <GameCore::AI::GlobalAi::GetEffectAnalyzer()@plt>
    0x2137e30: mov    rdi,rax
    0x2137e33: mov    rsi,r15
    0x2137e36: mov    rdx,r12
    0x2137e39: call   1ed4e70 <GameCore::AI::GameEffectAnalyzer::InitializeModifierAnalysis(std::__1::shared_ptr<GameEffects::IModifierDefinition> const&, GameCore::AI::ModifierAnalyzer&)@plt>
    0x2137e3e: add    r15,0x10
    0x2137e42: cmp    rbp,r15
    0x2137e45: lea    rbx,[rsp+0x90]
    0x2137e4d: jne    2137e10
    0x2137e4f: lea    rdi,[rsp+0x28]
    0x2137e54: lea    rsi,[rsp+0x30]
    0x2137e59: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2137e5e: lea    r15,[rsp+0x88]
    0x2137e66: mov    ebp,DWORD PTR [rsp+0x34]
    0x2137e6a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2137e6f: mov    rdi,rax
    0x2137e72: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2137e77: xor    esi,esi
    0x2137e79: mov    rdi,rax
    0x2137e7c: call   1fa8750 <GameCore::AI::GlobalAi::GetHorizon(GameCore::AI::ValueHorizon) const@plt>
    0x2137e81: mov    QWORD PTR [rsp],rbx
    0x2137e85: xor    ecx,ecx
    0x2137e87: mov    rdi,r15
    0x2137e8a: mov    esi,ebp
    0x2137e8c: lea    rdx,[rsp+0x28]
    0x2137e91: mov    r8d,eax
    0x2137e94: mov    r9,r13
    0x2137e97: call   1e176d0 <GameCore::AI::ValueManager::Value(GameCore::UnitPromotionTypes, FixedPointT<8u>, int, int, GameCore::Unit::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x2137e9c: mov    rdi,r15
    0x2137e9f: lea    rsi,[rsp+0x10]
    0x2137ea4: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2137ea9: test   al,al
    0x2137eab: je     2137ebe
    0x2137ead: lea    rdi,[rsp+0x10]
    0x2137eb2: mov    rsi,r15
    0x2137eb5: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2137eba: mov    DWORD PTR [rsp+0x14],ebp
    0x2137ebe: mov    rdi,rbx
    0x2137ec1: call   1e20e20 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2137ec6: lea    rbp,[rsp+0x38]
    0x2137ecb: mov    rdi,rbp
    0x2137ece: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x2137ed3: mov    r15,QWORD PTR [rsp+0x60]
    0x2137ed8: mov    r12,QWORD PTR [rsp+0x58]
    0x2137edd: mov    rcx,QWORD PTR [rsp+0x8]
    0x2137ee2: add    rcx,0x8
    0x2137ee6: cmp    rcx,QWORD PTR [rsp+0x70]
    0x2137eeb: jne    2137d8f
    0x2137ef1: mov    r15d,DWORD PTR [rsp+0x14]
    0x2137ef6: cmp    r15d,0xffffffff
    0x2137efa: lea    rbx,[rsp+0xa8]
    0x2137f02: je     2137f54
    0x2137f04: lea    rbp,[rsp+0x38]
    0x2137f09: mov    rdi,rbp
    0x2137f0c: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x2137f11: mov    edi,r15d
    0x2137f14: mov    rsi,rbp
    0x2137f17: call   1f98f40 <GameCore::Unit::Commands::Promote::MakeRequests(GameCore::UnitPromotionTypes, GameCore::Unit::Commands::Request*)@plt>
    0x2137f1c: mov    esi,DWORD PTR [r14]
    0x2137f1f: mov    rdi,rbx
    0x2137f22: call   1e5ee30 <GameCore::AI::HomelandUnit::SetID(unsigned int)@plt>
    0x2137f27: mov    esi,0x1
    0x2137f2c: mov    rdi,rbx
    0x2137f2f: call   1e6a110 <GameCore::AI::HomelandUnit::SetMarkComplete(bool)@plt>
    0x2137f34: mov    rdi,rbx
    0x2137f37: mov    rsi,rbp
    0x2137f3a: call   1f49d90 <GameCore::AI::HomelandUnit::SetUnitCommand(GameCore::Unit::Commands::Request const&)@plt>
    0x2137f3f: mov    rdi,QWORD PTR [rsp+0x68]
    0x2137f44: mov    rsi,rbx
    0x2137f47: call   1e03430 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::HomelandUnit const&)@plt>
    0x2137f4c: mov    rdi,rbp
    0x2137f4f: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x2137f54: lea    rbx,[rip+0xcf25bc]        # 2e2a517 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x2f7>
    0x2137f5b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2137f60: add    r14,0x4
    0x2137f64: mov    rdi,QWORD PTR [rsp+0x80]
    0x2137f6c: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2137f71: cmp    r14,rax
    0x2137f74: mov    rbp,QWORD PTR [rsp+0x20]
    0x2137f79: jne    2137c00
    0x2137f7f: mov    rdi,rbp
    0x2137f82: call   1f7a950 <GameCore::AI::Homeland::ExecuteCurrentMoves()@plt>
    0x2137f87: lea    rdi,[rsp+0xa8]
    0x2137f8f: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x2137f94: add    rsp,0xf8
    0x2137f9b: pop    rbx
    0x2137f9c: pop    r12
    0x2137f9e: pop    r13
    0x2137fa0: pop    r14
    0x2137fa2: pop    r15
    0x2137fa4: pop    rbp
    0x2137fa5: ret
    0x2137fa6: jmp    2137fee
    0x2137fa8: jmp    2137fee
    0x2137faa: mov    rbx,rax
    0x2137fad: lea    rdi,[rsp+0x38]
    0x2137fb2: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x2137fb7: jmp    2137ff1
    0x2137fb9: jmp    2137fd2
    0x2137fbb: mov    rbx,rax
    0x2137fbe: jmp    2137fe2
    0x2137fc0: jmp    2137fee
    0x2137fc2: jmp    2137fee
    0x2137fc4: jmp    2137fee
    0x2137fc6: jmp    2137fee
    0x2137fc8: jmp    2137fee
    0x2137fca: jmp    2137fd2
    0x2137fcc: jmp    2137fee
    0x2137fce: jmp    2137fee
    0x2137fd0: jmp    2137fee
    0x2137fd2: mov    rbx,rax
    0x2137fd5: lea    rdi,[rsp+0x90]
    0x2137fdd: call   1e20e20 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2137fe2: lea    rdi,[rsp+0x38]
    0x2137fe7: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x2137fec: jmp    2137ff1
    0x2137fee: mov    rbx,rax
    0x2137ff1: lea    rdi,[rsp+0xa8]
    0x2137ff9: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x2137ffe: mov    rdi,rbx
    0x2138001: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2137b80";
}
// XP2 pending 0x2138010
void GameCore::AI::Homeland::PlotReligiousCombatMoves() {
    /* XP2 assembly
    0x2138010: push   rbp
    0x2138011: push   r15
    0x2138013: push   r14
    0x2138015: push   r13
    0x2138017: push   r12
    0x2138019: push   rbx
    0x213801a: sub    rsp,0x108
    0x2138021: mov    r13,rdi
    0x2138024: lea    rdi,[rsp+0xb8]
    0x213802c: call   1e7f520 <GameCore::AI::HomelandUnit::HomelandUnit()@plt>
    0x2138031: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2138036: mov    rcx,QWORD PTR [rax]
    0x2138039: mov    esi,0xa5819a7c
    0x213803e: mov    rdi,rax
    0x2138041: call   QWORD PTR [rcx+0x48]
    0x2138044: mov    r15,rax
    0x2138047: mov    rdi,QWORD PTR [r13+0xa0]
    0x213804e: call   1e21140 <GameCore::Player::Instance::GetReligiousAI()@plt>
    0x2138053: mov    rdi,rax
    0x2138056: call   1f6a4b0 <GameCore::AI::Religious::GetFavoredReligion() const@plt>
    0x213805b: mov    ebx,eax
    0x213805d: cmp    ebx,0xffffffff
    0x2138060: je     2138524
    0x2138066: mov    rdi,QWORD PTR [r13+0xa0]
    0x213806d: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2138072: mov    rdi,rax
    0x2138075: call   1f0e640 <GameCore::AI::Targets::begin() const@plt>
    0x213807a: mov    rbp,rax
    0x213807d: lea    r14,[r13+0x130]
    0x2138084: jmp    2138094
    0x2138086: cs nop WORD PTR [rax+rax*1+0x0]
    0x2138090: add    rbp,0x28
    0x2138094: mov    rdi,QWORD PTR [r13+0xa0]
    0x213809b: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x21380a0: mov    rdi,rax
    0x21380a3: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x21380a8: cmp    rbp,rax
    0x21380ab: je     213851c
    0x21380b1: mov    eax,DWORD PTR [rbp+0x0]
    0x21380b4: mov    rcx,QWORD PTR [rip+0x19d0f05]        # 3b08fc0 <GameCore::AI::TARGET_RELIGIOUS_UNIT-0xf78f0>
    0x21380bb: cmp    eax,DWORD PTR [rcx]
    0x21380bd: jne    2138090
    0x21380bf: lea    rdi,[rbp+0x10]
    0x21380c3: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x21380c8: mov    r12,rax
    0x21380cb: test   r12,r12
    0x21380ce: je     2138090
    0x21380d0: mov    rdi,r12
    0x21380d3: call   1f0a840 <GameCore::Unit::Instance::GetReligion() const@plt>
    0x21380d8: mov    rdi,rax
    0x21380db: call   1fb8c28 <GameCore::Unit::Religion::GetReligionType() const@plt>
    0x21380e0: cmp    ebx,eax
    0x21380e2: je     2138090
    0x21380e4: lea    rdi,[rsp+0xa0]
    0x21380ec: call   1f691f0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21380f1: mov    DWORD PTR [rsp+0x24],ebx
    0x21380f5: mov    QWORD PTR [rsp+0x10],r15
    0x21380fa: mov    rdi,r14
    0x21380fd: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2138102: mov    rbx,rax
    0x2138105: mov    QWORD PTR [rsp+0x80],r14
    0x213810d: mov    rdi,r14
    0x2138110: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2138115: mov    r14,rax
    0x2138118: cmp    rbx,r14
    0x213811b: je     213820d
    0x2138121: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2138130: mov    rdi,QWORD PTR [r13+0xa0]
    0x2138137: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x213813c: mov    esi,DWORD PTR [rbx]
    0x213813e: mov    rdi,rax
    0x2138141: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2138146: mov    QWORD PTR [rsp+0x28],rax
    0x213814b: test   rax,rax
    0x213814e: je     2138200
    0x2138154: mov    rdi,rax
    0x2138157: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x213815c: test   al,al
    0x213815e: jne    2138200
    0x2138164: mov    rdi,QWORD PTR [rsp+0x28]
    0x2138169: call   1fa4020 <GameCore::Unit::IInstance::IsHuman() const@plt>
    0x213816e: test   al,al
    0x2138170: jne    2138200
    0x2138176: mov    rdi,QWORD PTR [rsp+0x28]
    0x213817b: call   1f0a840 <GameCore::Unit::Instance::GetReligion() const@plt>
    0x2138180: mov    rdi,rax
    0x2138183: call   1fb89d8 <GameCore::Unit::Religion::GetReligiousStrength() const@plt>
    0x2138188: test   eax,eax
    0x213818a: jle    2138200
    0x213818c: mov    rdi,QWORD PTR [rsp+0x28]
    0x2138191: call   1ec88e0 <GameCore::Unit::Instance::GetCombatModifiers() const@plt>
    0x2138196: mov    rdi,rax
    0x2138199: call   1ed7710 <GameCore::Unit::CombatModifiers::IsCannotAttack() const@plt>
    0x213819e: test   al,al
    0x21381a0: jne    2138200
    0x21381a2: mov    rdi,QWORD PTR [rsp+0x28]
    0x21381a7: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x21381ac: test   rax,rax
    0x21381af: je     2138200
    0x21381b1: mov    rdi,QWORD PTR [rsp+0x28]
    0x21381b6: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x21381bb: mov    r15,rax
    0x21381be: mov    rdi,r12
    0x21381c1: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x21381c6: mov    edx,0x2
    0x21381cb: mov    ecx,0x1
    0x21381d0: mov    r8d,0x1
    0x21381d6: xor    r9d,r9d
    0x21381d9: mov    rdi,r15
    0x21381dc: mov    rsi,rax
    0x21381df: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x21381e4: test   al,al
    0x21381e6: je     2138200
    0x21381e8: lea    rdi,[rsp+0xa0]
    0x21381f0: lea    rsi,[rsp+0x28]
    0x21381f5: call   1f195d0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance const* const&)@plt>
    0x21381fa: nop    WORD PTR [rax+rax*1+0x0]
    0x2138200: add    rbx,0x4
    0x2138204: cmp    r14,rbx
    0x2138207: jne    2138130
    0x213820d: lea    rdi,[rsp+0x88]
    0x2138215: call   1ea6d30 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x213821a: mov    rdi,QWORD PTR [r13+0xa0]
    0x2138221: call   1e2fed0 <GameCore::Player::Instance::GetTacticalAI()@plt>
    0x2138226: mov    rbx,rax
    0x2138229: mov    rdi,QWORD PTR [r13+0xa0]
    0x2138230: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2138235: mov    rdi,rax
    0x2138238: call   1f7cf30 <GameCore::AI::Targets::GetTargetList() const@plt>
    0x213823d: lea    r14,[rsp+0x28]
    0x2138242: mov    rdi,r14
    0x2138245: mov    rsi,rax
    0x2138248: call   213c1f0 <GameCore::AI::TargetList GameCore::AI::TargetList::Filter<GameCore::AI::Homeland::PlotReligiousCombatMoves()::$_3>(GameCore::AI::Homeland::PlotReligiousCombatMoves()::$_3) const>
    0x213824d: mov    r8d,0x1
    0x2138253: mov    r9d,0x1
    0x2138259: mov    rdi,rbx
    0x213825c: lea    rsi,[rsp+0xa0]
    0x2138264: mov    rdx,r14
    0x2138267: lea    rcx,[rsp+0x88]
    0x213826f: call   1e06a70 <GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)@plt>
    0x2138274: mov    rdi,r14
    0x2138277: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x213827c: mov    r15,QWORD PTR [rsp+0x10]
    0x2138281: test   r15,r15
    0x2138284: je     2138424
    0x213828a: mov    rax,QWORD PTR [r15]
    0x213828d: mov    rdi,r15
    0x2138290: call   QWORD PTR [rax+0x38]
    0x2138293: test   al,al
    0x2138295: je     2138424
    0x213829b: lea    rbx,[rsp+0x88]
    0x21382a3: mov    rdi,rbx
    0x21382a6: call   1fb3b60 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21382ab: mov    r14,rax
    0x21382ae: mov    rdi,rbx
    0x21382b1: call   1e141a0 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21382b6: mov    QWORD PTR [rsp+0x78],rax
    0x21382bb: cmp    r14,rax
    0x21382be: je     2138424
    0x21382c4: cmp    DWORD PTR [r14+0x2c],0x0
    0x21382c9: js     2138415
    0x21382cf: mov    rdi,QWORD PTR [r13+0xa0]
    0x21382d6: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21382db: mov    rbx,rax
    0x21382de: mov    rdi,r14
    0x21382e1: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x21382e6: mov    rdi,rbx
    0x21382e9: mov    esi,eax
    0x21382eb: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x21382f0: mov    QWORD PTR [rsp+0x8],rax
    0x21382f5: mov    rax,QWORD PTR [r15]
    0x21382f8: mov    r15,QWORD PTR [rax+0x10]
    0x21382fc: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2138301: mov    rdi,rax
    0x2138304: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2138309: mov    DWORD PTR [rsp+0x20],eax
    0x213830d: mov    rdi,QWORD PTR [r13+0xa0]
    0x2138314: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2138319: mov    DWORD PTR [rsp+0x1c],eax
    0x213831d: mov    rdi,QWORD PTR [rip+0x19d0c9c]        # 3b08fc0 <GameCore::AI::TARGET_RELIGIOUS_UNIT-0xf78f0>
    0x2138324: call   1e02a70 <GameCore::AI::Targets::TargetName(GameCore::AI::AiTargetType const&)@plt>
    0x2138329: mov    QWORD PTR [rsp+0x70],rax
    0x213832e: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2138333: mov    rbx,rax
    0x2138336: mov    rdi,r12
    0x2138339: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x213833e: mov    rdi,rbx
    0x2138341: mov    esi,eax
    0x2138343: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2138348: mov    rdi,rax
    0x213834b: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x2138350: mov    QWORD PTR [rsp+0x68],rax
    0x2138355: mov    rdi,r12
    0x2138358: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x213835d: mov    QWORD PTR [rsp+0x60],rax
    0x2138362: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2138367: mov    rbx,rax
    0x213836a: mov    rdi,QWORD PTR [rsp+0x8]
    0x213836f: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2138374: mov    rdi,rbx
    0x2138377: mov    esi,eax
    0x2138379: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x213837e: mov    rdi,rax
    0x2138381: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x2138386: mov    rbx,rax
    0x2138389: mov    rdi,QWORD PTR [rsp+0x8]
    0x213838e: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2138393: mov    QWORD PTR [rsp+0x58],rax
    0x2138398: mov    eax,DWORD PTR [r14+0x20]
    0x213839c: mov    QWORD PTR [rsp+0x50],rax
    0x21383a1: mov    eax,DWORD PTR [r14+0x10]
    0x21383a5: mov    QWORD PTR [rsp+0x48],rax
    0x21383aa: mov    r10d,DWORD PTR [r14+0x14]
    0x21383ae: mov    r11d,DWORD PTR [r14+0x18]
    0x21383b2: mov    QWORD PTR [rsp+0x8],r15
    0x21383b7: mov    r15d,DWORD PTR [r14+0x1c]
    0x21383bb: sub    rsp,0x8
    0x21383bf: mov    eax,0x0
    0x21383c4: mov    rdi,QWORD PTR [rsp+0x18]
    0x21383c9: lea    rsi,[rip+0xcf2161]        # 2e2a531 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x311>
    0x21383d0: mov    edx,DWORD PTR [rsp+0x28]
    0x21383d4: mov    ecx,DWORD PTR [rsp+0x24]
    0x21383d8: lea    r8,[rip+0xcc2597]        # 2dfa976 <_fini+0x9a2>
    0x21383df: mov    r9,QWORD PTR [rsp+0x78]
    0x21383e4: push   r15
    0x21383e6: mov    r15,QWORD PTR [rsp+0x20]
    0x21383eb: push   r11
    0x21383ed: push   r10
    0x21383ef: push   QWORD PTR [rsp+0x68]
    0x21383f3: push   QWORD PTR [rsp+0x78]
    0x21383f7: push   QWORD PTR [rsp+0x88]
    0x21383fe: push   rbx
    0x21383ff: push   QWORD PTR [rsp+0xa0]
    0x2138406: push   QWORD PTR [rsp+0xb0]
    0x213840d: call   QWORD PTR [rsp+0x58]
    0x2138411: add    rsp,0x50
    0x2138415: add    r14,0x38
    0x2138419: cmp    QWORD PTR [rsp+0x78],r14
    0x213841e: jne    21382c4
    0x2138424: mov    rdi,QWORD PTR [r13+0xa0]
    0x213842b: call   1e2fed0 <GameCore::Player::Instance::GetTacticalAI()@plt>
    0x2138430: mov    rdi,rax
    0x2138433: lea    rsi,[rsp+0x88]
    0x213843b: call   1e8d030 <GameCore::AI::Tactical::ExecuteAttack(Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2138440: lea    rbx,[rsp+0x28]
    0x2138445: mov    rdi,rbx
    0x2138448: call   1f42af0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x213844d: lea    r14,[rsp+0xa0]
    0x2138455: mov    rdi,r14
    0x2138458: call   1e95680 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x213845d: mov    esi,eax
    0x213845f: mov    rdi,rbx
    0x2138462: call   1f616d0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2138467: mov    rdi,r14
    0x213846a: call   1f0a7a0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x213846f: mov    rbx,rax
    0x2138472: mov    rdi,r14
    0x2138475: call   1e5ea00 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x213847a: mov    r14,rax
    0x213847d: cmp    rbx,r14
    0x2138480: je     21384e7
    0x2138482: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2138490: mov    rdi,QWORD PTR [rbx]
    0x2138493: call   1faff50 <GameCore::Unit::Instance::HasMoved() const@plt>
    0x2138498: test   al,al
    0x213849a: jne    21384de
    0x213849c: mov    rdi,QWORD PTR [rbx]
    0x213849f: call   1eab780 <GameCore::Unit::Instance::HasAttacked() const@plt>
    0x21384a4: test   al,al
    0x21384a6: jne    21384de
    0x21384a8: mov    rdi,QWORD PTR [r13+0xa0]
    0x21384af: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21384b4: mov    r15,rax
    0x21384b7: mov    rdi,QWORD PTR [rbx]
    0x21384ba: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x21384bf: mov    rdi,r15
    0x21384c2: mov    r15,QWORD PTR [rsp+0x10]
    0x21384c7: mov    esi,eax
    0x21384c9: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x21384ce: mov    rdi,r13
    0x21384d1: mov    rsi,rax
    0x21384d4: lea    rdx,[rsp+0x28]
    0x21384d9: call   1eed030 <GameCore::AI::Homeland::MoveToSafestPoint(GameCore::Unit::Instance*, Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x21384de: add    rbx,0x8
    0x21384e2: cmp    r14,rbx
    0x21384e5: jne    2138490
    0x21384e7: lea    rdi,[rsp+0x28]
    0x21384ec: call   1f47f30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21384f1: lea    rdi,[rsp+0x88]
    0x21384f9: call   1ee3350 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21384fe: lea    rdi,[rsp+0xa0]
    0x2138506: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x213850b: mov    ebx,DWORD PTR [rsp+0x24]
    0x213850f: mov    r14,QWORD PTR [rsp+0x80]
    0x2138517: jmp    2138090
    0x213851c: mov    rdi,r13
    0x213851f: call   1f7a950 <GameCore::AI::Homeland::ExecuteCurrentMoves()@plt>
    0x2138524: lea    rdi,[rsp+0xb8]
    0x213852c: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x2138531: add    rsp,0x108
    0x2138538: pop    rbx
    0x2138539: pop    r12
    0x213853b: pop    r13
    0x213853d: pop    r14
    0x213853f: pop    r15
    0x2138541: pop    rbp
    0x2138542: ret
    0x2138543: jmp    2138594
    0x2138545: jmp    2138594
    0x2138547: jmp    2138594
    0x2138549: jmp    2138578
    0x213854b: mov    rbx,rax
    0x213854e: jmp    2138585
    0x2138550: mov    rbx,rax
    0x2138553: lea    rdi,[rsp+0x28]
    0x2138558: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x213855d: jmp    2138585
    0x213855f: mov    rbx,rax
    0x2138562: jmp    2138585
    0x2138564: jmp    2138599
    0x2138566: mov    rbx,rax
    0x2138569: jmp    2138585
    0x213856b: jmp    2138594
    0x213856d: jmp    2138578
    0x213856f: jmp    2138594
    0x2138571: mov    rbx,rax
    0x2138574: jmp    2138585
    0x2138576: jmp    2138594
    0x2138578: mov    rbx,rax
    0x213857b: lea    rdi,[rsp+0x28]
    0x2138580: call   1f47f30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2138585: lea    rdi,[rsp+0x88]
    0x213858d: call   1ee3350 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2138592: jmp    213859c
    0x2138594: mov    rbx,rax
    0x2138597: jmp    21385a9
    0x2138599: mov    rbx,rax
    0x213859c: lea    rdi,[rsp+0xa0]
    0x21385a4: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21385a9: lea    rdi,[rsp+0xb8]
    0x21385b1: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x21385b6: mov    rdi,rbx
    0x21385b9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2138010";
}
// XP2 pending 0x21385c0
void GameCore::AI::Homeland::PlotReligiousHealMoves() {
    /* XP2 assembly
    0x21385c0: push   rbp
    0x21385c1: push   r15
    0x21385c3: push   r14
    0x21385c5: push   r13
    0x21385c7: push   r12
    0x21385c9: push   rbx
    0x21385ca: sub    rsp,0xc8
    0x21385d1: mov    r12,rdi
    0x21385d4: mov    rdi,QWORD PTR [r12+0xa0]
    0x21385dc: call   1e21140 <GameCore::Player::Instance::GetReligiousAI()@plt>
    0x21385e1: mov    rdi,rax
    0x21385e4: call   1f6a4b0 <GameCore::AI::Religious::GetFavoredReligion() const@plt>
    0x21385e9: cmp    eax,0xffffffff
    0x21385ec: je     2138aac
    0x21385f2: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21385f7: mov    QWORD PTR [rsp+0x40],rax
    0x21385fc: lea    rbp,[r12+0x130]
    0x2138604: mov    rdi,rbp
    0x2138607: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x213860c: mov    rbx,rax
    0x213860f: mov    rdi,rbp
    0x2138612: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2138617: mov    QWORD PTR [rsp+0x48],rax
    0x213861c: cmp    rbx,rax
    0x213861f: je     2138aa4
    0x2138625: lea    rax,[r12+0x148]
    0x213862d: mov    QWORD PTR [rsp+0x18],rax
    0x2138632: lea    rbp,[rsp+0x58]
    0x2138637: lea    r15,[rsp+0xa8]
    0x213863f: lea    r13,[rsp+0x38]
    0x2138644: mov    QWORD PTR [rsp+0x28],r12
    0x2138649: nop    DWORD PTR [rax+0x0]
    0x2138650: mov    rdi,QWORD PTR [r12+0xa0]
    0x2138658: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x213865d: mov    QWORD PTR [rsp+0x50],rbx
    0x2138662: mov    esi,DWORD PTR [rbx]
    0x2138664: mov    rdi,rax
    0x2138667: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x213866c: mov    r14,rax
    0x213866f: test   r14,r14
    0x2138672: je     2138a90
    0x2138678: mov    rdi,r14
    0x213867b: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2138680: test   al,al
    0x2138682: jne    2138a90
    0x2138688: mov    rdi,r14
    0x213868b: call   1fa4020 <GameCore::Unit::IInstance::IsHuman() const@plt>
    0x2138690: test   al,al
    0x2138692: jne    2138a90
    0x2138698: mov    rdi,r14
    0x213869b: call   1f0a840 <GameCore::Unit::Instance::GetReligion() const@plt>
    0x21386a0: mov    rdi,rax
    0x21386a3: call   1fb8b48 <GameCore::Unit::Religion::GetReligiousHealCharges() const@plt>
    0x21386a8: test   eax,eax
    0x21386aa: jle    2138a90
    0x21386b0: mov    rdi,QWORD PTR [r12+0xa0]
    0x21386b8: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21386bd: mov    r12,rax
    0x21386c0: mov    rdi,r12
    0x21386c3: call   1f61d00 <GameCore::Player::Units::begin() const@plt>
    0x21386c8: mov    QWORD PTR [rsp+0x58],rax
    0x21386cd: mov    rdi,r12
    0x21386d0: call   1edecd0 <GameCore::Player::Units::end() const@plt>
    0x21386d5: mov    QWORD PTR [rsp+0xa8],rax
    0x21386dd: mov    rdi,rbp
    0x21386e0: mov    rsi,r15
    0x21386e3: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21386e8: test   al,al
    0x21386ea: je     2138816
    0x21386f0: xor    eax,eax
    0x21386f2: mov    QWORD PTR [rsp+0x10],rax
    0x21386f7: mov    DWORD PTR [rsp+0xc],0x0
    0x21386ff: xor    eax,eax
    0x2138701: mov    QWORD PTR [rsp+0x30],rax
    0x2138706: xor    eax,eax
    0x2138708: mov    QWORD PTR [rsp+0x20],rax
    0x213870d: nop    DWORD PTR [rax]
    0x2138710: mov    rbx,r13
    0x2138713: mov    r13,r15
    0x2138716: mov    r15,rbp
    0x2138719: mov    rdi,rbp
    0x213871c: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2138721: mov    r12,rax
    0x2138724: mov    rdi,r12
    0x2138727: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x213872c: mov    ebp,eax
    0x213872e: mov    rdi,r14
    0x2138731: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2138736: cmp    ebp,eax
    0x2138738: je     21387f0
    0x213873e: mov    rdi,r12
    0x2138741: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2138746: test   al,al
    0x2138748: jne    21387f0
    0x213874e: mov    rdi,r12
    0x2138751: call   1f0a840 <GameCore::Unit::Instance::GetReligion() const@plt>
    0x2138756: mov    rdi,rax
    0x2138759: call   1fb89d8 <GameCore::Unit::Religion::GetReligiousStrength() const@plt>
    0x213875e: test   eax,eax
    0x2138760: jle    21387f0
    0x2138766: mov    rdi,r14
    0x2138769: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x213876e: mov    rbp,rax
    0x2138771: mov    rdi,r12
    0x2138774: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2138779: mov    rdi,QWORD PTR [rsp+0x40]
    0x213877e: mov    rsi,rbp
    0x2138781: mov    rdx,rax
    0x2138784: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2138789: mov    ebp,eax
    0x213878b: mov    rdi,r12
    0x213878e: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x2138793: test   eax,eax
    0x2138795: jle    21387a5
    0x2138797: cmp    QWORD PTR [rsp+0x10],0x0
    0x213879d: je     21387dc
    0x213879f: cmp    ebp,DWORD PTR [rsp+0x20]
    0x21387a3: jl     21387dc
    0x21387a5: mov    rdi,r12
    0x21387a8: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x21387ad: test   eax,eax
    0x21387af: jne    21387f0
    0x21387b1: mov    rax,QWORD PTR [rsp+0x30]
    0x21387b6: mov    rdx,rax
    0x21387b9: test   rdx,rdx
    0x21387bc: sete   al
    0x21387bf: mov    esi,DWORD PTR [rsp+0xc]
    0x21387c3: cmp    ebp,esi
    0x21387c5: setl   cl
    0x21387c8: or     cl,al
    0x21387ca: cmovne rdx,r12
    0x21387ce: mov    QWORD PTR [rsp+0x30],rdx
    0x21387d3: cmovne esi,ebp
    0x21387d6: mov    DWORD PTR [rsp+0xc],esi
    0x21387da: jmp    21387f0
    0x21387dc: mov    eax,ebp
    0x21387de: mov    QWORD PTR [rsp+0x20],rax
    0x21387e3: mov    QWORD PTR [rsp+0x10],r12
    0x21387e8: nop    DWORD PTR [rax+rax*1+0x0]
    0x21387f0: mov    rbp,r15
    0x21387f3: mov    r15,r13
    0x21387f6: mov    r13,rbx
    0x21387f9: mov    rdi,rbp
    0x21387fc: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2138801: mov    rdi,rbp
    0x2138804: mov    rsi,r15
    0x2138807: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x213880c: test   al,al
    0x213880e: jne    2138710
    0x2138814: jmp    2138833
    0x2138816: xor    eax,eax
    0x2138818: mov    QWORD PTR [rsp+0x20],rax
    0x213881d: xor    eax,eax
    0x213881f: mov    QWORD PTR [rsp+0x30],rax
    0x2138824: mov    DWORD PTR [rsp+0xc],0x0
    0x213882c: xor    eax,eax
    0x213882e: mov    QWORD PTR [rsp+0x10],rax
    0x2138833: mov    rdi,r13
    0x2138836: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x213883b: mov    rbx,QWORD PTR [rsp+0x10]
    0x2138840: test   rbx,rbx
    0x2138843: je     213890d
    0x2138849: mov    rdi,r14
    0x213884c: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x2138851: mov    r12,rax
    0x2138854: mov    rdi,rbx
    0x2138857: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x213885c: mov    edx,0x1
    0x2138861: mov    ecx,0x1
    0x2138866: mov    r8d,0x1
    0x213886c: mov    rdi,r12
    0x213886f: mov    rsi,rax
    0x2138872: mov    r9,r13
    0x2138875: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x213887a: test   al,al
    0x213887c: je     213890d
    0x2138882: mov    rdi,rbp
    0x2138885: call   1e7f520 <GameCore::AI::HomelandUnit::HomelandUnit()@plt>
    0x213888a: mov    rdi,r14
    0x213888d: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2138892: mov    rdi,rbp
    0x2138895: mov    esi,eax
    0x2138897: call   1e5ee30 <GameCore::AI::HomelandUnit::SetID(unsigned int)@plt>
    0x213889c: mov    esi,0x1
    0x21388a1: mov    rdi,rbp
    0x21388a4: call   1e6a110 <GameCore::AI::HomelandUnit::SetMarkComplete(bool)@plt>
    0x21388a9: mov    esi,DWORD PTR [rsp+0x38]
    0x21388ad: mov    edx,DWORD PTR [rsp+0x3c]
    0x21388b1: xor    ecx,ecx
    0x21388b3: mov    rdi,r15
    0x21388b6: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x21388bb: mov    r12,QWORD PTR [rsp+0x28]
    0x21388c0: mov    rdi,rbp
    0x21388c3: mov    rsi,r15
    0x21388c6: call   1f35bd0 <GameCore::AI::HomelandUnit::SetUnitOrder(GameCore::Unit::Operations::Request const&)@plt>
    0x21388cb: mov    rdi,r15
    0x21388ce: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x21388d3: mov    rdi,QWORD PTR [rsp+0x18]
    0x21388d8: mov    rsi,rbp
    0x21388db: call   1e03430 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::HomelandUnit const&)@plt>
    0x21388e0: mov    rdi,r15
    0x21388e3: call   1f4a110 <GameCore::Unit::Operations::ReligiousHeal::MakeRequest()@plt>
    0x21388e8: mov    rdi,rbp
    0x21388eb: mov    rsi,r15
    0x21388ee: call   1f35bd0 <GameCore::AI::HomelandUnit::SetUnitOrder(GameCore::Unit::Operations::Request const&)@plt>
    0x21388f3: mov    rdi,r15
    0x21388f6: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x21388fb: mov    rdi,QWORD PTR [rsp+0x18]
    0x2138900: mov    rsi,rbp
    0x2138903: call   1e03430 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::HomelandUnit const&)@plt>
    0x2138908: jmp    2138a83
    0x213890d: mov    rax,QWORD PTR [rsp+0x30]
    0x2138912: test   rax,rax
    0x2138915: je     21389ae
    0x213891b: mov    rcx,QWORD PTR [rsp+0x20]
    0x2138920: add    ecx,ecx
    0x2138922: cmp    DWORD PTR [rsp+0xc],ecx
    0x2138926: jge    21389ae
    0x213892c: mov    rbx,rax
    0x213892f: mov    rdi,rbp
    0x2138932: call   1e7f520 <GameCore::AI::HomelandUnit::HomelandUnit()@plt>
    0x2138937: mov    rdi,r14
    0x213893a: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x213893f: mov    rdi,rbp
    0x2138942: mov    esi,eax
    0x2138944: call   1e5ee30 <GameCore::AI::HomelandUnit::SetID(unsigned int)@plt>
    0x2138949: mov    esi,0x1
    0x213894e: mov    rdi,rbp
    0x2138951: call   1e6a110 <GameCore::AI::HomelandUnit::SetMarkComplete(bool)@plt>
    0x2138956: mov    rdi,rbx
    0x2138959: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x213895e: mov    r14d,DWORD PTR [rax]
    0x2138961: mov    rdi,rbx
    0x2138964: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2138969: mov    edx,DWORD PTR [rax+0x4]
    0x213896c: mov    ecx,0x1000
    0x2138971: mov    rdi,r15
    0x2138974: mov    esi,r14d
    0x2138977: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x213897c: mov    rdi,rbp
    0x213897f: mov    rsi,r15
    0x2138982: call   1f35bd0 <GameCore::AI::HomelandUnit::SetUnitOrder(GameCore::Unit::Operations::Request const&)@plt>
    0x2138987: mov    rdi,r15
    0x213898a: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x213898f: mov    rdi,QWORD PTR [rsp+0x18]
    0x2138994: mov    rsi,rbp
    0x2138997: call   1e03430 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::HomelandUnit const&)@plt>
    0x213899c: mov    rdi,rbp
    0x213899f: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x21389a4: mov    r12,QWORD PTR [rsp+0x28]
    0x21389a9: jmp    2138a90
    0x21389ae: mov    rax,QWORD PTR [rsp+0x10]
    0x21389b3: test   rax,rax
    0x21389b6: je     2138a2f
    0x21389b8: mov    rbx,rax
    0x21389bb: mov    rdi,rbp
    0x21389be: call   1e7f520 <GameCore::AI::HomelandUnit::HomelandUnit()@plt>
    0x21389c3: mov    rdi,r14
    0x21389c6: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x21389cb: mov    rdi,rbp
    0x21389ce: mov    esi,eax
    0x21389d0: call   1e5ee30 <GameCore::AI::HomelandUnit::SetID(unsigned int)@plt>
    0x21389d5: mov    esi,0x1
    0x21389da: mov    rdi,rbp
    0x21389dd: call   1e6a110 <GameCore::AI::HomelandUnit::SetMarkComplete(bool)@plt>
    0x21389e2: mov    rdi,rbx
    0x21389e5: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x21389ea: mov    r12,QWORD PTR [rsp+0x28]
    0x21389ef: mov    r14d,DWORD PTR [rax]
    0x21389f2: mov    rdi,rbx
    0x21389f5: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x21389fa: mov    edx,DWORD PTR [rax+0x4]
    0x21389fd: mov    ecx,0x1000
    0x2138a02: mov    rdi,r15
    0x2138a05: mov    esi,r14d
    0x2138a08: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x2138a0d: mov    rdi,rbp
    0x2138a10: mov    rsi,r15
    0x2138a13: call   1f35bd0 <GameCore::AI::HomelandUnit::SetUnitOrder(GameCore::Unit::Operations::Request const&)@plt>
    0x2138a18: mov    rdi,r15
    0x2138a1b: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x2138a20: mov    rdi,QWORD PTR [rsp+0x18]
    0x2138a25: mov    rsi,rbp
    0x2138a28: call   1e03430 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::HomelandUnit const&)@plt>
    0x2138a2d: jmp    2138a83
    0x2138a2f: mov    rdi,rbp
    0x2138a32: call   1e7f520 <GameCore::AI::HomelandUnit::HomelandUnit()@plt>
    0x2138a37: mov    rdi,r14
    0x2138a3a: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2138a3f: mov    rdi,rbp
    0x2138a42: mov    esi,eax
    0x2138a44: call   1e5ee30 <GameCore::AI::HomelandUnit::SetID(unsigned int)@plt>
    0x2138a49: mov    esi,0x1
    0x2138a4e: mov    rdi,rbp
    0x2138a51: call   1e6a110 <GameCore::AI::HomelandUnit::SetMarkComplete(bool)@plt>
    0x2138a56: mov    rdi,r15
    0x2138a59: call   1f2afd0 <GameCore::Unit::Operations::Fortify::MakeRequest()@plt>
    0x2138a5e: mov    r12,QWORD PTR [rsp+0x28]
    0x2138a63: mov    rdi,rbp
    0x2138a66: mov    rsi,r15
    0x2138a69: call   1f35bd0 <GameCore::AI::HomelandUnit::SetUnitOrder(GameCore::Unit::Operations::Request const&)@plt>
    0x2138a6e: mov    rdi,r15
    0x2138a71: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x2138a76: mov    rdi,QWORD PTR [rsp+0x18]
    0x2138a7b: mov    rsi,rbp
    0x2138a7e: call   1e03430 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::HomelandUnit const&)@plt>
    0x2138a83: mov    rdi,rbp
    0x2138a86: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x2138a8b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2138a90: mov    rbx,QWORD PTR [rsp+0x50]
    0x2138a95: add    rbx,0x4
    0x2138a99: cmp    rbx,QWORD PTR [rsp+0x48]
    0x2138a9e: jne    2138650
    0x2138aa4: mov    rdi,r12
    0x2138aa7: call   1f7a950 <GameCore::AI::Homeland::ExecuteCurrentMoves()@plt>
    0x2138aac: add    rsp,0xc8
    0x2138ab3: pop    rbx
    0x2138ab4: pop    r12
    0x2138ab6: pop    r13
    0x2138ab8: pop    r14
    0x2138aba: pop    r15
    0x2138abc: pop    rbp
    0x2138abd: ret
    0x2138abe: jmp    2138ace
    0x2138ac0: jmp    2138ace
    0x2138ac2: jmp    2138ace
    0x2138ac4: jmp    2138ace
    0x2138ac6: jmp    2138ace
    0x2138ac8: jmp    2138ace
    0x2138aca: jmp    2138ace
    0x2138acc: jmp    2138ace
    0x2138ace: mov    rbx,rax
    0x2138ad1: lea    rdi,[rsp+0x58]
    0x2138ad6: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x2138adb: mov    rdi,rbx
    0x2138ade: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21385c0";
}
// XP2 pending 0x2139860
void GameCore::AI::Homeland::PlotSupportFormationMoves() {
    /* XP2 assembly
    0x2139860: push   rbp
    0x2139861: push   r15
    0x2139863: push   r14
    0x2139865: push   r13
    0x2139867: push   r12
    0x2139869: push   rbx
    0x213986a: sub    rsp,0x118
    0x2139871: mov    r15,rdi
    0x2139874: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2139879: mov    rcx,QWORD PTR [rax]
    0x213987c: mov    esi,0xa5819a7c
    0x2139881: mov    rdi,rax
    0x2139884: call   QWORD PTR [rcx+0x48]
    0x2139887: mov    QWORD PTR [rsp+0x28],rax
    0x213988c: lea    rbp,[r15+0x130]
    0x2139893: mov    rdi,rbp
    0x2139896: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x213989b: mov    rbx,rax
    0x213989e: mov    rdi,rbp
    0x21398a1: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21398a6: mov    QWORD PTR [rsp+0x48],rax
    0x21398ab: cmp    rbx,rax
    0x21398ae: je     2139d6f
    0x21398b4: lea    rax,[r15+0x148]
    0x21398bb: mov    QWORD PTR [rsp+0x40],rax
    0x21398c0: lea    r12,[rsp+0xc8]
    0x21398c8: nop    DWORD PTR [rax+rax*1+0x0]
    0x21398d0: mov    rdi,QWORD PTR [r15+0xa0]
    0x21398d7: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21398dc: mov    esi,DWORD PTR [rbx]
    0x21398de: mov    rdi,rax
    0x21398e1: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x21398e6: mov    r14,rax
    0x21398e9: test   r14,r14
    0x21398ec: je     2139d60
    0x21398f2: mov    rdi,r14
    0x21398f5: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x21398fa: test   al,al
    0x21398fc: jne    2139d60
    0x2139902: mov    rdi,r14
    0x2139905: call   1faa410 <GameCore::Unit::CInstance::GetFormationClass() const@plt>
    0x213990a: cmp    eax,0x2
    0x213990d: je     2139927
    0x213990f: mov    rdi,r14
    0x2139912: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x2139917: mov    rdi,rax
    0x213991a: call   1f7c3a0 <GameCore::Definition::Unit::IsFoundCity() const@plt>
    0x213991f: test   al,al
    0x2139921: je     2139d60
    0x2139927: mov    rdi,r14
    0x213992a: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x213992f: mov    rdi,rax
    0x2139932: call   1f1a390 <GameCore::Formation::Instance::GetUnits() const@plt>
    0x2139937: mov    rdi,rax
    0x213993a: call   1e5bb90 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 4u, 1u, 51u> >::size() const@plt>
    0x213993f: cmp    eax,0x1
    0x2139942: jne    2139d60
    0x2139948: mov    rdi,r14
    0x213994b: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x2139950: test   rax,rax
    0x2139953: je     2139d60
    0x2139959: mov    QWORD PTR [rsp+0x30],rax
    0x213995e: mov    rdi,QWORD PTR [r15+0xa0]
    0x2139965: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x213996a: mov    rbp,rax
    0x213996d: mov    rdi,rbp
    0x2139970: call   1f61d00 <GameCore::Player::Units::begin() const@plt>
    0x2139975: mov    QWORD PTR [rsp+0xc8],rax
    0x213997d: mov    rdi,rbp
    0x2139980: call   1edecd0 <GameCore::Player::Units::end() const@plt>
    0x2139985: mov    QWORD PTR [rsp+0x70],rax
    0x213998a: mov    rdi,r12
    0x213998d: lea    rbp,[rsp+0x70]
    0x2139992: mov    rsi,rbp
    0x2139995: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x213999a: test   al,al
    0x213999c: je     21399c1
    0x213999e: xor    eax,eax
    0x21399a0: mov    QWORD PTR [rsp+0x10],rax
    0x21399a5: mov    DWORD PTR [rsp+0x20],0x0
    0x21399ad: mov    DWORD PTR [rsp+0xc],0x0
    0x21399b5: xor    eax,eax
    0x21399b7: mov    QWORD PTR [rsp+0x18],rax
    0x21399bc: jmp    2139ac0
    0x21399c1: xor    ebp,ebp
    0x21399c3: xor    eax,eax
    0x21399c5: mov    QWORD PTR [rsp+0x18],rax
    0x21399ca: cmp    QWORD PTR [rsp+0x28],0x0
    0x21399d0: jne    2139c86
    0x21399d6: jmp    2139d60
    0x21399db: mov    rdi,r13
    0x21399de: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x21399e3: mov    edx,0x2
    0x21399e8: xor    ecx,ecx
    0x21399ea: xor    r8d,r8d
    0x21399ed: xor    r9d,r9d
    0x21399f0: mov    rdi,QWORD PTR [rsp+0x30]
    0x21399f5: mov    rsi,rax
    0x21399f8: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x21399fd: test   al,al
    0x21399ff: je     2139a47
    0x2139a01: cmp    QWORD PTR [rsp+0x10],0x0
    0x2139a07: lea    rbp,[rsp+0x70]
    0x2139a0c: je     2139a22
    0x2139a0e: xor    esi,esi
    0x2139a10: mov    rdi,r13
    0x2139a13: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x2139a18: cmp    eax,DWORD PTR [rsp+0xc]
    0x2139a1c: jle    2139b60
    0x2139a22: xor    esi,esi
    0x2139a24: mov    rdi,r13
    0x2139a27: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x2139a2c: mov    DWORD PTR [rsp+0xc],eax
    0x2139a30: mov    rdi,r13
    0x2139a33: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2139a38: mov    QWORD PTR [rsp+0x18],rax
    0x2139a3d: mov    QWORD PTR [rsp+0x10],r13
    0x2139a42: jmp    2139b60
    0x2139a47: cmp    DWORD PTR [rsp+0xc],0x0
    0x2139a4c: je     2139a5a
    0x2139a4e: cmp    QWORD PTR [rsp+0x10],0x0
    0x2139a54: jne    2139b56
    0x2139a5a: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2139a5f: mov    QWORD PTR [rsp+0x38],rax
    0x2139a64: mov    rdi,r13
    0x2139a67: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2139a6c: mov    rbp,rax
    0x2139a6f: mov    rdi,r14
    0x2139a72: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2139a77: mov    rdi,QWORD PTR [rsp+0x38]
    0x2139a7c: mov    rsi,rbp
    0x2139a7f: mov    rdx,rax
    0x2139a82: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2139a87: mov    ebp,eax
    0x2139a89: cmp    QWORD PTR [rsp+0x10],0x0
    0x2139a8f: je     2139a9b
    0x2139a91: cmp    ebp,DWORD PTR [rsp+0x20]
    0x2139a95: jge    2139b56
    0x2139a9b: mov    rdi,r13
    0x2139a9e: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2139aa3: mov    QWORD PTR [rsp+0x18],rax
    0x2139aa8: mov    DWORD PTR [rsp+0x20],ebp
    0x2139aac: mov    QWORD PTR [rsp+0x10],r13
    0x2139ab1: jmp    2139b56
    0x2139ab6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2139ac0: mov    rdi,r12
    0x2139ac3: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2139ac8: mov    r13,rax
    0x2139acb: mov    rdi,r13
    0x2139ace: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2139ad3: test   al,al
    0x2139ad5: jne    2139b60
    0x2139adb: mov    rdi,r13
    0x2139ade: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2139ae3: mov    rdi,rax
    0x2139ae6: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2139aeb: test   al,al
    0x2139aed: je     2139b60
    0x2139aef: mov    rdi,r13
    0x2139af2: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x2139af7: cmp    eax,0xffffffff
    0x2139afa: je     2139b0d
    0x2139afc: mov    rdi,r13
    0x2139aff: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x2139b04: cmp    eax,DWORD PTR [r15+0xb8]
    0x2139b0b: jne    2139b60
    0x2139b0d: mov    rdi,r13
    0x2139b10: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2139b15: mov    ebp,eax
    0x2139b17: mov    rdi,r14
    0x2139b1a: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2139b1f: cmp    ebp,eax
    0x2139b21: jne    2139b56
    0x2139b23: xor    esi,esi
    0x2139b25: mov    rdi,r13
    0x2139b28: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x2139b2d: test   eax,eax
    0x2139b2f: jle    2139b56
    0x2139b31: mov    rdi,r13
    0x2139b34: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x2139b39: mov    rbp,rax
    0x2139b3c: mov    rdi,r14
    0x2139b3f: call   1faa410 <GameCore::Unit::CInstance::GetFormationClass() const@plt>
    0x2139b44: mov    rdi,rbp
    0x2139b47: mov    esi,eax
    0x2139b49: call   1fb4810 <GameCore::Formation::Instance::IncludesUnitOfClass(GameCore::FormationClassTypes) const@plt>
    0x2139b4e: test   al,al
    0x2139b50: je     21399db
    0x2139b56: lea    rbp,[rsp+0x70]
    0x2139b5b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2139b60: mov    rdi,r12
    0x2139b63: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2139b68: mov    rdi,r12
    0x2139b6b: mov    rsi,rbp
    0x2139b6e: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2139b73: test   al,al
    0x2139b75: jne    2139ac0
    0x2139b7b: cmp    QWORD PTR [rsp+0x10],0x0
    0x2139b81: je     2139c78
    0x2139b87: mov    rdi,r12
    0x2139b8a: call   1e7f520 <GameCore::AI::HomelandUnit::HomelandUnit()@plt>
    0x2139b8f: mov    rdi,r14
    0x2139b92: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2139b97: mov    rdi,r12
    0x2139b9a: mov    esi,eax
    0x2139b9c: call   1e5ee30 <GameCore::AI::HomelandUnit::SetID(unsigned int)@plt>
    0x2139ba1: mov    r13,QWORD PTR [rsp+0x18]
    0x2139ba6: mov    rdi,r13
    0x2139ba9: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x2139bae: mov    DWORD PTR [rsp+0x10],eax
    0x2139bb2: mov    rdi,r13
    0x2139bb5: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x2139bba: xor    ecx,ecx
    0x2139bbc: mov    rdi,rbp
    0x2139bbf: mov    esi,DWORD PTR [rsp+0x10]
    0x2139bc3: mov    edx,eax
    0x2139bc5: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x2139bca: mov    rdi,r12
    0x2139bcd: mov    rsi,rbp
    0x2139bd0: call   1f35bd0 <GameCore::AI::HomelandUnit::SetUnitOrder(GameCore::Unit::Operations::Request const&)@plt>
    0x2139bd5: mov    rdi,rbp
    0x2139bd8: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x2139bdd: mov    r13,QWORD PTR [rsp+0x40]
    0x2139be2: mov    rdi,r13
    0x2139be5: mov    rsi,r12
    0x2139be8: call   1e03430 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::HomelandUnit const&)@plt>
    0x2139bed: mov    rdi,rbp
    0x2139bf0: call   1e7f520 <GameCore::AI::HomelandUnit::HomelandUnit()@plt>
    0x2139bf5: lea    rdi,[rsp+0x50]
    0x2139bfa: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x2139bff: lea    rbp,[rsp+0xc0]
    0x2139c07: mov    rdi,rbp
    0x2139c0a: mov    rsi,r14
    0x2139c0d: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2139c12: mov    rdi,rbp
    0x2139c15: lea    rsi,[rsp+0x50]
    0x2139c1a: call   1f52960 <GameCore::Unit::Commands::EnterFormation::MakeRequests(GameCore::Player::UnitID const&, GameCore::Unit::Commands::Request*)@plt>
    0x2139c1f: mov    rdi,r14
    0x2139c22: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2139c27: lea    rbp,[rsp+0x70]
    0x2139c2c: mov    rdi,rbp
    0x2139c2f: mov    esi,eax
    0x2139c31: call   1e5ee30 <GameCore::AI::HomelandUnit::SetID(unsigned int)@plt>
    0x2139c36: mov    rdi,rbp
    0x2139c39: lea    rsi,[rsp+0x50]
    0x2139c3e: call   1f49d90 <GameCore::AI::HomelandUnit::SetUnitCommand(GameCore::Unit::Commands::Request const&)@plt>
    0x2139c43: mov    rdi,r13
    0x2139c46: mov    rsi,r12
    0x2139c49: call   1e03430 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::HomelandUnit const&)@plt>
    0x2139c4e: lea    rdi,[rsp+0x50]
    0x2139c53: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x2139c58: mov    rdi,rbp
    0x2139c5b: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x2139c60: mov    rdi,r12
    0x2139c63: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x2139c68: mov    bpl,0x1
    0x2139c6b: cmp    QWORD PTR [rsp+0x28],0x0
    0x2139c71: jne    2139c86
    0x2139c73: jmp    2139d60
    0x2139c78: xor    ebp,ebp
    0x2139c7a: cmp    QWORD PTR [rsp+0x28],0x0
    0x2139c80: je     2139d60
    0x2139c86: mov    rdi,QWORD PTR [rsp+0x28]
    0x2139c8b: mov    rax,QWORD PTR [rdi]
    0x2139c8e: call   QWORD PTR [rax+0x38]
    0x2139c91: and    bpl,al
    0x2139c94: cmp    bpl,0x1
    0x2139c98: jne    2139d60
    0x2139c9e: mov    rax,QWORD PTR [rsp+0x28]
    0x2139ca3: mov    rax,QWORD PTR [rax]
    0x2139ca6: mov    rax,QWORD PTR [rax+0x10]
    0x2139caa: mov    QWORD PTR [rsp+0x10],rax
    0x2139caf: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2139cb4: mov    rdi,rax
    0x2139cb7: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2139cbc: mov    DWORD PTR [rsp+0x30],eax
    0x2139cc0: mov    rdi,QWORD PTR [r15+0xa0]
    0x2139cc7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2139ccc: mov    DWORD PTR [rsp+0xc],eax
    0x2139cd0: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2139cd5: mov    rbp,rax
    0x2139cd8: mov    rdi,r14
    0x2139cdb: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2139ce0: mov    rdi,rbp
    0x2139ce3: mov    esi,eax
    0x2139ce5: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2139cea: mov    rdi,rax
    0x2139ced: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x2139cf2: mov    QWORD PTR [rsp+0x20],rax
    0x2139cf7: mov    rdi,r14
    0x2139cfa: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2139cff: mov    r14d,eax
    0x2139d02: mov    rbp,QWORD PTR [rsp+0x18]
    0x2139d07: mov    rdi,rbp
    0x2139d0a: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x2139d0f: mov    r13d,eax
    0x2139d12: mov    rdi,rbp
    0x2139d15: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x2139d1a: mov    ebp,eax
    0x2139d1c: sub    rsp,0x8
    0x2139d20: mov    eax,0x0
    0x2139d25: mov    rdi,QWORD PTR [rsp+0x30]
    0x2139d2a: lea    rsi,[rip+0xcf084f]        # 2e2a580 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x360>
    0x2139d31: mov    edx,DWORD PTR [rsp+0x38]
    0x2139d35: mov    ecx,DWORD PTR [rsp+0x14]
    0x2139d39: lea    r8,[rip+0xcc0b51]        # 2dfa891 <_fini+0x8bd>
    0x2139d40: mov    r9,QWORD PTR [rsp+0x28]
    0x2139d45: push   rbp
    0x2139d46: push   r13
    0x2139d48: push   r14
    0x2139d4a: call   QWORD PTR [rsp+0x30]
    0x2139d4e: add    rsp,0x20
    0x2139d52: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2139d60: add    rbx,0x4
    0x2139d64: cmp    rbx,QWORD PTR [rsp+0x48]
    0x2139d69: jne    21398d0
    0x2139d6f: mov    rdi,r15
    0x2139d72: call   1f7a950 <GameCore::AI::Homeland::ExecuteCurrentMoves()@plt>
    0x2139d77: add    rsp,0x118
    0x2139d7e: pop    rbx
    0x2139d7f: pop    r12
    0x2139d81: pop    r13
    0x2139d83: pop    r14
    0x2139d85: pop    r15
    0x2139d87: pop    rbp
    0x2139d88: ret
    0x2139d89: jmp    2139d9f
    0x2139d8b: mov    rbx,rax
    0x2139d8e: jmp    2139dac
    0x2139d90: mov    rbx,rax
    0x2139d93: jmp    2139db6
    0x2139d95: mov    rbx,rax
    0x2139d98: jmp    2139db6
    0x2139d9a: mov    rbx,rax
    0x2139d9d: jmp    2139db6
    0x2139d9f: mov    rbx,rax
    0x2139da2: lea    rdi,[rsp+0x50]
    0x2139da7: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x2139dac: lea    rdi,[rsp+0x70]
    0x2139db1: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x2139db6: lea    rdi,[rsp+0xc8]
    0x2139dbe: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x2139dc3: mov    rdi,rbx
    0x2139dc6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2139860";
}
// XP2 pending 0x2138af0
void GameCore::AI::Homeland::PlotRockbandMoves() {
    /* XP2 assembly
    0x2138af0: push   rbp
    0x2138af1: push   r15
    0x2138af3: push   r14
    0x2138af5: push   r13
    0x2138af7: push   r12
    0x2138af9: push   rbx
    0x2138afa: sub    rsp,0x128
    0x2138b01: mov    r15,rdi
    0x2138b04: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2138b09: mov    rcx,QWORD PTR [rax]
    0x2138b0c: mov    esi,0xa5819a7c
    0x2138b11: mov    rdi,rax
    0x2138b14: call   QWORD PTR [rcx+0x48]
    0x2138b17: mov    QWORD PTR [rsp+0x10],rax
    0x2138b1c: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2138b21: lea    rbp,[r15+0x130]
    0x2138b28: mov    rdi,rbp
    0x2138b2b: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2138b30: mov    rbx,rax
    0x2138b33: mov    rdi,rbp
    0x2138b36: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2138b3b: mov    rbp,rax
    0x2138b3e: cmp    rbx,rbp
    0x2138b41: je     2138eed
    0x2138b47: mov    rax,QWORD PTR [rip+0x19d4882]        # 3b0d3d0 <String::Base<(String::Encoding)1>::EmptyString>
    0x2138b4e: mov    rax,QWORD PTR [rax]
    0x2138b51: mov    QWORD PTR [rsp+0x48],rax
    0x2138b56: lea    rax,[r15+0x148]
    0x2138b5d: mov    QWORD PTR [rsp+0x20],rax
    0x2138b62: lea    r13,[rsp+0xb8]
    0x2138b6a: lea    r12,[rsp+0x8]
    0x2138b6f: mov    QWORD PTR [rsp+0x40],rbp
    0x2138b74: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2138b80: mov    rdi,QWORD PTR [r15+0xa0]
    0x2138b87: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2138b8c: mov    esi,DWORD PTR [rbx]
    0x2138b8e: mov    rdi,rax
    0x2138b91: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2138b96: mov    r14,rax
    0x2138b99: test   r14,r14
    0x2138b9c: je     2138ee0
    0x2138ba2: mov    rdi,r14
    0x2138ba5: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2138baa: test   al,al
    0x2138bac: jne    2138ee0
    0x2138bb2: mov    rdi,r14
    0x2138bb5: call   1fa4020 <GameCore::Unit::IInstance::IsHuman() const@plt>
    0x2138bba: test   al,al
    0x2138bbc: jne    2138ee0
    0x2138bc2: mov    rdi,r14
    0x2138bc5: call   1ef2310 <GameCore::Rules::Tourism::CanEverTourismBomb(GameCore::Unit::Instance const*)@plt>
    0x2138bca: test   al,al
    0x2138bcc: je     2138ee0
    0x2138bd2: mov    rdi,r14
    0x2138bd5: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x2138bda: mov    rdi,rax
    0x2138bdd: call   1f24320 <GameCore::Unit::Experience::GetVeteranName() const@plt>
    0x2138be2: mov    rdi,rax
    0x2138be5: mov    rsi,QWORD PTR [rsp+0x48]
    0x2138bea: call   1f01440 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::operator==(char const*) const@plt>
    0x2138bef: test   al,al
    0x2138bf1: je     2138c93
    0x2138bf7: mov    rdi,r13
    0x2138bfa: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2138bff: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2138c04: xor    ecx,ecx
    0x2138c06: lea    rdi,[rsp+0x50]
    0x2138c0b: mov    rsi,rax
    0x2138c0e: mov    rdx,QWORD PTR [rip+0x19e3a33]        # 3b1c648 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)+0x1b37408>
    0x2138c15: call   1f03f80 <fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short> fastdelegate::MakeDelegate<GameCore::Game::Instance, GameCore::Game::Instance, unsigned short, char const*, unsigned short>(GameCore::Game::Instance*, unsigned short (GameCore::Game::Instance::*)(unsigned short, char const*))@plt>
    0x2138c1a: call   1e922f0 <GameCore::Game::NameManager::Edit()@plt>
    0x2138c1f: mov    r12,rax
    0x2138c22: lea    rdi,[rsp+0xa0]
    0x2138c2a: lea    rsi,[rsp+0x50]
    0x2138c2f: call   1e16b10 <fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>::FastDelegate2(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short> const&)@plt>
    0x2138c34: mov    rdi,r12
    0x2138c37: mov    rsi,r14
    0x2138c3a: mov    rdx,r13
    0x2138c3d: lea    rcx,[rsp+0xa0]
    0x2138c45: call   1e00730 <GameCore::Game::NameManager::GenerateUnitName(GameCore::Unit::Instance const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&, fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>)@plt>
    0x2138c4a: test   al,al
    0x2138c4c: je     2138c86
    0x2138c4e: mov    rdi,r14
    0x2138c51: call   1f402a0 <GameCore::Unit::Instance::EditExperience()@plt>
    0x2138c56: mov    r12,rax
    0x2138c59: mov    rdi,r13
    0x2138c5c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2138c61: lea    rdi,[rsp+0x28]
    0x2138c66: mov    rsi,rax
    0x2138c69: call   1ef59a0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT(char const*)@plt>
    0x2138c6e: mov    rdi,r12
    0x2138c71: lea    r12,[rsp+0x28]
    0x2138c76: mov    rsi,r12
    0x2138c79: call   1e67a60 <GameCore::Unit::Experience::SetVeteranName(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>)@plt>
    0x2138c7e: mov    rdi,r12
    0x2138c81: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2138c86: mov    rdi,r13
    0x2138c89: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2138c8e: lea    r12,[rsp+0x8]
    0x2138c93: mov    rdi,QWORD PTR [r15+0xa0]
    0x2138c9a: call   1f0a220 <GameCore::Player::Instance::GetCultureAI()@plt>
    0x2138c9f: mov    rdi,rax
    0x2138ca2: call   1ee9900 <GameCore::AI::CultureAi::GetRockBandDestinations() const@plt>
    0x2138ca7: mov    r13,rax
    0x2138caa: mov    rdi,r12
    0x2138cad: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2138cb2: mov    rdi,r13
    0x2138cb5: call   1ecffc0 <Types::Vector<GameCore::AI::RockBandAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2138cba: mov    rbp,rax
    0x2138cbd: mov    rdi,r13
    0x2138cc0: call   1e1fb20 <Types::Vector<GameCore::AI::RockBandAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2138cc5: mov    r13,rax
    0x2138cc8: cmp    rbp,r13
    0x2138ccb: je     2138d08
    0x2138ccd: nop    DWORD PTR [rax]
    0x2138cd0: mov    rdi,rbp
    0x2138cd3: call   1f81490 <GameCore::AI::RockBandAnalysis::BestUnit() const@plt>
    0x2138cd8: mov    r12d,DWORD PTR [rax]
    0x2138cdb: mov    rdi,r14
    0x2138cde: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2138ce3: cmp    r12d,eax
    0x2138ce6: jne    2138cff
    0x2138ce8: lea    rdi,[rsp+0x50]
    0x2138ced: mov    rsi,rbp
    0x2138cf0: call   1e62670 <GameCore::AI::RockBandAnalysis::Location() const@plt>
    0x2138cf5: mov    rax,QWORD PTR [rsp+0x50]
    0x2138cfa: mov    QWORD PTR [rsp+0x8],rax
    0x2138cff: add    rbp,0x20
    0x2138d03: cmp    r13,rbp
    0x2138d06: jne    2138cd0
    0x2138d08: lea    r12,[rsp+0x8]
    0x2138d0d: mov    rdi,r12
    0x2138d10: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2138d15: test   al,al
    0x2138d17: lea    r13,[rsp+0xb8]
    0x2138d1f: je     2138ed2
    0x2138d25: lea    rbp,[rsp+0x50]
    0x2138d2a: mov    rdi,rbp
    0x2138d2d: call   1e7f520 <GameCore::AI::HomelandUnit::HomelandUnit()@plt>
    0x2138d32: mov    rdi,r14
    0x2138d35: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2138d3a: mov    rdi,rbp
    0x2138d3d: mov    esi,eax
    0x2138d3f: call   1e5ee30 <GameCore::AI::HomelandUnit::SetID(unsigned int)@plt>
    0x2138d44: xor    esi,esi
    0x2138d46: mov    rdi,rbp
    0x2138d49: call   1e6a110 <GameCore::AI::HomelandUnit::SetMarkComplete(bool)@plt>
    0x2138d4e: mov    esi,DWORD PTR [rsp+0x8]
    0x2138d52: mov    edx,DWORD PTR [rsp+0xc]
    0x2138d56: mov    ecx,0x1000
    0x2138d5b: mov    rdi,r13
    0x2138d5e: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x2138d63: mov    rdi,rbp
    0x2138d66: mov    rsi,r13
    0x2138d69: call   1f35bd0 <GameCore::AI::HomelandUnit::SetUnitOrder(GameCore::Unit::Operations::Request const&)@plt>
    0x2138d6e: mov    rdi,r13
    0x2138d71: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x2138d76: mov    rdi,QWORD PTR [rsp+0x20]
    0x2138d7b: mov    rsi,rbp
    0x2138d7e: call   1e03430 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::HomelandUnit const&)@plt>
    0x2138d83: mov    rdi,r13
    0x2138d86: call   1e7f520 <GameCore::AI::HomelandUnit::HomelandUnit()@plt>
    0x2138d8b: mov    rdi,r14
    0x2138d8e: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2138d93: mov    rdi,r13
    0x2138d96: mov    esi,eax
    0x2138d98: call   1e5ee30 <GameCore::AI::HomelandUnit::SetID(unsigned int)@plt>
    0x2138d9d: mov    esi,0x1
    0x2138da2: mov    rdi,r13
    0x2138da5: call   1e6a110 <GameCore::AI::HomelandUnit::SetMarkComplete(bool)@plt>
    0x2138daa: lea    rbp,[rsp+0x108]
    0x2138db2: mov    rdi,rbp
    0x2138db5: mov    rsi,r12
    0x2138db8: call   1f95300 <GameCore::Unit::Operations::XP2::TourismBomb::MakeRequest(GameCore::PlotCoord const&)@plt>
    0x2138dbd: mov    rdi,r13
    0x2138dc0: mov    rsi,rbp
    0x2138dc3: call   1f35bd0 <GameCore::AI::HomelandUnit::SetUnitOrder(GameCore::Unit::Operations::Request const&)@plt>
    0x2138dc8: mov    rdi,rbp
    0x2138dcb: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x2138dd0: mov    rdi,QWORD PTR [rsp+0x20]
    0x2138dd5: mov    rsi,r13
    0x2138dd8: call   1e03430 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::HomelandUnit const&)@plt>
    0x2138ddd: cmp    QWORD PTR [rsp+0x10],0x0
    0x2138de3: je     2138eb8
    0x2138de9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2138dee: mov    rax,QWORD PTR [rdi]
    0x2138df1: call   QWORD PTR [rax+0x38]
    0x2138df4: test   al,al
    0x2138df6: je     2138eb8
    0x2138dfc: mov    rax,QWORD PTR [rsp+0x10]
    0x2138e01: mov    rax,QWORD PTR [rax]
    0x2138e04: mov    r13,QWORD PTR [rax+0x10]
    0x2138e08: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2138e0d: mov    rdi,rax
    0x2138e10: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2138e15: mov    DWORD PTR [rsp+0x1c],eax
    0x2138e19: mov    rdi,QWORD PTR [r15+0xa0]
    0x2138e20: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2138e25: mov    DWORD PTR [rsp+0x18],eax
    0x2138e29: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2138e2e: mov    rbp,rax
    0x2138e31: mov    rdi,r14
    0x2138e34: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2138e39: mov    rdi,rbp
    0x2138e3c: mov    esi,eax
    0x2138e3e: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2138e43: mov    rdi,rax
    0x2138e46: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x2138e4b: mov    QWORD PTR [rsp+0x38],rax
    0x2138e50: mov    rdi,r14
    0x2138e53: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2138e58: mov    QWORD PTR [rsp+0x30],rax
    0x2138e5d: mov    rdi,r14
    0x2138e60: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2138e65: mov    ebp,DWORD PTR [rax]
    0x2138e67: mov    rdi,r14
    0x2138e6a: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2138e6f: mov    r10d,DWORD PTR [rax+0x4]
    0x2138e73: mov    r11d,DWORD PTR [rsp+0x8]
    0x2138e78: mov    r14d,DWORD PTR [rsp+0xc]
    0x2138e7d: sub    rsp,0x8
    0x2138e81: mov    eax,0x0
    0x2138e86: mov    rdi,QWORD PTR [rsp+0x18]
    0x2138e8b: lea    rsi,[rip+0xcf170d]        # 2e2a59f <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x37f>
    0x2138e92: mov    edx,DWORD PTR [rsp+0x24]
    0x2138e96: mov    ecx,DWORD PTR [rsp+0x20]
    0x2138e9a: lea    r8,[rip+0xcf172c]        # 2e2a5cd <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x3ad>
    0x2138ea1: mov    r9,QWORD PTR [rsp+0x40]
    0x2138ea6: push   r14
    0x2138ea8: push   r11
    0x2138eaa: push   r10
    0x2138eac: push   rbp
    0x2138ead: push   QWORD PTR [rsp+0x58]
    0x2138eb1: call   r13
    0x2138eb4: add    rsp,0x30
    0x2138eb8: lea    r13,[rsp+0xb8]
    0x2138ec0: mov    rdi,r13
    0x2138ec3: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x2138ec8: lea    rdi,[rsp+0x50]
    0x2138ecd: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x2138ed2: mov    rbp,QWORD PTR [rsp+0x40]
    0x2138ed7: nop    WORD PTR [rax+rax*1+0x0]
    0x2138ee0: add    rbx,0x4
    0x2138ee4: cmp    rbx,rbp
    0x2138ee7: jne    2138b80
    0x2138eed: mov    rdi,r15
    0x2138ef0: call   1f7a950 <GameCore::AI::Homeland::ExecuteCurrentMoves()@plt>
    0x2138ef5: add    rsp,0x128
    0x2138efc: pop    rbx
    0x2138efd: pop    r12
    0x2138eff: pop    r13
    0x2138f01: pop    r14
    0x2138f03: pop    r15
    0x2138f05: pop    rbp
    0x2138f06: ret
    0x2138f07: mov    rbx,rax
    0x2138f0a: lea    rdi,[rsp+0x28]
    0x2138f0f: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2138f14: jmp    2138f46
    0x2138f16: jmp    2138f27
    0x2138f18: mov    rbx,rax
    0x2138f1b: jmp    2138f37
    0x2138f1d: mov    rbx,rax
    0x2138f20: jmp    2138f37
    0x2138f22: mov    rbx,rax
    0x2138f25: jmp    2138f37
    0x2138f27: mov    rbx,rax
    0x2138f2a: lea    rdi,[rsp+0xb8]
    0x2138f32: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x2138f37: lea    rdi,[rsp+0x50]
    0x2138f3c: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x2138f41: jmp    2138f53
    0x2138f43: mov    rbx,rax
    0x2138f46: lea    rdi,[rsp+0xb8]
    0x2138f4e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2138f53: mov    rdi,rbx
    0x2138f56: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2138af0";
}
// XP2 pending 0x21358a0
void GameCore::AI::Homeland::PlotUnescortedCivilianAttackMoves() {
    /* XP2 assembly
    0x21358a0: push   rbp
    0x21358a1: push   r15
    0x21358a3: push   r14
    0x21358a5: push   r13
    0x21358a7: push   r12
    0x21358a9: push   rbx
    0x21358aa: sub    rsp,0xa8
    0x21358b1: mov    rbp,rdi
    0x21358b4: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21358b9: mov    rcx,QWORD PTR [rax]
    0x21358bc: mov    esi,0xa5819a7c
    0x21358c1: mov    rdi,rax
    0x21358c4: call   QWORD PTR [rcx+0x48]
    0x21358c7: mov    QWORD PTR [rsp+0x18],rax
    0x21358cc: mov    rdi,QWORD PTR [rbp+0xa0]
    0x21358d3: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x21358d8: mov    rdi,rax
    0x21358db: call   1f0e640 <GameCore::AI::Targets::begin() const@plt>
    0x21358e0: mov    rbx,rax
    0x21358e3: mov    QWORD PTR [rsp+0x10],rbp
    0x21358e8: mov    rdi,QWORD PTR [rbp+0xa0]
    0x21358ef: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x21358f4: mov    rdi,rax
    0x21358f7: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x21358fc: cmp    rbx,rax
    0x21358ff: je     2135c2b
    0x2135905: mov    rax,QWORD PTR [rsp+0x10]
    0x213590a: lea    rcx,[rax+0x130]
    0x2135911: mov    QWORD PTR [rsp+0x30],rcx
    0x2135916: lea    r12,[rax+0x148]
    0x213591d: lea    rbp,[rsp+0x58]
    0x2135922: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2135930: mov    QWORD PTR [rsp+0x28],rbx
    0x2135935: mov    eax,DWORD PTR [rbx]
    0x2135937: mov    rcx,QWORD PTR [rip+0x19e62c2]        # 3b1bc00 <GameCore::AI::TARGET_CIVILIAN-0xe4cb8>
    0x213593e: cmp    eax,DWORD PTR [rcx]
    0x2135940: jne    2135c00
    0x2135946: mov    rax,QWORD PTR [rsp+0x28]
    0x213594b: lea    rdi,[rax+0x10]
    0x213594f: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x2135954: mov    QWORD PTR [rsp+0x8],rax
    0x2135959: test   rax,rax
    0x213595c: je     2135c00
    0x2135962: mov    rdi,QWORD PTR [rsp+0x8]
    0x2135967: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x213596c: test   al,al
    0x213596e: jne    2135c00
    0x2135974: mov    rbx,QWORD PTR [rsp+0x30]
    0x2135979: mov    rdi,rbx
    0x213597c: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2135981: mov    r14,rax
    0x2135984: mov    rdi,rbx
    0x2135987: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x213598c: mov    r15,rax
    0x213598f: cmp    r14,r15
    0x2135992: jne    21359ad
    0x2135994: jmp    2135c00
    0x2135999: nop    DWORD PTR [rax+0x0]
    0x21359a0: add    r14,0x4
    0x21359a4: cmp    r14,r15
    0x21359a7: je     2135c00
    0x21359ad: mov    rdi,r12
    0x21359b0: call   1eef5b0 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21359b5: mov    rbx,rax
    0x21359b8: mov    rdi,r12
    0x21359bb: call   1e0eb50 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21359c0: mov    r13,rax
    0x21359c3: mov    eax,DWORD PTR [r14]
    0x21359c6: mov    DWORD PTR [rsp+0x58],eax
    0x21359ca: cmp    rbx,r13
    0x21359cd: je     21359e8
    0x21359cf: nop
    0x21359d0: mov    rdi,rbp
    0x21359d3: mov    rsi,rbx
    0x21359d6: call   213c590 <GameCore::AI::Homeland::PlotUnescortedCivilianAttackMoves()::$_4::operator()(GameCore::AI::HomelandUnit const&) const>
    0x21359db: test   al,al
    0x21359dd: jne    21359e8
    0x21359df: add    rbx,0x50
    0x21359e3: cmp    r13,rbx
    0x21359e6: jne    21359d0
    0x21359e8: mov    rdi,r12
    0x21359eb: call   1e0eb50 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21359f0: cmp    rbx,rax
    0x21359f3: jne    21359a0
    0x21359f5: mov    rax,QWORD PTR [rsp+0x10]
    0x21359fa: mov    rdi,QWORD PTR [rax+0xa0]
    0x2135a01: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2135a06: mov    esi,DWORD PTR [r14]
    0x2135a09: mov    rdi,rax
    0x2135a0c: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2135a11: mov    rbx,rax
    0x2135a14: test   rbx,rbx
    0x2135a17: je     21359a0
    0x2135a19: mov    rdi,rbx
    0x2135a1c: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2135a21: test   al,al
    0x2135a23: jne    21359a0
    0x2135a29: mov    rdi,rbx
    0x2135a2c: call   1fa4020 <GameCore::Unit::IInstance::IsHuman() const@plt>
    0x2135a31: test   al,al
    0x2135a33: jne    21359a0
    0x2135a39: mov    rdi,rbx
    0x2135a3c: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x2135a41: mov    rdi,rax
    0x2135a44: call   1e98940 <GameCore::Formation::Instance::CanCapture() const@plt>
    0x2135a49: test   al,al
    0x2135a4b: je     21359a0
    0x2135a51: mov    rdi,rbx
    0x2135a54: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x2135a59: test   rax,rax
    0x2135a5c: je     2135c00
    0x2135a62: mov    rdi,rbx
    0x2135a65: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x2135a6a: mov    r14,rax
    0x2135a6d: mov    rdi,QWORD PTR [rsp+0x8]
    0x2135a72: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2135a77: mov    edx,0x2
    0x2135a7c: xor    ecx,ecx
    0x2135a7e: xor    r8d,r8d
    0x2135a81: xor    r9d,r9d
    0x2135a84: mov    rdi,r14
    0x2135a87: mov    rsi,rax
    0x2135a8a: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x2135a8f: test   al,al
    0x2135a91: je     2135c00
    0x2135a97: mov    rdi,rbp
    0x2135a9a: call   1e7f520 <GameCore::AI::HomelandUnit::HomelandUnit()@plt>
    0x2135a9f: mov    rdi,rbx
    0x2135aa2: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2135aa7: mov    rdi,rbp
    0x2135aaa: mov    esi,eax
    0x2135aac: call   1e5ee30 <GameCore::AI::HomelandUnit::SetID(unsigned int)@plt>
    0x2135ab1: mov    esi,0x1
    0x2135ab6: mov    rdi,rbp
    0x2135ab9: call   1e6a110 <GameCore::AI::HomelandUnit::SetMarkComplete(bool)@plt>
    0x2135abe: mov    rdi,QWORD PTR [rsp+0x8]
    0x2135ac3: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2135ac8: mov    r14d,DWORD PTR [rax]
    0x2135acb: mov    rdi,QWORD PTR [rsp+0x8]
    0x2135ad0: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2135ad5: mov    edx,DWORD PTR [rax+0x4]
    0x2135ad8: mov    ecx,0x10
    0x2135add: lea    rdi,[rsp+0x38]
    0x2135ae2: mov    esi,r14d
    0x2135ae5: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x2135aea: mov    rdi,rbp
    0x2135aed: lea    r14,[rsp+0x38]
    0x2135af2: mov    rsi,r14
    0x2135af5: call   1f35bd0 <GameCore::AI::HomelandUnit::SetUnitOrder(GameCore::Unit::Operations::Request const&)@plt>
    0x2135afa: mov    rdi,r14
    0x2135afd: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x2135b02: mov    rdi,r12
    0x2135b05: mov    rsi,rbp
    0x2135b08: call   1e03430 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::HomelandUnit const&)@plt>
    0x2135b0d: cmp    QWORD PTR [rsp+0x18],0x0
    0x2135b13: je     2135bf8
    0x2135b19: mov    rdi,QWORD PTR [rsp+0x18]
    0x2135b1e: mov    rax,QWORD PTR [rdi]
    0x2135b21: call   QWORD PTR [rax+0x38]
    0x2135b24: test   al,al
    0x2135b26: je     2135bf8
    0x2135b2c: mov    rax,QWORD PTR [rsp+0x18]
    0x2135b31: mov    rax,QWORD PTR [rax]
    0x2135b34: mov    r13,QWORD PTR [rax+0x10]
    0x2135b38: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2135b3d: mov    rdi,rax
    0x2135b40: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2135b45: mov    DWORD PTR [rsp+0x24],eax
    0x2135b49: mov    rax,QWORD PTR [rsp+0x10]
    0x2135b4e: mov    rdi,QWORD PTR [rax+0xa0]
    0x2135b55: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2135b5a: mov    DWORD PTR [rsp+0x20],eax
    0x2135b5e: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2135b63: mov    r14,rax
    0x2135b66: mov    rdi,QWORD PTR [rsp+0x8]
    0x2135b6b: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2135b70: mov    rdi,r14
    0x2135b73: mov    esi,eax
    0x2135b75: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2135b7a: mov    rdi,rax
    0x2135b7d: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x2135b82: mov    r14,rax
    0x2135b85: mov    rdi,QWORD PTR [rsp+0x8]
    0x2135b8a: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2135b8f: mov    QWORD PTR [rsp+0x8],rax
    0x2135b94: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2135b99: mov    r15,rax
    0x2135b9c: mov    rdi,rbx
    0x2135b9f: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2135ba4: mov    rdi,r15
    0x2135ba7: mov    esi,eax
    0x2135ba9: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2135bae: mov    rdi,rax
    0x2135bb1: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x2135bb6: mov    r15,rax
    0x2135bb9: mov    rdi,rbx
    0x2135bbc: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2135bc1: mov    ebx,eax
    0x2135bc3: sub    rsp,0x8
    0x2135bc7: mov    eax,0x0
    0x2135bcc: mov    rdi,QWORD PTR [rsp+0x20]
    0x2135bd1: lea    rsi,[rip+0xcf4a08]        # 2e2a5e0 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x3c0>
    0x2135bd8: mov    edx,DWORD PTR [rsp+0x2c]
    0x2135bdc: mov    ecx,DWORD PTR [rsp+0x28]
    0x2135be0: lea    r8,[rip+0xcf4a18]        # 2e2a5ff <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x3df>
    0x2135be7: mov    r9,r14
    0x2135bea: push   rbx
    0x2135beb: push   r15
    0x2135bed: push   QWORD PTR [rsp+0x20]
    0x2135bf1: call   r13
    0x2135bf4: add    rsp,0x20
    0x2135bf8: mov    rdi,rbp
    0x2135bfb: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x2135c00: mov    rbx,QWORD PTR [rsp+0x28]
    0x2135c05: add    rbx,0x28
    0x2135c09: mov    rax,QWORD PTR [rsp+0x10]
    0x2135c0e: mov    rdi,QWORD PTR [rax+0xa0]
    0x2135c15: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2135c1a: mov    rdi,rax
    0x2135c1d: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x2135c22: cmp    rbx,rax
    0x2135c25: jne    2135930
    0x2135c2b: mov    rdi,QWORD PTR [rsp+0x10]
    0x2135c30: call   1f7a950 <GameCore::AI::Homeland::ExecuteCurrentMoves()@plt>
    0x2135c35: add    rsp,0xa8
    0x2135c3c: pop    rbx
    0x2135c3d: pop    r12
    0x2135c3f: pop    r13
    0x2135c41: pop    r14
    0x2135c43: pop    r15
    0x2135c45: pop    rbp
    0x2135c46: ret
    0x2135c47: jmp    2135c49
    0x2135c49: mov    rbx,rax
    0x2135c4c: lea    rdi,[rsp+0x58]
    0x2135c51: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x2135c56: mov    rdi,rbx
    0x2135c59: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21358a0";
}
// XP2 pending 0x21394e0
void GameCore::AI::Homeland::PlotWanderMoves() {
    /* XP2 assembly
    0x21394e0: push   rbp
    0x21394e1: push   r15
    0x21394e3: push   r14
    0x21394e5: push   r13
    0x21394e7: push   r12
    0x21394e9: push   rbx
    0x21394ea: sub    rsp,0xf8
    0x21394f1: mov    r13,rdi
    0x21394f4: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21394f9: mov    rdi,QWORD PTR [r13+0xa0]
    0x2139500: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x2139505: mov    r14,rax
    0x2139508: mov    rdi,QWORD PTR [r13+0xa0]
    0x213950f: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x2139514: mov    r15,rax
    0x2139517: mov    rdi,QWORD PTR [r13+0xa0]
    0x213951e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2139523: mov    edi,eax
    0x2139525: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x213952a: mov    QWORD PTR [rsp+0x30],rax
    0x213952f: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2139534: mov    rdx,QWORD PTR [rip+0x19e310d]        # 3b1c648 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)+0x1b37408>
    0x213953b: lea    rdi,[rsp+0x70]
    0x2139540: xor    ecx,ecx
    0x2139542: mov    rsi,rax
    0x2139545: call   1f03f80 <fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short> fastdelegate::MakeDelegate<GameCore::Game::Instance, GameCore::Game::Instance, unsigned short, char const*, unsigned short>(GameCore::Game::Instance*, unsigned short (GameCore::Game::Instance::*)(unsigned short, char const*))@plt>
    0x213954a: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x213954f: mov    rcx,QWORD PTR [rax]
    0x2139552: mov    esi,0xa5819a7c
    0x2139557: mov    rdi,rax
    0x213955a: call   QWORD PTR [rcx+0x48]
    0x213955d: lea    rdi,[rsp+0x88]
    0x2139565: call   1e7f520 <GameCore::AI::HomelandUnit::HomelandUnit()@plt>
    0x213956a: lea    rbp,[r13+0x130]
    0x2139571: mov    rdi,rbp
    0x2139574: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2139579: mov    rbx,rax
    0x213957c: mov    rdi,rbp
    0x213957f: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2139584: mov    rbp,rax
    0x2139587: cmp    rbx,rbp
    0x213958a: je     21397fd
    0x2139590: lea    rax,[r13+0x148]
    0x2139597: mov    QWORD PTR [rsp+0x28],rax
    0x213959c: jmp    21396a0
    0x21395a1: mov    edx,DWORD PTR [rsp]
    0x21395a4: jmp    2139669
    0x21395a9: nop    DWORD PTR [rax+0x0]
    0x21395b0: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21395b5: mov    rcx,QWORD PTR [rax]
    0x21395b8: mov    rdi,rax
    0x21395bb: call   QWORD PTR [rcx+0xc0]
    0x21395c1: mov    rdi,rax
    0x21395c4: mov    rsi,r15
    0x21395c7: mov    edx,DWORD PTR [rsp+0x4]
    0x21395cb: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x21395d0: mov    r14,rax
    0x21395d3: mov    rdi,QWORD PTR [r13+0xa0]
    0x21395da: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21395df: mov    edi,eax
    0x21395e1: mov    rsi,r14
    0x21395e4: call   1ecf1c0 <GameCore::Unit::Placement::HasVisibleEnemyUnit(GameCore::PlayerTypes, GameCore::Map::ComponentIDFixedVector const&)@plt>
    0x21395e9: test   al,al
    0x21395eb: jne    2139680
    0x21395f1: mov    rdi,r12
    0x21395f4: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x21395f9: xor    edx,edx
    0x21395fb: mov    rdi,rax
    0x21395fe: mov    rsi,r14
    0x2139601: call   1f60130 <GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(GameCore::Formation::Instance const*, GameCore::Map::ComponentIDFixedVector const&, bool)@plt>
    0x2139606: test   eax,eax
    0x2139608: jne    2139680
    0x213960a: cmp    DWORD PTR [r15+0x8],0x1
    0x213960f: jne    2139680
    0x2139611: mov    rdi,QWORD PTR [rsp+0x8]
    0x2139616: mov    rsi,r15
    0x2139619: call   1f9ac50 <GameCore::AI::InfluenceMap::GetInfluence(GameCore::PlotCoord const&) const@plt>
    0x213961e: test   eax,eax
    0x2139620: je     213963c
    0x2139622: mov    rdi,r14
    0x2139625: call   1f28b90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::size() const@plt>
    0x213962a: xor    ecx,ecx
    0x213962c: test   eax,eax
    0x213962e: setne  cl
    0x2139631: lea    eax,[rcx+rcx*2]
    0x2139634: add    eax,0x1
    0x2139637: mov    DWORD PTR [rsp],eax
    0x213963a: jmp    2139643
    0x213963c: mov    DWORD PTR [rsp],0x2
    0x2139643: mov    rdi,QWORD PTR [rsp+0x30]
    0x2139648: mov    rsi,r15
    0x213964b: call   1ee5be0 <GameCore::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    0x2139650: test   al,al
    0x2139652: je     2139664
    0x2139654: mov    rdi,r14
    0x2139657: call   1f28b90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::size() const@plt>
    0x213965c: test   eax,eax
    0x213965e: je     21395a1
    0x2139664: mov    edx,DWORD PTR [rsp]
    0x2139667: add    edx,edx
    0x2139669: lea    rdi,[rsp+0x38]
    0x213966e: mov    rsi,r15
    0x2139671: call   1edb3f0 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::push_back(GameCore::PlotCoord const&, int)@plt>
    0x2139676: cs nop WORD PTR [rax+rax*1+0x0]
    0x2139680: add    r15,0x10
    0x2139684: cmp    rbp,r15
    0x2139687: jne    21395b0
    0x213968d: jmp    213972e
    0x2139692: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21396a0: mov    esi,DWORD PTR [rbx]
    0x21396a2: mov    rdi,r14
    0x21396a5: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x21396aa: mov    r12,rax
    0x21396ad: test   r12,r12
    0x21396b0: je     21397f0
    0x21396b6: mov    rdi,r12
    0x21396b9: call   1e07700 <GameCore::Unit::IInstance::HasProcessedTurn() const@plt>
    0x21396be: test   al,al
    0x21396c0: jne    21397f0
    0x21396c6: mov    rdi,r12
    0x21396c9: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x21396ce: test   al,al
    0x21396d0: jne    21397f0
    0x21396d6: lea    rdi,[rsp+0x38]
    0x21396db: call   1edf780 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedVector()@plt>
    0x21396e0: mov    QWORD PTR [rsp+0x10],rbp
    0x21396e5: mov    rdi,r12
    0x21396e8: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x21396ed: mov    rbp,rax
    0x21396f0: test   rbp,rbp
    0x21396f3: je     21397e1
    0x21396f9: mov    rdi,r12
    0x21396fc: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x2139701: mov    DWORD PTR [rsp+0x4],eax
    0x2139705: mov    QWORD PTR [rsp+0x8],r15
    0x213970a: mov    rdi,rbp
    0x213970d: call   1e47e90 <GameCore::AI::Planning::Instance::begin() const@plt>
    0x2139712: mov    r15,rax
    0x2139715: mov    rdi,rbp
    0x2139718: call   1eb6950 <GameCore::AI::Planning::Instance::end() const@plt>
    0x213971d: mov    rbp,rax
    0x2139720: mov    QWORD PTR [rsp+0x20],r14
    0x2139725: cmp    r15,rbp
    0x2139728: jne    21395b0
    0x213972e: lea    rdi,[rsp+0x38]
    0x2139733: call   1fab6c0 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::size() const@plt>
    0x2139738: mov    r14,QWORD PTR [rsp+0x20]
    0x213973d: mov    r15,QWORD PTR [rsp+0x8]
    0x2139742: test   eax,eax
    0x2139744: mov    rbp,QWORD PTR [rsp+0x10]
    0x2139749: jle    21397d5
    0x213974f: lea    rdi,[rsp+0x18]
    0x2139754: lea    rsi,[rsp+0x38]
    0x2139759: lea    rdx,[rsp+0x70]
    0x213975e: lea    rcx,[rip+0xcf0eaf]        # 2e2a614 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x3f4>
    0x2139765: call   1ee01b0 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::ChooseAtRandom(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)@plt>
    0x213976a: mov    rdi,r12
    0x213976d: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2139772: lea    r12,[rsp+0x88]
    0x213977a: mov    rdi,r12
    0x213977d: mov    esi,eax
    0x213977f: call   1e5ee30 <GameCore::AI::HomelandUnit::SetID(unsigned int)@plt>
    0x2139784: xor    esi,esi
    0x2139786: mov    rdi,r12
    0x2139789: call   1e6a110 <GameCore::AI::HomelandUnit::SetMarkComplete(bool)@plt>
    0x213978e: mov    esi,DWORD PTR [rsp+0x18]
    0x2139792: mov    edx,DWORD PTR [rsp+0x1c]
    0x2139796: xor    ecx,ecx
    0x2139798: lea    r12,[rsp+0xd8]
    0x21397a0: mov    rdi,r12
    0x21397a3: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x21397a8: lea    rax,[rsp+0x88]
    0x21397b0: mov    rdi,rax
    0x21397b3: mov    rsi,r12
    0x21397b6: call   1f35bd0 <GameCore::AI::HomelandUnit::SetUnitOrder(GameCore::Unit::Operations::Request const&)@plt>
    0x21397bb: mov    rdi,r12
    0x21397be: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x21397c3: mov    rdi,QWORD PTR [rsp+0x28]
    0x21397c8: lea    rsi,[rsp+0x88]
    0x21397d0: call   1e03430 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::HomelandUnit const&)@plt>
    0x21397d5: lea    rdi,[rsp+0x38]
    0x21397da: call   1e8e1f0 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::~WeightedVector()@plt>
    0x21397df: jmp    21397f0
    0x21397e1: lea    rdi,[rsp+0x38]
    0x21397e6: call   1e8e1f0 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::~WeightedVector()@plt>
    0x21397eb: mov    rbp,QWORD PTR [rsp+0x10]
    0x21397f0: add    rbx,0x4
    0x21397f4: cmp    rbx,rbp
    0x21397f7: jne    21396a0
    0x21397fd: mov    rdi,r13
    0x2139800: call   1f7a950 <GameCore::AI::Homeland::ExecuteCurrentMoves()@plt>
    0x2139805: lea    rdi,[rsp+0x88]
    0x213980d: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x2139812: add    rsp,0xf8
    0x2139819: pop    rbx
    0x213981a: pop    r12
    0x213981c: pop    r13
    0x213981e: pop    r14
    0x2139820: pop    r15
    0x2139822: pop    rbp
    0x2139823: ret
    0x2139824: jmp    2139843
    0x2139826: jmp    2139834
    0x2139828: jmp    2139834
    0x213982a: jmp    2139834
    0x213982c: jmp    2139834
    0x213982e: jmp    2139834
    0x2139830: jmp    2139834
    0x2139832: jmp    2139843
    0x2139834: mov    rbx,rax
    0x2139837: lea    rdi,[rsp+0x38]
    0x213983c: call   1e8e1f0 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::~WeightedVector()@plt>
    0x2139841: jmp    2139846
    0x2139843: mov    rbx,rax
    0x2139846: lea    rdi,[rsp+0x88]
    0x213984e: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x2139853: mov    rdi,rbx
    0x2139856: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21394e0";
}
// XP2 pending 0x213a3a0
void GameCore::AI::Homeland::ExecuteCurrentMoves() {
    /* XP2 assembly
    0x213a3a0: push   rbp
    0x213a3a1: push   r15
    0x213a3a3: push   r14
    0x213a3a5: push   r13
    0x213a3a7: push   r12
    0x213a3a9: push   rbx
    0x213a3aa: push   rax
    0x213a3ab: mov    QWORD PTR [rsp],rdi
    0x213a3af: lea    r15,[rdi+0x148]
    0x213a3b6: mov    rdi,r15
    0x213a3b9: call   1eef5b0 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x213a3be: mov    rbx,rax
    0x213a3c1: mov    rdi,r15
    0x213a3c4: call   1e0eb50 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x213a3c9: cmp    rbx,rax
    0x213a3cc: je     213a5b5
    0x213a3d2: mov    rax,QWORD PTR [rsp]
    0x213a3d6: lea    r12,[rax+0x130]
    0x213a3dd: nop    DWORD PTR [rax]
    0x213a3e0: mov    rax,QWORD PTR [rsp]
    0x213a3e4: mov    rdi,QWORD PTR [rax+0xa0]
    0x213a3eb: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x213a3f0: mov    rbp,rax
    0x213a3f3: mov    rdi,rbx
    0x213a3f6: call   1e9f180 <GameCore::AI::HomelandUnit::GetID() const@plt>
    0x213a3fb: mov    rdi,rbp
    0x213a3fe: mov    esi,eax
    0x213a400: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x213a405: mov    r13,rax
    0x213a408: test   r13,r13
    0x213a40b: je     213a5a0
    0x213a411: mov    rdi,rbx
    0x213a414: call   1eecb50 <GameCore::AI::HomelandUnit::GetUnitOrder() const@plt>
    0x213a419: cmp    DWORD PTR [rax],0xffffffff
    0x213a41c: je     213a4c0
    0x213a422: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x213a427: mov    rbp,rax
    0x213a42a: mov    rax,QWORD PTR [rbp+0x0]
    0x213a42e: mov    r14,QWORD PTR [rax+0x68]
    0x213a432: mov    rdi,rbx
    0x213a435: call   1eecb50 <GameCore::AI::HomelandUnit::GetUnitOrder() const@plt>
    0x213a43a: xor    ecx,ecx
    0x213a43c: mov    rdi,rbp
    0x213a43f: mov    rsi,r13
    0x213a442: mov    rdx,rax
    0x213a445: call   r14
    0x213a448: mov    rdi,rbx
    0x213a44b: call   1f14980 <GameCore::AI::HomelandUnit::MarkComplete() const@plt>
    0x213a450: test   al,al
    0x213a452: je     213a4c0
    0x213a454: mov    esi,0x1
    0x213a459: mov    rdi,r13
    0x213a45c: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x213a461: mov    rdi,r12
    0x213a464: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x213a469: mov    rbp,rax
    0x213a46c: mov    rdi,r12
    0x213a46f: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x213a474: mov    r14,rax
    0x213a477: mov    rdi,rbx
    0x213a47a: call   1e9f180 <GameCore::AI::HomelandUnit::GetID() const@plt>
    0x213a47f: cmp    rbp,r14
    0x213a482: je     213a49e
    0x213a484: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x213a490: cmp    DWORD PTR [rbp+0x0],eax
    0x213a493: je     213a49e
    0x213a495: add    rbp,0x4
    0x213a499: cmp    r14,rbp
    0x213a49c: jne    213a490
    0x213a49e: mov    rdi,r12
    0x213a4a1: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x213a4a6: cmp    rbp,rax
    0x213a4a9: je     213a4c0
    0x213a4ab: mov    rdi,r12
    0x213a4ae: mov    rsi,rbp
    0x213a4b1: call   1ebf5c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::erase(unsigned int*)@plt>
    0x213a4b6: cs nop WORD PTR [rax+rax*1+0x0]
    0x213a4c0: mov    rdi,rbx
    0x213a4c3: call   1eaf3d0 <GameCore::AI::HomelandUnit::GetUnitCommand() const@plt>
    0x213a4c8: cmp    DWORD PTR [rax],0xffffffff
    0x213a4cb: je     213a5a0
    0x213a4d1: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x213a4d6: mov    rbp,rax
    0x213a4d9: mov    rax,QWORD PTR [rbp+0x0]
    0x213a4dd: mov    r14,QWORD PTR [rax+0x50]
    0x213a4e1: mov    rdi,rbx
    0x213a4e4: call   1eaf3d0 <GameCore::AI::HomelandUnit::GetUnitCommand() const@plt>
    0x213a4e9: xor    ecx,ecx
    0x213a4eb: xor    r8d,r8d
    0x213a4ee: mov    rdi,rbp
    0x213a4f1: mov    rsi,r13
    0x213a4f4: mov    rdx,rax
    0x213a4f7: call   r14
    0x213a4fa: test   al,al
    0x213a4fc: je     213a5a0
    0x213a502: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x213a507: mov    rbp,rax
    0x213a50a: mov    rax,QWORD PTR [rbp+0x0]
    0x213a50e: mov    r14,QWORD PTR [rax+0x60]
    0x213a512: mov    rdi,rbx
    0x213a515: call   1eaf3d0 <GameCore::AI::HomelandUnit::GetUnitCommand() const@plt>
    0x213a51a: mov    rdi,rbp
    0x213a51d: mov    rsi,r13
    0x213a520: mov    rdx,rax
    0x213a523: call   r14
    0x213a526: mov    rdi,rbx
    0x213a529: call   1f14980 <GameCore::AI::HomelandUnit::MarkComplete() const@plt>
    0x213a52e: test   al,al
    0x213a530: je     213a5a0
    0x213a532: mov    esi,0x1
    0x213a537: mov    rdi,r13
    0x213a53a: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x213a53f: mov    rdi,r12
    0x213a542: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x213a547: mov    rbp,rax
    0x213a54a: mov    rdi,r12
    0x213a54d: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x213a552: mov    r14,rax
    0x213a555: mov    rdi,rbx
    0x213a558: call   1e9f180 <GameCore::AI::HomelandUnit::GetID() const@plt>
    0x213a55d: cmp    rbp,r14
    0x213a560: je     213a57e
    0x213a562: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x213a570: cmp    DWORD PTR [rbp+0x0],eax
    0x213a573: je     213a57e
    0x213a575: add    rbp,0x4
    0x213a579: cmp    r14,rbp
    0x213a57c: jne    213a570
    0x213a57e: mov    rdi,r12
    0x213a581: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x213a586: cmp    rbp,rax
    0x213a589: je     213a5a0
    0x213a58b: mov    rdi,r12
    0x213a58e: mov    rsi,rbp
    0x213a591: call   1ebf5c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::erase(unsigned int*)@plt>
    0x213a596: cs nop WORD PTR [rax+rax*1+0x0]
    0x213a5a0: add    rbx,0x50
    0x213a5a4: mov    rdi,r15
    0x213a5a7: call   1e0eb50 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x213a5ac: cmp    rbx,rax
    0x213a5af: jne    213a3e0
    0x213a5b5: mov    rdi,r15
    0x213a5b8: add    rsp,0x8
    0x213a5bc: pop    rbx
    0x213a5bd: pop    r12
    0x213a5bf: pop    r13
    0x213a5c1: pop    r14
    0x213a5c3: pop    r15
    0x213a5c5: pop    rbp
    0x213a5c6: jmp    1e83840 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    */
    throw "TODO: reconstruct 0x213a3a0";
}
// XP2 pending 0x213b490
bool GameCore::AI::Homeland::IsValidExplorerEndTurnPlot(const GameCore::Unit::Instance * unit, const GameCore::Map::Plot::Instance * plot) {
    /* XP2 assembly
    0x213b490: push   rbp
    0x213b491: push   r15
    0x213b493: push   r14
    0x213b495: push   r13
    0x213b497: push   r12
    0x213b499: push   rbx
    0x213b49a: sub    rsp,0x18
    0x213b49e: mov    r15,rsi
    0x213b4a1: mov    r14,rdi
    0x213b4a4: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x213b4a9: mov    rbx,rax
    0x213b4ac: mov    rdi,r14
    0x213b4af: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x213b4b4: mov    rdi,rbx
    0x213b4b7: mov    esi,eax
    0x213b4b9: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x213b4be: mov    r13,rax
    0x213b4c1: mov    rdi,r13
    0x213b4c4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x213b4c9: mov    edi,eax
    0x213b4cb: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x213b4d0: mov    r12,rax
    0x213b4d3: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x213b4d8: mov    rdi,rax
    0x213b4db: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x213b4e0: mov    ebp,eax
    0x213b4e2: mov    rdi,r13
    0x213b4e5: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x213b4ea: mov    rdi,rax
    0x213b4ed: call   1f5c490 <GameCore::AI::Targets::GetReleaseTurn() const@plt>
    0x213b4f2: cmp    ebp,eax
    0x213b4f4: setl   bpl
    0x213b4f8: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x213b4fd: mov    rdi,rax
    0x213b500: call   1fb19c0 <GameCore::Game::Climate::Manager::GetStormModel() const@plt>
    0x213b505: mov    rbx,rax
    0x213b508: mov    rdi,r15
    0x213b50b: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x213b510: mov    rdi,rbx
    0x213b513: mov    esi,eax
    0x213b515: call   1ea64c0 <GameCore::Game::Climate::StormModel::GetActiveStormAtPlot(int) const@plt>
    0x213b51a: test   rax,rax
    0x213b51d: jne    213b5a8
    0x213b523: mov    QWORD PTR [rsp+0x8],r14
    0x213b528: mov    rdi,r14
    0x213b52b: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x213b530: mov    rbx,rax
    0x213b533: lea    r14,[rsp+0x10]
    0x213b538: mov    rdi,r14
    0x213b53b: mov    rsi,r15
    0x213b53e: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213b543: mov    rdi,rbx
    0x213b546: mov    rsi,r14
    0x213b549: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x213b54e: test   al,al
    0x213b550: jne    213b5a8
    0x213b552: lea    rbx,[rsp+0x10]
    0x213b557: mov    rdi,rbx
    0x213b55a: mov    rsi,r15
    0x213b55d: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213b562: mov    rdi,r12
    0x213b565: mov    rsi,rbx
    0x213b568: call   1ee5be0 <GameCore::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    0x213b56d: test   al,al
    0x213b56f: je     213b5a8
    0x213b571: mov    rdi,r15
    0x213b574: call   1fb97b0 <GameCore::Map::Plot::Instance::IsOwned() const@plt>
    0x213b579: test   al,al
    0x213b57b: mov    r14,QWORD PTR [rsp+0x8]
    0x213b580: je     213b59c
    0x213b582: mov    rdi,r15
    0x213b585: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x213b58a: mov    ebx,eax
    0x213b58c: mov    rdi,r13
    0x213b58f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x213b594: cmp    ebx,eax
    0x213b596: jne    213b64c
    0x213b59c: mov    rdi,r15
    0x213b59f: call   1fb95c8 <GameCore::Map::Plot::Instance::GetUnitCount() const@plt>
    0x213b5a4: test   eax,eax
    0x213b5a6: jle    213b5bb
    0x213b5a8: xor    ebp,ebp
    0x213b5aa: mov    eax,ebp
    0x213b5ac: add    rsp,0x18
    0x213b5b0: pop    rbx
    0x213b5b1: pop    r12
    0x213b5b3: pop    r13
    0x213b5b5: pop    r14
    0x213b5b7: pop    r15
    0x213b5b9: pop    rbp
    0x213b5ba: ret
    0x213b5bb: mov    rdi,r14
    0x213b5be: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x213b5c3: mov    rdi,r14
    0x213b5c6: mov    r14d,eax
    0x213b5c9: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x213b5ce: mov    rbp,rax
    0x213b5d1: mov    rdi,r15
    0x213b5d4: call   1f3a0b0 <GameCore::Map::Plot::Instance::GetArea() const@plt>
    0x213b5d9: mov    rbx,rax
    0x213b5dc: mov    rdi,rbp
    0x213b5df: call   1f3a0b0 <GameCore::Map::Plot::Instance::GetArea() const@plt>
    0x213b5e4: cmp    rbx,rax
    0x213b5e7: je     213b5fb
    0x213b5e9: mov    rdi,QWORD PTR [rsp+0x8]
    0x213b5ee: call   1e8e3a0 <GameCore::Unit::Instance::CanEmbark() const@plt>
    0x213b5f3: test   al,al
    0x213b5f5: je     213b6b5
    0x213b5fb: mov    rax,QWORD PTR [r15]
    0x213b5fe: mov    rdi,r15
    0x213b601: call   QWORD PTR [rax+0x38]
    0x213b604: mov    rdi,rax
    0x213b607: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x213b60c: cmp    eax,0xffffffff
    0x213b60f: je     213b6d3
    0x213b615: mov    rax,QWORD PTR [r15]
    0x213b618: mov    rdi,r15
    0x213b61b: call   QWORD PTR [rax+0x38]
    0x213b61e: lea    rbx,[rsp+0x10]
    0x213b623: mov    rdi,rbx
    0x213b626: mov    rsi,rax
    0x213b629: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x213b62e: mov    rdi,rbx
    0x213b631: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x213b636: mov    ebx,eax
    0x213b638: mov    rdi,QWORD PTR [rsp+0x8]
    0x213b63d: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x213b642: cmp    ebx,eax
    0x213b644: sete   al
    0x213b647: jmp    213b5ac
    0x213b64c: mov    rdi,r15
    0x213b64f: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x213b654: mov    rdi,r13
    0x213b657: mov    esi,eax
    0x213b659: call   1f09ab0 <GameCore::Player::Instance::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x213b65e: test   al,al
    0x213b660: jne    213b5aa
    0x213b666: mov    rdi,r13
    0x213b669: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x213b66e: mov    rbx,rax
    0x213b671: mov    rdi,r15
    0x213b674: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x213b679: mov    rdi,rbx
    0x213b67c: mov    esi,eax
    0x213b67e: call   1f39730 <GameCore::Player::Diplomacy::HasOpenBordersFrom(GameCore::PlayerTypes) const@plt>
    0x213b683: test   al,al
    0x213b685: jne    213b59c
    0x213b68b: mov    rdi,r13
    0x213b68e: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x213b693: mov    rbx,rax
    0x213b696: mov    rdi,r15
    0x213b699: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x213b69e: mov    rdi,rbx
    0x213b6a1: mov    esi,eax
    0x213b6a3: call   1fb9230 <GameCore::Player::Diplomacy::HasAllied(GameCore::PlayerTypes) const@plt>
    0x213b6a8: test   al,al
    0x213b6aa: jne    213b59c
    0x213b6b0: jmp    213b5a8
    0x213b6b5: test   r14d,r14d
    0x213b6b8: jne    213b5a8
    0x213b6be: mov    rdi,r15
    0x213b6c1: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x213b6c6: test   al,al
    0x213b6c8: je     213b5a8
    0x213b6ce: jmp    213b5fb
    0x213b6d3: mov    bpl,0x1
    0x213b6d6: jmp    213b5aa
    */
    throw "TODO: reconstruct 0x213b490";
}
// XP2 pending 0x213b6e0
int GameCore::AI::Homeland::ExpectedNumRevealedTiles(const GameCore::Map::Plot::Instance * plot, GameCore::PlayerTypes player, int baseVisibility, bool & hasGoodyHut, bool & hasRoad) {
    /* XP2 assembly
    0x213b6e0: push   rbp
    0x213b6e1: push   r15
    0x213b6e3: push   r14
    0x213b6e5: push   r13
    0x213b6e7: push   r12
    0x213b6e9: push   rbx
    0x213b6ea: sub    rsp,0x18
    0x213b6ee: mov    rbp,rcx
    0x213b6f1: mov    BYTE PTR [rbp+0x0],0x0
    0x213b6f5: mov    r14,r8
    0x213b6f8: mov    BYTE PTR [r14],0x0
    0x213b6fc: mov    r15d,edx
    0x213b6ff: mov    rbx,rdi
    0x213b702: xor    r13d,r13d
    0x213b705: test   rbx,rbx
    0x213b708: je     213b81d
    0x213b70e: mov    DWORD PTR [rsp+0xc],esi
    0x213b712: mov    edi,esi
    0x213b714: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x213b719: mov    r12,rax
    0x213b71c: mov    rdi,rbx
    0x213b71f: call   1e56420 <GameCore::Map::Plot::Instance::IsGoodyHut() const@plt>
    0x213b724: test   al,al
    0x213b726: je     213b747
    0x213b728: mov    rdi,rbx
    0x213b72b: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x213b730: mov    rdi,r12
    0x213b733: mov    esi,eax
    0x213b735: call   1f29c80 <GameCore::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x213b73a: test   al,al
    0x213b73c: je     213b747
    0x213b73e: mov    BYTE PTR [rbp+0x0],0x1
    0x213b742: jmp    213b81d
    0x213b747: mov    DWORD PTR [rsp+0x8],r15d
    0x213b74c: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x213b751: mov    r15,rax
    0x213b754: lea    rdi,[rsp+0x10]
    0x213b759: mov    rsi,rbx
    0x213b75c: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213b761: mov    al,BYTE PTR [rip+0x1ac5651]        # 3c00db8 <guard variable for GameCore::AI::Homeland::ExpectedNumRevealedTiles(GameCore::Map::Plot::Instance const*, GameCore::PlayerTypes, int, bool&, bool&)::visiblePlots>
    0x213b767: test   al,al
    0x213b769: je     213b82f
    0x213b76f: lea    rbp,[rip+0x1ac562a]        # 3c00da0 <GameCore::AI::Homeland::ExpectedNumRevealedTiles(GameCore::Map::Plot::Instance const*, GameCore::PlayerTypes, int, bool&, bool&)::visiblePlots>
    0x213b776: mov    rdi,rbp
    0x213b779: call   1f266c0 <Types::Vector<GameCore::Unit::Sight::PlotEntry, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x213b77e: mov    esi,0x40
    0x213b783: mov    rdi,rbp
    0x213b786: call   1e59580 <Types::Vector<GameCore::Unit::Sight::PlotEntry, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x213b78b: mov    edx,DWORD PTR [rsp+0x10]
    0x213b78f: mov    ecx,DWORD PTR [rsp+0x14]
    0x213b793: mov    QWORD PTR [rsp],rbp
    0x213b797: xor    r13d,r13d
    0x213b79a: xor    r8d,r8d
    0x213b79d: xor    r9d,r9d
    0x213b7a0: mov    edi,DWORD PTR [rsp+0xc]
    0x213b7a4: mov    esi,DWORD PTR [rsp+0x8]
    0x213b7a8: call   1e9cbf0 <GameCore::Unit::Sight::Manager::GetSightPlots(GameCore::PlayerTypes, int, int, int, bool, bool, Types::Vector<GameCore::Unit::Sight::PlotEntry, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x213b7ad: mov    rdi,rbp
    0x213b7b0: call   1fb4020 <Types::Vector<GameCore::Unit::Sight::PlotEntry, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x213b7b5: mov    rbx,rax
    0x213b7b8: mov    rdi,rbp
    0x213b7bb: call   1f657f0 <Types::Vector<GameCore::Unit::Sight::PlotEntry, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x213b7c0: mov    rbp,rax
    0x213b7c3: cmp    rbx,rbp
    0x213b7c6: je     213b81d
    0x213b7c8: xor    r13d,r13d
    0x213b7cb: nop    DWORD PTR [rax+rax*1+0x0]
    0x213b7d0: mov    esi,DWORD PTR [rbx]
    0x213b7d2: mov    rdi,r12
    0x213b7d5: call   1f29c80 <GameCore::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x213b7da: test   al,al
    0x213b7dc: je     213b810
    0x213b7de: cmp    BYTE PTR [r14],0x0
    0x213b7e2: jne    213b814
    0x213b7e4: mov    rax,QWORD PTR [r15]
    0x213b7e7: mov    esi,DWORD PTR [rbx]
    0x213b7e9: mov    rdi,r15
    0x213b7ec: call   QWORD PTR [rax+0x48]
    0x213b7ef: mov    rdi,rax
    0x213b7f2: call   1fb9738 <GameCore::Map::Plot::Instance::IsRoute() const@plt>
    0x213b7f7: test   al,al
    0x213b7f9: je     213b814
    0x213b7fb: mov    BYTE PTR [r14],0x1
    0x213b7ff: jmp    213b814
    0x213b801: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x213b810: add    r13d,0x1
    0x213b814: add    rbx,0x8
    0x213b818: cmp    rbp,rbx
    0x213b81b: jne    213b7d0
    0x213b81d: mov    eax,r13d
    0x213b820: add    rsp,0x18
    0x213b824: pop    rbx
    0x213b825: pop    r12
    0x213b827: pop    r13
    0x213b829: pop    r14
    0x213b82b: pop    r15
    0x213b82d: pop    rbp
    0x213b82e: ret
    0x213b82f: lea    rdi,[rip+0x1ac5582]        # 3c00db8 <guard variable for GameCore::AI::Homeland::ExpectedNumRevealedTiles(GameCore::Map::Plot::Instance const*, GameCore::PlayerTypes, int, bool&, bool&)::visiblePlots>
    0x213b836: call   1e7ece0 <__cxa_guard_acquire@plt>
    0x213b83b: test   eax,eax
    0x213b83d: je     213b76f
    0x213b843: lea    rdi,[rip+0x1ac5556]        # 3c00da0 <GameCore::AI::Homeland::ExpectedNumRevealedTiles(GameCore::Map::Plot::Instance const*, GameCore::PlayerTypes, int, bool&, bool&)::visiblePlots>
    0x213b84a: call   1f391e0 <Types::Vector<GameCore::Unit::Sight::PlotEntry, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x213b84f: mov    rdi,QWORD PTR [rip+0x19dec02]        # 3b1a458 <Types::Vector<GameCore::Unit::Sight::PlotEntry, Types::LinearAlloc::Default<1u, 0u> >::~Vector()+0x19dd1f8>
    0x213b856: lea    rsi,[rip+0x1ac5543]        # 3c00da0 <GameCore::AI::Homeland::ExpectedNumRevealedTiles(GameCore::Map::Plot::Instance const*, GameCore::PlayerTypes, int, bool&, bool&)::visiblePlots>
    0x213b85d: lea    rdx,[rip+0x1ac3a5c]        # 3bff2c0 <__dso_handle>
    0x213b864: call   1f47140 <__cxa_atexit@plt>
    0x213b869: lea    rdi,[rip+0x1ac5548]        # 3c00db8 <guard variable for GameCore::AI::Homeland::ExpectedNumRevealedTiles(GameCore::Map::Plot::Instance const*, GameCore::PlayerTypes, int, bool&, bool&)::visiblePlots>
    0x213b870: call   1fb1160 <__cxa_guard_release@plt>
    0x213b875: jmp    213b76f
    0x213b87a: mov    rbx,rax
    0x213b87d: lea    rdi,[rip+0x1ac5534]        # 3c00db8 <guard variable for GameCore::AI::Homeland::ExpectedNumRevealedTiles(GameCore::Map::Plot::Instance const*, GameCore::PlayerTypes, int, bool&, bool&)::visiblePlots>
    0x213b884: call   1ee9f90 <__cxa_guard_abort@plt>
    0x213b889: mov    rdi,rbx
    0x213b88c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x213b6e0";
}
// XP2 pending 0x213b8a0
int GameCore::AI::Homeland::ExpectedNumUnseenTiles(const GameCore::Map::Plot::Instance * plot, GameCore::PlayerTypes player, int baseVisibility) {
    /* XP2 assembly
    0x213b8a0: push   rbp
    0x213b8a1: push   r15
    0x213b8a3: push   r14
    0x213b8a5: push   r13
    0x213b8a7: push   r12
    0x213b8a9: push   rbx
    0x213b8aa: sub    rsp,0x18
    0x213b8ae: mov    r14d,edx
    0x213b8b1: mov    r15d,esi
    0x213b8b4: mov    rbx,rdi
    0x213b8b7: test   rbx,rbx
    0x213b8ba: je     213b96c
    0x213b8c0: mov    edi,r15d
    0x213b8c3: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x213b8c8: mov    r12,rax
    0x213b8cb: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x213b8d0: lea    rdi,[rsp+0x10]
    0x213b8d5: mov    rsi,rbx
    0x213b8d8: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213b8dd: mov    al,BYTE PTR [rip+0x1ac54f5]        # 3c00dd8 <guard variable for GameCore::AI::Homeland::ExpectedNumUnseenTiles(GameCore::Map::Plot::Instance const*, GameCore::PlayerTypes, int)::visiblePlots>
    0x213b8e3: test   al,al
    0x213b8e5: je     213b97f
    0x213b8eb: lea    r13,[rip+0x1ac54ce]        # 3c00dc0 <GameCore::AI::Homeland::ExpectedNumUnseenTiles(GameCore::Map::Plot::Instance const*, GameCore::PlayerTypes, int)::visiblePlots>
    0x213b8f2: mov    rdi,r13
    0x213b8f5: call   1f266c0 <Types::Vector<GameCore::Unit::Sight::PlotEntry, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x213b8fa: mov    esi,0x40
    0x213b8ff: mov    rdi,r13
    0x213b902: call   1e59580 <Types::Vector<GameCore::Unit::Sight::PlotEntry, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x213b907: mov    edx,DWORD PTR [rsp+0x10]
    0x213b90b: mov    ecx,DWORD PTR [rsp+0x14]
    0x213b90f: mov    QWORD PTR [rsp],r13
    0x213b913: xor    ebp,ebp
    0x213b915: xor    r8d,r8d
    0x213b918: xor    r9d,r9d
    0x213b91b: mov    edi,r15d
    0x213b91e: mov    esi,r14d
    0x213b921: call   1e9cbf0 <GameCore::Unit::Sight::Manager::GetSightPlots(GameCore::PlayerTypes, int, int, int, bool, bool, Types::Vector<GameCore::Unit::Sight::PlotEntry, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x213b926: mov    rdi,r13
    0x213b929: call   1fb4020 <Types::Vector<GameCore::Unit::Sight::PlotEntry, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x213b92e: mov    rbx,rax
    0x213b931: mov    rdi,r13
    0x213b934: call   1f657f0 <Types::Vector<GameCore::Unit::Sight::PlotEntry, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x213b939: mov    r14,rax
    0x213b93c: cmp    rbx,r14
    0x213b93f: je     213b96e
    0x213b941: xor    ebp,ebp
    0x213b943: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x213b950: mov    esi,DWORD PTR [rbx]
    0x213b952: mov    rdi,r12
    0x213b955: call   1e6db60 <GameCore::Map::Player::Visibility::Instance::IsVisible(unsigned int) const@plt>
    0x213b95a: xor    al,0x1
    0x213b95c: movzx  eax,al
    0x213b95f: add    ebp,eax
    0x213b961: add    rbx,0x8
    0x213b965: cmp    r14,rbx
    0x213b968: jne    213b950
    0x213b96a: jmp    213b96e
    0x213b96c: xor    ebp,ebp
    0x213b96e: mov    eax,ebp
    0x213b970: add    rsp,0x18
    0x213b974: pop    rbx
    0x213b975: pop    r12
    0x213b977: pop    r13
    0x213b979: pop    r14
    0x213b97b: pop    r15
    0x213b97d: pop    rbp
    0x213b97e: ret
    0x213b97f: lea    rdi,[rip+0x1ac5452]        # 3c00dd8 <guard variable for GameCore::AI::Homeland::ExpectedNumUnseenTiles(GameCore::Map::Plot::Instance const*, GameCore::PlayerTypes, int)::visiblePlots>
    0x213b986: call   1e7ece0 <__cxa_guard_acquire@plt>
    0x213b98b: test   eax,eax
    0x213b98d: je     213b8eb
    0x213b993: lea    rdi,[rip+0x1ac5426]        # 3c00dc0 <GameCore::AI::Homeland::ExpectedNumUnseenTiles(GameCore::Map::Plot::Instance const*, GameCore::PlayerTypes, int)::visiblePlots>
    0x213b99a: call   1f391e0 <Types::Vector<GameCore::Unit::Sight::PlotEntry, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x213b99f: mov    rdi,QWORD PTR [rip+0x19deab2]        # 3b1a458 <Types::Vector<GameCore::Unit::Sight::PlotEntry, Types::LinearAlloc::Default<1u, 0u> >::~Vector()+0x19dd1f8>
    0x213b9a6: lea    rsi,[rip+0x1ac5413]        # 3c00dc0 <GameCore::AI::Homeland::ExpectedNumUnseenTiles(GameCore::Map::Plot::Instance const*, GameCore::PlayerTypes, int)::visiblePlots>
    0x213b9ad: lea    rdx,[rip+0x1ac390c]        # 3bff2c0 <__dso_handle>
    0x213b9b4: call   1f47140 <__cxa_atexit@plt>
    0x213b9b9: lea    rdi,[rip+0x1ac5418]        # 3c00dd8 <guard variable for GameCore::AI::Homeland::ExpectedNumUnseenTiles(GameCore::Map::Plot::Instance const*, GameCore::PlayerTypes, int)::visiblePlots>
    0x213b9c0: call   1fb1160 <__cxa_guard_release@plt>
    0x213b9c5: jmp    213b8eb
    0x213b9ca: mov    rbx,rax
    0x213b9cd: lea    rdi,[rip+0x1ac5404]        # 3c00dd8 <guard variable for GameCore::AI::Homeland::ExpectedNumUnseenTiles(GameCore::Map::Plot::Instance const*, GameCore::PlayerTypes, int)::visiblePlots>
    0x213b9d4: call   1ee9f90 <__cxa_guard_abort@plt>
    0x213b9d9: mov    rdi,rbx
    0x213b9dc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x213b8a0";
}
// XP2 pending 0x213b9f0
const GameCore::Map::Plot::Instance * GameCore::AI::Homeland::GetClosestUnrevealedPlotInRegions(const GameCore::PlotCoord & origin, const GameCore::IdList & regionIds, const GameCore::Unit::Instance * unit) {
    /* XP2 assembly
    0x213b9f0: push   rbp
    0x213b9f1: push   r15
    0x213b9f3: push   r14
    0x213b9f5: push   r13
    0x213b9f7: push   r12
    0x213b9f9: push   rbx
    0x213b9fa: sub    rsp,0x78
    0x213b9fe: mov    rbp,rdx
    0x213ba01: mov    rbx,rsi
    0x213ba04: mov    QWORD PTR [rsp+0x18],rdi
    0x213ba09: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x213ba0e: mov    r12,rax
    0x213ba11: mov    QWORD PTR [rsp+0x20],rbp
    0x213ba16: mov    rdi,rbp
    0x213ba19: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x213ba1e: mov    edi,eax
    0x213ba20: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x213ba25: mov    QWORD PTR [rsp+0x28],rax
    0x213ba2a: mov    rdi,r12
    0x213ba2d: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x213ba32: xor    ecx,ecx
    0x213ba34: mov    QWORD PTR [rsp+0x10],rcx
    0x213ba39: mov    DWORD PTR [rsp+0xc],eax
    0x213ba3d: test   eax,eax
    0x213ba3f: jle    213bbd1
    0x213ba45: xor    eax,eax
    0x213ba47: mov    QWORD PTR [rsp],rax
    0x213ba4b: xor    r15d,r15d
    0x213ba4e: jmp    213bae0
    0x213ba53: lea    rbp,[rsp+0x30]
    0x213ba58: mov    rdi,rbp
    0x213ba5b: mov    rsi,r14
    0x213ba5e: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213ba63: mov    QWORD PTR [rsp+0x60],0x0
    0x213ba6c: xor    edx,edx
    0x213ba6e: xor    ecx,ecx
    0x213ba70: mov    r8d,0x7fffffff
    0x213ba76: mov    rdi,QWORD PTR [rsp+0x20]
    0x213ba7b: mov    rsi,rbp
    0x213ba7e: lea    rax,[rsp+0x40]
    0x213ba83: mov    r9,rax
    0x213ba86: call   1edde60 <GameCore::Unit::Placement::IsValidLocation(GameCore::Unit::Instance const*, GameCore::PlotCoord const&, unsigned int, GameCore::PlotCoord*, int, std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>)@plt>
    0x213ba8b: mov    ebp,eax
    0x213ba8d: lea    rdi,[rsp+0x40]
    0x213ba92: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x213ba97: test   r13b,r13b
    0x213ba9a: test   ebp,ebp
    0x213ba9c: je     213bbc0
    0x213baa2: mov    rdi,r14
    0x213baa5: call   1fb95c8 <GameCore::Map::Plot::Instance::GetUnitCount() const@plt>
    0x213baaa: test   eax,eax
    0x213baac: jne    213bbc0
    0x213bab2: lea    rbp,[rsp+0x30]
    0x213bab7: mov    rdi,rbp
    0x213baba: mov    rsi,r14
    0x213babd: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213bac2: mov    rdi,r12
    0x213bac5: mov    rsi,QWORD PTR [rsp+0x18]
    0x213baca: mov    rdx,rbp
    0x213bacd: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x213bad2: mov    QWORD PTR [rsp+0x10],rax
    0x213bad7: mov    QWORD PTR [rsp],r14
    0x213badb: jmp    213bbc0
    0x213bae0: mov    rax,QWORD PTR [r12]
    0x213bae4: mov    rdi,r12
    0x213bae7: mov    esi,r15d
    0x213baea: call   QWORD PTR [rax+0x58]
    0x213baed: mov    r14,rax
    0x213baf0: mov    rdi,r14
    0x213baf3: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x213baf8: test   rax,rax
    0x213bafb: je     213bb20
    0x213bafd: mov    rdi,r14
    0x213bb00: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x213bb05: mov    rdi,rax
    0x213bb08: call   1f82030 <GameCore::Map::Region::Instance::GetID() const@plt>
    0x213bb0d: mov    ebp,eax
    0x213bb0f: jmp    213bb25
    0x213bb11: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x213bb20: mov    ebp,0xffffffff
    0x213bb25: mov    rdi,rbx
    0x213bb28: call   1e683b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x213bb2d: mov    r13,rax
    0x213bb30: mov    rdi,rbx
    0x213bb33: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x213bb38: cmp    r13,rax
    0x213bb3b: je     213bb4f
    0x213bb3d: nop    DWORD PTR [rax]
    0x213bb40: cmp    DWORD PTR [r13+0x0],ebp
    0x213bb44: je     213bb4f
    0x213bb46: add    r13,0x4
    0x213bb4a: cmp    rax,r13
    0x213bb4d: jne    213bb40
    0x213bb4f: mov    rdi,rbx
    0x213bb52: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x213bb57: cmp    r13,rax
    0x213bb5a: je     213bbc0
    0x213bb5c: mov    rdi,QWORD PTR [rsp+0x28]
    0x213bb61: mov    esi,r15d
    0x213bb64: call   1f29c80 <GameCore::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x213bb69: test   al,al
    0x213bb6b: jne    213bbc0
    0x213bb6d: cmp    QWORD PTR [rsp],0x0
    0x213bb72: je     213bb9f
    0x213bb74: lea    rbp,[rsp+0x38]
    0x213bb79: mov    rdi,rbp
    0x213bb7c: mov    rsi,r14
    0x213bb7f: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213bb84: mov    rdi,r12
    0x213bb87: mov    rsi,QWORD PTR [rsp+0x18]
    0x213bb8c: mov    rdx,rbp
    0x213bb8f: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x213bb94: mov    r13b,0x1
    0x213bb97: cmp    eax,DWORD PTR [rsp+0x10]
    0x213bb9b: jl     213bba2
    0x213bb9d: jmp    213bbc0
    0x213bb9f: xor    r13d,r13d
    0x213bba2: mov    rdi,r14
    0x213bba5: call   1fb95c8 <GameCore::Map::Plot::Instance::GetUnitCount() const@plt>
    0x213bbaa: test   eax,eax
    0x213bbac: je     213ba53
    0x213bbb2: test   r13b,r13b
    0x213bbb5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x213bbc0: add    r15d,0x1
    0x213bbc4: cmp    r15d,DWORD PTR [rsp+0xc]
    0x213bbc9: jl     213bae0
    0x213bbcf: jmp    213bbd7
    0x213bbd1: xor    eax,eax
    0x213bbd3: mov    QWORD PTR [rsp],rax
    0x213bbd7: mov    rax,QWORD PTR [rsp]
    0x213bbdb: add    rsp,0x78
    0x213bbdf: pop    rbx
    0x213bbe0: pop    r12
    0x213bbe2: pop    r13
    0x213bbe4: pop    r14
    0x213bbe6: pop    r15
    0x213bbe8: pop    rbp
    0x213bbe9: ret
    0x213bbea: mov    rbx,rax
    0x213bbed: lea    rdi,[rsp+0x40]
    0x213bbf2: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x213bbf7: test   r13b,r13b
    0x213bbfa: mov    rdi,rbx
    0x213bbfd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x213b9f0";
}
// XP2 pending 0x213bc10
const GameCore::Map::Plot::Instance * GameCore::AI::Homeland::GetClosestUnrevealedPlotInArea(const GameCore::PlotCoord & origin, GameCore::IDType areaId, const GameCore::Unit::Instance * unit) {
    /* XP2 assembly
    0x213bc10: push   rbp
    0x213bc11: push   r15
    0x213bc13: push   r14
    0x213bc15: push   r13
    0x213bc17: push   r12
    0x213bc19: push   rbx
    0x213bc1a: sub    rsp,0x78
    0x213bc1e: mov    r14,rdx
    0x213bc21: mov    r13d,esi
    0x213bc24: mov    QWORD PTR [rsp+0x20],rdi
    0x213bc29: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x213bc2e: mov    rbx,rax
    0x213bc31: mov    rdi,r14
    0x213bc34: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x213bc39: mov    edi,eax
    0x213bc3b: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x213bc40: mov    QWORD PTR [rsp+0x30],rax
    0x213bc45: mov    rdi,rbx
    0x213bc48: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x213bc4d: mov    ebp,eax
    0x213bc4f: xor    eax,eax
    0x213bc51: mov    QWORD PTR [rsp+0x18],rax
    0x213bc56: test   ebp,ebp
    0x213bc58: jle    213bdcf
    0x213bc5e: mov    QWORD PTR [rsp+0x28],r14
    0x213bc63: lea    r12,[rsp+0x10]
    0x213bc68: xor    eax,eax
    0x213bc6a: mov    QWORD PTR [rsp+0x8],rax
    0x213bc6f: xor    r15d,r15d
    0x213bc72: mov    DWORD PTR [rsp+0x4],r13d
    0x213bc77: nop    WORD PTR [rax+rax*1+0x0]
    0x213bc80: mov    rax,QWORD PTR [rbx]
    0x213bc83: mov    rdi,rbx
    0x213bc86: mov    esi,r15d
    0x213bc89: call   QWORD PTR [rax+0x58]
    0x213bc8c: mov    r14,rax
    0x213bc8f: test   r14,r14
    0x213bc92: je     213bdc0
    0x213bc98: mov    rdi,r14
    0x213bc9b: call   1f3a0b0 <GameCore::Map::Plot::Instance::GetArea() const@plt>
    0x213bca0: test   rax,rax
    0x213bca3: je     213bcc0
    0x213bca5: mov    rdi,r14
    0x213bca8: call   1f3a0b0 <GameCore::Map::Plot::Instance::GetArea() const@plt>
    0x213bcad: mov    rdi,rax
    0x213bcb0: call   1f7c790 <GameCore::Map::Area::Instance::GetID() const@plt>
    0x213bcb5: cmp    eax,r13d
    0x213bcb8: je     213bcce
    0x213bcba: jmp    213bdc0
    0x213bcbf: nop
    0x213bcc0: mov    eax,0xffffffff
    0x213bcc5: cmp    eax,r13d
    0x213bcc8: jne    213bdc0
    0x213bcce: mov    rdi,QWORD PTR [rsp+0x30]
    0x213bcd3: mov    esi,r15d
    0x213bcd6: call   1f29c80 <GameCore::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x213bcdb: test   al,al
    0x213bcdd: jne    213bdc0
    0x213bce3: cmp    QWORD PTR [rsp+0x8],0x0
    0x213bce9: je     213bd13
    0x213bceb: mov    rdi,r12
    0x213bcee: mov    rsi,r14
    0x213bcf1: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213bcf6: mov    rdi,rbx
    0x213bcf9: mov    rsi,QWORD PTR [rsp+0x20]
    0x213bcfe: mov    rdx,r12
    0x213bd01: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x213bd06: mov    cl,0x1
    0x213bd08: cmp    eax,DWORD PTR [rsp+0x18]
    0x213bd0c: jl     213bd15
    0x213bd0e: jmp    213bdc0
    0x213bd13: xor    ecx,ecx
    0x213bd15: mov    DWORD PTR [rsp],ecx
    0x213bd18: mov    rdi,r14
    0x213bd1b: call   1fb95c8 <GameCore::Map::Plot::Instance::GetUnitCount() const@plt>
    0x213bd20: test   eax,eax
    0x213bd22: je     213bd2d
    0x213bd24: cmp    BYTE PTR [rsp],0x0
    0x213bd28: jmp    213bdc0
    0x213bd2d: lea    r12,[rsp+0x38]
    0x213bd32: mov    rdi,r12
    0x213bd35: mov    rsi,r14
    0x213bd38: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213bd3d: mov    QWORD PTR [rsp+0x60],0x0
    0x213bd46: xor    edx,edx
    0x213bd48: xor    ecx,ecx
    0x213bd4a: mov    r8d,0x7fffffff
    0x213bd50: mov    rdi,QWORD PTR [rsp+0x28]
    0x213bd55: mov    rsi,r12
    0x213bd58: lea    r13,[rsp+0x40]
    0x213bd5d: mov    r9,r13
    0x213bd60: call   1edde60 <GameCore::Unit::Placement::IsValidLocation(GameCore::Unit::Instance const*, GameCore::PlotCoord const&, unsigned int, GameCore::PlotCoord*, int, std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>)@plt>
    0x213bd65: mov    r12d,eax
    0x213bd68: mov    rdi,r13
    0x213bd6b: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x213bd70: cmp    BYTE PTR [rsp],0x0
    0x213bd74: test   r12d,r12d
    0x213bd77: mov    r13d,DWORD PTR [rsp+0x4]
    0x213bd7c: lea    r12,[rsp+0x10]
    0x213bd81: je     213bdc0
    0x213bd83: lea    r12,[rsp+0x38]
    0x213bd88: mov    rdi,r12
    0x213bd8b: mov    rsi,r14
    0x213bd8e: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213bd93: mov    rdi,rbx
    0x213bd96: mov    rsi,QWORD PTR [rsp+0x20]
    0x213bd9b: mov    rdx,r12
    0x213bd9e: lea    r12,[rsp+0x10]
    0x213bda3: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x213bda8: mov    QWORD PTR [rsp+0x18],rax
    0x213bdad: mov    QWORD PTR [rsp+0x8],r14
    0x213bdb2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x213bdc0: add    r15d,0x1
    0x213bdc4: cmp    r15d,ebp
    0x213bdc7: jl     213bc80
    0x213bdcd: jmp    213bdd6
    0x213bdcf: xor    eax,eax
    0x213bdd1: mov    QWORD PTR [rsp+0x8],rax
    0x213bdd6: mov    rax,QWORD PTR [rsp+0x8]
    0x213bddb: add    rsp,0x78
    0x213bddf: pop    rbx
    0x213bde0: pop    r12
    0x213bde2: pop    r13
    0x213bde4: pop    r14
    0x213bde6: pop    r15
    0x213bde8: pop    rbp
    0x213bde9: ret
    0x213bdea: mov    rbx,rax
    0x213bded: lea    rdi,[rsp+0x40]
    0x213bdf2: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x213bdf7: cmp    BYTE PTR [rsp],0x0
    0x213bdfb: mov    rdi,rbx
    0x213bdfe: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x213bc10";
}
// XP2 pending 0x213be90
void GameCore::AI::Homeland::MoveToSafestPoint(GameCore::Unit::Instance * unit, Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1, 0> > & usedSafeyPoints) {
    /* XP2 assembly
    0x213be90: push   rbp
    0x213be91: push   r15
    0x213be93: push   r14
    0x213be95: push   r13
    0x213be97: push   r12
    0x213be99: push   rbx
    0x213be9a: sub    rsp,0xb8
    0x213bea1: mov    r13,rdx
    0x213bea4: mov    r15,rsi
    0x213bea7: mov    QWORD PTR [rsp+0x18],rdi
    0x213beac: mov    rdi,QWORD PTR [rdi+0xa0]
    0x213beb3: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x213beb8: mov    rbx,rax
    0x213bebb: mov    rdi,r15
    0x213bebe: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x213bec3: lea    r12,[rsp+0x38]
    0x213bec8: mov    rdi,r12
    0x213becb: mov    rsi,rax
    0x213bece: call   1f0cea0 <GameCore::Formation::Instance::GetMovesRemaining() const@plt>
    0x213bed3: lea    rbp,[rsp+0x60]
    0x213bed8: mov    rdi,rbp
    0x213bedb: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x213bee0: mov    DWORD PTR [rsp],0x0
    0x213bee7: xor    r8d,r8d
    0x213beea: mov    rdi,rbx
    0x213beed: mov    rsi,r15
    0x213bef0: mov    rdx,r12
    0x213bef3: mov    rcx,r13
    0x213bef6: mov    r9,rbp
    0x213bef9: call   1ee6760 <GameCore::AI::InfluenceMap::GetSafestMovePlotFor(GameCore::Unit::Instance*, FixedPointT<8u>, Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> > const*, bool, GameCore::PlotCoord, int) const@plt>
    0x213befe: mov    r14,rax
    0x213bf01: test   r14,r14
    0x213bf04: je     213c088
    0x213bf0a: lea    rbp,[rsp+0x68]
    0x213bf0f: mov    rdi,rbp
    0x213bf12: mov    rsi,r14
    0x213bf15: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213bf1a: mov    rdi,r13
    0x213bf1d: mov    rsi,rbp
    0x213bf20: call   1e480e0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlotCoord&&)@plt>
    0x213bf25: lea    rbp,[rsp+0x68]
    0x213bf2a: mov    rdi,rbp
    0x213bf2d: call   1e7f520 <GameCore::AI::HomelandUnit::HomelandUnit()@plt>
    0x213bf32: mov    rdi,r15
    0x213bf35: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x213bf3a: mov    rdi,rbp
    0x213bf3d: mov    esi,eax
    0x213bf3f: call   1e5ee30 <GameCore::AI::HomelandUnit::SetID(unsigned int)@plt>
    0x213bf44: mov    esi,0x1
    0x213bf49: mov    rdi,rbp
    0x213bf4c: call   1e6a110 <GameCore::AI::HomelandUnit::SetMarkComplete(bool)@plt>
    0x213bf51: mov    rdi,r14
    0x213bf54: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x213bf59: mov    ebp,eax
    0x213bf5b: mov    rdi,r14
    0x213bf5e: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x213bf63: lea    rdi,[rsp+0x40]
    0x213bf68: xor    ecx,ecx
    0x213bf6a: mov    esi,ebp
    0x213bf6c: mov    edx,eax
    0x213bf6e: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x213bf73: lea    rbp,[rsp+0x68]
    0x213bf78: lea    rbx,[rsp+0x40]
    0x213bf7d: mov    rdi,rbp
    0x213bf80: mov    rsi,rbx
    0x213bf83: call   1f35bd0 <GameCore::AI::HomelandUnit::SetUnitOrder(GameCore::Unit::Operations::Request const&)@plt>
    0x213bf88: mov    rdi,rbx
    0x213bf8b: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x213bf90: mov    rbx,QWORD PTR [rsp+0x18]
    0x213bf95: lea    rdi,[rbx+0x148]
    0x213bf9c: mov    rsi,rbp
    0x213bf9f: call   1e03430 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::HomelandUnit const&)@plt>
    0x213bfa4: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x213bfa9: mov    rcx,QWORD PTR [rax]
    0x213bfac: mov    esi,0xa5819a7c
    0x213bfb1: mov    rdi,rax
    0x213bfb4: call   QWORD PTR [rcx+0x48]
    0x213bfb7: mov    r12,rax
    0x213bfba: test   r12,r12
    0x213bfbd: je     213c1a5
    0x213bfc3: mov    rax,QWORD PTR [r12]
    0x213bfc7: mov    rdi,r12
    0x213bfca: call   QWORD PTR [rax+0x38]
    0x213bfcd: test   al,al
    0x213bfcf: je     213c1a5
    0x213bfd5: mov    rax,QWORD PTR [r12]
    0x213bfd9: mov    rax,QWORD PTR [rax+0x10]
    0x213bfdd: mov    QWORD PTR [rsp+0x28],rax
    0x213bfe2: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x213bfe7: mov    rdi,rax
    0x213bfea: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x213bfef: mov    DWORD PTR [rsp+0x24],eax
    0x213bff3: mov    rdi,QWORD PTR [rbx+0xa0]
    0x213bffa: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x213bfff: mov    r13d,eax
    0x213c002: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x213c007: mov    rbp,rax
    0x213c00a: mov    rdi,r15
    0x213c00d: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x213c012: mov    rdi,rbp
    0x213c015: mov    esi,eax
    0x213c017: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x213c01c: mov    rdi,rax
    0x213c01f: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x213c024: mov    QWORD PTR [rsp+0x18],rax
    0x213c029: mov    rdi,r15
    0x213c02c: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x213c031: mov    ebp,eax
    0x213c033: lea    rdi,[rsp+0x40]
    0x213c038: mov    rsi,r14
    0x213c03b: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213c040: mov    ebx,DWORD PTR [rsp+0x40]
    0x213c044: lea    rdi,[rsp+0x30]
    0x213c049: mov    rsi,r14
    0x213c04c: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x213c051: mov    eax,DWORD PTR [rsp+0x34]
    0x213c055: mov    DWORD PTR [rsp+0x10],eax
    0x213c059: mov    DWORD PTR [rsp+0x8],ebx
    0x213c05d: mov    DWORD PTR [rsp],ebp
    0x213c060: lea    rsi,[rip+0xcee2c5]        # 2e2a32c <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x10c>
    0x213c067: lea    r8,[rip+0xcee5b7]        # 2e2a625 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x405>
    0x213c06e: xor    eax,eax
    0x213c070: mov    rdi,r12
    0x213c073: mov    edx,DWORD PTR [rsp+0x24]
    0x213c077: mov    ecx,r13d
    0x213c07a: mov    r9,QWORD PTR [rsp+0x18]
    0x213c07f: call   QWORD PTR [rsp+0x28]
    0x213c083: jmp    213c1a5
    0x213c088: mov    rdi,r15
    0x213c08b: call   1f58620 <GameCore::Unit::Instance::IsBarbarian() const@plt>
    0x213c090: test   al,al
    0x213c092: je     213c1af
    0x213c098: lea    rbx,[rsp+0x68]
    0x213c09d: mov    rdi,rbx
    0x213c0a0: call   1e7f520 <GameCore::AI::HomelandUnit::HomelandUnit()@plt>
    0x213c0a5: mov    rdi,r15
    0x213c0a8: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x213c0ad: mov    rdi,rbx
    0x213c0b0: mov    esi,eax
    0x213c0b2: call   1e5ee30 <GameCore::AI::HomelandUnit::SetID(unsigned int)@plt>
    0x213c0b7: mov    esi,0x1
    0x213c0bc: mov    rdi,rbx
    0x213c0bf: call   1e6a110 <GameCore::AI::HomelandUnit::SetMarkComplete(bool)@plt>
    0x213c0c4: lea    rdi,[rsp+0x40]
    0x213c0c9: call   1f2afd0 <GameCore::Unit::Operations::Fortify::MakeRequest()@plt>
    0x213c0ce: lea    rbx,[rsp+0x68]
    0x213c0d3: lea    rbp,[rsp+0x40]
    0x213c0d8: mov    rdi,rbx
    0x213c0db: mov    rsi,rbp
    0x213c0de: call   1f35bd0 <GameCore::AI::HomelandUnit::SetUnitOrder(GameCore::Unit::Operations::Request const&)@plt>
    0x213c0e3: mov    rdi,rbp
    0x213c0e6: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x213c0eb: mov    rax,QWORD PTR [rsp+0x18]
    0x213c0f0: lea    rdi,[rax+0x148]
    0x213c0f7: mov    rsi,rbx
    0x213c0fa: call   1e03430 <Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::HomelandUnit const&)@plt>
    0x213c0ff: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x213c104: mov    rcx,QWORD PTR [rax]
    0x213c107: mov    esi,0xa5819a7c
    0x213c10c: mov    rdi,rax
    0x213c10f: call   QWORD PTR [rcx+0x48]
    0x213c112: mov    rbx,rax
    0x213c115: test   rbx,rbx
    0x213c118: je     213c1a5
    0x213c11e: mov    rax,QWORD PTR [rbx]
    0x213c121: mov    rdi,rbx
    0x213c124: call   QWORD PTR [rax+0x38]
    0x213c127: test   al,al
    0x213c129: je     213c1a5
    0x213c12b: mov    rax,QWORD PTR [rbx]
    0x213c12e: mov    r13,QWORD PTR [rax+0x10]
    0x213c132: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x213c137: mov    rdi,rax
    0x213c13a: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x213c13f: mov    r12d,eax
    0x213c142: mov    rax,QWORD PTR [rsp+0x18]
    0x213c147: mov    rdi,QWORD PTR [rax+0xa0]
    0x213c14e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x213c153: mov    r14d,eax
    0x213c156: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x213c15b: mov    rbp,rax
    0x213c15e: mov    rdi,r15
    0x213c161: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x213c166: mov    rdi,rbp
    0x213c169: mov    esi,eax
    0x213c16b: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x213c170: mov    rdi,rax
    0x213c173: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x213c178: mov    rbp,rax
    0x213c17b: mov    rdi,r15
    0x213c17e: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x213c183: mov    DWORD PTR [rsp],eax
    0x213c186: lea    rsi,[rip+0xcee4ab]        # 2e2a638 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x418>
    0x213c18d: lea    r8,[rip+0xcee491]        # 2e2a625 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x405>
    0x213c194: xor    eax,eax
    0x213c196: mov    rdi,rbx
    0x213c199: mov    edx,r12d
    0x213c19c: mov    ecx,r14d
    0x213c19f: mov    r9,rbp
    0x213c1a2: call   r13
    0x213c1a5: lea    rdi,[rsp+0x68]
    0x213c1aa: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x213c1af: add    rsp,0xb8
    0x213c1b6: pop    rbx
    0x213c1b7: pop    r12
    0x213c1b9: pop    r13
    0x213c1bb: pop    r14
    0x213c1bd: pop    r15
    0x213c1bf: pop    rbp
    0x213c1c0: ret
    0x213c1c1: jmp    213c1cf
    0x213c1c3: jmp    213c1cf
    0x213c1c5: jmp    213c1cf
    0x213c1c7: jmp    213c1cf
    0x213c1c9: jmp    213c1cf
    0x213c1cb: jmp    213c1cf
    0x213c1cd: jmp    213c1cf
    0x213c1cf: mov    rbx,rax
    0x213c1d2: lea    rdi,[rsp+0x68]
    0x213c1d7: call   1f28040 <GameCore::AI::HomelandUnit::~HomelandUnit()@plt>
    0x213c1dc: mov    rdi,rbx
    0x213c1df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x213be90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::HomelandAiControlCallbacks
// XP2 pending 0x2134bd0
GameCore::AI::HomelandAiControlCallbacks::HomelandAiControlCallbacks(GameCore::AI::Homeland * ai) {
    /* XP2 assembly
    0x2134bd0: push   r14
    0x2134bd2: push   rbx
    0x2134bd3: push   rax
    0x2134bd4: mov    r14,rsi
    0x2134bd7: mov    rbx,rdi
    0x2134bda: call   1e42e50 <GameCore::AI::Control::Callbacks::Callbacks()@plt>
    0x2134bdf: mov    rax,QWORD PTR [rip+0x19db752]        # 3b10338 <vtable for GameCore::AI::HomelandAiControlCallbacks+0xf3200>
    0x2134be6: add    rax,0x10
    0x2134bea: mov    QWORD PTR [rbx],rax
    0x2134bed: mov    QWORD PTR [rbx+0x8],r14
    0x2134bf1: add    rsp,0x8
    0x2134bf5: pop    rbx
    0x2134bf6: pop    r14
    0x2134bf8: ret
    */
    throw "TODO: reconstruct 0x2134bd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::HomelandAiRecruiter
// XP2 pending 0x213c9a0
GameCore::AI::HomelandAiRecruiter::HomelandAiRecruiter() {
    /* XP2 assembly
    0x213c9a0: push   rbx
    0x213c9a1: mov    rbx,rdi
    0x213c9a4: call   1dfe380 <GameCore::AI::Control::UnitEvaluator::UnitEvaluator()@plt>
    0x213c9a9: mov    rax,QWORD PTR [rip+0x19d5e88]        # 3b12838 <vtable for GameCore::AI::HomelandAiRecruiter+0xf56a8>
    0x213c9b0: add    rax,0x10
    0x213c9b4: mov    QWORD PTR [rbx],rax
    0x213c9b7: pop    rbx
    0x213c9b8: ret
    */
    throw "TODO: reconstruct 0x213c9a0";
}
// XP2 pending 0x213d510
bool GameCore::AI::HomelandAiRecruiter::ChooseUnitsFrom(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & availableUnits) {
    /* XP2 assembly
    0x213d510: push   r15
    0x213d512: push   r14
    0x213d514: push   rbx
    0x213d515: mov    r14,rsi
    0x213d518: mov    rdi,r14
    0x213d51b: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x213d520: mov    rbx,rax
    0x213d523: jmp    213d546
    0x213d525: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x213d530: lea    r15,[rbx-0x8]
    0x213d534: mov    rdi,r14
    0x213d537: mov    rsi,rbx
    0x213d53a: call   1e394e0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::Unit::Instance**)@plt>
    0x213d53f: mov    rbx,r15
    0x213d542: add    rbx,0x8
    0x213d546: mov    rdi,r14
    0x213d549: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x213d54e: cmp    rbx,rax
    0x213d551: je     213d5ae
    0x213d553: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x213d558: mov    r15,rax
    0x213d55b: mov    rdi,QWORD PTR [rbx]
    0x213d55e: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x213d563: mov    rdi,r15
    0x213d566: mov    esi,eax
    0x213d568: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x213d56d: mov    rdi,rax
    0x213d570: call   1e45f30 <GameCore::Definition::Unit::IsMakeTradeRoute() const@plt>
    0x213d575: test   al,al
    0x213d577: jne    213d530
    0x213d579: mov    rdi,QWORD PTR [rbx]
    0x213d57c: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x213d581: test   al,al
    0x213d583: jne    213d530
    0x213d585: mov    rdi,QWORD PTR [rbx]
    0x213d588: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x213d58d: mov    rdi,rax
    0x213d590: call   1eb1900 <GameCore::Definition::Unit::IsSpy() const@plt>
    0x213d595: test   al,al
    0x213d597: je     213d5a8
    0x213d599: mov    rsi,rbx
    0x213d59c: lea    rbx,[rbx-0x8]
    0x213d5a0: mov    rdi,r14
    0x213d5a3: call   1e394e0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::Unit::Instance**)@plt>
    0x213d5a8: add    rbx,0x8
    0x213d5ac: jmp    213d546
    0x213d5ae: mov    rdi,r14
    0x213d5b1: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x213d5b6: test   eax,eax
    0x213d5b8: setne  al
    0x213d5bb: pop    rbx
    0x213d5bc: pop    r14
    0x213d5be: pop    r15
    0x213d5c0: ret
    */
    throw "TODO: reconstruct 0x213d510";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::HomelandUnit
// XP2 pending 0x213cc50
GameCore::AI::HomelandUnit::~HomelandUnit() {
    /* XP2 assembly
    0x213cc50: push   rbx
    0x213cc51: mov    rbx,rdi
    0x213cc54: lea    rdi,[rbx+0x30]
    0x213cc58: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x213cc5d: add    rbx,0x10
    0x213cc61: mov    rdi,rbx
    0x213cc64: pop    rbx
    0x213cc65: jmp    1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    */
    throw "TODO: reconstruct 0x213cc50";
}
// XP2 pending 0x2140210
GameCore::AI::HomelandUnit::HomelandUnit(const GameCore::AI::HomelandUnit &) {
    /* XP2 assembly
    0x2140210: push   r14
    0x2140212: push   rbx
    0x2140213: push   rax
    0x2140214: mov    r14,rsi
    0x2140217: mov    rbx,rdi
    0x214021a: mov    al,BYTE PTR [r14+0x8]
    0x214021e: mov    BYTE PTR [rbx+0x8],al
    0x2140221: mov    rax,QWORD PTR [r14]
    0x2140224: mov    QWORD PTR [rbx],rax
    0x2140227: lea    rdi,[rbx+0x10]
    0x214022b: lea    rsi,[r14+0x10]
    0x214022f: call   1edf1a0 <GameCore::Unit::Commands::Request::Request(GameCore::Unit::Commands::Request const&)@plt>
    0x2140234: add    rbx,0x30
    0x2140238: add    r14,0x30
    0x214023c: mov    rdi,rbx
    0x214023f: mov    rsi,r14
    0x2140242: add    rsp,0x8
    0x2140246: pop    rbx
    0x2140247: pop    r14
    0x2140249: jmp    1e6d9b0 <GameCore::Unit::Operations::Request::Request(GameCore::Unit::Operations::Request const&)@plt>
    */
    throw "TODO: reconstruct 0x2140210";
}
// XP2 pending 0x21402d0
GameCore::AI::HomelandUnit::HomelandUnit(GameCore::AI::HomelandUnit &&) {
    /* XP2 assembly
    0x21402d0: push   r14
    0x21402d2: push   rbx
    0x21402d3: push   rax
    0x21402d4: mov    r14,rsi
    0x21402d7: mov    rbx,rdi
    0x21402da: mov    al,BYTE PTR [r14+0x8]
    0x21402de: mov    BYTE PTR [rbx+0x8],al
    0x21402e1: mov    rax,QWORD PTR [r14]
    0x21402e4: mov    QWORD PTR [rbx],rax
    0x21402e7: lea    rdi,[rbx+0x10]
    0x21402eb: lea    rsi,[r14+0x10]
    0x21402ef: call   1f49fa0 <GameCore::Unit::Commands::Request::Request(GameCore::Unit::Commands::Request&&)@plt>
    0x21402f4: add    rbx,0x30
    0x21402f8: add    r14,0x30
    0x21402fc: mov    rdi,rbx
    0x21402ff: mov    rsi,r14
    0x2140302: add    rsp,0x8
    0x2140306: pop    rbx
    0x2140307: pop    r14
    0x2140309: jmp    1ee4a20 <GameCore::Unit::Operations::Request::Request(GameCore::Unit::Operations::Request&&)@plt>
    */
    throw "TODO: reconstruct 0x21402d0";
}
// XP2 pending 0x2134b80
GameCore::AI::HomelandUnit::HomelandUnit() {
    /* XP2 assembly
    0x2134b80: push   r14
    0x2134b82: push   rbx
    0x2134b83: push   rax
    0x2134b84: mov    rbx,rdi
    0x2134b87: mov    QWORD PTR [rbx],0x0
    0x2134b8e: mov    BYTE PTR [rbx+0x8],0x1
    0x2134b92: lea    r14,[rbx+0x10]
    0x2134b96: mov    rdi,r14
    0x2134b99: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x2134b9e: add    rbx,0x30
    0x2134ba2: mov    esi,0xffffffff
    0x2134ba7: mov    rdi,rbx
    0x2134baa: call   1f80d90 <GameCore::Unit::Operations::Request::Request(GameCore::UnitOperationTypes)@plt>
    0x2134baf: add    rsp,0x8
    0x2134bb3: pop    rbx
    0x2134bb4: pop    r14
    0x2134bb6: ret
    0x2134bb7: mov    rbx,rax
    0x2134bba: mov    rdi,r14
    0x2134bbd: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x2134bc2: mov    rdi,rbx
    0x2134bc5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2134b80";
}
// XP2 pending 0x213ca30
void GameCore::AI::HomelandUnit::SetID(uint id) {
    /* XP2 assembly
    0x213ca30: mov    DWORD PTR [rdi],esi
    0x213ca32: ret
    */
    throw "TODO: reconstruct 0x213ca30";
}
// XP2 pending 0x213d0f0
int GameCore::AI::HomelandUnit::GetID() const {
    /* XP2 assembly
    0x213d0f0: mov    eax,DWORD PTR [rdi]
    0x213d0f2: ret
    */
    throw "TODO: reconstruct 0x213d0f0";
}
// XP2 pending 0x213ca40
void GameCore::AI::HomelandUnit::SetMarkComplete(bool mark) {
    /* XP2 assembly
    0x213ca40: mov    BYTE PTR [rdi+0x8],sil
    0x213ca44: ret
    */
    throw "TODO: reconstruct 0x213ca40";
}
// XP2 pending 0x213d110
bool GameCore::AI::HomelandUnit::MarkComplete() const {
    /* XP2 assembly
    0x213d110: mov    al,BYTE PTR [rdi+0x8]
    0x213d113: ret
    */
    throw "TODO: reconstruct 0x213d110";
}
// XP2 pending 0x213cd00
void GameCore::AI::HomelandUnit::SetUnitCommand(const GameCore::Unit::Commands::Request & request) {
    /* XP2 assembly
    0x213cd00: add    rdi,0x10
    0x213cd04: jmp    1f42930 <GameCore::Unit::Commands::Request::operator=(GameCore::Unit::Commands::Request const&)@plt>
    */
    throw "TODO: reconstruct 0x213cd00";
}
// XP2 pending 0x213d1b0
const GameCore::Unit::Commands::Request & GameCore::AI::HomelandUnit::GetUnitCommand() const {
    /* XP2 assembly
    0x213d1b0: lea    rax,[rdi+0x10]
    0x213d1b4: ret
    */
    throw "TODO: reconstruct 0x213d1b0";
}
// XP2 pending 0x213ca50
void GameCore::AI::HomelandUnit::SetUnitOrder(const GameCore::Unit::Operations::Request & request) {
    /* XP2 assembly
    0x213ca50: add    rdi,0x30
    0x213ca54: jmp    1f06750 <GameCore::Unit::Operations::Request::operator=(GameCore::Unit::Operations::Request const&)@plt>
    */
    throw "TODO: reconstruct 0x213ca50";
}
// XP2 pending 0x213d100
const GameCore::Unit::Operations::Request & GameCore::AI::HomelandUnit::GetUnitOrder() const {
    /* XP2 assembly
    0x213d100: lea    rax,[rdi+0x30]
    0x213d104: ret
    */
    throw "TODO: reconstruct 0x213d100";
}
#endif // XP2 scaffold
