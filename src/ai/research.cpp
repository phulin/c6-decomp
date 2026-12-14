
#if 0 // XP2 scaffold
// GameCore::AI::Research
// XP2 pending 0x2184a60
GameCore::AI::Research::Research() {
    /* XP2 assembly
    0x2184a60: push   rbp
    0x2184a61: push   r15
    0x2184a63: push   r14
    0x2184a65: push   r13
    0x2184a67: push   r12
    0x2184a69: push   rbx
    0x2184a6a: sub    rsp,0x98
    0x2184a71: mov    rbx,rdi
    0x2184a74: lea    rsi,[rip+0xca9e61]        # 2e2e8dc <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x11c>
    0x2184a7b: lea    rdi,[rsp+0x18]
    0x2184a80: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2184a85: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x2184a8a: lea    rdx,[rsp+0x18]
    0x2184a8f: mov    rdi,rbx
    0x2184a92: mov    rsi,rbx
    0x2184a95: mov    rcx,rax
    0x2184a98: call   1e94460 <FAutoArchiveClassContainer<GameCore::AI::Research>::FAutoArchiveClassContainer(GameCore::AI::Research&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x2184a9d: lea    rdi,[rsp+0x18]
    0x2184aa2: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184aa7: mov    BYTE PTR [rbx+0x98],0x0
    0x2184aae: lea    rsi,[rip+0xc77e07]        # 2dfc8bc <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0xec>
    0x2184ab5: lea    rdi,[rsp+0x18]
    0x2184aba: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2184abf: lea    r14,[rbx+0xa8]
    0x2184ac6: mov    DWORD PTR [rsp+0x14],0x3
    0x2184ace: lea    rsi,[rsp+0x18]
    0x2184ad3: lea    rcx,[rsp+0x14]
    0x2184ad8: xor    r8d,r8d
    0x2184adb: mov    rdi,r14
    0x2184ade: mov    rdx,rbx
    0x2184ae1: call   1fabe70 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Research>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::AI::Control::ControlPriority&&, bool)@plt>
    0x2184ae6: lea    rdi,[rsp+0x18]
    0x2184aeb: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184af0: lea    r15,[rbx+0xc0]
    0x2184af7: mov    rdi,r15
    0x2184afa: mov    QWORD PTR [rsp+0x90],r14
    0x2184b02: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2184b07: lea    r12,[rbx+0xd0]
    0x2184b0e: mov    rdi,r12
    0x2184b11: mov    QWORD PTR [rsp+0x88],r15
    0x2184b19: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2184b1e: lea    rbp,[rbx+0xe0]
    0x2184b25: mov    rdi,rbp
    0x2184b28: mov    QWORD PTR [rsp+0x80],r12
    0x2184b30: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2184b35: lea    r13,[rbx+0xf0]
    0x2184b3c: mov    rdi,r13
    0x2184b3f: mov    QWORD PTR [rsp+0x78],rbp
    0x2184b44: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2184b49: lea    rdi,[rbx+0x100]
    0x2184b50: mov    QWORD PTR [rsp+0x68],rdi
    0x2184b55: mov    QWORD PTR [rsp+0x70],r13
    0x2184b5a: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2184b5f: lea    rdi,[rbx+0x110]
    0x2184b66: mov    QWORD PTR [rsp+0x60],rdi
    0x2184b6b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2184b70: lea    rdi,[rbx+0x120]
    0x2184b77: mov    QWORD PTR [rsp+0x58],rdi
    0x2184b7c: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2184b81: lea    rsi,[rip+0xc77d3f]        # 2dfc8c7 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0xf7>
    0x2184b88: lea    rdi,[rsp+0x18]
    0x2184b8d: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2184b92: lea    rdi,[rbx+0x130]
    0x2184b99: mov    BYTE PTR [rsp+0x14],0x0
    0x2184b9e: lea    rsi,[rsp+0x18]
    0x2184ba3: lea    rcx,[rsp+0x14]
    0x2184ba8: xor    r8d,r8d
    0x2184bab: mov    QWORD PTR [rsp+0x50],rdi
    0x2184bb0: mov    rdx,rbx
    0x2184bb3: call   1ea6480 <FAutoVariable<bool, GameCore::AI::Research>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x2184bb8: lea    rdi,[rsp+0x18]
    0x2184bbd: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184bc2: lea    rdi,[rbx+0x148]
    0x2184bc9: mov    QWORD PTR [rsp+0x48],rdi
    0x2184bce: call   1e78ff0 <GameCore::AI::TechAnalyzer::TechAnalyzer()@plt>
    0x2184bd3: lea    rsi,[rip+0xc77ccf]        # 2dfc8a9 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0xd9>
    0x2184bda: lea    rdi,[rsp+0x18]
    0x2184bdf: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2184be4: lea    rdi,[rbx+0x180]
    0x2184beb: lea    rsi,[rsp+0x18]
    0x2184bf0: mov    QWORD PTR [rsp+0x40],rdi
    0x2184bf5: mov    rdx,rbx
    0x2184bf8: call   1e88b70 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2184bfd: lea    rdi,[rsp+0x18]
    0x2184c02: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184c07: lea    rsi,[rip+0xc7ce02]        # 2e01a10 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x1e0>
    0x2184c0e: lea    rdi,[rsp+0x18]
    0x2184c13: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2184c18: lea    rdi,[rbx+0x1a8]
    0x2184c1f: lea    rsi,[rsp+0x18]
    0x2184c24: mov    QWORD PTR [rsp+0x38],rdi
    0x2184c29: mov    rdx,rbx
    0x2184c2c: call   1e05650 <FAutoVariable<GameCore::AI::BoostManager, GameCore::AI::Research>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2184c31: lea    rdi,[rsp+0x18]
    0x2184c36: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184c3b: lea    rsi,[rip+0xca9ca7]        # 2e2e8e9 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x129>
    0x2184c42: lea    rdi,[rsp+0x18]
    0x2184c47: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2184c4c: lea    r12,[rbx+0x1f8]
    0x2184c53: lea    rsi,[rsp+0x18]
    0x2184c58: mov    rdi,r12
    0x2184c5b: mov    rdx,rbx
    0x2184c5e: call   1e040b0 <FAutoVariable<Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2184c63: lea    rdi,[rsp+0x18]
    0x2184c68: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184c6d: lea    rsi,[rip+0xca9c84]        # 2e2e8f8 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x138>
    0x2184c74: lea    rdi,[rsp+0x18]
    0x2184c79: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2184c7e: lea    r13,[rbx+0x220]
    0x2184c85: lea    rsi,[rsp+0x18]
    0x2184c8a: mov    rdi,r13
    0x2184c8d: mov    rdx,rbx
    0x2184c90: call   1fad510 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2184c95: lea    rdi,[rsp+0x18]
    0x2184c9a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184c9f: lea    rsi,[rip+0xca9c68]        # 2e2e90e <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x14e>
    0x2184ca6: lea    rdi,[rsp+0x18]
    0x2184cab: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2184cb0: lea    rbp,[rbx+0x248]
    0x2184cb7: mov    DWORD PTR [rsp+0x14],0xffffffff
    0x2184cbf: lea    rsi,[rsp+0x18]
    0x2184cc4: lea    rcx,[rsp+0x14]
    0x2184cc9: xor    r8d,r8d
    0x2184ccc: mov    rdi,rbp
    0x2184ccf: mov    rdx,rbx
    0x2184cd2: call   1ef1250 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Research>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::TechTypes&&, bool)@plt>
    0x2184cd7: lea    rdi,[rsp+0x18]
    0x2184cdc: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184ce1: lea    rsi,[rip+0xca9c37]        # 2e2e91f <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x15f>
    0x2184ce8: lea    rdi,[rsp+0x18]
    0x2184ced: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2184cf2: lea    r14,[rbx+0x260]
    0x2184cf9: lea    rsi,[rsp+0x18]
    0x2184cfe: mov    rdi,r14
    0x2184d01: mov    rdx,rbx
    0x2184d04: call   1e34aa0 <FAutoVariable<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>, GameCore::AI::Research>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2184d09: lea    rdi,[rsp+0x18]
    0x2184d0e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184d13: lea    rsi,[rip+0xca9c14]        # 2e2e92e <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x16e>
    0x2184d1a: lea    rdi,[rsp+0x18]
    0x2184d1f: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2184d24: lea    r15,[rbx+0x290]
    0x2184d2b: lea    rsi,[rsp+0x18]
    0x2184d30: mov    rdi,r15
    0x2184d33: mov    rdx,rbx
    0x2184d36: call   1f4a450 <FAutoVariable<int, GameCore::AI::Research>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2184d3b: lea    rdi,[rsp+0x18]
    0x2184d40: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184d45: lea    rdi,[rbx+0x2a8]
    0x2184d4c: call   1ed41f0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2184d51: mov    QWORD PTR [rbx+0xa0],0x0
    0x2184d5c: add    rsp,0x98
    0x2184d63: pop    rbx
    0x2184d64: pop    r12
    0x2184d66: pop    r13
    0x2184d68: pop    r14
    0x2184d6a: pop    r15
    0x2184d6c: pop    rbp
    0x2184d6d: ret
    0x2184d6e: mov    QWORD PTR [rsp+0x8],rax
    0x2184d73: mov    rdi,r15
    0x2184d76: call   1ef6840 <FAutoVariable<int, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x2184d7b: jmp    2184d93
    0x2184d7d: mov    QWORD PTR [rsp+0x8],rax
    0x2184d82: lea    rdi,[rsp+0x18]
    0x2184d87: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184d8c: jmp    2184d93
    0x2184d8e: mov    QWORD PTR [rsp+0x8],rax
    0x2184d93: mov    rdi,r14
    0x2184d96: call   1e2d240 <FAutoVariable<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x2184d9b: jmp    2184db3
    0x2184d9d: mov    QWORD PTR [rsp+0x8],rax
    0x2184da2: lea    rdi,[rsp+0x18]
    0x2184da7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184dac: jmp    2184db3
    0x2184dae: mov    QWORD PTR [rsp+0x8],rax
    0x2184db3: mov    rdi,rbp
    0x2184db6: call   1f383e0 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x2184dbb: mov    rdi,r13
    0x2184dbe: call   1ea7920 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x2184dc3: mov    rdi,r12
    0x2184dc6: call   1e67a00 <FAutoVariable<Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x2184dcb: mov    rdi,QWORD PTR [rsp+0x38]
    0x2184dd0: call   1e063b0 <FAutoVariable<GameCore::AI::BoostManager, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x2184dd5: mov    rdi,QWORD PTR [rsp+0x40]
    0x2184dda: call   1f42e40 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x2184ddf: mov    rdi,QWORD PTR [rsp+0x48]
    0x2184de4: call   1e147b0 <Platform::Job::~Job()@plt>
    0x2184de9: mov    rdi,QWORD PTR [rsp+0x50]
    0x2184dee: call   1f7f2b0 <FAutoVariable<bool, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x2184df3: mov    rdi,QWORD PTR [rsp+0x58]
    0x2184df8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2184dfd: mov    rdi,QWORD PTR [rsp+0x60]
    0x2184e02: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2184e07: mov    rdi,QWORD PTR [rsp+0x68]
    0x2184e0c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2184e11: mov    rdi,QWORD PTR [rsp+0x70]
    0x2184e16: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2184e1b: mov    rdi,QWORD PTR [rsp+0x78]
    0x2184e20: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2184e25: mov    rdi,QWORD PTR [rsp+0x80]
    0x2184e2d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2184e32: mov    rdi,QWORD PTR [rsp+0x88]
    0x2184e3a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2184e3f: mov    rdi,QWORD PTR [rsp+0x90]
    0x2184e47: call   1e079e0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x2184e4c: mov    rdi,rbx
    0x2184e4f: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2184e54: mov    rdi,QWORD PTR [rsp+0x8]
    0x2184e59: call   1f76d40 <_Unwind_Resume@plt>
    0x2184e5e: mov    QWORD PTR [rsp+0x8],rax
    0x2184e63: lea    rdi,[rsp+0x18]
    0x2184e68: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184e6d: jmp    2184dbb
    0x2184e72: mov    QWORD PTR [rsp+0x8],rax
    0x2184e77: jmp    2184dbb
    0x2184e7c: mov    QWORD PTR [rsp+0x8],rax
    0x2184e81: lea    rdi,[rsp+0x18]
    0x2184e86: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184e8b: jmp    2184dc3
    0x2184e90: mov    QWORD PTR [rsp+0x8],rax
    0x2184e95: jmp    2184dc3
    0x2184e9a: mov    QWORD PTR [rsp+0x8],rax
    0x2184e9f: lea    rdi,[rsp+0x18]
    0x2184ea4: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184ea9: jmp    2184dcb
    0x2184eae: mov    QWORD PTR [rsp+0x8],rax
    0x2184eb3: jmp    2184dcb
    0x2184eb8: mov    QWORD PTR [rsp+0x8],rax
    0x2184ebd: lea    rdi,[rsp+0x18]
    0x2184ec2: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184ec7: jmp    2184dd5
    0x2184ecc: mov    QWORD PTR [rsp+0x8],rax
    0x2184ed1: jmp    2184dd5
    0x2184ed6: mov    QWORD PTR [rsp+0x8],rax
    0x2184edb: lea    rdi,[rsp+0x18]
    0x2184ee0: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184ee5: jmp    2184ddf
    0x2184eea: mov    QWORD PTR [rsp+0x8],rax
    0x2184eef: jmp    2184ddf
    0x2184ef4: mov    QWORD PTR [rsp+0x8],rax
    0x2184ef9: jmp    2184de9
    0x2184efe: mov    QWORD PTR [rsp+0x8],rax
    0x2184f03: lea    rdi,[rsp+0x18]
    0x2184f08: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184f0d: jmp    2184df3
    0x2184f12: mov    QWORD PTR [rsp+0x8],rax
    0x2184f17: jmp    2184df3
    0x2184f1c: mov    QWORD PTR [rsp+0x8],rax
    0x2184f21: jmp    2184dfd
    0x2184f26: mov    QWORD PTR [rsp+0x8],rax
    0x2184f2b: jmp    2184e07
    0x2184f30: mov    QWORD PTR [rsp+0x8],rax
    0x2184f35: jmp    2184e11
    0x2184f3a: mov    QWORD PTR [rsp+0x8],rax
    0x2184f3f: jmp    2184e1b
    0x2184f44: mov    QWORD PTR [rsp+0x8],rax
    0x2184f49: jmp    2184e25
    0x2184f4e: mov    QWORD PTR [rsp+0x8],rax
    0x2184f53: jmp    2184e32
    0x2184f58: mov    QWORD PTR [rsp+0x8],rax
    0x2184f5d: jmp    2184e3f
    0x2184f62: mov    QWORD PTR [rsp+0x8],rax
    0x2184f67: lea    rdi,[rsp+0x18]
    0x2184f6c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184f71: jmp    2184e4c
    0x2184f76: mov    QWORD PTR [rsp+0x8],rax
    0x2184f7b: jmp    2184e4c
    0x2184f80: mov    QWORD PTR [rsp+0x8],rax
    0x2184f85: lea    rdi,[rsp+0x18]
    0x2184f8a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2184f8f: mov    rdi,QWORD PTR [rsp+0x8]
    0x2184f94: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2184a60";
}
// XP2 pending 0x2184fa0
GameCore::AI::Research::~Research() {
    /* XP2 assembly
    0x2184fa0: push   rbx
    0x2184fa1: mov    rbx,rdi
    0x2184fa4: lea    rdi,[rbx+0x2a8]
    0x2184fab: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2184fb0: lea    rdi,[rbx+0x290]
    0x2184fb7: call   1ef6840 <FAutoVariable<int, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x2184fbc: lea    rdi,[rbx+0x260]
    0x2184fc3: call   1e2d240 <FAutoVariable<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x2184fc8: lea    rdi,[rbx+0x248]
    0x2184fcf: call   1f383e0 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x2184fd4: lea    rdi,[rbx+0x220]
    0x2184fdb: call   1ea7920 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x2184fe0: lea    rdi,[rbx+0x1f8]
    0x2184fe7: call   1e67a00 <FAutoVariable<Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x2184fec: lea    rdi,[rbx+0x1a8]
    0x2184ff3: call   1e063b0 <FAutoVariable<GameCore::AI::BoostManager, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x2184ff8: lea    rdi,[rbx+0x180]
    0x2184fff: call   1f42e40 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x2185004: lea    rdi,[rbx+0x148]
    0x218500b: call   1e147b0 <Platform::Job::~Job()@plt>
    0x2185010: lea    rdi,[rbx+0x130]
    0x2185017: call   1f7f2b0 <FAutoVariable<bool, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x218501c: lea    rdi,[rbx+0x120]
    0x2185023: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2185028: lea    rdi,[rbx+0x110]
    0x218502f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2185034: lea    rdi,[rbx+0x100]
    0x218503b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2185040: lea    rdi,[rbx+0xf0]
    0x2185047: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x218504c: lea    rdi,[rbx+0xe0]
    0x2185053: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2185058: lea    rdi,[rbx+0xd0]
    0x218505f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2185064: lea    rdi,[rbx+0xc0]
    0x218506b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2185070: lea    rdi,[rbx+0xa8]
    0x2185077: call   1e079e0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Research>::~FAutoVariable()@plt>
    0x218507c: mov    rdi,rbx
    0x218507f: pop    rbx
    0x2185080: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    throw "TODO: reconstruct 0x2184fa0";
}
// XP2 pending 0x2185090
bool GameCore::AI::Research::Initialize(GameCore::Player::Instance * pPlayer) {
    /* XP2 assembly
    0x2185090: push   rbx
    0x2185091: sub    rsp,0x10
    0x2185095: mov    rbx,rdi
    0x2185098: cmp    BYTE PTR [rbx+0x98],0x0
    0x218509f: jne    21850f8
    0x21850a1: mov    QWORD PTR [rbx+0xa0],rsi
    0x21850a8: mov    rdi,rbx
    0x21850ab: call   1f38750 <GameCore::AI::Research::InitArchive()@plt>
    0x21850b0: mov    rsi,QWORD PTR [rbx+0xa0]
    0x21850b7: mov    rdi,rbx
    0x21850ba: call   1e3b9b0 <GameCore::AI::Research::InitializeLists(GameCore::Player::Instance const*)@plt>
    0x21850bf: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x21850c7: lea    rdi,[rbx+0x248]
    0x21850ce: lea    rsi,[rsp+0xc]
    0x21850d3: call   1e651b0 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Research>::operator=(GameCore::TechTypes&&)@plt>
    0x21850d8: mov    DWORD PTR [rsp+0x8],0x0
    0x21850e0: lea    rdi,[rbx+0x290]
    0x21850e7: lea    rsi,[rsp+0x8]
    0x21850ec: call   1eef510 <FAutoVariable<int, GameCore::AI::Research>::operator=(int&&)@plt>
    0x21850f1: mov    BYTE PTR [rbx+0x98],0x1
    0x21850f8: mov    al,0x1
    0x21850fa: add    rsp,0x10
    0x21850fe: pop    rbx
    0x21850ff: ret
    */
    throw "TODO: reconstruct 0x2185090";
}
// XP2 pending 0x21871b0
void GameCore::AI::Research::InitializePostLoad() {
    /* XP2 assembly
    0x21871b0: push   r14
    0x21871b2: push   rbx
    0x21871b3: push   rax
    0x21871b4: add    rdi,0x180
    0x21871bb: call   1f906d0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x21871c0: mov    r14,rax
    0x21871c3: mov    rdi,r14
    0x21871c6: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21871cb: mov    rbx,rax
    0x21871ce: mov    rdi,r14
    0x21871d1: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21871d6: mov    r14,rax
    0x21871d9: cmp    rbx,r14
    0x21871dc: je     21871f1
    0x21871de: xchg   ax,ax
    0x21871e0: mov    rdi,rbx
    0x21871e3: call   1e08150 <GameCore::AI::Control::Handle::InitializePostLoad()@plt>
    0x21871e8: add    rbx,0x10
    0x21871ec: cmp    r14,rbx
    0x21871ef: jne    21871e0
    0x21871f1: add    rsp,0x8
    0x21871f5: pop    rbx
    0x21871f6: pop    r14
    0x21871f8: ret
    */
    throw "TODO: reconstruct 0x21871b0";
}
// XP2 pending 0x2187200
void GameCore::AI::Research::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    /* XP2 assembly
    0x2187200: push   rbp
    0x2187201: push   r15
    0x2187203: push   r14
    0x2187205: push   rbx
    0x2187206: push   rax
    0x2187207: mov    r14d,esi
    0x218720a: mov    rbx,rdi
    0x218720d: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2187212: mov    rdi,rax
    0x2187215: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x218721a: mov    rdi,rax
    0x218721d: call   1e43dd0 <GameCore::AI::GlobalAi::GetTechsHandler()@plt>
    0x2187222: mov    r15,rax
    0x2187225: lea    rdi,[rbx+0x260]
    0x218722c: call   1e22b10 <FAutoVariable<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>, GameCore::AI::Research>::edit()@plt>
    0x2187231: mov    rdi,rax
    0x2187234: call   1f76a40 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>::edit()@plt>
    0x2187239: mov    rbp,rax
    0x218723c: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2187243: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x2187248: mov    rdi,r15
    0x218724b: mov    rsi,rbp
    0x218724e: mov    edx,r14d
    0x2187251: mov    ecx,eax
    0x2187253: call   1ea06f0 <GameCore::AI::Lists::Handler<bool>::ExecuteAgendaQuery(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::AgendaTypes, GameCore::HandicapTypes)@plt>
    0x2187258: add    rbx,0x1a8
    0x218725f: mov    rdi,rbx
    0x2187262: call   1fa30e0 <FAutoVariable<GameCore::AI::BoostManager, GameCore::AI::Research>::edit()@plt>
    0x2187267: mov    rdi,rax
    0x218726a: mov    esi,r14d
    0x218726d: add    rsp,0x8
    0x2187271: pop    rbx
    0x2187272: pop    r14
    0x2187274: pop    r15
    0x2187276: pop    rbp
    0x2187277: jmp    1f53310 <GameCore::AI::BoostManager::AddPlayerAgenda(GameCore::AgendaTypes)@plt>
    */
    throw "TODO: reconstruct 0x2187200";
}
// XP2 pending 0x2185920
bool GameCore::AI::Research::IsInitialized() const {
    /* XP2 assembly
    0x2185920: mov    al,BYTE PTR [rdi+0x98]
    0x2185926: ret
    */
    throw "TODO: reconstruct 0x2185920";
}
// XP2 pending 0x2185930
void GameCore::AI::Research::Uninitialize() {
    /* XP2 assembly
    0x2185930: push   rbx
    0x2185931: mov    rbx,rdi
    0x2185934: cmp    BYTE PTR [rbx+0x98],0x0
    0x218593b: je     2185a5f
    0x2185941: mov    BYTE PTR [rbx+0x98],0x0
    0x2185948: mov    esi,0xffffffff
    0x218594d: mov    rdi,rbx
    0x2185950: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x2185955: lea    rdi,[rbx+0x180]
    0x218595c: call   1f906d0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2185961: mov    rdi,rax
    0x2185964: call   1f6e790 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2185969: lea    rdi,[rbx+0x1a8]
    0x2185970: call   1fa30e0 <FAutoVariable<GameCore::AI::BoostManager, GameCore::AI::Research>::edit()@plt>
    0x2185975: mov    rdi,rax
    0x2185978: call   1f8eea0 <GameCore::AI::BoostManager::Uninitialize()@plt>
    0x218597d: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2185984: test   rdi,rdi
    0x2185987: je     2185a5f
    0x218598d: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2185992: lea    rdi,[rax+0x18]
    0x2185996: lea    rsi,[rbx+0xc0]
    0x218599d: call   1e51df0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x21859a2: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21859a9: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21859ae: lea    rdi,[rax+0x1f8]
    0x21859b5: lea    rsi,[rbx+0xd0]
    0x21859bc: call   1e2fe60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x21859c1: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21859c8: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21859cd: lea    rdi,[rax+0x228]
    0x21859d4: lea    rsi,[rbx+0xe0]
    0x21859db: call   1f10db0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x21859e0: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21859e7: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21859ec: lea    rdi,[rax+0x1e0]
    0x21859f3: lea    rsi,[rbx+0xf0]
    0x21859fa: call   1e51620 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x21859ff: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2185a06: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2185a0b: lea    rdi,[rax+0x258]
    0x2185a12: lea    rsi,[rbx+0x100]
    0x2185a19: call   1f5abb0 <GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x2185a1e: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2185a25: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2185a2a: lea    rdi,[rax+0x270]
    0x2185a31: lea    rsi,[rbx+0x110]
    0x2185a38: call   1e5c5c0 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle&), GameCore::Message::CollectorOr<bool> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x2185a3d: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2185a44: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2185a49: lea    rdi,[rax+0x168]
    0x2185a50: add    rbx,0x120
    0x2185a57: mov    rsi,rbx
    0x2185a5a: call   1e8e080 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x2185a5f: pop    rbx
    0x2185a60: ret
    */
    throw "TODO: reconstruct 0x2185930";
}
// XP2 pending 0x2186b40
GameCore::PlayerTypes GameCore::AI::Research::GetOwner() const {
    /* XP2 assembly
    0x2186b40: mov    rdi,QWORD PTR [rdi+0xa0]
    0x2186b47: jmp    1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    */
    throw "TODO: reconstruct 0x2186b40";
}
// XP2 pending 0x2186b50
void GameCore::AI::Research::OnResearchCompleted(GameCore::TechTypes completedTech) {
    /* XP2 assembly
    0x2186b50: push   rbp
    0x2186b51: push   r15
    0x2186b53: push   r14
    0x2186b55: push   r13
    0x2186b57: push   r12
    0x2186b59: push   rbx
    0x2186b5a: push   rax
    0x2186b5b: mov    r14d,esi
    0x2186b5e: mov    r15,rdi
    0x2186b61: mov    DWORD PTR [rsp+0x4],0x0
    0x2186b69: lea    rdi,[r15+0x290]
    0x2186b70: lea    rsi,[rsp+0x4]
    0x2186b75: call   1eef510 <FAutoVariable<int, GameCore::AI::Research>::operator=(int&&)@plt>
    0x2186b7a: lea    rdi,[r15+0x1f8]
    0x2186b81: call   1e5c5f0 <FAutoVariable<Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2186b86: mov    rbp,rax
    0x2186b89: mov    rdi,rbp
    0x2186b8c: call   1ef55c0 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2186b91: mov    rbx,rax
    0x2186b94: mov    rdi,rbp
    0x2186b97: call   1f24b90 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2186b9c: mov    r12,rax
    0x2186b9f: cmp    rbx,r12
    0x2186ba2: je     2186be9
    0x2186ba4: lea    r13,[r15+0x208]
    0x2186bab: lea    rbp,[r15+0x270]
    0x2186bb2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2186bc0: mov    rdi,rbx
    0x2186bc3: call   1f1bdb0 <GameCore::AI::TechTreeAnalysis::GoalTech() const@plt>
    0x2186bc8: mov    rdi,rbp
    0x2186bcb: mov    esi,eax
    0x2186bcd: call   1f1c9e0 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>::operator[](int) const@plt>
    0x2186bd2: movzx  edx,BYTE PTR [rax]
    0x2186bd5: mov    rdi,rbx
    0x2186bd8: mov    rsi,r13
    0x2186bdb: call   1f1c210 <GameCore::AI::TechTreeAnalysis::CalculateFullValue(Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> > const&, bool)@plt>
    0x2186be0: add    rbx,0x50
    0x2186be4: cmp    r12,rbx
    0x2186be7: jne    2186bc0
    0x2186be9: mov    rdi,QWORD PTR [r15+0xa0]
    0x2186bf0: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x2186bf5: lea    rdi,[r15+0x180]
    0x2186bfc: call   1f906d0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2186c01: mov    rbx,rax
    0x2186c04: mov    rdi,rbx
    0x2186c07: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2186c0c: mov    rbp,rax
    0x2186c0f: mov    rdi,rbx
    0x2186c12: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2186c17: mov    rbx,rax
    0x2186c1a: cmp    rbp,rbx
    0x2186c1d: je     2186cb5
    0x2186c23: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2186c30: mov    rdi,rbp
    0x2186c33: call   1ee2d60 <GameCore::AI::Control::Handle::get()@plt>
    0x2186c38: test   rax,rax
    0x2186c3b: je     2186ca0
    0x2186c3d: mov    rdi,rbp
    0x2186c40: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x2186c45: mov    rdi,rax
    0x2186c48: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x2186c4d: cmp    eax,0x5
    0x2186c50: je     2186c67
    0x2186c52: mov    rdi,rbp
    0x2186c55: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x2186c5a: mov    rdi,rax
    0x2186c5d: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x2186c62: cmp    eax,0x3
    0x2186c65: jne    2186ca0
    0x2186c67: mov    rdi,rbp
    0x2186c6a: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x2186c6f: mov    rcx,QWORD PTR [rax]
    0x2186c72: mov    rdi,rax
    0x2186c75: mov    rsi,r15
    0x2186c78: call   QWORD PTR [rcx+0x70]
    0x2186c7b: mov    rdi,rbp
    0x2186c7e: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x2186c83: mov    rcx,QWORD PTR [rax]
    0x2186c86: mov    rdi,rax
    0x2186c89: mov    rsi,r15
    0x2186c8c: call   QWORD PTR [rcx+0x40]
    0x2186c8f: jmp    2186ca8
    0x2186c91: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2186ca0: mov    rdi,rbp
    0x2186ca3: call   1ef7d80 <GameCore::AI::Control::Handle::Release()@plt>
    0x2186ca8: add    rbp,0x10
    0x2186cac: cmp    rbx,rbp
    0x2186caf: jne    2186c30
    0x2186cb5: call   1ef02a0 <GameCore::Definitions::GetRoute_XP2Definitions()@plt>
    0x2186cba: mov    rbp,rax
    0x2186cbd: mov    rdi,rbp
    0x2186cc0: call   1eb68f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::begin() const@plt>
    0x2186cc5: mov    rbx,rax
    0x2186cc8: mov    rdi,rbp
    0x2186ccb: call   1eec8c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::end() const@plt>
    0x2186cd0: mov    r12,rax
    0x2186cd3: cmp    rbx,r12
    0x2186cd6: je     2186d49
    0x2186cd8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2186ce0: mov    rbp,QWORD PTR [rbx]
    0x2186ce3: test   rbp,rbp
    0x2186ce6: je     2186d40
    0x2186ce8: mov    rdi,rbp
    0x2186ceb: call   1f32200 <GameCore::Definition::Route_XP2::GetPrereqTechReference() const@plt>
    0x2186cf0: test   rax,rax
    0x2186cf3: je     2186d40
    0x2186cf5: mov    rdi,rbp
    0x2186cf8: call   1f228c0 <GameCore::Definition::Route_XP2::GetCollectionIndex() const@plt>
    0x2186cfd: mov    r13d,eax
    0x2186d00: mov    rdi,rbp
    0x2186d03: call   1f32200 <GameCore::Definition::Route_XP2::GetPrereqTechReference() const@plt>
    0x2186d08: mov    rdi,rax
    0x2186d0b: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x2186d10: cmp    eax,r14d
    0x2186d13: jne    2186d40
    0x2186d15: cmp    r13d,0xffffffff
    0x2186d19: je     2186d40
    0x2186d1b: cmp    eax,0xffffffff
    0x2186d1e: je     2186d40
    0x2186d20: mov    rdi,QWORD PTR [r15+0xa0]
    0x2186d27: call   1f3b350 <GameCore::Player::Instance::GetEconomicAI()@plt>
    0x2186d2c: mov    rdi,rax
    0x2186d2f: mov    esi,r13d
    0x2186d32: call   1f3db60 <GameCore::AI::Economic::UnlockNewTradeRoute(GameCore::RouteTypes)@plt>
    0x2186d37: nop    WORD PTR [rax+rax*1+0x0]
    0x2186d40: add    rbx,0x8
    0x2186d44: cmp    r12,rbx
    0x2186d47: jne    2186ce0
    0x2186d49: mov    rdi,r15
    0x2186d4c: mov    esi,r14d
    0x2186d4f: call   1e6cad0 <GameCore::AI::Research::QueueNextTech(GameCore::TechTypes)@plt>
    0x2186d54: add    rsp,0x8
    0x2186d58: pop    rbx
    0x2186d59: pop    r12
    0x2186d5b: pop    r13
    0x2186d5d: pop    r14
    0x2186d5f: pop    r15
    0x2186d61: pop    rbp
    0x2186d62: ret
    */
    throw "TODO: reconstruct 0x2186b50";
}
// XP2 pending 0x2186d70
GameCore::TechTypes GameCore::AI::Research::GetCurrentResearch() const {
    /* XP2 assembly
    0x2186d70: push   rax
    0x2186d71: mov    rdi,QWORD PTR [rdi+0xa0]
    0x2186d78: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2186d7d: mov    rdi,rax
    0x2186d80: pop    rax
    0x2186d81: jmp    1fb9360 <GameCore::Player::Techs::GetResearchingTech() const@plt>
    */
    throw "TODO: reconstruct 0x2186d70";
}
// XP2 pending 0x2186d90
void GameCore::AI::Research::SetResearchTarget(GameCore::TechTypes tech) {
    /* XP2 assembly
    0x2186d90: push   rax
    0x2186d91: mov    DWORD PTR [rsp+0x4],esi
    0x2186d95: add    rdi,0x248
    0x2186d9c: lea    rsi,[rsp+0x4]
    0x2186da1: call   1e46990 <void CopyAssignment<GameCore::TechTypes, FAutoVariable<GameCore::TechTypes, GameCore::AI::Research> >(FAutoVariable<GameCore::TechTypes, GameCore::AI::Research>&, GameCore::TechTypes const&)@plt>
    0x2186da6: pop    rax
    0x2186da7: ret
    */
    throw "TODO: reconstruct 0x2186d90";
}
// XP2 pending 0x2186db0
bool GameCore::AI::Research::HasTech(GameCore::TechTypes tech) const {
    /* XP2 assembly
    0x2186db0: push   rbx
    0x2186db1: mov    ebx,esi
    0x2186db3: mov    rdi,QWORD PTR [rdi+0xa0]
    0x2186dba: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2186dbf: mov    rdi,rax
    0x2186dc2: mov    esi,ebx
    0x2186dc4: pop    rbx
    0x2186dc5: jmp    1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2186db0";
}
// XP2 pending 0x2186dd0
GameCore::TechTypes GameCore::AI::Research::GetBestResearchAgreementTech(GameCore::PlayerTypes partner) const {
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
    throw "TODO: reconstruct 0x2186dd0";
}
// XP2 pending 0x2186f60
int GameCore::AI::Research::EstimatedTurnsToResearch(GameCore::TechTypes tech) const {
    /* XP2 assembly
    0x2186f60: push   rbp
    0x2186f61: push   r15
    0x2186f63: push   r14
    0x2186f65: push   rbx
    0x2186f66: push   rax
    0x2186f67: mov    r14,rdi
    0x2186f6a: xor    ebp,ebp
    0x2186f6c: cmp    esi,0xffffffff
    0x2186f6f: je     2186fec
    0x2186f71: lea    rdi,[r14+0x208]
    0x2186f78: movsxd rsi,esi
    0x2186f7b: call   1efe0a0 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2186f80: mov    rbx,rax
    0x2186f83: mov    rdi,rbx
    0x2186f86: call   1e98b20 <GameCore::AI::TechTreeAnalysis::HasTech() const@plt>
    0x2186f8b: test   al,al
    0x2186f8d: jne    2186fec
    0x2186f8f: mov    rdi,rbx
    0x2186f92: call   1e01590 <GameCore::AI::TechTreeAnalysis::GetNumTurns() const@plt>
    0x2186f97: test   eax,eax
    0x2186f99: jle    2186fa7
    0x2186f9b: mov    rdi,rbx
    0x2186f9e: call   1e01590 <GameCore::AI::TechTreeAnalysis::GetNumTurns() const@plt>
    0x2186fa3: mov    ebp,eax
    0x2186fa5: jmp    2186fac
    0x2186fa7: mov    ebp,0x1f4
    0x2186fac: mov    rdi,QWORD PTR [r14+0xa0]
    0x2186fb3: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2186fb8: mov    rdi,rax
    0x2186fbb: call   1fb9360 <GameCore::Player::Techs::GetResearchingTech() const@plt>
    0x2186fc0: mov    r15d,eax
    0x2186fc3: cmp    ebp,0x1f3
    0x2186fc9: jg     2186fec
    0x2186fcb: mov    rdi,rbx
    0x2186fce: call   1e65bc0 <GameCore::AI::TechTreeAnalysis::NextTech() const@plt>
    0x2186fd3: cmp    eax,r15d
    0x2186fd6: je     2186fec
    0x2186fd8: mov    rdi,rbx
    0x2186fdb: call   1f1bdb0 <GameCore::AI::TechTreeAnalysis::GoalTech() const@plt>
    0x2186fe0: cmp    eax,r15d
    0x2186fe3: je     2186fec
    0x2186fe5: add    ebp,DWORD PTR [r14+0x2a0]
    0x2186fec: mov    eax,ebp
    0x2186fee: add    rsp,0x8
    0x2186ff2: pop    rbx
    0x2186ff3: pop    r14
    0x2186ff5: pop    r15
    0x2186ff7: pop    rbp
    0x2186ff8: ret
    */
    throw "TODO: reconstruct 0x2186f60";
}
// XP2 pending 0x2187000
GameCore::FixedPoint GameCore::AI::Research::TechValue(GameCore::TechTypes tech) const {
    /* XP2 assembly
    0x2187000: push   rbx
    0x2187001: mov    rbx,rdi
    0x2187004: cmp    edx,0xffffffff
    0x2187007: je     218702b
    0x2187009: add    rsi,0x208
    0x2187010: movsxd rax,edx
    0x2187013: mov    rdi,rsi
    0x2187016: mov    rsi,rax
    0x2187019: call   1efe0a0 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x218701e: mov    rdi,rbx
    0x2187021: mov    rsi,rax
    0x2187024: call   1f0bf10 <GameCore::AI::TechTreeAnalysis::Value() const@plt>
    0x2187029: jmp    218703a
    0x218702b: mov    rsi,QWORD PTR [rip+0x1985356]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x2187032: mov    rdi,rbx
    0x2187035: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x218703a: mov    rax,rbx
    0x218703d: pop    rbx
    0x218703e: ret
    */
    throw "TODO: reconstruct 0x2187000";
}
// XP2 pending 0x2187060
void GameCore::AI::Research::IncreasePriority(GameCore::TechTypes tech, GameCore::FixedPoint amount) {
    /* XP2 assembly
    0x2187060: push   r15
    0x2187062: push   r14
    0x2187064: push   r13
    0x2187066: push   r12
    0x2187068: push   rbx
    0x2187069: sub    rsp,0x20
    0x218706d: mov    r14,rdx
    0x2187070: mov    rbx,rdi
    0x2187073: lea    rdi,[rbx+0x208]
    0x218707a: movsxd r15,esi
    0x218707d: mov    rsi,r15
    0x2187080: call   1efe0a0 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2187085: lea    r12,[rsp+0x18]
    0x218708a: mov    rdi,r12
    0x218708d: mov    rsi,rax
    0x2187090: call   1f0bf10 <GameCore::AI::TechTreeAnalysis::Value() const@plt>
    0x2187095: lea    r13,[rsp+0x10]
    0x218709a: xor    esi,esi
    0x218709c: mov    rdi,r13
    0x218709f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21870a4: mov    rdi,r12
    0x21870a7: mov    rsi,r13
    0x21870aa: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x21870af: test   al,al
    0x21870b1: je     21870eb
    0x21870b3: add    rbx,0x1f8
    0x21870ba: mov    rdi,rbx
    0x21870bd: call   1e5c5f0 <FAutoVariable<Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x21870c2: mov    rdi,rax
    0x21870c5: mov    rsi,r15
    0x21870c8: call   1f83140 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21870cd: mov    rbx,rax
    0x21870d0: lea    r15,[rsp+0x8]
    0x21870d5: mov    rdi,r15
    0x21870d8: mov    rsi,r14
    0x21870db: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21870e0: mov    rdi,rbx
    0x21870e3: mov    rsi,r15
    0x21870e6: call   1e87e60 <GameCore::AI::TechTreeAnalysis::Increase(FixedPointT<8u>)@plt>
    0x21870eb: add    rsp,0x20
    0x21870ef: pop    rbx
    0x21870f0: pop    r12
    0x21870f2: pop    r13
    0x21870f4: pop    r14
    0x21870f6: pop    r15
    0x21870f8: ret
    */
    throw "TODO: reconstruct 0x2187060";
}
// XP2 pending 0x1fe50b0
bool GameCore::AI::Research::HasAnalyzedTechTree() const {
    /* XP2 assembly
    0x1fe50b0: push   rbx
    0x1fe50b1: mov    rbx,rdi
    0x1fe50b4: lea    rdi,[rbx+0x148]
    0x1fe50bb: call   1e6cb40 <GameCore::AI::TechAnalyzer::IsUpdated() const@plt>
    0x1fe50c0: test   al,al
    0x1fe50c2: je     1fe50d0
    0x1fe50c4: cmp    BYTE PTR [rbx+0x140],0x0
    0x1fe50cb: setne  al
    0x1fe50ce: jmp    1fe50d2
    0x1fe50d0: xor    eax,eax
    0x1fe50d2: pop    rbx
    0x1fe50d3: ret
    */
    throw "TODO: reconstruct 0x1fe50b0";
}
// XP2 pending 0x2187040
bool GameCore::AI::Research::HasTechBoostFor(GameCore::TechTypes tech) const {
    /* XP2 assembly
    0x2187040: push   rbx
    0x2187041: mov    ebx,esi
    0x2187043: mov    rdi,QWORD PTR [rdi+0xa0]
    0x218704a: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x218704f: mov    rdi,rax
    0x2187052: mov    esi,ebx
    0x2187054: pop    rbx
    0x2187055: jmp    1fb8978 <GameCore::Player::Techs::HasBoostBeenTriggered(GameCore::TechTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2187040";
}
// XP2 pending 0x210ce40
Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::Research::EditFavoredTechs() {
    /* XP2 assembly
    0x210ce40: push   rax
    0x210ce41: add    rdi,0x260
    0x210ce48: call   1e22b10 <FAutoVariable<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>, GameCore::AI::Research>::edit()@plt>
    0x210ce4d: mov    rdi,rax
    0x210ce50: pop    rax
    0x210ce51: jmp    1f76a40 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>::edit()@plt>
    */
    throw "TODO: reconstruct 0x210ce40";
}
// XP2 pending 0x2187100
void GameCore::AI::Research::AddFavoredTech(GameCore::TechTypes tech, bool favored) {
    /* XP2 assembly
    0x2187100: push   rbp
    0x2187101: push   r14
    0x2187103: push   rbx
    0x2187104: mov    r14d,edx
    0x2187107: mov    ebp,esi
    0x2187109: mov    rbx,rdi
    0x218710c: lea    rdi,[rbx+0x270]
    0x2187113: call   1f1c9e0 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>::operator[](int) const@plt>
    0x2187118: movzx  eax,BYTE PTR [rax]
    0x218711b: cmp    eax,r14d
    0x218711e: je     218713c
    0x2187120: add    rbx,0x260
    0x2187127: mov    rdi,rbx
    0x218712a: call   1e22b10 <FAutoVariable<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>, GameCore::AI::Research>::edit()@plt>
    0x218712f: mov    rdi,rax
    0x2187132: mov    esi,ebp
    0x2187134: call   1e3bcd0 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>::operator[](int)@plt>
    0x2187139: mov    BYTE PTR [rax],r14b
    0x218713c: pop    rbx
    0x218713d: pop    r14
    0x218713f: pop    rbp
    0x2187140: ret
    */
    throw "TODO: reconstruct 0x2187100";
}
// XP2 pending 0x21d6250
bool GameCore::AI::Research::IsFavoredTech(GameCore::TechTypes tech) const {
    /* XP2 assembly
    0x21d6250: push   rax
    0x21d6251: add    rdi,0x270
    0x21d6258: call   1f1c9e0 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>::operator[](int) const@plt>
    0x21d625d: mov    al,BYTE PTR [rax]
    0x21d625f: pop    rcx
    0x21d6260: ret
    */
    throw "TODO: reconstruct 0x21d6250";
}
// XP2 pending 0x2185a70
void GameCore::AI::Research::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    /* XP2 assembly
    0x2185a70: push   rbp
    0x2185a71: push   r15
    0x2185a73: push   r14
    0x2185a75: push   r13
    0x2185a77: push   r12
    0x2185a79: push   rbx
    0x2185a7a: sub    rsp,0x58
    0x2185a7e: mov    r12d,edx
    0x2185a81: mov    r13,rdi
    0x2185a84: mov    DWORD PTR [rsp+0x2c],esi
    0x2185a88: mov    rdi,QWORD PTR [r13+0xa0]
    0x2185a8f: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x2185a94: lea    rdi,[r13+0xa8]
    0x2185a9b: lea    rsi,[rsp+0x2c]
    0x2185aa0: call   1f9bc70 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Research>::operator==(GameCore::AI::Control::ControlPriority const&) const@plt>
    0x2185aa5: test   al,al
    0x2185aa7: je     21860bb
    0x2185aad: test   r12b,r12b
    0x2185ab0: je     21860bb
    0x2185ab6: mov    rdi,QWORD PTR [r13+0xa0]
    0x2185abd: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2185ac2: mov    rdi,rax
    0x2185ac5: call   1e6ce10 <GameCore::Player::Techs::GetTurnsLeft() const@plt>
    0x2185aca: mov    DWORD PTR [rsp+0x10],eax
    0x2185ace: lea    rdi,[r13+0x290]
    0x2185ad5: lea    rsi,[rsp+0x10]
    0x2185ada: call   1eef510 <FAutoVariable<int, GameCore::AI::Research>::operator=(int&&)@plt>
    0x2185adf: lea    rdi,[r13+0x180]
    0x2185ae6: mov    QWORD PTR [rsp+0x30],rdi
    0x2185aeb: call   1f906d0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2185af0: mov    rbx,rax
    0x2185af3: mov    rdi,rbx
    0x2185af6: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2185afb: mov    rbp,rax
    0x2185afe: mov    rdi,rbx
    0x2185b01: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2185b06: mov    rbx,rax
    0x2185b09: cmp    rbp,rbx
    0x2185b0c: je     2185bd6
    0x2185b12: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2185b20: mov    rdi,rbp
    0x2185b23: call   1ee2d60 <GameCore::AI::Control::Handle::get()@plt>
    0x2185b28: test   rax,rax
    0x2185b2b: je     2185ba0
    0x2185b2d: mov    rdi,rbp
    0x2185b30: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x2185b35: mov    rdi,rax
    0x2185b38: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x2185b3d: cmp    eax,0x5
    0x2185b40: je     2185b57
    0x2185b42: mov    rdi,rbp
    0x2185b45: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x2185b4a: mov    rdi,rax
    0x2185b4d: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x2185b52: cmp    eax,0x3
    0x2185b55: jne    2185ba0
    0x2185b57: mov    rdi,rbp
    0x2185b5a: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x2185b5f: mov    rcx,QWORD PTR [rax]
    0x2185b62: mov    rdi,rax
    0x2185b65: mov    rsi,r13
    0x2185b68: call   QWORD PTR [rcx+0xa0]
    0x2185b6e: test   al,al
    0x2185b70: je     2185ba0
    0x2185b72: mov    rdi,rbp
    0x2185b75: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x2185b7a: mov    rcx,QWORD PTR [rax]
    0x2185b7d: mov    rdi,rax
    0x2185b80: mov    rsi,r13
    0x2185b83: call   QWORD PTR [rcx+0x70]
    0x2185b86: test   al,al
    0x2185b88: je     2185bc9
    0x2185b8a: mov    rdi,rbp
    0x2185b8d: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x2185b92: mov    rcx,QWORD PTR [rax]
    0x2185b95: mov    rdi,rax
    0x2185b98: mov    rsi,r13
    0x2185b9b: call   QWORD PTR [rcx+0x40]
    0x2185b9e: jmp    2185bc9
    0x2185ba0: mov    rdi,rbp
    0x2185ba3: call   1ee2d60 <GameCore::AI::Control::Handle::get()@plt>
    0x2185ba8: test   rax,rax
    0x2185bab: je     2185bc1
    0x2185bad: mov    rdi,rbp
    0x2185bb0: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x2185bb5: mov    rcx,QWORD PTR [rax]
    0x2185bb8: mov    rdi,rax
    0x2185bbb: mov    rsi,r13
    0x2185bbe: call   QWORD PTR [rcx+0x70]
    0x2185bc1: mov    rdi,rbp
    0x2185bc4: call   1ef7d80 <GameCore::AI::Control::Handle::Release()@plt>
    0x2185bc9: add    rbp,0x10
    0x2185bcd: cmp    rbx,rbp
    0x2185bd0: jne    2185b20
    0x2185bd6: lea    rdi,[r13+0x1f8]
    0x2185bdd: mov    QWORD PTR [rsp+0x8],rdi
    0x2185be2: call   1e5c5f0 <FAutoVariable<Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2185be7: mov    rbp,rax
    0x2185bea: mov    rdi,rbp
    0x2185bed: call   1ef55c0 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2185bf2: mov    rbx,rax
    0x2185bf5: mov    rdi,rbp
    0x2185bf8: call   1f24b90 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2185bfd: mov    r14,rax
    0x2185c00: cmp    rbx,r14
    0x2185c03: je     2185c49
    0x2185c05: lea    r15,[r13+0x208]
    0x2185c0c: lea    rbp,[r13+0x270]
    0x2185c13: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2185c20: mov    rdi,rbx
    0x2185c23: call   1f1bdb0 <GameCore::AI::TechTreeAnalysis::GoalTech() const@plt>
    0x2185c28: mov    rdi,rbp
    0x2185c2b: mov    esi,eax
    0x2185c2d: call   1f1c9e0 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>::operator[](int) const@plt>
    0x2185c32: movzx  edx,BYTE PTR [rax]
    0x2185c35: mov    rdi,rbx
    0x2185c38: mov    rsi,r15
    0x2185c3b: call   1f1c210 <GameCore::AI::TechTreeAnalysis::CalculateFullValue(Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> > const&, bool)@plt>
    0x2185c40: add    rbx,0x50
    0x2185c44: cmp    r14,rbx
    0x2185c47: jne    2185c20
    0x2185c49: mov    rbx,QWORD PTR [rsp+0x30]
    0x2185c4e: mov    rdi,rbx
    0x2185c51: call   1f906d0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2185c56: mov    r14,rax
    0x2185c59: mov    rdi,rbx
    0x2185c5c: call   1f906d0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2185c61: mov    rdi,rax
    0x2185c64: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2185c69: mov    rbp,rax
    0x2185c6c: mov    rdi,rbx
    0x2185c6f: call   1f906d0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2185c74: mov    rdi,rax
    0x2185c77: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2185c7c: mov    QWORD PTR [rsp+0x10],0x0
    0x2185c85: lea    rdx,[rsp+0x10]
    0x2185c8a: mov    rdi,rbp
    0x2185c8d: mov    rsi,rax
    0x2185c90: call   1e27390 <GameCore::AI::Control::Handle* std::__1::remove<GameCore::AI::Control::Handle*, decltype(nullptr)>(GameCore::AI::Control::Handle*, GameCore::AI::Control::Handle*, decltype(nullptr) const&)@plt>
    0x2185c95: mov    rbp,rax
    0x2185c98: mov    rdi,rbx
    0x2185c9b: call   1f906d0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2185ca0: mov    rdi,rax
    0x2185ca3: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2185ca8: mov    rdi,r14
    0x2185cab: mov    rsi,rbp
    0x2185cae: mov    rdx,rax
    0x2185cb1: call   1f02870 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::AI::Control::Handle*, GameCore::AI::Control::Handle*)@plt>
    0x2185cb6: mov    rdi,QWORD PTR [r13+0xa0]
    0x2185cbd: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2185cc2: mov    rdi,rax
    0x2185cc5: call   1fb9360 <GameCore::Player::Techs::GetResearchingTech() const@plt>
    0x2185cca: mov    ebx,eax
    0x2185ccc: cmp    ebx,0xffffffff
    0x2185ccf: je     2185e98
    0x2185cd5: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2185cda: mov    rdi,rax
    0x2185cdd: call   1ecffe0 <GameCore::Game::GlobalParameters::AI_CURRENT_TASK_BIAS() const@plt>
    0x2185ce2: mov    QWORD PTR [rsp+0x38],rax
    0x2185ce7: lea    rdi,[r13+0x248]
    0x2185cee: mov    DWORD PTR [rsp],0xffffffff
    0x2185cf5: mov    rsi,rsp
    0x2185cf8: call   1e2b350 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Research>::operator!=(GameCore::TechTypes const&) const@plt>
    0x2185cfd: lea    r15,[r13+0x208]
    0x2185d04: test   al,al
    0x2185d06: mov    DWORD PTR [rsp+0x28],r12d
    0x2185d0b: mov    DWORD PTR [rsp+0x4],ebx
    0x2185d0f: je     2185d1a
    0x2185d11: movsxd rsi,DWORD PTR [r13+0x258]
    0x2185d18: jmp    2185d1d
    0x2185d1a: movsxd rsi,ebx
    0x2185d1d: mov    rdi,r15
    0x2185d20: call   1efe0a0 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2185d25: lea    rdi,[rsp+0x10]
    0x2185d2a: mov    rsi,rax
    0x2185d2d: call   1f0bf10 <GameCore::AI::TechTreeAnalysis::Value() const@plt>
    0x2185d32: mov    rdi,r15
    0x2185d35: call   1ea56c0 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2185d3a: mov    rbx,rax
    0x2185d3d: mov    rdi,r15
    0x2185d40: call   1f83550 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2185d45: mov    r12,rax
    0x2185d48: cmp    rbx,r12
    0x2185d4b: je     2185d83
    0x2185d4d: mov    rbp,rbx
    0x2185d50: add    rbp,0x50
    0x2185d54: cmp    rbp,r12
    0x2185d57: je     2185d83
    0x2185d59: nop    DWORD PTR [rax+0x0]
    0x2185d60: mov    rdi,rbx
    0x2185d63: mov    rsi,rbp
    0x2185d66: call   2187280 <GameCore::AI::Research::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)::$_0::operator()(GameCore::AI::TechTreeAnalysis const&, GameCore::AI::TechTreeAnalysis const&) const>
    0x2185d6b: mov    r14,rbp
    0x2185d6e: test   al,al
    0x2185d70: jne    2185d75
    0x2185d72: mov    r14,rbx
    0x2185d75: add    rbp,0x50
    0x2185d79: mov    rbx,r14
    0x2185d7c: cmp    r12,rbp
    0x2185d7f: jne    2185d60
    0x2185d81: jmp    2185d86
    0x2185d83: mov    r14,rbx
    0x2185d86: mov    rdi,r15
    0x2185d89: call   1f83550 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2185d8e: cmp    r14,rax
    0x2185d91: mov    r12d,DWORD PTR [rsp+0x28]
    0x2185d96: mov    ebx,DWORD PTR [rsp+0x4]
    0x2185d9a: je     2185e93
    0x2185da0: mov    rdi,r14
    0x2185da3: call   1e65bc0 <GameCore::AI::TechTreeAnalysis::NextTech() const@plt>
    0x2185da8: cmp    eax,ebx
    0x2185daa: je     2185e93
    0x2185db0: mov    rax,QWORD PTR [rsp+0x38]
    0x2185db5: add    eax,eax
    0x2185db7: lea    ebx,[rax+rax*4]
    0x2185dba: lea    r15,[rsp+0x50]
    0x2185dbf: mov    rdi,r15
    0x2185dc2: mov    rsi,r14
    0x2185dc5: call   1f0bf10 <GameCore::AI::TechTreeAnalysis::Value() const@plt>
    0x2185dca: lea    rbp,[rsp+0x48]
    0x2185dcf: mov    rdi,rbp
    0x2185dd2: mov    esi,ebx
    0x2185dd4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2185dd9: mov    rbx,rsp
    0x2185ddc: lea    rsi,[rsp+0x10]
    0x2185de1: mov    rdi,rbx
    0x2185de4: mov    rdx,rbp
    0x2185de7: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2185dec: mov    rdi,r15
    0x2185def: mov    rsi,rbx
    0x2185df2: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2185df7: test   al,al
    0x2185df9: je     2185e8f
    0x2185dff: mov    rdi,QWORD PTR [r13+0xa0]
    0x2185e06: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2185e0b: mov    rbx,rax
    0x2185e0e: mov    rdi,r14
    0x2185e11: call   1e65bc0 <GameCore::AI::TechTreeAnalysis::NextTech() const@plt>
    0x2185e16: mov    rdi,rbx
    0x2185e19: mov    esi,eax
    0x2185e1b: call   1fb8ef0 <GameCore::Player::Techs::CanResearch(GameCore::TechTypes) const@plt>
    0x2185e20: test   al,al
    0x2185e22: je     2185e8f
    0x2185e24: mov    rdi,r14
    0x2185e27: call   1e65bc0 <GameCore::AI::TechTreeAnalysis::NextTech() const@plt>
    0x2185e2c: mov    ebx,eax
    0x2185e2e: mov    rdi,r14
    0x2185e31: call   1f1bdb0 <GameCore::AI::TechTreeAnalysis::GoalTech() const@plt>
    0x2185e36: cmp    ebx,eax
    0x2185e38: mov    ebx,DWORD PTR [rsp+0x4]
    0x2185e3c: jne    2185e93
    0x2185e3e: mov    rdi,QWORD PTR [rsp+0x30]
    0x2185e43: call   1f906d0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2185e48: mov    rbp,rax
    0x2185e4b: mov    rdi,rbp
    0x2185e4e: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2185e53: mov    rbx,rax
    0x2185e56: mov    rdi,rbp
    0x2185e59: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2185e5e: mov    rbp,rax
    0x2185e61: cmp    rbx,rbp
    0x2185e64: je     2185e98
    0x2185e66: cs nop WORD PTR [rax+rax*1+0x0]
    0x2185e70: mov    rdi,rbx
    0x2185e73: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x2185e78: mov    rcx,QWORD PTR [rax]
    0x2185e7b: mov    rdi,rax
    0x2185e7e: mov    rsi,r13
    0x2185e81: call   QWORD PTR [rcx+0x70]
    0x2185e84: add    rbx,0x10
    0x2185e88: cmp    rbp,rbx
    0x2185e8b: jne    2185e70
    0x2185e8d: jmp    2185e98
    0x2185e8f: mov    ebx,DWORD PTR [rsp+0x4]
    0x2185e93: cmp    ebx,0xffffffff
    0x2185e96: jne    2185eb5
    0x2185e98: mov    rdi,QWORD PTR [r13+0xa0]
    0x2185e9f: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2185ea4: test   al,al
    0x2185ea6: jne    2185eb5
    0x2185ea8: mov    esi,0xffffffff
    0x2185ead: mov    rdi,r13
    0x2185eb0: call   1e6cad0 <GameCore::AI::Research::QueueNextTech(GameCore::TechTypes)@plt>
    0x2185eb5: lea    rdi,[rsp+0x40]
    0x2185eba: mov    esi,0x48062f97
    0x2185ebf: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2185ec4: mov    rdi,QWORD PTR [r13+0xa0]
    0x2185ecb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2185ed0: mov    rdi,QWORD PTR [rsp+0x40]
    0x2185ed5: mov    edx,0xffffffff
    0x2185eda: mov    esi,eax
    0x2185edc: call   1e8db60 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, int, int)@plt>
    0x2185ee1: mov    rdi,QWORD PTR [r13+0xa0]
    0x2185ee8: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2185eed: test   al,al
    0x2185eef: jne    21860ae
    0x2185ef5: mov    rbx,QWORD PTR [rsp+0x8]
    0x2185efa: mov    rdi,rbx
    0x2185efd: call   1e5c5f0 <FAutoVariable<Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2185f02: mov    rdi,rax
    0x2185f05: call   1ef55c0 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2185f0a: mov    r14,rax
    0x2185f0d: mov    rdi,rbx
    0x2185f10: call   1e5c5f0 <FAutoVariable<Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2185f15: mov    rdi,rax
    0x2185f18: call   1f24b90 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2185f1d: mov    r15,rax
    0x2185f20: sub    rax,r14
    0x2185f23: mov    rbx,rax
    0x2185f26: sar    rbx,0x4
    0x2185f2a: movabs rcx,0xcccccccccccccccd
    0x2185f34: imul   rbx,rcx
    0x2185f38: test   rax,rax
    0x2185f3b: jle    2185f4d
    0x2185f3d: mov    rdi,rbx
    0x2185f40: call   1e3c200 <std::__1::pair<GameCore::AI::TechTreeAnalysis*, long> std::__1::get_temporary_buffer<GameCore::AI::TechTreeAnalysis>(long)@plt>
    0x2185f45: mov    rbp,rax
    0x2185f48: mov    r9,rdx
    0x2185f4b: jmp    2185f52
    0x2185f4d: xor    ebp,ebp
    0x2185f4f: xor    r9d,r9d
    0x2185f52: lea    rdx,[rsp+0x10]
    0x2185f57: mov    rdi,r14
    0x2185f5a: mov    rsi,r15
    0x2185f5d: mov    rcx,rbx
    0x2185f60: mov    r8,rbp
    0x2185f63: call   2187450 <void std::__1::__stable_sort<GameCore::AI::Research::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)::$_2&, GameCore::AI::TechTreeAnalysis*>(GameCore::AI::TechTreeAnalysis*, GameCore::AI::TechTreeAnalysis*, GameCore::AI::Research::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)::$_2&, std::__1::iterator_traits<GameCore::AI::TechTreeAnalysis*>::difference_type, std::__1::iterator_traits<GameCore::AI::TechTreeAnalysis*>::value_type*, long)>
    0x2185f68: test   rbp,rbp
    0x2185f6b: je     2185f75
    0x2185f6d: mov    rdi,rbp
    0x2185f70: call   1e79f60 <operator delete(void*)@plt>
    0x2185f75: lea    rdi,[rsp+0x10]
    0x2185f7a: call   1f402c0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2185f7f: mov    rdi,QWORD PTR [rsp+0x8]
    0x2185f84: call   1e5c5f0 <FAutoVariable<Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2185f89: mov    rdi,rax
    0x2185f8c: call   1eaa1f0 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2185f91: mov    esi,eax
    0x2185f93: lea    rdi,[rsp+0x10]
    0x2185f98: call   1e270b0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2185f9d: mov    rdi,QWORD PTR [rsp+0x8]
    0x2185fa2: call   1e5c5f0 <FAutoVariable<Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2185fa7: mov    rbp,rax
    0x2185faa: mov    rdi,rbp
    0x2185fad: call   1ef55c0 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2185fb2: mov    rbx,rax
    0x2185fb5: mov    rdi,rbp
    0x2185fb8: call   1f24b90 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2185fbd: mov    rbp,rax
    0x2185fc0: cmp    rbx,rbp
    0x2185fc3: je     2186007
    0x2185fc5: lea    r14,[rsp+0x10]
    0x2185fca: mov    r15,rsp
    0x2185fcd: nop    DWORD PTR [rax]
    0x2185fd0: mov    rdi,rbx
    0x2185fd3: call   1e01590 <GameCore::AI::TechTreeAnalysis::GetNumTurns() const@plt>
    0x2185fd8: test   eax,eax
    0x2185fda: js     2185ffe
    0x2185fdc: mov    rdi,rbx
    0x2185fdf: call   1e648c0 <GameCore::AI::TechTreeAnalysis::HasBoost() const@plt>
    0x2185fe4: test   al,al
    0x2185fe6: jne    2185ffe
    0x2185fe8: mov    rdi,rbx
    0x2185feb: call   1f1bdb0 <GameCore::AI::TechTreeAnalysis::GoalTech() const@plt>
    0x2185ff0: mov    DWORD PTR [rsp],eax
    0x2185ff3: mov    rdi,r14
    0x2185ff6: mov    rsi,r15
    0x2185ff9: call   1f4aed0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::TechTypes&&)@plt>
    0x2185ffe: add    rbx,0x50
    0x2186002: cmp    rbp,rbx
    0x2186005: jne    2185fd0
    0x2186007: lea    rdi,[r13+0x1a8]
    0x218600e: call   1fa30e0 <FAutoVariable<GameCore::AI::BoostManager, GameCore::AI::Research>::edit()@plt>
    0x2186013: lea    rdx,[rip+0xca896b]        # 2e2e985 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x1c5>
    0x218601a: lea    rsi,[rsp+0x10]
    0x218601f: mov    rdi,rax
    0x2186022: call   1e01b20 <GameCore::AI::BoostManager::ManageBoosts(Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> > const&, char const*)@plt>
    0x2186027: mov    rdi,QWORD PTR [rsp+0x8]
    0x218602c: call   1e5c5f0 <FAutoVariable<Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2186031: mov    rdi,rax
    0x2186034: call   1ef55c0 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2186039: mov    r14,rax
    0x218603c: mov    rdi,QWORD PTR [rsp+0x8]
    0x2186041: call   1e5c5f0 <FAutoVariable<Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2186046: mov    rdi,rax
    0x2186049: call   1f24b90 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x218604e: mov    r15,rax
    0x2186051: sub    rax,r14
    0x2186054: mov    rbx,rax
    0x2186057: sar    rbx,0x4
    0x218605b: movabs rcx,0xcccccccccccccccd
    0x2186065: imul   rbx,rcx
    0x2186069: test   rax,rax
    0x218606c: jle    218607e
    0x218606e: mov    rdi,rbx
    0x2186071: call   1e3c200 <std::__1::pair<GameCore::AI::TechTreeAnalysis*, long> std::__1::get_temporary_buffer<GameCore::AI::TechTreeAnalysis>(long)@plt>
    0x2186076: mov    rbp,rax
    0x2186079: mov    r9,rdx
    0x218607c: jmp    2186083
    0x218607e: xor    ebp,ebp
    0x2186080: xor    r9d,r9d
    0x2186083: mov    rdx,rsp
    0x2186086: mov    rdi,r14
    0x2186089: mov    rsi,r15
    0x218608c: mov    rcx,rbx
    0x218608f: mov    r8,rbp
    0x2186092: call   2188290 <void std::__1::__stable_sort<GameCore::AI::Research::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)::$_3&, GameCore::AI::TechTreeAnalysis*>(GameCore::AI::TechTreeAnalysis*, GameCore::AI::TechTreeAnalysis*, GameCore::AI::Research::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)::$_3&, std::__1::iterator_traits<GameCore::AI::TechTreeAnalysis*>::difference_type, std::__1::iterator_traits<GameCore::AI::TechTreeAnalysis*>::value_type*, long)>
    0x2186097: test   rbp,rbp
    0x218609a: je     21860a4
    0x218609c: mov    rdi,rbp
    0x218609f: call   1e79f60 <operator delete(void*)@plt>
    0x21860a4: lea    rdi,[rsp+0x10]
    0x21860a9: call   1f3a1b0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21860ae: test   r12b,r12b
    0x21860b1: je     21860bb
    0x21860b3: mov    rdi,r13
    0x21860b6: call   1e20660 <GameCore::AI::Research::LogTechScores()@plt>
    0x21860bb: add    rsp,0x58
    0x21860bf: pop    rbx
    0x21860c0: pop    r12
    0x21860c2: pop    r13
    0x21860c4: pop    r14
    0x21860c6: pop    r15
    0x21860c8: pop    rbp
    0x21860c9: ret
    0x21860ca: mov    rbx,rax
    0x21860cd: test   rbp,rbp
    0x21860d0: je     21860fb
    0x21860d2: mov    rdi,rbp
    0x21860d5: call   1e79f60 <operator delete(void*)@plt>
    0x21860da: jmp    21860fb
    0x21860dc: jmp    21860f8
    0x21860de: mov    rbx,rax
    0x21860e1: test   rbp,rbp
    0x21860e4: je     2186105
    0x21860e6: mov    rdi,rbp
    0x21860e9: call   1e79f60 <operator delete(void*)@plt>
    0x21860ee: mov    rdi,rbx
    0x21860f1: call   1f76d40 <_Unwind_Resume@plt>
    0x21860f6: jmp    21860f8
    0x21860f8: mov    rbx,rax
    0x21860fb: lea    rdi,[rsp+0x10]
    0x2186100: call   1f3a1b0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2186105: mov    rdi,rbx
    0x2186108: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2185a70";
}
// XP2 pending 0x2186670
void GameCore::AI::Research::DoTurnDeactivate(GameCore::AI::Control::ControlPriority priority) {
    /* XP2 assembly
    0x2186670: push   rbx
    0x2186671: mov    rbx,rdi
    0x2186674: call   1fabe00 <GameCore::AI::Research::UpdateTreeSearchInfo()@plt>
    0x2186679: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2186680: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2186685: mov    rdi,rax
    0x2186688: call   1fb9360 <GameCore::Player::Techs::GetResearchingTech() const@plt>
    0x218668d: cmp    eax,0xffffffff
    0x2186690: jne    21866a2
    0x2186692: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2186699: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x218669e: test   al,al
    0x21866a0: je     21866a4
    0x21866a2: pop    rbx
    0x21866a3: ret
    0x21866a4: mov    esi,0xffffffff
    0x21866a9: mov    rdi,rbx
    0x21866ac: pop    rbx
    0x21866ad: jmp    1e6cad0 <GameCore::AI::Research::QueueNextTech(GameCore::TechTypes)@plt>
    */
    throw "TODO: reconstruct 0x2186670";
}
// XP2 pending 0x2189660
const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::Research::GetTechModifierAnalyzers() const {
    /* XP2 assembly
    0x2189660: lea    rax,[rdi+0x2a8]
    0x2189667: ret
    */
    throw "TODO: reconstruct 0x2189660";
}
// XP2 pending 0x21867e0
void GameCore::AI::Research::GetBestTechsToResearch(uint numTechs, GameCore::FixedPoint minScore, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & techs, Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & scores) const {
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
    throw "TODO: reconstruct 0x21867e0";
}
// XP2 pending 0x21851b0
void GameCore::AI::Research::InitializeLists(const GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x21851b0: push   rbp
    0x21851b1: push   r15
    0x21851b3: push   r14
    0x21851b5: push   r13
    0x21851b7: push   r12
    0x21851b9: push   rbx
    0x21851ba: sub    rsp,0x1c8
    0x21851c1: mov    r14,rsi
    0x21851c4: mov    r15,rdi
    0x21851c7: mov    BYTE PTR [rsp+0x8],0x0
    0x21851cc: lea    rdi,[r15+0x130]
    0x21851d3: lea    rsi,[rsp+0x8]
    0x21851d8: call   1e18ab0 <FAutoVariable<bool, GameCore::AI::Research>::operator=(bool&&)@plt>
    0x21851dd: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x21851e2: mov    rdi,rax
    0x21851e5: call   1e84ba0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::GetCount() const@plt>
    0x21851ea: mov    ebx,eax
    0x21851ec: lea    r12,[r15+0x1f8]
    0x21851f3: mov    rdi,r12
    0x21851f6: call   1e5c5f0 <FAutoVariable<Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x21851fb: mov    ebp,ebx
    0x21851fd: mov    rdi,rax
    0x2185200: mov    rsi,rbp
    0x2185203: call   1f27e00 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2185208: test   ebx,ebx
    0x218520a: je     2185239
    0x218520c: xor    ebx,ebx
    0x218520e: xchg   ax,ax
    0x2185210: mov    rdi,r12
    0x2185213: call   1e5c5f0 <FAutoVariable<Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2185218: mov    rdi,rax
    0x218521b: mov    rsi,rbx
    0x218521e: call   1f83140 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2185223: mov    rdi,rax
    0x2185226: mov    esi,ebx
    0x2185228: mov    rdx,r14
    0x218522b: call   1e65600 <GameCore::AI::TechTreeAnalysis::Initialize(GameCore::TechTypes, GameCore::Player::Instance const&)@plt>
    0x2185230: add    rbx,0x1
    0x2185234: cmp    rbp,rbx
    0x2185237: jne    2185210
    0x2185239: lea    rbx,[r15+0x148]
    0x2185240: mov    rdi,r12
    0x2185243: call   1e5c5f0 <FAutoVariable<Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2185248: mov    rdi,rbx
    0x218524b: mov    rsi,rax
    0x218524e: call   1f720f0 <GameCore::AI::TechAnalyzer::Initialize(Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x2185253: lea    rdi,[r15+0x1a8]
    0x218525a: call   1fa30e0 <FAutoVariable<GameCore::AI::BoostManager, GameCore::AI::Research>::edit()@plt>
    0x218525f: mov    rsi,QWORD PTR [r15+0xa0]
    0x2185266: mov    edx,0x3
    0x218526b: mov    rdi,rax
    0x218526e: call   1ede0a0 <GameCore::AI::BoostManager::Initialize(GameCore::Player::Instance*, unsigned int)@plt>
    0x2185273: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2185278: mov    rdi,rax
    0x218527b: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x2185280: mov    ebx,eax
    0x2185282: lea    rdi,[r15+0x220]
    0x2185289: call   1f138f0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x218528e: mov    DWORD PTR [rsp+0x8],0x0
    0x2185296: lea    rdx,[rsp+0x8]
    0x218529b: mov    rdi,rax
    0x218529e: mov    esi,ebx
    0x21852a0: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x21852a5: mov    rdi,r14
    0x21852a8: call   1f7cfc0 <GameCore::AI::GlobalAi::HasAiPersonality(GameCore::Player::Instance const*)@plt>
    0x21852ad: test   al,al
    0x21852af: je     2185352
    0x21852b5: mov    rdi,r14
    0x21852b8: call   1f82820 <GameCore::AI::GlobalAi::GetLeaderType(GameCore::Player::Instance const*)@plt>
    0x21852bd: mov    ebp,eax
    0x21852bf: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21852c4: mov    rdi,rax
    0x21852c7: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21852cc: mov    rdi,rax
    0x21852cf: call   1e43dd0 <GameCore::AI::GlobalAi::GetTechsHandler()@plt>
    0x21852d4: mov    r12,rax
    0x21852d7: cmp    ebp,0xffffffff
    0x21852da: je     2185334
    0x21852dc: call   1f50f90 <GameCore::Definitions::GetLeaderDefinitions()@plt>
    0x21852e1: mov    rdi,rax
    0x21852e4: mov    esi,ebp
    0x21852e6: call   1f8e8b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::At(unsigned int) const@plt>
    0x21852eb: mov    rdi,rax
    0x21852ee: call   1e61160 <GameCore::Definition::Leader::GetLeaderType() const@plt>
    0x21852f3: mov    r13,rax
    0x21852f6: lea    rdi,[r15+0x260]
    0x21852fd: call   1e22b10 <FAutoVariable<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>, GameCore::AI::Research>::edit()@plt>
    0x2185302: mov    rdi,rax
    0x2185305: call   1f76a40 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>::edit()@plt>
    0x218530a: mov    rbx,rax
    0x218530d: mov    rdi,r14
    0x2185310: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x2185315: mov    ebp,eax
    0x2185317: mov    rdi,r14
    0x218531a: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x218531f: mov    rdi,r12
    0x2185322: mov    rsi,rbx
    0x2185325: mov    rdx,r13
    0x2185328: mov    ecx,ebp
    0x218532a: mov    r8d,eax
    0x218532d: call   1f16000 <GameCore::AI::Lists::Handler<bool>::ExecuteLeaderQuery(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x2185332: jmp    2185352
    0x2185334: lea    rdi,[r15+0x260]
    0x218533b: call   1e22b10 <FAutoVariable<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>, GameCore::AI::Research>::edit()@plt>
    0x2185340: mov    BYTE PTR [rsp+0x8],0x0
    0x2185345: lea    rsi,[rsp+0x8]
    0x218534a: mov    rdi,rax
    0x218534d: call   1eec8e0 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>::Initialize(bool const&)@plt>
    0x2185352: mov    rdi,QWORD PTR [r15+0xa0]
    0x2185359: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x218535e: lea    rbx,[rax+0x18]
    0x2185362: mov    rdx,QWORD PTR [rip+0x1993ea7]        # 3b19210 <GameCore::AI::Research::OnResearchCompleted(GameCore::TechTypes)+0x19926c0>
    0x2185369: lea    rbp,[rsp+0x190]
    0x2185371: xor    ecx,ecx
    0x2185373: mov    rdi,rbp
    0x2185376: mov    rsi,r15
    0x2185379: call   1f917a0 <std::__1::function<void (GameCore::TechTypes)> GameCore::Message::Slot<GameCore::AI::Research, void, GameCore::TechTypes>(GameCore::AI::Research*, void (GameCore::AI::Research::*)(GameCore::TechTypes))@plt>
    0x218537e: lea    rdi,[rsp+0x8]
    0x2185383: mov    rsi,rbx
    0x2185386: mov    rdx,rbp
    0x2185389: call   1f40e60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::TechTypes)>)@plt>
    0x218538e: lea    rdi,[r15+0xc0]
    0x2185395: lea    rsi,[rsp+0x8]
    0x218539a: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x218539f: lea    rdi,[rsp+0x8]
    0x21853a4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21853a9: lea    rdi,[rsp+0x190]
    0x21853b1: call   1f26680 <std::__1::function<void (GameCore::TechTypes)>::~function()@plt>
    0x21853b6: mov    rdi,QWORD PTR [r15+0xa0]
    0x21853bd: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21853c2: lea    rbx,[rax+0x1f8]
    0x21853c9: mov    rdx,QWORD PTR [rip+0x199a238]        # 3b1f608 <GameCore::AI::Research::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x1999b98>
    0x21853d0: lea    rbp,[rsp+0x160]
    0x21853d8: xor    ecx,ecx
    0x21853da: mov    rdi,rbp
    0x21853dd: mov    rsi,r15
    0x21853e0: call   1e46d50 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Research, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Research*, void (GameCore::AI::Research::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x21853e5: lea    rdi,[rsp+0x8]
    0x21853ea: mov    rsi,rbx
    0x21853ed: mov    rdx,rbp
    0x21853f0: call   1e24950 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>)@plt>
    0x21853f5: lea    rdi,[r15+0xd0]
    0x21853fc: lea    rsi,[rsp+0x8]
    0x2185401: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2185406: lea    rdi,[rsp+0x8]
    0x218540b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2185410: lea    rdi,[rsp+0x160]
    0x2185418: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x218541d: mov    rdi,QWORD PTR [r15+0xa0]
    0x2185424: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2185429: lea    rbx,[rax+0x228]
    0x2185430: mov    rdx,QWORD PTR [rip+0x1995cb9]        # 3b1b0f0 <GameCore::AI::Research::DoTurnDeactivate(GameCore::AI::Control::ControlPriority)+0x1994a80>
    0x2185437: lea    rbp,[rsp+0x130]
    0x218543f: xor    ecx,ecx
    0x2185441: mov    rdi,rbp
    0x2185444: mov    rsi,r15
    0x2185447: call   1e608a0 <std::__1::function<void (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Research, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Research*, void (GameCore::AI::Research::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x218544c: lea    rdi,[rsp+0x8]
    0x2185451: mov    rsi,rbx
    0x2185454: mov    rdx,rbp
    0x2185457: call   1e65d60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::AI::Control::ControlPriority)>)@plt>
    0x218545c: lea    rdi,[r15+0xe0]
    0x2185463: lea    rsi,[rsp+0x8]
    0x2185468: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x218546d: lea    rdi,[rsp+0x8]
    0x2185472: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2185477: lea    rdi,[rsp+0x130]
    0x218547f: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2185484: mov    rdi,QWORD PTR [r15+0xa0]
    0x218548b: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2185490: lea    rbx,[rax+0x1e0]
    0x2185497: lea    rbp,[rsp+0x100]
    0x218549f: mov    rdi,rbp
    0x21854a2: mov    rsi,r15
    0x21854a5: call   2187150 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::function<GameCore::AI::Research::InitializeLists(GameCore::Player::Instance const*)::$_4, void>(GameCore::AI::Research::InitializeLists(GameCore::Player::Instance const*)::$_4)>
    0x21854aa: lea    rdi,[rsp+0x8]
    0x21854af: mov    rsi,rbx
    0x21854b2: mov    rdx,rbp
    0x21854b5: call   1e488c0 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::Subscribe(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>)@plt>
    0x21854ba: lea    rdi,[r15+0xf0]
    0x21854c1: lea    rsi,[rsp+0x8]
    0x21854c6: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x21854cb: lea    rdi,[rsp+0x8]
    0x21854d0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21854d5: lea    rdi,[rsp+0x100]
    0x21854dd: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x21854e2: mov    rdi,QWORD PTR [r15+0xa0]
    0x21854e9: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21854ee: lea    rbx,[rax+0x270]
    0x21854f5: mov    rdx,QWORD PTR [rip+0x1998ef4]        # 3b1e3f0 <GameCore::AI::Research::ReceiveContract(GameCore::AI::Control::Handle&)+0x19974f0>
    0x21854fc: lea    rbp,[rsp+0xd0]
    0x2185504: xor    ecx,ecx
    0x2185506: mov    rdi,rbp
    0x2185509: mov    rsi,r15
    0x218550c: call   1edd080 <std::__1::function<bool (GameCore::AI::Control::Handle&)> GameCore::Message::Slot<GameCore::AI::Research, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Research*, bool (GameCore::AI::Research::*)(GameCore::AI::Control::Handle&))@plt>
    0x2185511: lea    rdi,[rsp+0x8]
    0x2185516: mov    rsi,rbx
    0x2185519: mov    rdx,rbp
    0x218551c: call   1e33b80 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle&), GameCore::Message::CollectorOr<bool> >::Subscribe(std::__1::function<bool (GameCore::AI::Control::Handle&)>)@plt>
    0x2185521: lea    rdi,[r15+0x110]
    0x2185528: lea    rsi,[rsp+0x8]
    0x218552d: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2185532: lea    rdi,[rsp+0x8]
    0x2185537: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x218553c: lea    rdi,[rsp+0xd0]
    0x2185544: call   1f332e0 <std::__1::function<bool (GameCore::AI::Control::Handle&)>::~function()@plt>
    0x2185549: mov    rdi,QWORD PTR [r15+0xa0]
    0x2185550: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2185555: lea    rbx,[rax+0x168]
    0x218555c: lea    rbp,[rsp+0xa0]
    0x2185564: mov    rdi,rbp
    0x2185567: mov    rsi,r15
    0x218556a: call   2187170 <std::__1::function<bool (GameCore::UnitTypes)>::function<GameCore::AI::Research::InitializeLists(GameCore::Player::Instance const*)::$_5, void>(GameCore::AI::Research::InitializeLists(GameCore::Player::Instance const*)::$_5)>
    0x218556f: lea    rdi,[rsp+0x8]
    0x2185574: mov    rsi,rbx
    0x2185577: mov    rdx,rbp
    0x218557a: call   1f6c970 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::Subscribe(std::__1::function<bool (GameCore::UnitTypes)>)@plt>
    0x218557f: lea    rdi,[r15+0x120]
    0x2185586: lea    rsi,[rsp+0x8]
    0x218558b: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2185590: lea    rdi,[rsp+0x8]
    0x2185595: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x218559a: lea    rdi,[rsp+0xa0]
    0x21855a2: call   1f29330 <std::__1::function<bool (GameCore::UnitTypes)>::~function()@plt>
    0x21855a7: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21855ac: mov    rdi,rax
    0x21855af: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21855b4: mov    rdi,rax
    0x21855b7: call   1f8b130 <GameCore::AI::GlobalAi::GetEffectAnalyzer()@plt>
    0x21855bc: mov    r13,rax
    0x21855bf: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21855c4: mov    rdi,rax
    0x21855c7: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x21855cc: mov    rdi,rax
    0x21855cf: call   1e02540 <GameEffects::Instance::GetDatabaseUtility()@plt>
    0x21855d4: mov    QWORD PTR [rsp+0x38],rax
    0x21855d9: lea    rbx,[r15+0x2a8]
    0x21855e0: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x21855e5: mov    rdi,rax
    0x21855e8: call   1e84ba0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::GetCount() const@plt>
    0x21855ed: mov    esi,eax
    0x21855ef: mov    rdi,rbx
    0x21855f2: call   1e9c760 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x21855f7: call   1fa9af0 <GameEffects::DatabaseUtility::GetTechModifiersSql()@plt>
    0x21855fc: mov    QWORD PTR [rsp+0x30],rax
    0x2185601: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x2185606: mov    rbp,rax
    0x2185609: mov    rdi,rbp
    0x218560c: call   1f3e7b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::begin() const@plt>
    0x2185611: mov    r12,rax
    0x2185614: mov    rdi,rbp
    0x2185617: call   1ebbef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::end() const@plt>
    0x218561c: mov    QWORD PTR [rsp+0x28],rax
    0x2185621: cmp    r12,rax
    0x2185624: je     21856f8
    0x218562a: lea    rbp,[rsp+0x8]
    0x218562f: mov    QWORD PTR [rsp+0x20],r14
    0x2185634: mov    rdi,QWORD PTR [r12]
    0x2185638: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x218563d: mov    rdi,QWORD PTR [r12]
    0x2185641: call   1fb7a60 <GameCore::Definition::Technology::GetTechnologyType() const@plt>
    0x2185646: mov    rdi,rbp
    0x2185649: mov    rsi,QWORD PTR [rsp+0x38]
    0x218564e: mov    rdx,QWORD PTR [rsp+0x30]
    0x2185653: mov    rcx,rax
    0x2185656: call   1f18110 <GameEffects::DatabaseUtility::GetModifierDefinitions(char const*, char const*) const@plt>
    0x218565b: mov    rdi,rbx
    0x218565e: call   1f37070 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x2185663: mov    rdi,rbx
    0x2185666: call   1ee21a0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x218566b: mov    rcx,QWORD PTR [rsp+0x10]
    0x2185670: sub    rcx,QWORD PTR [rsp+0x8]
    0x2185675: shr    rcx,0x4
    0x2185679: mov    esi,ecx
    0x218567b: mov    rdi,rax
    0x218567e: call   1e45170 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2185683: mov    rbp,QWORD PTR [rsp+0x8]
    0x2185688: mov    r14,QWORD PTR [rsp+0x10]
    0x218568d: cmp    rbp,r14
    0x2185690: je     21856d7
    0x2185692: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21856a0: mov    rdi,rbx
    0x21856a3: call   1ee21a0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x21856a8: mov    rdi,rax
    0x21856ab: call   1e02d50 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x21856b0: mov    rdi,rbx
    0x21856b3: call   1ee21a0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x21856b8: mov    rdi,rax
    0x21856bb: call   1f2fe20 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x21856c0: mov    rdi,r13
    0x21856c3: mov    rsi,rbp
    0x21856c6: mov    rdx,rax
    0x21856c9: call   1ed4e70 <GameCore::AI::GameEffectAnalyzer::InitializeModifierAnalysis(std::__1::shared_ptr<GameEffects::IModifierDefinition> const&, GameCore::AI::ModifierAnalyzer&)@plt>
    0x21856ce: add    rbp,0x10
    0x21856d2: cmp    r14,rbp
    0x21856d5: jne    21856a0
    0x21856d7: lea    rbp,[rsp+0x8]
    0x21856dc: mov    rdi,rbp
    0x21856df: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x21856e4: add    r12,0x8
    0x21856e8: cmp    r12,QWORD PTR [rsp+0x28]
    0x21856ed: mov    r14,QWORD PTR [rsp+0x20]
    0x21856f2: jne    2185634
    0x21856f8: mov    rdi,r14
    0x21856fb: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x2185700: test   al,al
    0x2185702: je     218575c
    0x2185704: mov    rdi,QWORD PTR [r15+0xa0]
    0x218570b: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2185710: lea    rbx,[rax+0x258]
    0x2185717: lea    rbp,[rsp+0x40]
    0x218571c: mov    rdi,rbp
    0x218571f: mov    rsi,r15
    0x2185722: call   2187190 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::function<GameCore::AI::Research::InitializeLists(GameCore::Player::Instance const*)::$_6, void>(GameCore::AI::Research::InitializeLists(GameCore::Player::Instance const*)::$_6)>
    0x2185727: lea    rdi,[rsp+0x8]
    0x218572c: mov    rsi,rbx
    0x218572f: mov    rdx,rbp
    0x2185732: call   1e1e000 <GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::Subscribe(std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>)@plt>
    0x2185737: add    r15,0x100
    0x218573e: lea    rsi,[rsp+0x8]
    0x2185743: mov    rdi,r15
    0x2185746: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x218574b: lea    rdi,[rsp+0x8]
    0x2185750: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2185755: lea    rdi,[rsp+0x40]
    0x218575a: jmp    21857bb
    0x218575c: mov    rdi,QWORD PTR [r15+0xa0]
    0x2185763: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2185768: lea    rbx,[rax+0x258]
    0x218576f: mov    rdx,QWORD PTR [rip+0x19833c2]        # 3b08b38 <GameCore::AI::Research::DoOffTurn(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)+0x1982098>
    0x2185776: lea    rbp,[rsp+0x70]
    0x218577b: xor    ecx,ecx
    0x218577d: mov    rdi,rbp
    0x2185780: mov    rsi,r15
    0x2185783: call   1eb08a0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)> GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))@plt>
    0x2185788: lea    rdi,[rsp+0x8]
    0x218578d: mov    rsi,rbx
    0x2185790: mov    rdx,rbp
    0x2185793: call   1e1e000 <GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::Subscribe(std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>)@plt>
    0x2185798: add    r15,0x100
    0x218579f: lea    rsi,[rsp+0x8]
    0x21857a4: mov    rdi,r15
    0x21857a7: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x21857ac: lea    rdi,[rsp+0x8]
    0x21857b1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21857b6: lea    rdi,[rsp+0x70]
    0x21857bb: call   1e862c0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::~function()@plt>
    0x21857c0: add    rsp,0x1c8
    0x21857c7: pop    rbx
    0x21857c8: pop    r12
    0x21857ca: pop    r13
    0x21857cc: pop    r14
    0x21857ce: pop    r15
    0x21857d0: pop    rbp
    0x21857d1: ret
    0x21857d2: mov    rbx,rax
    0x21857d5: lea    rdi,[rsp+0x8]
    0x21857da: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21857df: lea    rdi,[rsp+0x70]
    0x21857e4: jmp    2185807
    0x21857e6: mov    rbx,rax
    0x21857e9: lea    rdi,[rsp+0x70]
    0x21857ee: jmp    2185807
    0x21857f0: mov    rbx,rax
    0x21857f3: lea    rdi,[rsp+0x8]
    0x21857f8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21857fd: jmp    2185802
    0x21857ff: mov    rbx,rax
    0x2185802: lea    rdi,[rsp+0x40]
    0x2185807: call   1e862c0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::~function()@plt>
    0x218580c: mov    rdi,rbx
    0x218580f: call   1f76d40 <_Unwind_Resume@plt>
    0x2185814: mov    rbx,rax
    0x2185817: lea    rdi,[rsp+0x8]
    0x218581c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2185821: jmp    2185826
    0x2185823: mov    rbx,rax
    0x2185826: lea    rdi,[rsp+0xa0]
    0x218582e: call   1f29330 <std::__1::function<bool (GameCore::UnitTypes)>::~function()@plt>
    0x2185833: mov    rdi,rbx
    0x2185836: call   1f76d40 <_Unwind_Resume@plt>
    0x218583b: mov    rbx,rax
    0x218583e: lea    rdi,[rsp+0x8]
    0x2185843: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2185848: jmp    218584d
    0x218584a: mov    rbx,rax
    0x218584d: lea    rdi,[rsp+0xd0]
    0x2185855: call   1f332e0 <std::__1::function<bool (GameCore::AI::Control::Handle&)>::~function()@plt>
    0x218585a: mov    rdi,rbx
    0x218585d: call   1f76d40 <_Unwind_Resume@plt>
    0x2185862: mov    rbx,rax
    0x2185865: lea    rdi,[rsp+0x8]
    0x218586a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x218586f: jmp    2185874
    0x2185871: mov    rbx,rax
    0x2185874: lea    rdi,[rsp+0x100]
    0x218587c: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2185881: mov    rdi,rbx
    0x2185884: call   1f76d40 <_Unwind_Resume@plt>
    0x2185889: mov    rbx,rax
    0x218588c: lea    rdi,[rsp+0x8]
    0x2185891: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2185896: jmp    218589b
    0x2185898: mov    rbx,rax
    0x218589b: lea    rdi,[rsp+0x130]
    0x21858a3: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x21858a8: mov    rdi,rbx
    0x21858ab: call   1f76d40 <_Unwind_Resume@plt>
    0x21858b0: mov    rbx,rax
    0x21858b3: lea    rdi,[rsp+0x8]
    0x21858b8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21858bd: jmp    21858c2
    0x21858bf: mov    rbx,rax
    0x21858c2: lea    rdi,[rsp+0x160]
    0x21858ca: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x21858cf: mov    rdi,rbx
    0x21858d2: call   1f76d40 <_Unwind_Resume@plt>
    0x21858d7: mov    rbx,rax
    0x21858da: lea    rdi,[rsp+0x8]
    0x21858df: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21858e4: jmp    21858e9
    0x21858e6: mov    rbx,rax
    0x21858e9: lea    rdi,[rsp+0x190]
    0x21858f1: call   1f26680 <std::__1::function<void (GameCore::TechTypes)>::~function()@plt>
    0x21858f6: mov    rdi,rbx
    0x21858f9: call   1f76d40 <_Unwind_Resume@plt>
    0x21858fe: jmp    2185900
    0x2185900: mov    rbx,rax
    0x2185903: lea    rdi,[rsp+0x8]
    0x2185908: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x218590d: mov    rdi,rbx
    0x2185910: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21851b0";
}
// XP2 pending 0x2186110
void GameCore::AI::Research::QueueNextTech(GameCore::TechTypes completedTech) {
    /* XP2 assembly
    0x2186110: push   rbp
    0x2186111: push   r15
    0x2186113: push   r14
    0x2186115: push   r13
    0x2186117: push   r12
    0x2186119: push   rbx
    0x218611a: sub    rsp,0xa8
    0x2186121: mov    r14d,esi
    0x2186124: mov    rbp,rdi
    0x2186127: mov    rdi,QWORD PTR [rbp+0xa0]
    0x218612e: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2186133: test   al,al
    0x2186135: jne    21863dd
    0x218613b: mov    rdi,QWORD PTR [rbp+0xa0]
    0x2186142: call   1e764c0 <GameCore::Player::Instance::EditTechs()@plt>
    0x2186147: mov    QWORD PTR [rsp+0x8],rax
    0x218614c: lea    r15,[rbp+0x208]
    0x2186153: mov    rdi,r15
    0x2186156: call   1ea56c0 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x218615b: mov    rbx,rax
    0x218615e: mov    rdi,r15
    0x2186161: call   1f83550 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2186166: mov    r12,rax
    0x2186169: mov    DWORD PTR [rsp+0x18],r14d
    0x218616e: cmp    rbx,r12
    0x2186171: mov    QWORD PTR [rsp+0x10],rbp
    0x2186176: je     21861b6
    0x2186178: mov    r14,rbx
    0x218617b: add    r14,0x50
    0x218617f: cmp    r14,r12
    0x2186182: je     21861b6
    0x2186184: lea    r13,[rsp+0x18]
    0x2186189: nop    DWORD PTR [rax+0x0]
    0x2186190: mov    rdi,r13
    0x2186193: mov    rsi,rbx
    0x2186196: mov    rdx,r14
    0x2186199: call   21872e0 <GameCore::AI::Research::QueueNextTech(GameCore::TechTypes)::$_1::operator()(GameCore::AI::TechTreeAnalysis const&, GameCore::AI::TechTreeAnalysis const&) const>
    0x218619e: mov    rbp,r14
    0x21861a1: test   al,al
    0x21861a3: jne    21861a8
    0x21861a5: mov    rbp,rbx
    0x21861a8: add    r14,0x50
    0x21861ac: mov    rbx,rbp
    0x21861af: cmp    r12,r14
    0x21861b2: jne    2186190
    0x21861b4: jmp    21861b9
    0x21861b6: mov    rbp,rbx
    0x21861b9: mov    rdi,r15
    0x21861bc: call   1f83550 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21861c1: cmp    rbp,rax
    0x21861c4: je     218624e
    0x21861ca: mov    rdi,rbp
    0x21861cd: call   1e01590 <GameCore::AI::TechTreeAnalysis::GetNumTurns() const@plt>
    0x21861d2: test   eax,eax
    0x21861d4: jle    218624e
    0x21861d6: mov    rdi,rbp
    0x21861d9: call   1e65bc0 <GameCore::AI::TechTreeAnalysis::NextTech() const@plt>
    0x21861de: mov    rdi,QWORD PTR [rsp+0x8]
    0x21861e3: mov    esi,eax
    0x21861e5: call   1fb8ef0 <GameCore::Player::Techs::CanResearch(GameCore::TechTypes) const@plt>
    0x21861ea: test   al,al
    0x21861ec: je     218624e
    0x21861ee: mov    rdi,rbp
    0x21861f1: call   1f1bdb0 <GameCore::AI::TechTreeAnalysis::GoalTech() const@plt>
    0x21861f6: mov    DWORD PTR [rsp+0x18],eax
    0x21861fa: mov    rbx,QWORD PTR [rsp+0x10]
    0x21861ff: lea    rdi,[rbx+0x248]
    0x2186206: lea    rsi,[rsp+0x18]
    0x218620b: call   1e651b0 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Research>::operator=(GameCore::TechTypes&&)@plt>
    0x2186210: mov    rdi,rbp
    0x2186213: call   1e65bc0 <GameCore::AI::TechTreeAnalysis::NextTech() const@plt>
    0x2186218: xor    edx,edx
    0x218621a: mov    rbp,QWORD PTR [rsp+0x8]
    0x218621f: mov    rdi,rbp
    0x2186222: mov    esi,eax
    0x2186224: call   1fb7080 <GameCore::Player::Techs::SetResearchingTech(GameCore::TechTypes, GameCore::Player::Techs::InsertMode)@plt>
    0x2186229: mov    rdi,rbp
    0x218622c: call   1e6ce10 <GameCore::Player::Techs::GetTurnsLeft() const@plt>
    0x2186231: mov    DWORD PTR [rsp+0x18],eax
    0x2186235: add    rbx,0x290
    0x218623c: lea    rsi,[rsp+0x18]
    0x2186241: mov    rdi,rbx
    0x2186244: call   1eef510 <FAutoVariable<int, GameCore::AI::Research>::operator=(int&&)@plt>
    0x2186249: jmp    21863dd
    0x218624e: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x2186253: mov    rdi,rax
    0x2186256: call   1e84ba0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::GetCount() const@plt>
    0x218625b: mov    r13d,eax
    0x218625e: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2186263: mov    rdx,QWORD PTR [rip+0x19963de]        # 3b1c648 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)+0x1b37408>
    0x218626a: lea    rdi,[rsp+0x90]
    0x2186272: xor    ecx,ecx
    0x2186274: mov    rsi,rax
    0x2186277: call   1f03f80 <fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short> fastdelegate::MakeDelegate<GameCore::Game::Instance, GameCore::Game::Instance, unsigned short, char const*, unsigned short>(GameCore::Game::Instance*, unsigned short (GameCore::Game::Instance::*)(unsigned short, char const*))@plt>
    0x218627c: mov    rbp,QWORD PTR [rsp+0x10]
    0x2186281: lea    r15,[rbp+0x248]
    0x2186288: mov    DWORD PTR [rsp+0x18],0xffffffff
    0x2186290: lea    rsi,[rsp+0x18]
    0x2186295: mov    rdi,r15
    0x2186298: call   1fb2a30 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Research>::operator==(GameCore::TechTypes const&) const@plt>
    0x218629d: test   al,al
    0x218629f: jne    21862c3
    0x21862a1: mov    rdi,QWORD PTR [rbp+0xa0]
    0x21862a8: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x21862ad: mov    esi,DWORD PTR [rbp+0x258]
    0x21862b3: mov    rdi,rax
    0x21862b6: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x21862bb: test   al,al
    0x21862bd: je     21863dd
    0x21862c3: lea    rbx,[rsp+0x18]
    0x21862c8: mov    rdi,rbx
    0x21862cb: call   1e7d070 <GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::WeightedVector()@plt>
    0x21862d0: mov    rdi,rbx
    0x21862d3: call   1ed3610 <GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::clear()@plt>
    0x21862d8: test   r13d,r13d
    0x21862db: je     218633a
    0x21862dd: xor    ebx,ebx
    0x21862df: lea    r12,[rsp+0x18]
    0x21862e4: lea    r14,[rsp+0x4]
    0x21862e9: nop    DWORD PTR [rax+0x0]
    0x21862f0: mov    DWORD PTR [rsp+0x4],ebx
    0x21862f4: mov    rdi,QWORD PTR [rbp+0xa0]
    0x21862fb: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2186300: mov    esi,DWORD PTR [rsp+0x4]
    0x2186304: mov    rdi,rax
    0x2186307: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x218630c: test   al,al
    0x218630e: jne    2186332
    0x2186310: mov    esi,DWORD PTR [rsp+0x4]
    0x2186314: mov    rdi,QWORD PTR [rsp+0x8]
    0x2186319: call   1fb8ef0 <GameCore::Player::Techs::CanResearch(GameCore::TechTypes) const@plt>
    0x218631e: test   al,al
    0x2186320: je     2186332
    0x2186322: mov    edx,0x1
    0x2186327: mov    rdi,r12
    0x218632a: mov    rsi,r14
    0x218632d: call   1e0f800 <GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::push_back(GameCore::TechTypes const&, int)@plt>
    0x2186332: add    ebx,0x1
    0x2186335: cmp    ebx,r13d
    0x2186338: jb     21862f0
    0x218633a: lea    rdi,[rsp+0x18]
    0x218633f: call   1e39620 <GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::size() const@plt>
    0x2186344: test   eax,eax
    0x2186346: jle    21863d3
    0x218634c: lea    rdx,[rip+0xca8642]        # 2e2e995 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x1d5>
    0x2186353: lea    rdi,[rsp+0x18]
    0x2186358: lea    rsi,[rsp+0x90]
    0x2186360: call   1ecd240 <GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::ChooseAtRandom(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)@plt>
    0x2186365: mov    DWORD PTR [rsp+0x4],eax
    0x2186369: lea    rsi,[rsp+0x4]
    0x218636e: mov    rdi,r15
    0x2186371: call   1e651b0 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Research>::operator=(GameCore::TechTypes&&)@plt>
    0x2186376: mov    rdi,QWORD PTR [rbp+0xa0]
    0x218637d: call   1e764c0 <GameCore::Player::Instance::EditTechs()@plt>
    0x2186382: mov    esi,DWORD PTR [rbp+0x258]
    0x2186388: xor    edx,edx
    0x218638a: mov    rdi,rax
    0x218638d: call   1fb7080 <GameCore::Player::Techs::SetResearchingTech(GameCore::TechTypes, GameCore::Player::Techs::InsertMode)@plt>
    0x2186392: mov    rdi,QWORD PTR [rbp+0xa0]
    0x2186399: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x218639e: mov    rdi,rax
    0x21863a1: call   1e6ce10 <GameCore::Player::Techs::GetTurnsLeft() const@plt>
    0x21863a6: mov    DWORD PTR [rsp+0x4],eax
    0x21863aa: add    rbp,0x290
    0x21863b1: lea    rsi,[rsp+0x4]
    0x21863b6: mov    rdi,rbp
    0x21863b9: call   1eef510 <FAutoVariable<int, GameCore::AI::Research>::operator=(int&&)@plt>
    0x21863be: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x21863c6: lea    rsi,[rsp+0x4]
    0x21863cb: mov    rdi,r15
    0x21863ce: call   1e651b0 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Research>::operator=(GameCore::TechTypes&&)@plt>
    0x21863d3: lea    rdi,[rsp+0x18]
    0x21863d8: call   1fb3bd0 <GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::~WeightedVector()@plt>
    0x21863dd: add    rsp,0xa8
    0x21863e4: pop    rbx
    0x21863e5: pop    r12
    0x21863e7: pop    r13
    0x21863e9: pop    r14
    0x21863eb: pop    r15
    0x21863ed: pop    rbp
    0x21863ee: ret
    0x21863ef: jmp    21863f7
    0x21863f1: jmp    21863f7
    0x21863f3: jmp    21863f7
    0x21863f5: jmp    21863f7
    0x21863f7: mov    rbx,rax
    0x21863fa: lea    rdi,[rsp+0x18]
    0x21863ff: call   1fb3bd0 <GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::~WeightedVector()@plt>
    0x2186404: mov    rdi,rbx
    0x2186407: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2186110";
}
// XP2 pending 0x2186aa0
GameCore::AI::OffTurnProcessingStatus GameCore::AI::Research::DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue) {
    /* XP2 assembly
    0x2186aa0: push   r14
    0x2186aa2: push   rbx
    0x2186aa3: push   rax
    0x2186aa4: mov    r14,rsi
    0x2186aa7: mov    rbx,rdi
    0x2186aaa: xor    eax,eax
    0x2186aac: cmp    BYTE PTR [rbx+0x140],0x0
    0x2186ab3: jne    2186adb
    0x2186ab5: lea    rdi,[rbx+0x130]
    0x2186abc: mov    BYTE PTR [rsp+0x7],0x1
    0x2186ac1: lea    rsi,[rsp+0x7]
    0x2186ac6: call   1e18ab0 <FAutoVariable<bool, GameCore::AI::Research>::operator=(bool&&)@plt>
    0x2186acb: mov    rdi,rbx
    0x2186ace: call   1e0c230 <GameCore::AI::Research::AnalyzeMilitaryTech()@plt>
    0x2186ad3: mov    rdi,r14
    0x2186ad6: call   1ec3120 <std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>::operator()() const@plt>
    0x2186adb: add    rsp,0x8
    0x2186adf: pop    rbx
    0x2186ae0: pop    r14
    0x2186ae2: ret
    */
    throw "TODO: reconstruct 0x2186aa0";
}
// XP2 pending 0x2186f00
bool GameCore::AI::Research::ReceiveContract(GameCore::AI::Control::Handle & contract) {
    /* XP2 assembly
    0x2186f00: push   r15
    0x2186f02: push   r14
    0x2186f04: push   rbx
    0x2186f05: mov    r15,rsi
    0x2186f08: mov    r14,rdi
    0x2186f0b: xor    ebx,ebx
    0x2186f0d: xor    esi,esi
    0x2186f0f: mov    rdi,r15
    0x2186f12: call   1e859f0 <GameCore::AI::Control::Handle::operator!=(GameCore::AI::Control::Contract const*) const@plt>
    0x2186f17: test   al,al
    0x2186f19: je     2186f56
    0x2186f1b: mov    rdi,r15
    0x2186f1e: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x2186f23: mov    rcx,QWORD PTR [rax]
    0x2186f26: mov    rdi,rax
    0x2186f29: mov    rsi,r14
    0x2186f2c: call   QWORD PTR [rcx+0xa0]
    0x2186f32: test   al,al
    0x2186f34: je     2186f54
    0x2186f36: add    r14,0x180
    0x2186f3d: mov    rdi,r14
    0x2186f40: call   1f906d0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2186f45: mov    rdi,rax
    0x2186f48: mov    rsi,r15
    0x2186f4b: call   1e06740 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::Control::Handle const&)@plt>
    0x2186f50: mov    bl,0x1
    0x2186f52: jmp    2186f56
    0x2186f54: xor    ebx,ebx
    0x2186f56: mov    eax,ebx
    0x2186f58: pop    rbx
    0x2186f59: pop    r14
    0x2186f5b: pop    r15
    0x2186f5d: ret
    */
    throw "TODO: reconstruct 0x2186f00";
}
// XP2 pending 0x2186af0
void GameCore::AI::Research::AnalyzeMilitaryTech() {
    /* XP2 assembly
    0x2186af0: push   r14
    0x2186af2: push   rbx
    0x2186af3: push   rax
    0x2186af4: mov    r14,rdi
    0x2186af7: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2186afc: mov    rdi,rax
    0x2186aff: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2186b04: mov    rbx,rax
    0x2186b07: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x2186b0c: mov    rdi,rax
    0x2186b0f: call   1e84ba0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::GetCount() const@plt>
    0x2186b14: lea    rsi,[r14+0x148]
    0x2186b1b: lea    rdx,[rip+0xca7ebf]        # 2e2e9e1 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x221>
    0x2186b22: mov    rdi,rbx
    0x2186b25: call   1f5f3f0 <GameCore::AI::GlobalAi::SubmitJob(Platform::Job&, char const*)@plt>
    0x2186b2a: mov    rdi,rbx
    0x2186b2d: add    rsp,0x8
    0x2186b31: pop    rbx
    0x2186b32: pop    r14
    0x2186b34: jmp    1f564d0 <GameCore::AI::GlobalAi::RunJobs()@plt>
    */
    throw "TODO: reconstruct 0x2186af0";
}
// XP2 pending 0x21866c0
void GameCore::AI::Research::UpdateTreeSearchInfo() {
    /* XP2 assembly
    0x21866c0: push   rbp
    0x21866c1: push   r15
    0x21866c3: push   r14
    0x21866c5: push   r13
    0x21866c7: push   r12
    0x21866c9: push   rbx
    0x21866ca: sub    rsp,0x18
    0x21866ce: mov    r15,rdi
    0x21866d1: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x21866d6: mov    rdi,rax
    0x21866d9: call   1e84ba0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::GetCount() const@plt>
    0x21866de: mov    ebx,eax
    0x21866e0: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x21866e5: mov    rdi,rax
    0x21866e8: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x21866ed: mov    ebp,eax
    0x21866ef: lea    r14,[r15+0x220]
    0x21866f6: mov    rdi,r14
    0x21866f9: call   1f138f0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x21866fe: mov    DWORD PTR [rsp+0xc],0x0
    0x2186706: lea    rdx,[rsp+0xc]
    0x218670b: mov    rdi,rax
    0x218670e: mov    esi,ebp
    0x2186710: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x2186715: test   ebx,ebx
    0x2186717: jle    21867c7
    0x218671d: add    r15,0x208
    0x2186724: mov    eax,ebx
    0x2186726: mov    QWORD PTR [rsp+0x10],rax
    0x218672b: xor    r13d,r13d
    0x218672e: xchg   ax,ax
    0x2186730: mov    rdi,r15
    0x2186733: mov    rsi,r13
    0x2186736: call   1efe0a0 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x218673b: mov    rdi,rax
    0x218673e: call   1e01590 <GameCore::AI::TechTreeAnalysis::GetNumTurns() const@plt>
    0x2186743: mov    r12d,eax
    0x2186746: test   r12d,r12d
    0x2186749: js     21867b8
    0x218674b: mov    rdi,r15
    0x218674e: mov    rsi,r13
    0x2186751: call   1efe0a0 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2186756: mov    rdi,rax
    0x2186759: call   1ec8690 <GameCore::AI::TechTreeAnalysis::GetNumUnits() const@plt>
    0x218675e: test   eax,eax
    0x2186760: jle    21867b8
    0x2186762: xor    ebp,ebp
    0x2186764: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2186770: mov    rdi,r14
    0x2186773: call   1f138f0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2186778: mov    rbx,rax
    0x218677b: mov    rdi,r15
    0x218677e: mov    rsi,r13
    0x2186781: call   1efe0a0 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2186786: mov    rdi,rax
    0x2186789: mov    esi,ebp
    0x218678b: call   1f53ff0 <GameCore::AI::TechTreeAnalysis::GetUnit(int) const@plt>
    0x2186790: movsxd rsi,eax
    0x2186793: mov    rdi,rbx
    0x2186796: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x218679b: mov    DWORD PTR [rax],r12d
    0x218679e: add    ebp,0x1
    0x21867a1: mov    rdi,r15
    0x21867a4: mov    rsi,r13
    0x21867a7: call   1efe0a0 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x21867ac: mov    rdi,rax
    0x21867af: call   1ec8690 <GameCore::AI::TechTreeAnalysis::GetNumUnits() const@plt>
    0x21867b4: cmp    ebp,eax
    0x21867b6: jl     2186770
    0x21867b8: add    r13,0x1
    0x21867bc: cmp    r13,QWORD PTR [rsp+0x10]
    0x21867c1: jne    2186730
    0x21867c7: add    rsp,0x18
    0x21867cb: pop    rbx
    0x21867cc: pop    r12
    0x21867ce: pop    r13
    0x21867d0: pop    r14
    0x21867d2: pop    r15
    0x21867d4: pop    rbp
    0x21867d5: ret
    */
    throw "TODO: reconstruct 0x21866c0";
}
// XP2 pending 0x2186410
void GameCore::AI::Research::LogTechScores() {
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
    throw "TODO: reconstruct 0x2186410";
}
// XP2 pending 0x2185100
void GameCore::AI::Research::InitArchive() {
    /* XP2 assembly
    0x2185100: push   r14
    0x2185102: push   rbx
    0x2185103: push   rax
    0x2185104: mov    rbx,rdi
    0x2185107: mov    rdi,QWORD PTR [rbx+0xa0]
    0x218510e: call   1f76070 <GameCore::Player::Instance::IsParticipant() const@plt>
    0x2185113: test   al,al
    0x2185115: je     2185147
    0x2185117: mov    rdi,QWORD PTR [rbx+0xa0]
    0x218511e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2185123: mov    r14,rsp
    0x2185126: xor    edx,edx
    0x2185128: mov    ecx,0x3a
    0x218512d: mov    rdi,r14
    0x2185130: mov    esi,eax
    0x2185132: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x2185137: mov    rdi,r14
    0x218513a: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x218513f: mov    rdi,rbx
    0x2185142: mov    rsi,rax
    0x2185145: jmp    218514f
    0x2185147: mov    esi,0xffffffff
    0x218514c: mov    rdi,rbx
    0x218514f: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x2185154: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2185159: mov    rbx,QWORD PTR [rax]
    0x218515c: lea    rdx,[rip+0xca9891]        # 2e2e9f4 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x234>
    0x2185163: lea    r8,[rip+0xca97e6]        # 2e2e950 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x190>
    0x218516a: mov    esi,0xa461f845
    0x218516f: xor    ecx,ecx
    0x2185171: mov    rdi,rax
    0x2185174: call   QWORD PTR [rbx+0x40]
    0x2185177: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x218517c: mov    rbx,rax
    0x218517f: mov    rax,QWORD PTR [rbx]
    0x2185182: mov    r14,QWORD PTR [rax+0x28]
    0x2185186: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x218518b: mov    rcx,QWORD PTR [rax]
    0x218518e: mov    esi,0x10b39140
    0x2185193: mov    rdi,rax
    0x2185196: call   QWORD PTR [rcx+0x20]
    0x2185199: movzx  edx,al
    0x218519c: mov    esi,0xa461f845
    0x21851a1: mov    rdi,rbx
    0x21851a4: call   r14
    0x21851a7: add    rsp,0x8
    0x21851ab: pop    rbx
    0x21851ac: pop    r14
    0x21851ae: ret
    */
    throw "TODO: reconstruct 0x2185100";
}
// XP2 pending 0x2183e40
void GameCore::AI::Research::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2183e40: push   r15
    0x2183e42: push   r14
    0x2183e44: push   r12
    0x2183e46: push   rbx
    0x2183e47: sub    rsp,0x18
    0x2183e4b: mov    r14,rsi
    0x2183e4e: mov    rbx,rdi
    0x2183e51: lea    rsi,[rsp+0x10]
    0x2183e56: mov    rdi,r14
    0x2183e59: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x2183e5e: lea    rsi,[rsp+0x14]
    0x2183e63: mov    rdi,r14
    0x2183e66: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2183e6b: mov    edi,DWORD PTR [rsp+0x14]
    0x2183e6f: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2183e74: mov    QWORD PTR [rbx+0xa0],rax
    0x2183e7b: mov    rdi,rbx
    0x2183e7e: mov    rsi,rax
    0x2183e81: call   1e3b9b0 <GameCore::AI::Research::InitializeLists(GameCore::Player::Instance const*)@plt>
    0x2183e86: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x2183e8b: mov    rdi,r14
    0x2183e8e: mov    rsi,rax
    0x2183e91: call   1f874b0 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x2183e96: mov    DWORD PTR [rsp+0x8],eax
    0x2183e9a: lea    rdi,[rbx+0x248]
    0x2183ea1: lea    rsi,[rsp+0x8]
    0x2183ea6: call   1e651b0 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Research>::operator=(GameCore::TechTypes&&)@plt>
    0x2183eab: lea    r15,[rbx+0x220]
    0x2183eb2: cmp    DWORD PTR [rsp+0x10],0x1
    0x2183eb7: ja     2183f0a
    0x2183eb9: mov    rdi,r14
    0x2183ebc: mov    rsi,r15
    0x2183ebf: call   1f50d10 <Serialization::IStream& operator>><Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>(Serialization::IStream&, FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>&)@plt>
    0x2183ec4: lea    r12,[rbx+0x260]
    0x2183ecb: mov    rdi,r14
    0x2183ece: mov    rsi,r12
    0x2183ed1: call   1f59240 <Serialization::IStream& operator>><GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>, GameCore::AI::Research>(Serialization::IStream&, FAutoVariable<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>, GameCore::AI::Research>&)@plt>
    0x2183ed6: mov    rdi,r15
    0x2183ed9: call   1f138f0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2183ede: mov    r15,rax
    0x2183ee1: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2183ee6: mov    rdi,rax
    0x2183ee9: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x2183eee: mov    esi,eax
    0x2183ef0: mov    rdi,r15
    0x2183ef3: call   1ed1a20 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2183ef8: mov    rdi,r12
    0x2183efb: call   1e22b10 <FAutoVariable<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>, GameCore::AI::Research>::edit()@plt>
    0x2183f00: mov    rdi,rax
    0x2183f03: call   1e90330 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>::Reset()@plt>
    0x2183f08: jmp    2183f3f
    0x2183f0a: mov    rdi,r15
    0x2183f0d: call   1f138f0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2183f12: mov    rdi,rax
    0x2183f15: call   1eebea0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x2183f1a: mov    r15,rax
    0x2183f1d: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2183f22: mov    rdi,r14
    0x2183f25: mov    rsi,r15
    0x2183f28: mov    rdx,rax
    0x2183f2b: call   1f17e80 <bool Serialization::ReadIndexHashArray<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Serialization::IStream&, int*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x2183f30: lea    rsi,[rbx+0x260]
    0x2183f37: mov    rdi,r14
    0x2183f3a: call   1f59240 <Serialization::IStream& operator>><GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>, GameCore::AI::Research>(Serialization::IStream&, FAutoVariable<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>, GameCore::AI::Research>&)@plt>
    0x2183f3f: lea    rdi,[rbx+0x1f8]
    0x2183f46: call   1e5c5f0 <FAutoVariable<Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>::edit()@plt>
    0x2183f4b: mov    rdi,rax
    0x2183f4e: call   1e04120 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x2183f53: mov    r15,rax
    0x2183f56: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x2183f5b: mov    rdi,r14
    0x2183f5e: mov    rsi,r15
    0x2183f61: mov    rdx,rax
    0x2183f64: call   1f50940 <bool Serialization::ReadIndexHashArray<GameCore::AI::TechTreeAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Serialization::IStream&, GameCore::AI::TechTreeAnalysis*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x2183f69: lea    rdi,[rbx+0x148]
    0x2183f70: call   1e9c3b0 <GameCore::AI::TechAnalyzer::SetUpdated()@plt>
    0x2183f75: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2183f7c: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x2183f81: lea    rdi,[rbx+0x130]
    0x2183f88: call   1e48910 <FAutoVariable<bool, GameCore::AI::Research>::edit()@plt>
    0x2183f8d: mov    edx,DWORD PTR [rsp+0x10]
    0x2183f91: mov    DWORD PTR [rsp+0x8],0x3
    0x2183f99: mov    BYTE PTR [rsp+0xc],0x0
    0x2183f9e: lea    rcx,[rsp+0x8]
    0x2183fa3: lea    r8,[rsp+0xc]
    0x2183fa8: mov    rdi,r14
    0x2183fab: mov    rsi,rax
    0x2183fae: call   1e5ab10 <Serialization::IStream& Serialization::ReadVersioned<bool, bool>(Serialization::IStream&, bool&, int, int&&, bool&&)@plt>
    0x2183fb3: lea    rsi,[rbx+0x180]
    0x2183fba: mov    rdi,r14
    0x2183fbd: call   1e8b4f0 <Serialization::IStream& operator>><Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>(Serialization::IStream&, FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>&)@plt>
    0x2183fc2: lea    rsi,[rbx+0x1a8]
    0x2183fc9: mov    rdi,r14
    0x2183fcc: call   1ee6cf0 <Serialization::IStream& operator>><GameCore::AI::BoostManager, GameCore::AI::Research>(Serialization::IStream&, FAutoVariable<GameCore::AI::BoostManager, GameCore::AI::Research>&)@plt>
    0x2183fd1: lea    rsi,[rbx+0x290]
    0x2183fd8: mov    edx,DWORD PTR [rsp+0x10]
    0x2183fdc: mov    DWORD PTR [rsp+0x8],0x4
    0x2183fe4: mov    DWORD PTR [rsp+0xc],0x0
    0x2183fec: lea    rcx,[rsp+0x8]
    0x2183ff1: lea    r8,[rsp+0xc]
    0x2183ff6: mov    rdi,r14
    0x2183ff9: call   1faf340 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<int, GameCore::AI::Research>, int>(Serialization::IStream&, FAutoVariable<int, GameCore::AI::Research>&, int, int&&, int&&)@plt>
    0x2183ffe: mov    rdi,rbx
    0x2184001: call   1f38750 <GameCore::AI::Research::InitArchive()@plt>
    0x2184006: mov    BYTE PTR [rbx+0x98],0x1
    0x218400d: add    rsp,0x18
    0x2184011: pop    rbx
    0x2184012: pop    r12
    0x2184014: pop    r14
    0x2184016: pop    r15
    0x2184018: ret
    */
    throw "TODO: reconstruct 0x2183e40";
}
// XP2 pending 0x2183d20
void GameCore::AI::Research::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x2183d20: push   rbp
    0x2183d21: push   r14
    0x2183d23: push   rbx
    0x2183d24: sub    rsp,0x10
    0x2183d28: mov    rbx,rsi
    0x2183d2b: mov    r14,rdi
    0x2183d2e: mov    DWORD PTR [rsp+0xc],0x4
    0x2183d36: lea    rsi,[rsp+0xc]
    0x2183d3b: mov    rdi,rbx
    0x2183d3e: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x2183d43: mov    rdi,QWORD PTR [r14+0xa0]
    0x2183d4a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2183d4f: mov    DWORD PTR [rsp+0x8],eax
    0x2183d53: lea    rsi,[rsp+0x8]
    0x2183d58: mov    rdi,rbx
    0x2183d5b: call   1e8d360 <Serialization::operator<<(Serialization::OStream&, GameCore::PlayerTypes const&)@plt>
    0x2183d60: mov    ebp,DWORD PTR [r14+0x258]
    0x2183d67: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x2183d6c: mov    rdi,rbx
    0x2183d6f: mov    esi,ebp
    0x2183d71: mov    rdx,rax
    0x2183d74: call   1e4f5c0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x2183d79: lea    rdi,[r14+0x230]
    0x2183d80: call   1e6f860 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x2183d85: mov    rbp,rax
    0x2183d88: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2183d8d: mov    rdi,rbx
    0x2183d90: mov    rsi,rbp
    0x2183d93: mov    rdx,rax
    0x2183d96: call   1ec59d0 <bool Serialization::WriteIndexHashArray<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Serialization::OStream&, int const*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x2183d9b: lea    rsi,[r14+0x260]
    0x2183da2: mov    rdi,rbx
    0x2183da5: call   1f92b20 <Serialization::OStream& operator<< <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>, GameCore::AI::Research>(Serialization::OStream&, FAutoVariable<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>, GameCore::AI::Research> const&)@plt>
    0x2183daa: lea    rdi,[r14+0x208]
    0x2183db1: call   1ede980 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x2183db6: mov    rbp,rax
    0x2183db9: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x2183dbe: mov    rdi,rbx
    0x2183dc1: mov    rsi,rbp
    0x2183dc4: mov    rdx,rax
    0x2183dc7: call   1e80560 <bool Serialization::WriteIndexHashArray<GameCore::AI::TechTreeAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Serialization::OStream&, GameCore::AI::TechTreeAnalysis const*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x2183dcc: lea    rsi,[r14+0x130]
    0x2183dd3: mov    rdi,rbx
    0x2183dd6: call   1eaa700 <Serialization::OStream& operator<< <bool, GameCore::AI::Research>(Serialization::OStream&, FAutoVariable<bool, GameCore::AI::Research> const&)@plt>
    0x2183ddb: lea    rsi,[r14+0x180]
    0x2183de2: mov    rdi,rbx
    0x2183de5: call   1e160b0 <Serialization::OStream& operator<< <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research>(Serialization::OStream&, FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Research> const&)@plt>
    0x2183dea: lea    rsi,[r14+0x1a8]
    0x2183df1: mov    rdi,rbx
    0x2183df4: call   1f9ed30 <Serialization::OStream& operator<< <GameCore::AI::BoostManager, GameCore::AI::Research>(Serialization::OStream&, FAutoVariable<GameCore::AI::BoostManager, GameCore::AI::Research> const&)@plt>
    0x2183df9: lea    rsi,[r14+0x290]
    0x2183e00: mov    rdi,rbx
    0x2183e03: call   1eac8c0 <Serialization::OStream& operator<< <int, GameCore::AI::Research>(Serialization::OStream&, FAutoVariable<int, GameCore::AI::Research> const&)@plt>
    0x2183e08: add    rsp,0x10
    0x2183e0c: pop    rbx
    0x2183e0d: pop    r14
    0x2183e0f: pop    rbp
    0x2183e10: ret
    */
    throw "TODO: reconstruct 0x2183d20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::TechAnalyzer
// XP2 pending 0x218a5d0
GameCore::AI::TechAnalyzer::~TechAnalyzer() {
    /* XP2 assembly
    0x218a5d0: push   rbx
    0x218a5d1: mov    rbx,rdi
    0x218a5d4: call   1e147b0 <Platform::Job::~Job()@plt>
    0x218a5d9: mov    rdi,rbx
    0x218a5dc: pop    rbx
    0x218a5dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x218a5d0";
}
// XP2 pending 0x21849d0
GameCore::AI::TechAnalyzer::TechAnalyzer() {
    /* XP2 assembly
    0x21849d0: push   rbx
    0x21849d1: mov    rbx,rdi
    0x21849d4: call   1f4b010 <Platform::Job::Job()@plt>
    0x21849d9: mov    rax,QWORD PTR [rip+0x1983810]        # 3b081f0 <vtable for GameCore::AI::TechAnalyzer+0xe8450>
    0x21849e0: add    rax,0x10
    0x21849e4: mov    QWORD PTR [rbx],rax
    0x21849e7: mov    QWORD PTR [rbx+0x28],0x0
    0x21849ef: mov    BYTE PTR [rbx+0x30],0x0
    0x21849f3: pop    rbx
    0x21849f4: ret
    */
    throw "TODO: reconstruct 0x21849d0";
}
// XP2 pending 0x2184a00
void GameCore::AI::TechAnalyzer::Initialize(Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1, 0> > & analyzers) {
    /* XP2 assembly
    0x2184a00: mov    QWORD PTR [rdi+0x28],rsi
    0x2184a04: ret
    */
    throw "TODO: reconstruct 0x2184a00";
}
// XP2 pending 0x2184a10
void GameCore::AI::TechAnalyzer::Execute(const uint32 nThreadID) {
    /* XP2 assembly
    0x2184a10: push   r15
    0x2184a12: push   r14
    0x2184a14: push   rbx
    0x2184a15: mov    r14,rdi
    0x2184a18: mov    r15,QWORD PTR [r14+0x28]
    0x2184a1c: test   r15,r15
    0x2184a1f: je     2184a51
    0x2184a21: mov    rdi,r15
    0x2184a24: call   1ef55c0 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2184a29: mov    rbx,rax
    0x2184a2c: mov    rdi,r15
    0x2184a2f: call   1f24b90 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2184a34: mov    r15,rax
    0x2184a37: cmp    rbx,r15
    0x2184a3a: je     2184a51
    0x2184a3c: nop    DWORD PTR [rax+0x0]
    0x2184a40: mov    rdi,rbx
    0x2184a43: call   1f4e7d0 <GameCore::AI::TechTreeAnalysis::Evaluate()@plt>
    0x2184a48: add    rbx,0x50
    0x2184a4c: cmp    r15,rbx
    0x2184a4f: jne    2184a40
    0x2184a51: mov    BYTE PTR [r14+0x30],0x1
    0x2184a56: pop    rbx
    0x2184a57: pop    r14
    0x2184a59: pop    r15
    0x2184a5b: ret
    */
    throw "TODO: reconstruct 0x2184a10";
}
// XP2 pending 0x2191740
void GameCore::AI::TechAnalyzer::ResetTurn() {
    /* XP2 assembly
    0x2191740: mov    BYTE PTR [rdi+0x30],0x0
    0x2191744: ret
    */
    throw "TODO: reconstruct 0x2191740";
}
// XP2 pending 0x218a3f0
void GameCore::AI::TechAnalyzer::SetUpdated() {
    /* XP2 assembly
    0x218a3f0: mov    BYTE PTR [rdi+0x30],0x1
    0x218a3f4: ret
    */
    throw "TODO: reconstruct 0x218a3f0";
}
// XP2 pending 0x1fe7210
bool GameCore::AI::TechAnalyzer::IsUpdated() const {
    /* XP2 assembly
    0x1fe7210: mov    al,BYTE PTR [rdi+0x30]
    0x1fe7213: ret
    */
    throw "TODO: reconstruct 0x1fe7210";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::TechTreeAnalysis
// XP2 pending 0x218d860
GameCore::AI::TechTreeAnalysis::TechTreeAnalysis(const GameCore::AI::TechTreeAnalysis &) {
    /* XP2 assembly
    0x218d860: push   r15
    0x218d862: push   r14
    0x218d864: push   rbx
    0x218d865: mov    r15,rsi
    0x218d868: mov    rbx,rdi
    0x218d86b: movups xmm0,XMMWORD PTR [r15]
    0x218d86f: movups XMMWORD PTR [rbx],xmm0
    0x218d872: lea    rdi,[rbx+0x10]
    0x218d876: lea    rsi,[r15+0x10]
    0x218d87a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x218d87f: lea    rdi,[rbx+0x14]
    0x218d883: lea    rsi,[r15+0x14]
    0x218d887: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x218d88c: mov    rax,QWORD PTR [r15+0x18]
    0x218d890: mov    QWORD PTR [rbx+0x18],rax
    0x218d894: lea    r14,[rbx+0x20]
    0x218d898: lea    rsi,[r15+0x20]
    0x218d89c: mov    rdi,r14
    0x218d89f: call   1e80dc0 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x218d8a4: add    rbx,0x38
    0x218d8a8: add    r15,0x38
    0x218d8ac: mov    rdi,rbx
    0x218d8af: mov    rsi,r15
    0x218d8b2: call   1f9bf50 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x218d8b7: pop    rbx
    0x218d8b8: pop    r14
    0x218d8ba: pop    r15
    0x218d8bc: ret
    0x218d8bd: mov    rbx,rax
    0x218d8c0: mov    rdi,r14
    0x218d8c3: call   1f66f10 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x218d8c8: mov    rdi,rbx
    0x218d8cb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x218d860";
}
// XP2 pending 0x2190b20
GameCore::AI::TechTreeAnalysis & GameCore::AI::TechTreeAnalysis::operator=(const GameCore::AI::TechTreeAnalysis &) {
    /* XP2 assembly
    0x2190b20: push   r14
    0x2190b22: push   rbx
    0x2190b23: push   rax
    0x2190b24: mov    rbx,rsi
    0x2190b27: mov    r14,rdi
    0x2190b2a: movups xmm0,XMMWORD PTR [rbx]
    0x2190b2d: movups XMMWORD PTR [r14],xmm0
    0x2190b31: lea    rdi,[r14+0x10]
    0x2190b35: lea    rsi,[rbx+0x10]
    0x2190b39: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2190b3e: lea    rdi,[r14+0x14]
    0x2190b42: lea    rsi,[rbx+0x14]
    0x2190b46: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2190b4b: mov    rax,QWORD PTR [rbx+0x18]
    0x2190b4f: mov    QWORD PTR [r14+0x18],rax
    0x2190b53: lea    rdi,[r14+0x20]
    0x2190b57: lea    rsi,[rbx+0x20]
    0x2190b5b: call   1e040c0 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2190b60: lea    rdi,[r14+0x38]
    0x2190b64: add    rbx,0x38
    0x2190b68: mov    rsi,rbx
    0x2190b6b: call   1f7cbd0 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2190b70: mov    rax,r14
    0x2190b73: add    rsp,0x8
    0x2190b77: pop    rbx
    0x2190b78: pop    r14
    0x2190b7a: ret
    */
    throw "TODO: reconstruct 0x2190b20";
}
// XP2 pending 0x2184100
GameCore::AI::TechTreeAnalysis::TechTreeAnalysis() {
    /* XP2 assembly
    0x2184100: push   r14
    0x2184102: push   rbx
    0x2184103: push   rax
    0x2184104: mov    rbx,rdi
    0x2184107: mov    QWORD PTR [rbx],0xffffffffffffffff
    0x218410e: mov    QWORD PTR [rbx+0x8],0x0
    0x2184116: lea    rdi,[rbx+0x10]
    0x218411a: xor    esi,esi
    0x218411c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2184121: lea    rdi,[rbx+0x14]
    0x2184125: xor    esi,esi
    0x2184127: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x218412c: mov    WORD PTR [rbx+0x18],0x0
    0x2184132: mov    DWORD PTR [rbx+0x1c],0xffffffff
    0x2184139: lea    r14,[rbx+0x20]
    0x218413d: mov    rdi,r14
    0x2184140: call   1e66a70 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2184145: add    rbx,0x38
    0x2184149: mov    rdi,rbx
    0x218414c: call   1e32900 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2184151: add    rsp,0x8
    0x2184155: pop    rbx
    0x2184156: pop    r14
    0x2184158: ret
    0x2184159: mov    rbx,rax
    0x218415c: mov    rdi,r14
    0x218415f: call   1f66f10 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2184164: mov    rdi,rbx
    0x2184167: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2184100";
}
// XP2 pending 0x2184170
GameCore::AI::TechTreeAnalysis::~TechTreeAnalysis() {
    /* XP2 assembly
    0x2184170: push   rbx
    0x2184171: mov    rbx,rdi
    0x2184174: lea    rdi,[rbx+0x38]
    0x2184178: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x218417d: add    rbx,0x20
    0x2184181: mov    rdi,rbx
    0x2184184: pop    rbx
    0x2184185: jmp    1f66f10 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x2184170";
}
// XP2 pending 0x2184190
void GameCore::AI::TechTreeAnalysis::Initialize(GameCore::TechTypes tech, const GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x2184190: push   rbp
    0x2184191: push   r15
    0x2184193: push   r14
    0x2184195: push   r13
    0x2184197: push   r12
    0x2184199: push   rbx
    0x218419a: sub    rsp,0x18
    0x218419e: mov    r13d,esi
    0x21841a1: mov    rbp,rdi
    0x21841a4: mov    DWORD PTR [rbp+0x0],r13d
    0x21841a8: mov    rbx,rdx
    0x21841ab: mov    DWORD PTR [rbp+0x4],r13d
    0x21841af: mov    WORD PTR [rbp+0x18],0x0
    0x21841b5: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x21841ba: mov    rdi,rax
    0x21841bd: mov    esi,r13d
    0x21841c0: call   1f14090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::At(unsigned int) const@plt>
    0x21841c5: mov    rdi,rax
    0x21841c8: call   1f00300 <GameCore::Definition::Technology::IsRepeatable() const@plt>
    0x21841cd: mov    BYTE PTR [rbp+0x1b],al
    0x21841d0: mov    QWORD PTR [rbp+0x8],rbx
    0x21841d4: lea    rdi,[rbp+0x10]
    0x21841d8: xor    esi,esi
    0x21841da: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x21841df: mov    QWORD PTR [rsp+0x8],rbp
    0x21841e4: lea    rdi,[rbp+0x14]
    0x21841e8: xor    esi,esi
    0x21841ea: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x21841ef: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x21841f4: mov    rbp,rax
    0x21841f7: mov    rdi,rbp
    0x21841fa: call   1f2fb40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin() const@plt>
    0x21841ff: mov    rbx,rax
    0x2184202: mov    rdi,rbp
    0x2184205: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x218420a: mov    r15,rax
    0x218420d: cmp    rbx,r15
    0x2184210: je     2184266
    0x2184212: mov    rax,QWORD PTR [rsp+0x8]
    0x2184217: lea    r12,[rax+0x20]
    0x218421b: lea    rbp,[rsp+0x14]
    0x2184220: mov    rdi,QWORD PTR [rbx]
    0x2184223: call   1eef460 <GameCore::Definition::Unit::GetPrereqTechReference() const@plt>
    0x2184228: test   rax,rax
    0x218422b: je     218425d
    0x218422d: mov    rdi,QWORD PTR [rbx]
    0x2184230: call   1eef460 <GameCore::Definition::Unit::GetPrereqTechReference() const@plt>
    0x2184235: mov    rdi,rax
    0x2184238: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x218423d: mov    rcx,QWORD PTR [rsp+0x8]
    0x2184242: cmp    eax,DWORD PTR [rcx]
    0x2184244: jne    218425d
    0x2184246: mov    rdi,QWORD PTR [rbx]
    0x2184249: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x218424e: mov    DWORD PTR [rsp+0x14],eax
    0x2184252: mov    rdi,r12
    0x2184255: mov    rsi,rbp
    0x2184258: call   1f761c0 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::UnitTypes&&)@plt>
    0x218425d: add    rbx,0x8
    0x2184261: cmp    r15,rbx
    0x2184264: jne    2184220
    0x2184266: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x218426b: mov    rbp,rax
    0x218426e: mov    rdi,rbp
    0x2184271: call   1eceb00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin() const@plt>
    0x2184276: mov    rbx,rax
    0x2184279: mov    rdi,rbp
    0x218427c: call   1e09660 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end() const@plt>
    0x2184281: mov    r15,rax
    0x2184284: cmp    rbx,r15
    0x2184287: je     21842ee
    0x2184289: mov    rax,QWORD PTR [rsp+0x8]
    0x218428e: lea    r12,[rax+0x38]
    0x2184292: lea    rbp,[rsp+0x10]
    0x2184297: nop    WORD PTR [rax+rax*1+0x0]
    0x21842a0: mov    rdi,QWORD PTR [rbx]
    0x21842a3: call   1e02420 <GameCore::Definition::Building::GetPrereqTechReference() const@plt>
    0x21842a8: test   rax,rax
    0x21842ab: je     21842e5
    0x21842ad: mov    rdi,QWORD PTR [rbx]
    0x21842b0: call   1e02420 <GameCore::Definition::Building::GetPrereqTechReference() const@plt>
    0x21842b5: mov    rdi,rax
    0x21842b8: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x21842bd: mov    rcx,QWORD PTR [rsp+0x8]
    0x21842c2: cmp    eax,DWORD PTR [rcx]
    0x21842c4: jne    21842e5
    0x21842c6: mov    rdi,QWORD PTR [rbx]
    0x21842c9: call   1e02420 <GameCore::Definition::Building::GetPrereqTechReference() const@plt>
    0x21842ce: mov    rdi,rax
    0x21842d1: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x21842d6: mov    DWORD PTR [rsp+0x10],eax
    0x21842da: mov    rdi,r12
    0x21842dd: mov    rsi,rbp
    0x21842e0: call   1e01730 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::BuildingTypes&&)@plt>
    0x21842e5: add    rbx,0x8
    0x21842e9: cmp    r15,rbx
    0x21842ec: jne    21842a0
    0x21842ee: mov    rax,QWORD PTR [rsp+0x8]
    0x21842f3: mov    BYTE PTR [rax+0x1a],0x1
    0x21842f7: call   1f5c360 <GameCore::Game::Techs::Get()@plt>
    0x21842fc: mov    r15,rax
    0x21842ff: mov    rdi,r15
    0x2184302: call   1e2f8d0 <GameCore::Game::Techs::begin() const@plt>
    0x2184307: mov    rbx,rax
    0x218430a: mov    rdi,r15
    0x218430d: call   1ebbc70 <GameCore::Game::Techs::end() const@plt>
    0x2184312: mov    r12,rax
    0x2184315: cmp    rbx,r12
    0x2184318: jne    2184329
    0x218431a: jmp    2184384
    0x218431c: nop    DWORD PTR [rax+0x0]
    0x2184320: add    rbx,0x4
    0x2184324: cmp    rbx,r12
    0x2184327: je     2184384
    0x2184329: mov    esi,DWORD PTR [rbx]
    0x218432b: mov    rdi,r15
    0x218432e: call   1e47180 <GameCore::Game::Techs::GetTechPrerequisites(GameCore::TechTypes) const@plt>
    0x2184333: mov    r14,rax
    0x2184336: mov    rdi,r14
    0x2184339: call   1e0ed30 <eastl::vector<GameCore::TechTypes, eastl::allocator>::begin() const@plt>
    0x218433e: mov    rbp,rax
    0x2184341: mov    rdi,r14
    0x2184344: call   1f7d9b0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::end() const@plt>
    0x2184349: cmp    rbp,rax
    0x218434c: je     2184379
    0x218434e: xchg   ax,ax
    0x2184350: cmp    DWORD PTR [rbp+0x0],r13d
    0x2184354: je     2184370
    0x2184356: add    rbp,0x4
    0x218435a: cmp    rax,rbp
    0x218435d: jne    2184350
    0x218435f: jmp    2184379
    0x2184361: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2184370: mov    rax,QWORD PTR [rsp+0x8]
    0x2184375: mov    BYTE PTR [rax+0x1a],0x0
    0x2184379: mov    rax,QWORD PTR [rsp+0x8]
    0x218437e: cmp    BYTE PTR [rax+0x1a],0x0
    0x2184382: jne    2184320
    0x2184384: add    rsp,0x18
    0x2184388: pop    rbx
    0x2184389: pop    r12
    0x218438b: pop    r13
    0x218438d: pop    r14
    0x218438f: pop    r15
    0x2184391: pop    rbp
    0x2184392: ret
    */
    throw "TODO: reconstruct 0x2184190";
}
// XP2 pending 0x21843a0
void GameCore::AI::TechTreeAnalysis::Reset() {
    /* XP2 assembly
    0x21843a0: push   rbx
    0x21843a1: mov    rbx,rdi
    0x21843a4: mov    DWORD PTR [rbx+0x1c],0xffffffff
    0x21843ab: lea    rdi,[rbx+0x20]
    0x21843af: call   1eb7580 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x21843b4: add    rbx,0x38
    0x21843b8: mov    rdi,rbx
    0x21843bb: pop    rbx
    0x21843bc: jmp    1f63360 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    */
    throw "TODO: reconstruct 0x21843a0";
}
// XP2 pending 0x21843d0
void GameCore::AI::TechTreeAnalysis::Evaluate() {
    /* XP2 assembly
    0x21843d0: push   rbp
    0x21843d1: push   r15
    0x21843d3: push   r14
    0x21843d5: push   r13
    0x21843d7: push   r12
    0x21843d9: push   rbx
    0x21843da: sub    rsp,0x78
    0x21843de: mov    r12,rdi
    0x21843e1: mov    eax,DWORD PTR [r12]
    0x21843e5: mov    DWORD PTR [r12+0x4],eax
    0x21843ea: mov    rdi,QWORD PTR [r12+0x8]
    0x21843ef: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x21843f4: mov    rbx,rax
    0x21843f7: call   1f5c360 <GameCore::Game::Techs::Get()@plt>
    0x21843fc: mov    QWORD PTR [rsp+0x30],rax
    0x2184401: mov    DWORD PTR [r12+0x1c],0xffffffff
    0x218440a: mov    QWORD PTR [rsp+0x18],rbx
    0x218440f: mov    rdi,rbx
    0x2184412: call   1f1bdd0 <GameCore::Player::Techs::GetResearchQueue() const@plt>
    0x2184417: mov    rdi,rax
    0x218441a: call   1f9e040 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::Front() const@plt>
    0x218441f: test   rax,rax
    0x2184422: je     2184486
    0x2184424: mov    eax,DWORD PTR [rax]
    0x2184426: mov    DWORD PTR [rsp+0x14],eax
    0x218442a: cmp    BYTE PTR [r12+0x19],0x0
    0x2184430: je     2184496
    0x2184432: cmp    BYTE PTR [r12+0x1b],0x0
    0x2184438: jne    21844b1
    0x218443a: cmp    BYTE PTR [r12+0x18],0x0
    0x2184440: jne    2184454
    0x2184442: mov    esi,DWORD PTR [r12]
    0x2184446: mov    rdi,QWORD PTR [rsp+0x18]
    0x218444b: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x2184450: test   al,al
    0x2184452: je     21844b1
    0x2184454: mov    BYTE PTR [r12+0x18],0x1
    0x218445a: lea    rdi,[r12+0x10]
    0x218445f: xor    esi,esi
    0x2184461: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2184466: lea    rsi,[r12+0x10]
    0x218446b: add    r12,0x14
    0x218446f: mov    rdi,r12
    0x2184472: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2184477: add    rsp,0x78
    0x218447b: pop    rbx
    0x218447c: pop    r12
    0x218447e: pop    r13
    0x2184480: pop    r14
    0x2184482: pop    r15
    0x2184484: pop    rbp
    0x2184485: ret
    0x2184486: mov    DWORD PTR [rsp+0x14],0xffffffff
    0x218448e: cmp    BYTE PTR [r12+0x19],0x0
    0x2184494: jne    2184432
    0x2184496: mov    esi,DWORD PTR [r12]
    0x218449a: mov    rdi,QWORD PTR [rsp+0x18]
    0x218449f: call   1fb8978 <GameCore::Player::Techs::HasBoostBeenTriggered(GameCore::TechTypes) const@plt>
    0x21844a4: mov    BYTE PTR [r12+0x19],al
    0x21844a9: cmp    BYTE PTR [r12+0x1b],0x0
    0x21844af: je     218443a
    0x21844b1: lea    rbx,[rsp+0x60]
    0x21844b6: mov    rdi,rbx
    0x21844b9: call   1f402c0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21844be: mov    rdi,rbx
    0x21844c1: mov    rsi,r12
    0x21844c4: call   1e7ec70 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::TechTypes const&)@plt>
    0x21844c9: xor    r14d,r14d
    0x21844cc: lea    rbx,[rsp+0x60]
    0x21844d1: lea    r15,[rsp+0x40]
    0x21844d6: xor    ebp,ebp
    0x21844d8: mov    QWORD PTR [rsp+0x38],r12
    0x21844dd: mov    rdi,rbx
    0x21844e0: call   1f14080 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21844e5: test   eax,eax
    0x21844e7: je     218466d
    0x21844ed: mov    rdi,r15
    0x21844f0: call   1f402c0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21844f5: mov    DWORD PTR [rsp+0x28],ebp
    0x21844f9: mov    rdi,rbx
    0x21844fc: call   1ed4a70 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2184501: mov    rbp,rax
    0x2184504: mov    rdi,rbx
    0x2184507: call   1fb24e0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x218450c: mov    QWORD PTR [rsp+0x58],rax
    0x2184511: cmp    rbp,rax
    0x2184514: je     2184640
    0x218451a: mov    ebx,DWORD PTR [rbp+0x0]
    0x218451d: mov    rdi,QWORD PTR [r12+0x8]
    0x2184522: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2184527: mov    rdi,rax
    0x218452a: mov    esi,ebx
    0x218452c: call   1e81dd0 <GameCore::Player::Techs::GetTurnsLeft(GameCore::TechTypes) const@plt>
    0x2184531: mov    r15d,eax
    0x2184534: test   r15d,r15d
    0x2184537: jg     218454a
    0x2184539: xor    edx,edx
    0x218453b: mov    rdi,QWORD PTR [rsp+0x30]
    0x2184540: mov    esi,ebx
    0x2184542: call   1f4cff0 <GameCore::Game::Techs::GetTechCost(GameCore::TechTypes, bool) const@plt>
    0x2184547: mov    r15d,eax
    0x218454a: mov    rdi,QWORD PTR [r12+0x8]
    0x218454f: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2184554: mov    rdi,rax
    0x2184557: mov    esi,ebx
    0x2184559: call   1fb8ef0 <GameCore::Player::Techs::CanResearch(GameCore::TechTypes) const@plt>
    0x218455e: mov    DWORD PTR [rsp+0x2c],r14d
    0x2184563: test   al,al
    0x2184565: jne    2184620
    0x218456b: mov    rdi,QWORD PTR [rsp+0x30]
    0x2184570: mov    esi,ebx
    0x2184572: call   1e47180 <GameCore::Game::Techs::GetTechPrerequisites(GameCore::TechTypes) const@plt>
    0x2184577: mov    rbx,rax
    0x218457a: mov    rdi,rbx
    0x218457d: call   1e0ed30 <eastl::vector<GameCore::TechTypes, eastl::allocator>::begin() const@plt>
    0x2184582: mov    r12,rax
    0x2184585: mov    rdi,rbx
    0x2184588: call   1f7d9b0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::end() const@plt>
    0x218458d: mov    r14,rax
    0x2184590: cmp    r12,r14
    0x2184593: jne    21845a9
    0x2184595: jmp    2184620
    0x218459a: nop    WORD PTR [rax+rax*1+0x0]
    0x21845a0: add    r12,0x4
    0x21845a4: cmp    r12,r14
    0x21845a7: je     2184620
    0x21845a9: mov    esi,DWORD PTR [r12]
    0x21845ad: mov    DWORD PTR [rsp+0x10],esi
    0x21845b1: mov    rdi,QWORD PTR [rsp+0x18]
    0x21845b6: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x21845bb: test   al,al
    0x21845bd: jne    21845a0
    0x21845bf: lea    r13,[rsp+0x40]
    0x21845c4: mov    rdi,r13
    0x21845c7: call   1ed4a70 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21845cc: mov    rbx,rax
    0x21845cf: mov    rdi,r13
    0x21845d2: call   1fb24e0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21845d7: cmp    rbx,rax
    0x21845da: je     21845ed
    0x21845dc: mov    ecx,DWORD PTR [rsp+0x10]
    0x21845e0: cmp    DWORD PTR [rbx],ecx
    0x21845e2: je     21845ed
    0x21845e4: add    rbx,0x4
    0x21845e8: cmp    rax,rbx
    0x21845eb: jne    21845e0
    0x21845ed: lea    rdi,[rsp+0x40]
    0x21845f2: call   1fb24e0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21845f7: cmp    rbx,rax
    0x21845fa: jne    21845a0
    0x21845fc: lea    rdi,[rsp+0x40]
    0x2184601: lea    rsi,[rsp+0x10]
    0x2184606: call   1e7ec70 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::TechTypes const&)@plt>
    0x218460b: mov    eax,DWORD PTR [rsp+0x10]
    0x218460f: cmp    eax,DWORD PTR [rsp+0x14]
    0x2184613: je     21845a0
    0x2184615: mov    rcx,QWORD PTR [rsp+0x38]
    0x218461a: mov    DWORD PTR [rcx+0x4],eax
    0x218461d: jmp    21845a0
    0x218461f: nop
    0x2184620: mov    r14d,DWORD PTR [rsp+0x2c]
    0x2184625: add    r14d,r15d
    0x2184628: add    rbp,0x4
    0x218462c: cmp    rbp,QWORD PTR [rsp+0x58]
    0x2184631: mov    r12,QWORD PTR [rsp+0x38]
    0x2184636: jne    218451a
    0x218463c: nop    DWORD PTR [rax+0x0]
    0x2184640: lea    rbx,[rsp+0x60]
    0x2184645: mov    rdi,rbx
    0x2184648: lea    r15,[rsp+0x40]
    0x218464d: mov    rsi,r15
    0x2184650: call   1e8ce00 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2184655: mov    ebp,DWORD PTR [rsp+0x28]
    0x2184659: add    ebp,0x1
    0x218465c: mov    rdi,r15
    0x218465f: call   1f3a1b0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2184664: cmp    ebp,0x3
    0x2184667: jb     21844dd
    0x218466d: lea    rdi,[rsp+0x60]
    0x2184672: call   1f14080 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2184677: test   eax,eax
    0x2184679: jne    2184727
    0x218467f: xor    eax,eax
    0x2184681: test   r14d,r14d
    0x2184684: cmovns eax,r14d
    0x2184688: mov    DWORD PTR [r12+0x1c],eax
    0x218468d: mov    rdi,QWORD PTR [r12+0x8]
    0x2184692: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x2184697: lea    rdi,[rsp+0x40]
    0x218469c: mov    rsi,rax
    0x218469f: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x21846a4: mov    r14d,DWORD PTR [r12]
    0x21846a8: lea    rdi,[rsp+0x20]
    0x21846ad: lea    rsi,[rsp+0x40]
    0x21846b2: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21846b7: mov    r15d,DWORD PTR [r12+0x1c]
    0x21846bc: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21846c1: mov    rdi,rax
    0x21846c4: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21846c9: mov    esi,0x1
    0x21846ce: mov    rdi,rax
    0x21846d1: call   1fa8750 <GameCore::AI::GlobalAi::GetHorizon(GameCore::AI::ValueHorizon) const@plt>
    0x21846d6: mov    ebx,eax
    0x21846d8: mov    rbp,QWORD PTR [r12+0x8]
    0x21846dd: mov    rdi,rbp
    0x21846e0: call   1efb6e0 <GameCore::Player::Instance::GetResearchAI() const@plt>
    0x21846e5: mov    rdi,rax
    0x21846e8: call   1ea17c0 <GameCore::AI::Research::GetTechModifierAnalyzers() const@plt>
    0x21846ed: movsxd rsi,DWORD PTR [r12]
    0x21846f1: mov    rdi,rax
    0x21846f4: call   1f40ef0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x21846f9: mov    QWORD PTR [rsp],rax
    0x21846fd: lea    rdi,[rsp+0x10]
    0x2184702: lea    rdx,[rsp+0x20]
    0x2184707: mov    esi,r14d
    0x218470a: mov    ecx,r15d
    0x218470d: mov    r8d,ebx
    0x2184710: mov    r9,rbp
    0x2184713: call   1e42fc0 <GameCore::AI::ValueManager::Value(GameCore::TechTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x2184718: lea    rdi,[r12+0x10]
    0x218471d: lea    rsi,[rsp+0x10]
    0x2184722: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2184727: lea    rdi,[rsp+0x60]
    0x218472c: call   1f3a1b0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2184731: jmp    2184466
    0x2184736: jmp    218473e
    0x2184738: jmp    218473e
    0x218473a: jmp    218473e
    0x218473c: jmp    2184747
    0x218473e: mov    rbx,rax
    0x2184741: jmp    2184754
    0x2184743: jmp    2184747
    0x2184745: jmp    2184747
    0x2184747: mov    rbx,rax
    0x218474a: lea    rdi,[rsp+0x40]
    0x218474f: call   1f3a1b0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2184754: lea    rdi,[rsp+0x60]
    0x2184759: call   1f3a1b0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x218475e: mov    rdi,rbx
    0x2184761: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21843d0";
}
// XP2 pending 0x218a000
void GameCore::AI::TechTreeAnalysis::Increase(GameCore::FixedPoint amount) {
    /* XP2 assembly
    0x218a000: push   rax
    0x218a001: cmp    BYTE PTR [rdi+0x18],0x0
    0x218a005: je     218a009
    0x218a007: pop    rax
    0x218a008: ret
    0x218a009: add    rdi,0x14
    0x218a00d: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x218a012: pop    rax
    0x218a013: ret
    */
    throw "TODO: reconstruct 0x218a000";
}
// XP2 pending 0x2184770
void GameCore::AI::TechTreeAnalysis::CalculateFullValue(const Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1, 0> > & techAnalysis, bool isFavored) {
    /* XP2 assembly
    0x2184770: push   rbp
    0x2184771: push   r15
    0x2184773: push   r14
    0x2184775: push   r13
    0x2184777: push   r12
    0x2184779: push   rbx
    0x218477a: sub    rsp,0x68
    0x218477e: mov    QWORD PTR [rsp+0x20],rsi
    0x2184783: mov    r14,rdi
    0x2184786: cmp    DWORD PTR [r14+0x1c],0x0
    0x218478b: js     2184985
    0x2184791: mov    DWORD PTR [rsp+0x10],edx
    0x2184795: lea    rbx,[rsp+0x50]
    0x218479a: mov    rdi,rbx
    0x218479d: call   1f402c0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21847a2: mov    rdi,rbx
    0x21847a5: mov    rsi,r14
    0x21847a8: call   1e7ec70 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::TechTypes const&)@plt>
    0x21847ad: call   1f5c360 <GameCore::Game::Techs::Get()@plt>
    0x21847b2: mov    QWORD PTR [rsp+0x30],rax
    0x21847b7: lea    rax,[r14+0x14]
    0x21847bb: mov    QWORD PTR [rsp+0x18],rax
    0x21847c0: xor    ebx,ebx
    0x21847c2: lea    rbp,[rsp+0x50]
    0x21847c7: lea    r15,[rsp+0x8]
    0x21847cc: mov    rdi,rbp
    0x21847cf: call   1f14080 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21847d4: test   eax,eax
    0x21847d6: je     2184953
    0x21847dc: lea    rdi,[rsp+0x38]
    0x21847e1: call   1f402c0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21847e6: mov    DWORD PTR [rsp+0x14],ebx
    0x21847ea: mov    rdi,rbp
    0x21847ed: call   1ed4a70 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21847f2: mov    r12,rax
    0x21847f5: mov    rdi,rbp
    0x21847f8: call   1fb24e0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21847fd: mov    QWORD PTR [rsp+0x28],rax
    0x2184802: cmp    r12,rax
    0x2184805: je     2184920
    0x218480b: movsxd rbx,DWORD PTR [r12]
    0x218480f: cmp    ebx,DWORD PTR [r14]
    0x2184812: je     2184850
    0x2184814: mov    rdi,QWORD PTR [rsp+0x20]
    0x2184819: mov    rsi,rbx
    0x218481c: call   1efe0a0 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2184821: mov    rbp,rax
    0x2184824: xor    esi,esi
    0x2184826: mov    rdi,r15
    0x2184829: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x218482e: add    rbp,0x10
    0x2184832: mov    rdi,rbp
    0x2184835: mov    rsi,r15
    0x2184838: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x218483d: test   al,al
    0x218483f: cmovne rbp,r15
    0x2184843: mov    rdi,QWORD PTR [rsp+0x18]
    0x2184848: mov    rsi,rbp
    0x218484b: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2184850: mov    rdi,QWORD PTR [rsp+0x30]
    0x2184855: mov    esi,ebx
    0x2184857: call   1e47180 <GameCore::Game::Techs::GetTechPrerequisites(GameCore::TechTypes) const@plt>
    0x218485c: mov    rbp,rax
    0x218485f: mov    rdi,rbp
    0x2184862: call   1e0ed30 <eastl::vector<GameCore::TechTypes, eastl::allocator>::begin() const@plt>
    0x2184867: mov    rbx,rax
    0x218486a: mov    rdi,rbp
    0x218486d: call   1f7d9b0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::end() const@plt>
    0x2184872: mov    r15,rax
    0x2184875: cmp    rbx,r15
    0x2184878: lea    rbp,[rsp+0x38]
    0x218487d: je     2184909
    0x2184883: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2184890: mov    eax,DWORD PTR [rbx]
    0x2184892: mov    DWORD PTR [rsp+0x8],eax
    0x2184896: mov    rdi,QWORD PTR [r14+0x8]
    0x218489a: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x218489f: mov    esi,DWORD PTR [rsp+0x8]
    0x21848a3: mov    rdi,rax
    0x21848a6: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x21848ab: test   al,al
    0x21848ad: jne    2184900
    0x21848af: mov    rdi,rbp
    0x21848b2: call   1ed4a70 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21848b7: mov    r13,rax
    0x21848ba: mov    rdi,rbp
    0x21848bd: call   1fb24e0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21848c2: cmp    r13,rax
    0x21848c5: je     21848df
    0x21848c7: mov    ecx,DWORD PTR [rsp+0x8]
    0x21848cb: nop    DWORD PTR [rax+rax*1+0x0]
    0x21848d0: cmp    DWORD PTR [r13+0x0],ecx
    0x21848d4: je     21848df
    0x21848d6: add    r13,0x4
    0x21848da: cmp    rax,r13
    0x21848dd: jne    21848d0
    0x21848df: mov    rdi,rbp
    0x21848e2: call   1fb24e0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21848e7: cmp    r13,rax
    0x21848ea: jne    2184900
    0x21848ec: mov    rdi,rbp
    0x21848ef: lea    rsi,[rsp+0x8]
    0x21848f4: call   1e7ec70 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::TechTypes const&)@plt>
    0x21848f9: nop    DWORD PTR [rax+0x0]
    0x2184900: add    rbx,0x4
    0x2184904: cmp    rbx,r15
    0x2184907: jne    2184890
    0x2184909: add    r12,0x4
    0x218490d: cmp    r12,QWORD PTR [rsp+0x28]
    0x2184912: lea    r15,[rsp+0x8]
    0x2184917: jne    218480b
    0x218491d: nop    DWORD PTR [rax]
    0x2184920: mov    r12,r15
    0x2184923: lea    rbp,[rsp+0x50]
    0x2184928: mov    rdi,rbp
    0x218492b: lea    r15,[rsp+0x38]
    0x2184930: mov    rsi,r15
    0x2184933: call   1e8ce00 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2184938: mov    ebx,DWORD PTR [rsp+0x14]
    0x218493c: add    ebx,0x1
    0x218493f: mov    rdi,r15
    0x2184942: call   1f3a1b0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2184947: cmp    ebx,0x3
    0x218494a: mov    r15,r12
    0x218494d: jb     21847cc
    0x2184953: cmp    BYTE PTR [rsp+0x10],0x0
    0x2184958: je     218497b
    0x218495a: lea    rdi,[rsp+0x38]
    0x218495f: movss  xmm0,DWORD PTR [rip+0xc779e1]        # 2dfc348 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x98>
    0x2184967: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x218496c: lea    rsi,[rsp+0x38]
    0x2184971: mov    rdi,QWORD PTR [rsp+0x18]
    0x2184976: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x218497b: lea    rdi,[rsp+0x50]
    0x2184980: call   1f3a1b0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2184985: add    rsp,0x68
    0x2184989: pop    rbx
    0x218498a: pop    r12
    0x218498c: pop    r13
    0x218498e: pop    r14
    0x2184990: pop    r15
    0x2184992: pop    rbp
    0x2184993: ret
    0x2184994: jmp    21849a0
    0x2184996: jmp    21849a0
    0x2184998: jmp    21849a0
    0x218499a: jmp    21849a7
    0x218499c: jmp    21849a7
    0x218499e: jmp    21849a7
    0x21849a0: mov    rbx,rax
    0x21849a3: jmp    21849b4
    0x21849a5: jmp    21849a7
    0x21849a7: mov    rbx,rax
    0x21849aa: lea    rdi,[rsp+0x38]
    0x21849af: call   1f3a1b0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21849b4: lea    rdi,[rsp+0x50]
    0x21849b9: call   1f3a1b0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21849be: mov    rdi,rbx
    0x21849c1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2184770";
}
// XP2 pending 0x2189f60
bool GameCore::AI::TechTreeAnalysis::HasTech() const {
    /* XP2 assembly
    0x2189f60: mov    al,BYTE PTR [rdi+0x18]
    0x2189f63: ret
    */
    throw "TODO: reconstruct 0x2189f60";
}
// XP2 pending 0x2189dc0
bool GameCore::AI::TechTreeAnalysis::HasBoost() const {
    /* XP2 assembly
    0x2189dc0: mov    al,BYTE PTR [rdi+0x19]
    0x2189dc3: ret
    */
    throw "TODO: reconstruct 0x2189dc0";
}
// XP2 pending 0x218a5f0
bool GameCore::AI::TechTreeAnalysis::IsLeaf() const {
    /* XP2 assembly
    0x218a5f0: mov    al,BYTE PTR [rdi+0x1a]
    0x218a5f3: ret
    */
    throw "TODO: reconstruct 0x218a5f0";
}
// XP2 pending 0x2189d00
GameCore::TechTypes GameCore::AI::TechTreeAnalysis::GoalTech() const {
    /* XP2 assembly
    0x2189d00: mov    eax,DWORD PTR [rdi]
    0x2189d02: ret
    */
    throw "TODO: reconstruct 0x2189d00";
}
// XP2 pending 0x2189d70
GameCore::TechTypes GameCore::AI::TechTreeAnalysis::NextTech() const {
    /* XP2 assembly
    0x2189d70: mov    eax,DWORD PTR [rdi+0x4]
    0x2189d73: ret
    */
    throw "TODO: reconstruct 0x2189d70";
}
// XP2 pending 0x2189db0
int GameCore::AI::TechTreeAnalysis::GetNumTurns() const {
    /* XP2 assembly
    0x2189db0: mov    eax,DWORD PTR [rdi+0x1c]
    0x2189db3: ret
    */
    throw "TODO: reconstruct 0x2189db0";
}
// XP2 pending 0x2189fb0
int GameCore::AI::TechTreeAnalysis::GetNumUnits() const {
    /* XP2 assembly
    0x2189fb0: add    rdi,0x20
    0x2189fb4: jmp    1e74f50 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x2189fb0";
}
// XP2 pending 0x2189fc0
GameCore::UnitTypes GameCore::AI::TechTreeAnalysis::GetUnit(int i) const {
    /* XP2 assembly
    0x2189fc0: push   rax
    0x2189fc1: add    rdi,0x20
    0x2189fc5: movsxd rsi,esi
    0x2189fc8: call   1f11a30 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2189fcd: mov    eax,DWORD PTR [rax]
    0x2189fcf: pop    rcx
    0x2189fd0: ret
    */
    throw "TODO: reconstruct 0x2189fc0";
}
// XP2 pending 0x2190b00
GameCore::FixedPoint GameCore::AI::TechTreeAnalysis::SoloValue() const {
    /* XP2 assembly
    0x2190b00: push   rbx
    0x2190b01: mov    rbx,rdi
    0x2190b04: add    rsi,0x10
    0x2190b08: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2190b0d: mov    rax,rbx
    0x2190b10: pop    rbx
    0x2190b11: ret
    */
    throw "TODO: reconstruct 0x2190b00";
}
// XP2 pending 0x2189d20
GameCore::FixedPoint GameCore::AI::TechTreeAnalysis::Value() const {
    /* XP2 assembly
    0x2189d20: push   rbx
    0x2189d21: mov    rbx,rdi
    0x2189d24: add    rsi,0x14
    0x2189d28: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2189d2d: mov    rax,rbx
    0x2189d30: pop    rbx
    0x2189d31: ret
    */
    throw "TODO: reconstruct 0x2189d20";
}
// XP2 pending 0x2184070
AutoVariableString GameCore::AI::TechTreeAnalysis::toString() const {
    /* XP2 assembly
    0x2184070: push   rbp
    0x2184071: push   r15
    0x2184073: push   r14
    0x2184075: push   rbx
    0x2184076: push   rax
    0x2184077: mov    rbx,rsi
    0x218407a: mov    r14,rdi
    0x218407d: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2184082: mov    esi,0x80
    0x2184087: mov    rdi,r14
    0x218408a: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x218408f: mov    r15d,DWORD PTR [rbx]
    0x2184092: mov    ebp,DWORD PTR [rbx+0x4]
    0x2184095: lea    rdi,[rbx+0x10]
    0x2184099: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x218409e: cvtss2sd xmm0,xmm0
    0x21840a2: movsd  QWORD PTR [rsp],xmm0
    0x21840a7: lea    rdi,[rbx+0x14]
    0x21840ab: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x21840b0: cvtss2sd xmm1,xmm0
    0x21840b4: mov    r8d,DWORD PTR [rbx+0x1c]
    0x21840b8: lea    rsi,[rip+0xcaa7de]        # 2e2e89d <typeinfo name for GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xdd>
    0x21840bf: mov    al,0x2
    0x21840c1: mov    rdi,r14
    0x21840c4: mov    edx,r15d
    0x21840c7: mov    ecx,ebp
    0x21840c9: movsd  xmm0,QWORD PTR [rsp]
    0x21840ce: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x21840d3: mov    rax,r14
    0x21840d6: add    rsp,0x8
    0x21840da: pop    rbx
    0x21840db: pop    r14
    0x21840dd: pop    r15
    0x21840df: pop    rbp
    0x21840e0: ret
    0x21840e1: mov    rbx,rax
    0x21840e4: mov    rdi,r14
    0x21840e7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21840ec: mov    rdi,rbx
    0x21840ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2184070";
}
#endif // XP2 scaffold
