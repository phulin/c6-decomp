
#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BehaviorTree
// XP2 pending 0x26b3d60
GameCore::AI::BehaviorTree::BehaviorTree::BehaviorTree() {
    /* XP2 assembly
    0x26b3d60: push   rbp
    0x26b3d61: push   r15
    0x26b3d63: push   r14
    0x26b3d65: push   r13
    0x26b3d67: push   r12
    0x26b3d69: push   rbx
    0x26b3d6a: sub    rsp,0xc8
    0x26b3d71: mov    rbx,rdi
    0x26b3d74: lea    rsi,[rip+0x850010]        # 2f03d8b <typeinfo name for GameCore::AI::BehaviorTree::BehaviorTreeControlCallbacks+0x3b>
    0x26b3d7b: lea    rdi,[rsp+0x18]
    0x26b3d80: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x26b3d85: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x26b3d8a: lea    rdx,[rsp+0x18]
    0x26b3d8f: mov    rdi,rbx
    0x26b3d92: mov    rsi,rbx
    0x26b3d95: mov    rcx,rax
    0x26b3d98: call   1f3b4a0 <FAutoArchiveClassContainer<GameCore::AI::BehaviorTree::BehaviorTree>::FAutoArchiveClassContainer(GameCore::AI::BehaviorTree::BehaviorTree&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x26b3d9d: lea    rdi,[rsp+0x18]
    0x26b3da2: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b3da7: lea    rsi,[rip+0x84ffea]        # 2f03d98 <typeinfo name for GameCore::AI::BehaviorTree::BehaviorTreeControlCallbacks+0x48>
    0x26b3dae: lea    rdi,[rsp+0x18]
    0x26b3db3: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x26b3db8: lea    rbp,[rbx+0x98]
    0x26b3dbf: mov    DWORD PTR [rsp+0x10],0x0
    0x26b3dc7: lea    rsi,[rsp+0x18]
    0x26b3dcc: lea    rcx,[rsp+0x10]
    0x26b3dd1: xor    r8d,r8d
    0x26b3dd4: mov    rdi,rbp
    0x26b3dd7: mov    rdx,rbx
    0x26b3dda: call   1f7b460 <FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>::FAutoVariable(AutoVariableString const&, FAutoArchive&, unsigned int&&, bool)@plt>
    0x26b3ddf: lea    rdi,[rsp+0x18]
    0x26b3de4: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b3de9: lea    rsi,[rip+0x84ffb3]        # 2f03da3 <typeinfo name for GameCore::AI::BehaviorTree::BehaviorTreeControlCallbacks+0x53>
    0x26b3df0: lea    rdi,[rsp+0x18]
    0x26b3df5: mov    QWORD PTR [rsp+0xa8],rbp
    0x26b3dfd: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x26b3e02: lea    rdi,[rbx+0xb0]
    0x26b3e09: lea    rsi,[rsp+0x18]
    0x26b3e0e: mov    QWORD PTR [rsp+0x38],rdi
    0x26b3e13: mov    rdx,rbx
    0x26b3e16: call   1f01990 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x26b3e1b: lea    rdi,[rsp+0x18]
    0x26b3e20: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b3e25: lea    rsi,[rip+0x84ff85]        # 2f03db1 <typeinfo name for GameCore::AI::BehaviorTree::BehaviorTreeControlCallbacks+0x61>
    0x26b3e2c: lea    rdi,[rsp+0x18]
    0x26b3e31: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x26b3e36: lea    r15,[rbx+0xd8]
    0x26b3e3d: lea    rsi,[rsp+0x18]
    0x26b3e42: mov    rdi,r15
    0x26b3e45: mov    rdx,rbx
    0x26b3e48: call   1e6a660 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x26b3e4d: lea    rdi,[rsp+0x18]
    0x26b3e52: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b3e57: lea    rsi,[rip+0x84ff64]        # 2f03dc2 <typeinfo name for GameCore::AI::BehaviorTree::BehaviorTreeControlCallbacks+0x72>
    0x26b3e5e: lea    rdi,[rsp+0x18]
    0x26b3e63: mov    QWORD PTR [rsp+0xa0],r15
    0x26b3e6b: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x26b3e70: lea    r14,[rbx+0x100]
    0x26b3e77: lea    rsi,[rsp+0x18]
    0x26b3e7c: mov    rdi,r14
    0x26b3e7f: mov    rdx,rbx
    0x26b3e82: call   1f865d0 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x26b3e87: lea    rdi,[rsp+0x18]
    0x26b3e8c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b3e91: mov    QWORD PTR [rbx+0x128],0x0
    0x26b3e9c: lea    rsi,[rip+0x84ff2e]        # 2f03dd1 <typeinfo name for GameCore::AI::BehaviorTree::BehaviorTreeControlCallbacks+0x81>
    0x26b3ea3: lea    rdi,[rsp+0x18]
    0x26b3ea8: mov    QWORD PTR [rsp+0x98],r14
    0x26b3eb0: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x26b3eb5: lea    r12,[rbx+0x130]
    0x26b3ebc: mov    BYTE PTR [rsp+0x10],0x0
    0x26b3ec1: lea    rsi,[rsp+0x18]
    0x26b3ec6: lea    rcx,[rsp+0x10]
    0x26b3ecb: xor    r8d,r8d
    0x26b3ece: mov    rdi,r12
    0x26b3ed1: mov    rdx,rbx
    0x26b3ed4: call   1e9bcc0 <FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x26b3ed9: lea    rdi,[rsp+0x18]
    0x26b3ede: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b3ee3: lea    rsi,[rip+0x84fef2]        # 2f03ddc <typeinfo name for GameCore::AI::BehaviorTree::BehaviorTreeControlCallbacks+0x8c>
    0x26b3eea: lea    rdi,[rsp+0x18]
    0x26b3eef: mov    QWORD PTR [rsp+0x90],r12
    0x26b3ef7: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x26b3efc: lea    r13,[rbx+0x148]
    0x26b3f03: mov    BYTE PTR [rsp+0x10],0x0
    0x26b3f08: lea    rsi,[rsp+0x18]
    0x26b3f0d: lea    rcx,[rsp+0x10]
    0x26b3f12: xor    r8d,r8d
    0x26b3f15: mov    rdi,r13
    0x26b3f18: mov    rdx,rbx
    0x26b3f1b: call   1e9bcc0 <FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x26b3f20: lea    rdi,[rsp+0x18]
    0x26b3f25: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b3f2a: lea    rsi,[rip+0x84feb9]        # 2f03dea <typeinfo name for GameCore::AI::BehaviorTree::BehaviorTreeControlCallbacks+0x9a>
    0x26b3f31: lea    rdi,[rsp+0x18]
    0x26b3f36: mov    QWORD PTR [rsp+0x88],r13
    0x26b3f3e: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x26b3f43: lea    rbp,[rbx+0x160]
    0x26b3f4a: mov    BYTE PTR [rsp+0x10],0x0
    0x26b3f4f: lea    rsi,[rsp+0x18]
    0x26b3f54: lea    rcx,[rsp+0x10]
    0x26b3f59: xor    r8d,r8d
    0x26b3f5c: mov    rdi,rbp
    0x26b3f5f: mov    rdx,rbx
    0x26b3f62: call   1e9bcc0 <FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x26b3f67: lea    rdi,[rsp+0x18]
    0x26b3f6c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b3f71: lea    rsi,[rip+0x84fe83]        # 2f03dfb <typeinfo name for GameCore::AI::BehaviorTree::BehaviorTreeControlCallbacks+0xab>
    0x26b3f78: lea    rdi,[rsp+0x18]
    0x26b3f7d: mov    QWORD PTR [rsp+0x80],rbp
    0x26b3f85: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x26b3f8a: lea    rdi,[rbx+0x178]
    0x26b3f91: mov    BYTE PTR [rsp+0x10],0x1
    0x26b3f96: lea    rsi,[rsp+0x18]
    0x26b3f9b: lea    rcx,[rsp+0x10]
    0x26b3fa0: xor    r8d,r8d
    0x26b3fa3: mov    QWORD PTR [rsp+0x78],rdi
    0x26b3fa8: mov    rdx,rbx
    0x26b3fab: call   1e9bcc0 <FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x26b3fb0: lea    rdi,[rsp+0x18]
    0x26b3fb5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b3fba: lea    rsi,[rip+0x84fe4c]        # 2f03e0d <typeinfo name for GameCore::AI::BehaviorTree::BehaviorTreeControlCallbacks+0xbd>
    0x26b3fc1: lea    rdi,[rsp+0x18]
    0x26b3fc6: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x26b3fcb: lea    rdi,[rbx+0x190]
    0x26b3fd2: mov    BYTE PTR [rsp+0x10],0x0
    0x26b3fd7: lea    rsi,[rsp+0x18]
    0x26b3fdc: lea    rcx,[rsp+0x10]
    0x26b3fe1: xor    r8d,r8d
    0x26b3fe4: mov    QWORD PTR [rsp+0x70],rdi
    0x26b3fe9: mov    rdx,rbx
    0x26b3fec: call   1e9bcc0 <FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x26b3ff1: lea    rdi,[rsp+0x18]
    0x26b3ff6: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b3ffb: lea    rsi,[rip+0x7762ab]        # 2e2a2ad <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x8d>
    0x26b4002: lea    rdi,[rsp+0x18]
    0x26b4007: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x26b400c: lea    rdi,[rbx+0x1a8]
    0x26b4013: lea    rcx,[rip+0x84fd2a]        # 2f03d44 <GameCore::INVALID_ID>
    0x26b401a: lea    rsi,[rsp+0x18]
    0x26b401f: xor    r8d,r8d
    0x26b4022: mov    QWORD PTR [rsp+0x68],rdi
    0x26b4027: mov    rdx,rbx
    0x26b402a: call   1eda440 <FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>::FAutoVariable(AutoVariableString const&, FAutoArchive&, unsigned int const&, bool)@plt>
    0x26b402f: lea    rdi,[rsp+0x18]
    0x26b4034: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b4039: lea    rsi,[rip+0x84fddc]        # 2f03e1c <typeinfo name for GameCore::AI::BehaviorTree::BehaviorTreeControlCallbacks+0xcc>
    0x26b4040: lea    rdi,[rsp+0x18]
    0x26b4045: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x26b404a: lea    rdi,[rbx+0x1c0]
    0x26b4051: lea    rcx,[rip+0x84fcec]        # 2f03d44 <GameCore::INVALID_ID>
    0x26b4058: lea    rsi,[rsp+0x18]
    0x26b405d: xor    r8d,r8d
    0x26b4060: mov    QWORD PTR [rsp+0x60],rdi
    0x26b4065: mov    rdx,rbx
    0x26b4068: call   1eda440 <FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>::FAutoVariable(AutoVariableString const&, FAutoArchive&, unsigned int const&, bool)@plt>
    0x26b406d: lea    rdi,[rsp+0x18]
    0x26b4072: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b4077: lea    rsi,[rip+0x84fda7]        # 2f03e25 <typeinfo name for GameCore::AI::BehaviorTree::BehaviorTreeControlCallbacks+0xd5>
    0x26b407e: lea    rdi,[rsp+0x18]
    0x26b4083: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x26b4088: lea    rdi,[rbx+0x1d8]
    0x26b408f: mov    DWORD PTR [rsp+0x10],0xffffffff
    0x26b4097: lea    rsi,[rsp+0x18]
    0x26b409c: lea    rcx,[rsp+0x10]
    0x26b40a1: xor    r8d,r8d
    0x26b40a4: mov    QWORD PTR [rsp+0x58],rdi
    0x26b40a9: mov    rdx,rbx
    0x26b40ac: call   1ee3300 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::BehaviorTree::BehaviorTree>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::AI::Control::ControlPriority&&, bool)@plt>
    0x26b40b1: lea    rdi,[rsp+0x18]
    0x26b40b6: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b40bb: lea    rsi,[rip+0x84fd75]        # 2f03e37 <typeinfo name for GameCore::AI::BehaviorTree::BehaviorTreeControlCallbacks+0xe7>
    0x26b40c2: lea    rdi,[rsp+0x18]
    0x26b40c7: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x26b40cc: lea    rdi,[rbx+0x1f0]
    0x26b40d3: mov    DWORD PTR [rsp+0x10],0xffffffff
    0x26b40db: lea    rsi,[rsp+0x18]
    0x26b40e0: lea    rcx,[rsp+0x10]
    0x26b40e5: xor    r8d,r8d
    0x26b40e8: mov    QWORD PTR [rsp+0x50],rdi
    0x26b40ed: mov    rdx,rbx
    0x26b40f0: call   1ee3300 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::BehaviorTree::BehaviorTree>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::AI::Control::ControlPriority&&, bool)@plt>
    0x26b40f5: lea    rdi,[rsp+0x18]
    0x26b40fa: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b40ff: lea    rsi,[rip+0x84fd43]        # 2f03e49 <typeinfo name for GameCore::AI::BehaviorTree::BehaviorTreeControlCallbacks+0xf9>
    0x26b4106: lea    rdi,[rsp+0x18]
    0x26b410b: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x26b4110: lea    rdi,[rsp+0x10]
    0x26b4115: xor    esi,esi
    0x26b4117: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26b411c: lea    rdi,[rbx+0x208]
    0x26b4123: lea    rsi,[rsp+0x18]
    0x26b4128: lea    rcx,[rsp+0x10]
    0x26b412d: xor    r8d,r8d
    0x26b4130: mov    QWORD PTR [rsp+0x48],rdi
    0x26b4135: mov    rdx,rbx
    0x26b4138: call   1f8ae50 <FAutoVariable<FixedPointT<8u>, GameCore::AI::BehaviorTree::BehaviorTree>::FAutoVariable(AutoVariableString const&, FAutoArchive&, FixedPointT<8u>&&, bool)@plt>
    0x26b413d: lea    rdi,[rsp+0x18]
    0x26b4142: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b4147: lea    rdi,[rbx+0x220]
    0x26b414e: mov    rsi,rbx
    0x26b4151: call   1e5e100 <GameCore::AI::BehaviorTree::BehaviorTreeControlCallbacks::BehaviorTreeControlCallbacks(GameCore::AI::BehaviorTree::BehaviorTree*)@plt>
    0x26b4156: mov    QWORD PTR [rbx+0x230],0x0
    0x26b4161: lea    rdi,[rbx+0x238]
    0x26b4168: mov    QWORD PTR [rsp+0x40],rdi
    0x26b416d: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x26b4172: lea    rsi,[rip+0x84fcdf]        # 2f03e58 <typeinfo name for GameCore::AI::BehaviorTree::BehaviorTreeControlCallbacks+0x108>
    0x26b4179: lea    rdi,[rsp+0x18]
    0x26b417e: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x26b4183: lea    r12,[rbx+0x248]
    0x26b418a: lea    rsi,[rsp+0x18]
    0x26b418f: mov    rdi,r12
    0x26b4192: mov    rdx,rbx
    0x26b4195: call   1f357e0 <FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x26b419a: lea    rdi,[rsp+0x18]
    0x26b419f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b41a4: lea    rsi,[rip+0x84fcb9]        # 2f03e64 <typeinfo name for GameCore::AI::BehaviorTree::BehaviorTreeControlCallbacks+0x114>
    0x26b41ab: lea    rdi,[rsp+0x18]
    0x26b41b0: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x26b41b5: lea    r13,[rbx+0x260]
    0x26b41bc: lea    rsi,[rsp+0x18]
    0x26b41c1: mov    rdi,r13
    0x26b41c4: mov    rdx,rbx
    0x26b41c7: call   1f357e0 <FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x26b41cc: lea    rdi,[rsp+0x18]
    0x26b41d1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b41d6: lea    rsi,[rip+0x84fc8e]        # 2f03e6b <typeinfo name for GameCore::AI::BehaviorTree::BehaviorTreeControlCallbacks+0x11b>
    0x26b41dd: lea    rdi,[rsp+0x18]
    0x26b41e2: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x26b41e7: lea    r15,[rbx+0x278]
    0x26b41ee: lea    rsi,[rsp+0x18]
    0x26b41f3: mov    rdi,r15
    0x26b41f6: mov    rdx,rbx
    0x26b41f9: call   1e2c830 <FAutoVariable<GameCore::AI::GameModifierAnalysis, GameCore::AI::BehaviorTree::BehaviorTree>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x26b41fe: lea    rdi,[rsp+0x18]
    0x26b4203: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b4208: lea    rsi,[rip+0x84fc66]        # 2f03e75 <typeinfo name for GameCore::AI::BehaviorTree::BehaviorTreeControlCallbacks+0x125>
    0x26b420f: lea    rdi,[rsp+0x18]
    0x26b4214: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x26b4219: lea    rbp,[rbx+0x368]
    0x26b4220: lea    rcx,[rip+0x84fb1d]        # 2f03d44 <GameCore::INVALID_ID>
    0x26b4227: lea    rsi,[rsp+0x18]
    0x26b422c: xor    r8d,r8d
    0x26b422f: mov    rdi,rbp
    0x26b4232: mov    rdx,rbx
    0x26b4235: call   1eda440 <FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>::FAutoVariable(AutoVariableString const&, FAutoArchive&, unsigned int const&, bool)@plt>
    0x26b423a: lea    rdi,[rsp+0x18]
    0x26b423f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b4244: lea    rsi,[rip+0x74865e]        # 2dfc8a9 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0xd9>
    0x26b424b: lea    rdi,[rsp+0x18]
    0x26b4250: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x26b4255: lea    r14,[rbx+0x380]
    0x26b425c: lea    rsi,[rsp+0x18]
    0x26b4261: mov    rdi,r14
    0x26b4264: mov    rdx,rbx
    0x26b4267: call   1e20ce0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x26b426c: lea    rdi,[rsp+0x18]
    0x26b4271: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b4276: mov    rax,QWORD PTR [rip+0x1452843]        # 3b06ac0 <GameCore::AI::BehaviorTree::BehaviorTree::s_UpdateFunctionsInitialized-0xfac40>
    0x26b427d: cmp    BYTE PTR [rax],0x0
    0x26b4280: jne    26b4287
    0x26b4282: call   1edf5d0 <GameCore::AI::BehaviorTree::BehaviorTree::InitializeUpdateFunctions()@plt>
    0x26b4287: mov    rsi,QWORD PTR [rip+0x145bb9a]        # 3b0fe28 <GameCore::AI::BehaviorTree::BehaviorTree::SynchronizeDefinitions(FAutoVariableBase*)+0x145a208>
    0x26b428e: lea    rdi,[rsp+0xb0]
    0x26b4296: call   1e43a30 <fastdelegate::FastDelegate1<FAutoVariableBase*, void>::FastDelegate1(void (*)(FAutoVariableBase*))@plt>
    0x26b429b: lea    rsi,[rsp+0xb0]
    0x26b42a3: mov    rdi,QWORD PTR [rsp+0x38]
    0x26b42a8: call   1f71290 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::SetDeltaDesyncCallback(fastdelegate::FastDelegate1<FAutoVariableBase*, void>)@plt>
    0x26b42ad: add    rsp,0xc8
    0x26b42b4: pop    rbx
    0x26b42b5: pop    r12
    0x26b42b7: pop    r13
    0x26b42b9: pop    r14
    0x26b42bb: pop    r15
    0x26b42bd: pop    rbp
    0x26b42be: ret
    0x26b42bf: mov    QWORD PTR [rsp+0x8],rax
    0x26b42c4: lea    rdi,[rsp+0x18]
    0x26b42c9: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b42ce: jmp    26b4526
    0x26b42d3: mov    QWORD PTR [rsp+0x8],rax
    0x26b42d8: jmp    26b4526
    0x26b42dd: mov    QWORD PTR [rsp+0x8],rax
    0x26b42e2: lea    rdi,[rsp+0x18]
    0x26b42e7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b42ec: jmp    26b452e
    0x26b42f1: mov    QWORD PTR [rsp+0x8],rax
    0x26b42f6: jmp    26b452e
    0x26b42fb: mov    QWORD PTR [rsp+0x8],rax
    0x26b4300: lea    rdi,[rsp+0x18]
    0x26b4305: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b430a: jmp    26b4536
    0x26b430f: mov    QWORD PTR [rsp+0x8],rax
    0x26b4314: jmp    26b4536
    0x26b4319: mov    QWORD PTR [rsp+0x8],rax
    0x26b431e: lea    rdi,[rsp+0x18]
    0x26b4323: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b4328: jmp    26b453e
    0x26b432d: mov    QWORD PTR [rsp+0x8],rax
    0x26b4332: jmp    26b453e
    0x26b4337: mov    QWORD PTR [rsp+0x8],rax
    0x26b433c: lea    rdi,[rsp+0x18]
    0x26b4341: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b4346: jmp    26b4546
    0x26b434b: mov    QWORD PTR [rsp+0x8],rax
    0x26b4350: jmp    26b4546
    0x26b4355: mov    QWORD PTR [rsp+0x8],rax
    0x26b435a: jmp    26b4550
    0x26b435f: mov    QWORD PTR [rsp+0x8],rax
    0x26b4364: jmp    26b455a
    0x26b4369: mov    QWORD PTR [rsp+0x8],rax
    0x26b436e: lea    rdi,[rsp+0x18]
    0x26b4373: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b4378: jmp    26b4564
    0x26b437d: mov    QWORD PTR [rsp+0x8],rax
    0x26b4382: jmp    26b4564
    0x26b4387: mov    QWORD PTR [rsp+0x8],rax
    0x26b438c: lea    rdi,[rsp+0x18]
    0x26b4391: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b4396: jmp    26b456e
    0x26b439b: mov    QWORD PTR [rsp+0x8],rax
    0x26b43a0: jmp    26b456e
    0x26b43a5: mov    QWORD PTR [rsp+0x8],rax
    0x26b43aa: lea    rdi,[rsp+0x18]
    0x26b43af: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b43b4: jmp    26b4578
    0x26b43b9: mov    QWORD PTR [rsp+0x8],rax
    0x26b43be: jmp    26b4578
    0x26b43c3: mov    QWORD PTR [rsp+0x8],rax
    0x26b43c8: lea    rdi,[rsp+0x18]
    0x26b43cd: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b43d2: jmp    26b4582
    0x26b43d7: mov    QWORD PTR [rsp+0x8],rax
    0x26b43dc: jmp    26b4582
    0x26b43e1: mov    QWORD PTR [rsp+0x8],rax
    0x26b43e6: lea    rdi,[rsp+0x18]
    0x26b43eb: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b43f0: jmp    26b458c
    0x26b43f5: mov    QWORD PTR [rsp+0x8],rax
    0x26b43fa: jmp    26b458c
    0x26b43ff: mov    QWORD PTR [rsp+0x8],rax
    0x26b4404: lea    rdi,[rsp+0x18]
    0x26b4409: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b440e: jmp    26b4596
    0x26b4413: mov    QWORD PTR [rsp+0x8],rax
    0x26b4418: jmp    26b4596
    0x26b441d: mov    QWORD PTR [rsp+0x8],rax
    0x26b4422: lea    rdi,[rsp+0x18]
    0x26b4427: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b442c: jmp    26b45a3
    0x26b4431: mov    QWORD PTR [rsp+0x8],rax
    0x26b4436: jmp    26b45a3
    0x26b443b: mov    QWORD PTR [rsp+0x8],rax
    0x26b4440: lea    rdi,[rsp+0x18]
    0x26b4445: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b444a: jmp    26b45b0
    0x26b444f: mov    QWORD PTR [rsp+0x8],rax
    0x26b4454: jmp    26b45b0
    0x26b4459: mov    QWORD PTR [rsp+0x8],rax
    0x26b445e: lea    rdi,[rsp+0x18]
    0x26b4463: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b4468: jmp    26b45bd
    0x26b446d: mov    QWORD PTR [rsp+0x8],rax
    0x26b4472: jmp    26b45bd
    0x26b4477: mov    QWORD PTR [rsp+0x8],rax
    0x26b447c: lea    rdi,[rsp+0x18]
    0x26b4481: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b4486: jmp    26b45ca
    0x26b448b: mov    QWORD PTR [rsp+0x8],rax
    0x26b4490: jmp    26b45ca
    0x26b4495: mov    QWORD PTR [rsp+0x8],rax
    0x26b449a: lea    rdi,[rsp+0x18]
    0x26b449f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b44a4: jmp    26b45d7
    0x26b44a9: mov    QWORD PTR [rsp+0x8],rax
    0x26b44ae: jmp    26b45d7
    0x26b44b3: mov    QWORD PTR [rsp+0x8],rax
    0x26b44b8: lea    rdi,[rsp+0x18]
    0x26b44bd: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b44c2: jmp    26b45e1
    0x26b44c7: mov    QWORD PTR [rsp+0x8],rax
    0x26b44cc: jmp    26b45e1
    0x26b44d1: mov    QWORD PTR [rsp+0x8],rax
    0x26b44d6: lea    rdi,[rsp+0x18]
    0x26b44db: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b44e0: jmp    26b45ee
    0x26b44e5: mov    QWORD PTR [rsp+0x8],rax
    0x26b44ea: jmp    26b45ee
    0x26b44ef: mov    QWORD PTR [rsp+0x8],rax
    0x26b44f4: lea    rdi,[rsp+0x18]
    0x26b44f9: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b44fe: jmp    26b455a
    0x26b4500: mov    QWORD PTR [rsp+0x8],rax
    0x26b4505: lea    rdi,[rsp+0x18]
    0x26b450a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26b450f: mov    rdi,QWORD PTR [rsp+0x8]
    0x26b4514: call   1f76d40 <_Unwind_Resume@plt>
    0x26b4519: mov    QWORD PTR [rsp+0x8],rax
    0x26b451e: mov    rdi,r14
    0x26b4521: call   1e55e90 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b4526: mov    rdi,rbp
    0x26b4529: call   1ee1050 <FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b452e: mov    rdi,r15
    0x26b4531: call   1f16880 <FAutoVariable<GameCore::AI::GameModifierAnalysis, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b4536: mov    rdi,r13
    0x26b4539: call   1e531d0 <FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b453e: mov    rdi,r12
    0x26b4541: call   1e531d0 <FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b4546: mov    rdi,QWORD PTR [rsp+0x40]
    0x26b454b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26b4550: mov    rdi,QWORD PTR [rsp+0x48]
    0x26b4555: call   1e23c10 <FAutoVariable<FixedPointT<8u>, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b455a: mov    rdi,QWORD PTR [rsp+0x50]
    0x26b455f: call   1f9cf50 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b4564: mov    rdi,QWORD PTR [rsp+0x58]
    0x26b4569: call   1f9cf50 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b456e: mov    rdi,QWORD PTR [rsp+0x60]
    0x26b4573: call   1ee1050 <FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b4578: mov    rdi,QWORD PTR [rsp+0x68]
    0x26b457d: call   1ee1050 <FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b4582: mov    rdi,QWORD PTR [rsp+0x70]
    0x26b4587: call   1ef1f20 <FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b458c: mov    rdi,QWORD PTR [rsp+0x78]
    0x26b4591: call   1ef1f20 <FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b4596: mov    rdi,QWORD PTR [rsp+0x80]
    0x26b459e: call   1ef1f20 <FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b45a3: mov    rdi,QWORD PTR [rsp+0x88]
    0x26b45ab: call   1ef1f20 <FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b45b0: mov    rdi,QWORD PTR [rsp+0x90]
    0x26b45b8: call   1ef1f20 <FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b45bd: mov    rdi,QWORD PTR [rsp+0x98]
    0x26b45c5: call   1fad030 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b45ca: mov    rdi,QWORD PTR [rsp+0xa0]
    0x26b45d2: call   1f947b0 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b45d7: mov    rdi,QWORD PTR [rsp+0x38]
    0x26b45dc: call   1e8f2b0 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b45e1: mov    rdi,QWORD PTR [rsp+0xa8]
    0x26b45e9: call   1ee1050 <FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b45ee: mov    rdi,rbx
    0x26b45f1: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x26b45f6: mov    rdi,QWORD PTR [rsp+0x8]
    0x26b45fb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26b3d60";
}
// XP2 pending 0x26b5c90
GameCore::AI::BehaviorTree::BehaviorTree::~BehaviorTree() {
    /* XP2 assembly
    0x26b5c90: push   r14
    0x26b5c92: push   rbx
    0x26b5c93: push   rax
    0x26b5c94: mov    rbx,rdi
    0x26b5c97: call   1f447f0 <GameCore::AI::BehaviorTree::BehaviorTree::Uninitialize()@plt>
    0x26b5c9c: lea    rdi,[rbx+0x380]
    0x26b5ca3: call   1e55e90 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5ca8: lea    rdi,[rbx+0x368]
    0x26b5caf: call   1ee1050 <FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5cb4: lea    rdi,[rbx+0x278]
    0x26b5cbb: call   1f16880 <FAutoVariable<GameCore::AI::GameModifierAnalysis, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5cc0: lea    rdi,[rbx+0x260]
    0x26b5cc7: call   1e531d0 <FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5ccc: lea    rdi,[rbx+0x248]
    0x26b5cd3: call   1e531d0 <FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5cd8: lea    rdi,[rbx+0x238]
    0x26b5cdf: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26b5ce4: lea    rdi,[rbx+0x208]
    0x26b5ceb: call   1e23c10 <FAutoVariable<FixedPointT<8u>, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5cf0: lea    rdi,[rbx+0x1f0]
    0x26b5cf7: call   1f9cf50 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5cfc: lea    rdi,[rbx+0x1d8]
    0x26b5d03: call   1f9cf50 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5d08: lea    rdi,[rbx+0x1c0]
    0x26b5d0f: call   1ee1050 <FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5d14: lea    rdi,[rbx+0x1a8]
    0x26b5d1b: call   1ee1050 <FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5d20: lea    rdi,[rbx+0x190]
    0x26b5d27: call   1ef1f20 <FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5d2c: lea    rdi,[rbx+0x178]
    0x26b5d33: call   1ef1f20 <FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5d38: lea    rdi,[rbx+0x160]
    0x26b5d3f: call   1ef1f20 <FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5d44: lea    rdi,[rbx+0x148]
    0x26b5d4b: call   1ef1f20 <FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5d50: lea    rdi,[rbx+0x130]
    0x26b5d57: call   1ef1f20 <FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5d5c: lea    rdi,[rbx+0x100]
    0x26b5d63: call   1fad030 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5d68: lea    rdi,[rbx+0xd8]
    0x26b5d6f: call   1f947b0 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5d74: lea    rdi,[rbx+0xb0]
    0x26b5d7b: call   1e8f2b0 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5d80: lea    rdi,[rbx+0x98]
    0x26b5d87: call   1ee1050 <FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5d8c: mov    rdi,rbx
    0x26b5d8f: add    rsp,0x8
    0x26b5d93: pop    rbx
    0x26b5d94: pop    r14
    0x26b5d96: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x26b5d9b: mov    r14,rax
    0x26b5d9e: lea    rdi,[rbx+0x380]
    0x26b5da5: call   1e55e90 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5daa: lea    rdi,[rbx+0x368]
    0x26b5db1: call   1ee1050 <FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5db6: lea    rdi,[rbx+0x278]
    0x26b5dbd: call   1f16880 <FAutoVariable<GameCore::AI::GameModifierAnalysis, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5dc2: lea    rdi,[rbx+0x260]
    0x26b5dc9: call   1e531d0 <FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5dce: lea    rdi,[rbx+0x248]
    0x26b5dd5: call   1e531d0 <FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5dda: lea    rdi,[rbx+0x238]
    0x26b5de1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26b5de6: lea    rdi,[rbx+0x208]
    0x26b5ded: call   1e23c10 <FAutoVariable<FixedPointT<8u>, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5df2: lea    rdi,[rbx+0x1f0]
    0x26b5df9: call   1f9cf50 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5dfe: lea    rdi,[rbx+0x1d8]
    0x26b5e05: call   1f9cf50 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5e0a: lea    rdi,[rbx+0x1c0]
    0x26b5e11: call   1ee1050 <FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5e16: lea    rdi,[rbx+0x1a8]
    0x26b5e1d: call   1ee1050 <FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5e22: lea    rdi,[rbx+0x190]
    0x26b5e29: call   1ef1f20 <FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5e2e: lea    rdi,[rbx+0x178]
    0x26b5e35: call   1ef1f20 <FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5e3a: lea    rdi,[rbx+0x160]
    0x26b5e41: call   1ef1f20 <FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5e46: lea    rdi,[rbx+0x148]
    0x26b5e4d: call   1ef1f20 <FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5e52: lea    rdi,[rbx+0x130]
    0x26b5e59: call   1ef1f20 <FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5e5e: lea    rdi,[rbx+0x100]
    0x26b5e65: call   1fad030 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5e6a: lea    rdi,[rbx+0xd8]
    0x26b5e71: call   1f947b0 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5e76: lea    rdi,[rbx+0xb0]
    0x26b5e7d: call   1e8f2b0 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5e82: lea    rdi,[rbx+0x98]
    0x26b5e89: call   1ee1050 <FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>::~FAutoVariable()@plt>
    0x26b5e8e: mov    rdi,rbx
    0x26b5e91: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x26b5e96: mov    rdi,r14
    0x26b5e99: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x26b5c90";
}
// XP2 pending 0x26b61d0
void GameCore::AI::BehaviorTree::BehaviorTree::Initialize(unsigned int numNodes, GameCore::AI::BehaviorTree::Manager & manager, bool isPrototype) {
    /* XP2 assembly
    0x26b61d0: push   rbp
    0x26b61d1: push   r15
    0x26b61d3: push   r14
    0x26b61d5: push   r13
    0x26b61d7: push   r12
    0x26b61d9: push   rbx
    0x26b61da: push   rax
    0x26b61db: mov    r14d,ecx
    0x26b61de: mov    r15,rdx
    0x26b61e1: mov    rbx,rdi
    0x26b61e4: mov    DWORD PTR [rsp],esi
    0x26b61e7: lea    rdi,[rbx+0x98]
    0x26b61ee: mov    rsi,rsp
    0x26b61f1: call   1e1d300 <void CopyAssignment<unsigned int, FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree> >(FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>&, unsigned int const&)@plt>
    0x26b61f6: mov    ebp,DWORD PTR [rbx+0xa8]
    0x26b61fc: lea    r13,[rbx+0xb0]
    0x26b6203: mov    rdi,r13
    0x26b6206: call   1f69a70 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b620b: cmp    ebp,0x0
    0x26b620e: je     26b62a8
    0x26b6214: mov    esi,DWORD PTR [rsp]
    0x26b6217: mov    rdi,rax
    0x26b621a: call   1ebccb0 <Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x26b621f: lea    r12,[rbx+0xd8]
    0x26b6226: mov    rdi,r12
    0x26b6229: call   1f53bd0 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b622e: mov    esi,DWORD PTR [rsp]
    0x26b6231: mov    rdi,rax
    0x26b6234: call   1f85cc0 <Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x26b6239: lea    rdi,[rbx+0x100]
    0x26b6240: call   1ec44e0 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b6245: mov    esi,DWORD PTR [rsp]
    0x26b6248: mov    DWORD PTR [rsp+0x4],0x0
    0x26b6250: lea    rdx,[rsp+0x4]
    0x26b6255: mov    rdi,rax
    0x26b6258: call   1e1d9a0 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned int, GameCore::AI::BehaviorTree::ACTION_STATE const&)@plt>
    0x26b625d: mov    rdi,r13
    0x26b6260: call   1f69a70 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b6265: mov    rdi,rax
    0x26b6268: call   1e13290 <Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x26b626d: mov    ecx,DWORD PTR [rsp]
    0x26b6270: imul   rdx,rcx,0xb8
    0x26b6277: xor    esi,esi
    0x26b6279: mov    rdi,rax
    0x26b627c: call   1f59c70 <memset@plt>
    0x26b6281: mov    rdi,r12
    0x26b6284: call   1f53bd0 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b6289: mov    rdi,rax
    0x26b628c: call   1ea3160 <Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x26b6291: mov    ecx,DWORD PTR [rsp]
    0x26b6294: shl    rcx,0x2
    0x26b6298: lea    rdx,[rcx+rcx*4]
    0x26b629c: xor    esi,esi
    0x26b629e: mov    rdi,rax
    0x26b62a1: call   1f59c70 <memset@plt>
    0x26b62a6: jmp    26b62d8
    0x26b62a8: mov    rdi,rax
    0x26b62ab: call   1e40790 <Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26b62b0: lea    rdi,[rbx+0xd8]
    0x26b62b7: call   1f53bd0 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b62bc: mov    rdi,rax
    0x26b62bf: call   1f90460 <Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26b62c4: lea    rdi,[rbx+0x100]
    0x26b62cb: call   1ec44e0 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b62d0: mov    rdi,rax
    0x26b62d3: call   1f12cc0 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26b62d8: mov    QWORD PTR [rbx+0x230],r15
    0x26b62df: test   r14b,r14b
    0x26b62e2: jne    26b62ec
    0x26b62e4: mov    rdi,rbx
    0x26b62e7: call   1e0b190 <GameCore::AI::BehaviorTree::BehaviorTree::InitializeSignals()@plt>
    0x26b62ec: add    rsp,0x8
    0x26b62f0: pop    rbx
    0x26b62f1: pop    r12
    0x26b62f3: pop    r13
    0x26b62f5: pop    r14
    0x26b62f7: pop    r15
    0x26b62f9: pop    rbp
    0x26b62fa: ret
    */
    throw "TODO: reconstruct 0x26b61d0";
}
// XP2 pending 0x26b63a0
void GameCore::AI::BehaviorTree::BehaviorTree::InitializePostLoad() {
    /* XP2 assembly
    0x26b63a0: push   r14
    0x26b63a2: push   rbx
    0x26b63a3: push   rax
    0x26b63a4: add    rdi,0x380
    0x26b63ab: call   1f5e390 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b63b0: mov    r14,rax
    0x26b63b3: mov    rdi,r14
    0x26b63b6: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26b63bb: mov    rbx,rax
    0x26b63be: mov    rdi,r14
    0x26b63c1: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26b63c6: mov    r14,rax
    0x26b63c9: cmp    rbx,r14
    0x26b63cc: je     26b63e1
    0x26b63ce: xchg   ax,ax
    0x26b63d0: mov    rdi,rbx
    0x26b63d3: call   1e08150 <GameCore::AI::Control::Handle::InitializePostLoad()@plt>
    0x26b63d8: add    rbx,0x10
    0x26b63dc: cmp    r14,rbx
    0x26b63df: jne    26b63d0
    0x26b63e1: add    rsp,0x8
    0x26b63e5: pop    rbx
    0x26b63e6: pop    r14
    0x26b63e8: ret
    */
    throw "TODO: reconstruct 0x26b63a0";
}
// XP2 pending 0x26b63f0
void GameCore::AI::BehaviorTree::BehaviorTree::InitializeTreeId(GameCore::IDType index) {
    /* XP2 assembly
    0x26b63f0: push   r14
    0x26b63f2: push   rbx
    0x26b63f3: sub    rsp,0x18
    0x26b63f7: mov    rbx,rdi
    0x26b63fa: mov    DWORD PTR [rsp+0xc],esi
    0x26b63fe: lea    rdi,[rbx+0x1c0]
    0x26b6405: lea    rsi,[rsp+0xc]
    0x26b640a: call   1e1d300 <void CopyAssignment<unsigned int, FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree> >(FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>&, unsigned int const&)@plt>
    0x26b640f: mov    rdi,QWORD PTR [rbx+0x230]
    0x26b6416: call   1e3e7a0 <GameCore::AI::BehaviorTree::Manager::GetOwner()@plt>
    0x26b641b: mov    rdi,rax
    0x26b641e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26b6423: mov    edx,DWORD PTR [rsp+0xc]
    0x26b6427: lea    r14,[rsp+0x10]
    0x26b642c: mov    ecx,0x3f
    0x26b6431: mov    rdi,r14
    0x26b6434: mov    esi,eax
    0x26b6436: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x26b643b: mov    rdi,r14
    0x26b643e: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x26b6443: mov    rdi,rbx
    0x26b6446: mov    rsi,rax
    0x26b6449: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x26b644e: mov    rdi,rbx
    0x26b6451: call   1f2dd40 <FAutoArchive::getHeader()@plt>
    0x26b6456: mov    esi,0x5
    0x26b645b: mov    rdi,rax
    0x26b645e: call   1f89570 <FAutoArchiveHeader::SetPriority(unsigned char)@plt>
    0x26b6463: mov    esi,0x1
    0x26b6468: mov    rdi,rbx
    0x26b646b: call   1f61e10 <FAutoArchive::SetDebugFullPayloadDeltaUnion(bool)@plt>
    0x26b6470: add    rsp,0x18
    0x26b6474: pop    rbx
    0x26b6475: pop    r14
    0x26b6477: ret
    */
    throw "TODO: reconstruct 0x26b63f0";
}
// XP2 pending 0x26b5ea0
void GameCore::AI::BehaviorTree::BehaviorTree::Uninitialize() {
    /* XP2 assembly
    0x26b5ea0: push   rbp
    0x26b5ea1: push   r15
    0x26b5ea3: push   r14
    0x26b5ea5: push   r12
    0x26b5ea7: push   rbx
    0x26b5ea8: sub    rsp,0x10
    0x26b5eac: mov    r15,rdi
    0x26b5eaf: lea    r14,[r15+0x380]
    0x26b5eb6: mov    rdi,r14
    0x26b5eb9: call   1f5e390 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b5ebe: mov    r12,rax
    0x26b5ec1: mov    rdi,r12
    0x26b5ec4: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26b5ec9: mov    rbx,rax
    0x26b5ecc: mov    rdi,r12
    0x26b5ecf: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26b5ed4: mov    r12,rax
    0x26b5ed7: cmp    rbx,r12
    0x26b5eda: je     26b5f2c
    0x26b5edc: nop    DWORD PTR [rax+0x0]
    0x26b5ee0: mov    rdi,rbx
    0x26b5ee3: call   1ee2d60 <GameCore::AI::Control::Handle::get()@plt>
    0x26b5ee8: test   rax,rax
    0x26b5eeb: je     26b5f23
    0x26b5eed: mov    rdi,rbx
    0x26b5ef0: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x26b5ef5: mov    rdi,rax
    0x26b5ef8: call   1ef2200 <GameCore::AI::Control::Contract::GetOwner() const@plt>
    0x26b5efd: mov    ebp,eax
    0x26b5eff: mov    rdi,r15
    0x26b5f02: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26b5f07: cmp    ebp,eax
    0x26b5f09: jne    26b5f23
    0x26b5f0b: mov    rdi,rbx
    0x26b5f0e: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x26b5f13: mov    rdi,rax
    0x26b5f16: call   1e3f170 <GameCore::AI::Control::Contract::CancelContract()@plt>
    0x26b5f1b: mov    rdi,rbx
    0x26b5f1e: call   1ef7d80 <GameCore::AI::Control::Handle::Release()@plt>
    0x26b5f23: add    rbx,0x10
    0x26b5f27: cmp    r12,rbx
    0x26b5f2a: jne    26b5ee0
    0x26b5f2c: mov    rdi,r14
    0x26b5f2f: call   1f5e390 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b5f34: mov    rdi,rax
    0x26b5f37: call   1f6e790 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26b5f3c: mov    rdi,QWORD PTR [r15+0x230]
    0x26b5f43: test   rdi,rdi
    0x26b5f46: je     26b5fe6
    0x26b5f4c: call   1e3e7a0 <GameCore::AI::BehaviorTree::Manager::GetOwner()@plt>
    0x26b5f51: test   rax,rax
    0x26b5f54: je     26b5fe6
    0x26b5f5a: mov    rdi,QWORD PTR [r15+0x230]
    0x26b5f61: call   1e3e7a0 <GameCore::AI::BehaviorTree::Manager::GetOwner()@plt>
    0x26b5f66: mov    rdi,rax
    0x26b5f69: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26b5f6e: mov    rbx,rax
    0x26b5f71: lea    rdi,[r15+0x1a8]
    0x26b5f78: lea    rsi,[rip+0x84ddc5]        # 2f03d44 <GameCore::INVALID_ID>
    0x26b5f7f: call   1e92ff0 <FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>::operator!=(unsigned int const&) const@plt>
    0x26b5f84: test   al,al
    0x26b5f86: je     26b5fbf
    0x26b5f88: mov    esi,DWORD PTR [r15+0x1b8]
    0x26b5f8f: mov    rdi,rbx
    0x26b5f92: call   1e870d0 <GameCore::AI::Control::Manager::Find(unsigned int)@plt>
    0x26b5f97: test   rax,rax
    0x26b5f9a: je     26b5fbf
    0x26b5f9c: mov    rdi,rax
    0x26b5f9f: call   1e9aec0 <GameCore::AI::Control::Instance::GetCallbacks() const@plt>
    0x26b5fa4: lea    rcx,[r15+0x220]
    0x26b5fab: cmp    rax,rcx
    0x26b5fae: jne    26b5fbf
    0x26b5fb0: mov    esi,DWORD PTR [r15+0x1b8]
    0x26b5fb7: mov    rdi,rbx
    0x26b5fba: call   1f11270 <GameCore::AI::Control::Manager::DestroyController(unsigned int)@plt>
    0x26b5fbf: mov    rdi,QWORD PTR [r15+0x230]
    0x26b5fc6: call   1e3e7a0 <GameCore::AI::BehaviorTree::Manager::GetOwner()@plt>
    0x26b5fcb: mov    rdi,rax
    0x26b5fce: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x26b5fd3: lea    rdi,[rax+0x1c8]
    0x26b5fda: lea    rsi,[r15+0x238]
    0x26b5fe1: call   1eacda0 <GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > > >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x26b5fe6: lea    r14,[r15+0xb0]
    0x26b5fed: mov    rdi,r14
    0x26b5ff0: call   1f69a70 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b5ff5: mov    rbp,rax
    0x26b5ff8: mov    rdi,rbp
    0x26b5ffb: call   1f2df50 <Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26b6000: mov    rbx,rax
    0x26b6003: mov    rdi,rbp
    0x26b6006: call   1e210d0 <Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26b600b: mov    r12,rax
    0x26b600e: cmp    rbx,r12
    0x26b6011: je     26b603b
    0x26b6013: sub    r12,rbx
    0x26b6016: add    rbx,0x8
    0x26b601a: nop    WORD PTR [rax+rax*1+0x0]
    0x26b6020: mov    esi,DWORD PTR [rbx-0x4]
    0x26b6023: mov    rdi,rbx
    0x26b6026: call   1fa9fc0 <GameCore::AI::BehaviorTree::NodeData::UninitializeData(GameCore::AI::BehaviorTree::NODE_TYPE)@plt>
    0x26b602b: add    rbx,0xb8
    0x26b6032: add    r12,0xffffffffffffff48
    0x26b6039: jne    26b6020
    0x26b603b: mov    rdi,r14
    0x26b603e: call   1f69a70 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b6043: mov    rdi,rax
    0x26b6046: call   1e40790 <Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26b604b: lea    rdi,[r15+0xd8]
    0x26b6052: call   1f53bd0 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b6057: mov    rdi,rax
    0x26b605a: call   1f90460 <Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26b605f: lea    rdi,[r15+0x100]
    0x26b6066: call   1ec44e0 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b606b: mov    rdi,rax
    0x26b606e: call   1f12cc0 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26b6073: mov    DWORD PTR [rsp+0xc],0x0
    0x26b607b: lea    rdi,[r15+0x98]
    0x26b6082: lea    rsi,[rsp+0xc]
    0x26b6087: call   1f3a110 <FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>::operator=(unsigned int&&)@plt>
    0x26b608c: mov    QWORD PTR [r15+0x128],0x0
    0x26b6097: mov    BYTE PTR [rsp+0xc],0x0
    0x26b609c: lea    rdi,[r15+0x130]
    0x26b60a3: lea    rsi,[rsp+0xc]
    0x26b60a8: call   1f96310 <FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>::operator=(bool&&)@plt>
    0x26b60ad: mov    BYTE PTR [rsp+0xc],0x0
    0x26b60b2: lea    rdi,[r15+0x148]
    0x26b60b9: lea    rsi,[rsp+0xc]
    0x26b60be: call   1f96310 <FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>::operator=(bool&&)@plt>
    0x26b60c3: mov    BYTE PTR [rsp+0xc],0x0
    0x26b60c8: lea    rdi,[r15+0x160]
    0x26b60cf: lea    rsi,[rsp+0xc]
    0x26b60d4: call   1f96310 <FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>::operator=(bool&&)@plt>
    0x26b60d9: mov    BYTE PTR [rsp+0xc],0x1
    0x26b60de: lea    rdi,[r15+0x178]
    0x26b60e5: lea    rsi,[rsp+0xc]
    0x26b60ea: call   1f96310 <FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>::operator=(bool&&)@plt>
    0x26b60ef: mov    BYTE PTR [rsp+0xc],0x0
    0x26b60f4: lea    rdi,[r15+0x190]
    0x26b60fb: lea    rsi,[rsp+0xc]
    0x26b6100: call   1f96310 <FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>::operator=(bool&&)@plt>
    0x26b6105: lea    rdi,[r15+0x1a8]
    0x26b610c: lea    rbx,[rip+0x84dc31]        # 2f03d44 <GameCore::INVALID_ID>
    0x26b6113: mov    rsi,rbx
    0x26b6116: call   1e1d300 <void CopyAssignment<unsigned int, FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree> >(FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>&, unsigned int const&)@plt>
    0x26b611b: lea    rdi,[r15+0x1c0]
    0x26b6122: mov    rsi,rbx
    0x26b6125: call   1e1d300 <void CopyAssignment<unsigned int, FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree> >(FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>&, unsigned int const&)@plt>
    0x26b612a: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x26b6132: lea    rdi,[r15+0x1d8]
    0x26b6139: lea    rsi,[rsp+0xc]
    0x26b613e: call   1f8c4f0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::BehaviorTree::BehaviorTree>::operator=(GameCore::AI::Control::ControlPriority&&)@plt>
    0x26b6143: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x26b614b: lea    rdi,[r15+0x1f0]
    0x26b6152: lea    rsi,[rsp+0xc]
    0x26b6157: call   1f8c4f0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::BehaviorTree::BehaviorTree>::operator=(GameCore::AI::Control::ControlPriority&&)@plt>
    0x26b615c: lea    rdi,[r15+0x248]
    0x26b6163: call   1f45bf0 <FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b6168: mov    rdi,rax
    0x26b616b: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x26b6170: lea    rdi,[r15+0x260]
    0x26b6177: call   1f45bf0 <FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b617c: mov    rdi,rax
    0x26b617f: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x26b6184: mov    QWORD PTR [r15+0x230],0x0
    0x26b618f: mov    rdi,r15
    0x26b6192: call   1ef66e0 <GameCore::AI::BehaviorTree::BehaviorTree::EditOperation()@plt>
    0x26b6197: test   rax,rax
    0x26b619a: je     26b61ba
    0x26b619c: mov    rdi,rax
    0x26b619f: call   1e22b60 <GameCore::AI::Operation::Operation::Uninitialize()@plt>
    0x26b61a4: add    r15,0x368
    0x26b61ab: lea    rsi,[rip+0x84db92]        # 2f03d44 <GameCore::INVALID_ID>
    0x26b61b2: mov    rdi,r15
    0x26b61b5: call   1e1d300 <void CopyAssignment<unsigned int, FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree> >(FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>&, unsigned int const&)@plt>
    0x26b61ba: add    rsp,0x10
    0x26b61be: pop    rbx
    0x26b61bf: pop    r12
    0x26b61c1: pop    r14
    0x26b61c3: pop    r15
    0x26b61c5: pop    rbp
    0x26b61c6: ret
    */
    throw "TODO: reconstruct 0x26b5ea0";
}
// XP2 pending 0x26b64b0
void GameCore::AI::BehaviorTree::BehaviorTree::AddToAiControl(GameCore::Player::Instance & player, GameCore::AI::Control::ControlPriority priority) {
    /* XP2 assembly
    0x26b64b0: push   r14
    0x26b64b2: push   rbx
    0x26b64b3: push   rax
    0x26b64b4: mov    r14,rdi
    0x26b64b7: mov    DWORD PTR [rsp],edx
    0x26b64ba: mov    rdi,rsi
    0x26b64bd: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26b64c2: lea    rsi,[r14+0x220]
    0x26b64c9: mov    rdi,rax
    0x26b64cc: call   1edf310 <GameCore::AI::Control::Manager::CreateController(GameCore::AI::Control::Callbacks*)@plt>
    0x26b64d1: mov    rbx,rax
    0x26b64d4: test   rbx,rbx
    0x26b64d7: je     26b6501
    0x26b64d9: mov    esi,DWORD PTR [rsp]
    0x26b64dc: mov    rdi,rbx
    0x26b64df: call   1e7d3a0 <GameCore::AI::Control::Instance::SetRunPriority(GameCore::AI::Control::ControlPriority)@plt>
    0x26b64e4: mov    rdi,rbx
    0x26b64e7: call   1f91f40 <GameCore::AI::Control::Instance::GetID() const@plt>
    0x26b64ec: mov    DWORD PTR [rsp+0x4],eax
    0x26b64f0: lea    rdi,[r14+0x1a8]
    0x26b64f7: lea    rsi,[rsp+0x4]
    0x26b64fc: call   1f3a110 <FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>::operator=(unsigned int&&)@plt>
    0x26b6501: add    r14,0x1d8
    0x26b6508: mov    rsi,rsp
    0x26b650b: mov    rdi,r14
    0x26b650e: call   1e26d10 <void CopyAssignment<GameCore::AI::Control::ControlPriority, FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::BehaviorTree::BehaviorTree> >(FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::BehaviorTree::BehaviorTree>&, GameCore::AI::Control::ControlPriority const&)@plt>
    0x26b6513: add    rsp,0x8
    0x26b6517: pop    rbx
    0x26b6518: pop    r14
    0x26b651a: ret
    */
    throw "TODO: reconstruct 0x26b64b0";
}
// XP2 pending 0x26b8400
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::BehaviorTree::GetActionState() const {
    /* XP2 assembly
    0x26b8400: push   rax
    0x26b8401: cmp    DWORD PTR [rdi+0xa8],0x0
    0x26b8408: je     26b841c
    0x26b840a: add    rdi,0x110
    0x26b8411: xor    esi,esi
    0x26b8413: call   1ec9140 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26b8418: mov    eax,DWORD PTR [rax]
    0x26b841a: pop    rcx
    0x26b841b: ret
    0x26b841c: mov    eax,0x4
    0x26b8421: pop    rcx
    0x26b8422: ret
    */
    throw "TODO: reconstruct 0x26b8400";
}
// XP2 pending 0x1fcce60
GameCore::IDType GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const {
    /* XP2 assembly
    0x1fcce60: mov    rax,rdi
    0x1fcce63: mov    rdi,QWORD PTR [rax+0x128]
    0x1fcce6a: test   rdi,rdi
    0x1fcce6d: jne    1fcce60
    0x1fcce6f: mov    eax,DWORD PTR [rax+0x1b8]
    0x1fcce75: ret
    */
    throw "TODO: reconstruct 0x1fcce60";
}
// XP2 pending 0x1fe4830
GameCore::IDType GameCore::AI::BehaviorTree::BehaviorTree::GetTreeId() const {
    /* XP2 assembly
    0x1fe4830: mov    rax,rdi
    0x1fe4833: mov    rdi,QWORD PTR [rax+0x128]
    0x1fe483a: test   rdi,rdi
    0x1fe483d: jne    1fe4830
    0x1fe483f: mov    eax,DWORD PTR [rax+0x1d0]
    0x1fe4845: ret
    */
    throw "TODO: reconstruct 0x1fe4830";
}
// XP2 pending 0x26b7760
const String::Basic & GameCore::AI::BehaviorTree::BehaviorTree::GetTreeName() const {
    /* XP2 assembly
    0x26b7760: lea    rax,[rdi+0x270]
    0x26b7767: ret
    */
    throw "TODO: reconstruct 0x26b7760";
}
// XP2 pending 0x1fe4d20
void GameCore::AI::BehaviorTree::BehaviorTree::ChangeOwnerName(const String::Basic & name) {
    /* XP2 assembly
    0x1fe4d20: add    rdi,0x248
    0x1fe4d27: jmp    1f90270 <void CopyAssignment<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree> >(FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree>&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    */
    throw "TODO: reconstruct 0x1fe4d20";
}
// XP2 pending 0x214f930
GameCore::AI::Control::ControlPriority GameCore::AI::BehaviorTree::BehaviorTree::GetRequestPriority() const {
    /* XP2 assembly
    0x214f930: mov    rax,rdi
    0x214f933: mov    rdi,QWORD PTR [rax+0x128]
    0x214f93a: test   rdi,rdi
    0x214f93d: jne    214f930
    0x214f93f: mov    eax,DWORD PTR [rax+0x1e8]
    0x214f945: ret
    */
    throw "TODO: reconstruct 0x214f930";
}
// XP2 pending 0x214eeb0
GameCore::AI::Control::ControlPriority GameCore::AI::BehaviorTree::BehaviorTree::GetRecruitPriority() const {
    /* XP2 assembly
    0x214eeb0: push   rbx
    0x214eeb1: sub    rsp,0x10
    0x214eeb5: mov    rbx,rdi
    0x214eeb8: lea    rdi,[rbx+0x1f0]
    0x214eebf: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x214eec7: lea    rsi,[rsp+0xc]
    0x214eecc: call   1e182a0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::BehaviorTree::BehaviorTree>::operator!=(GameCore::AI::Control::ControlPriority const&) const@plt>
    0x214eed1: test   al,al
    0x214eed3: je     214eedd
    0x214eed5: mov    eax,DWORD PTR [rbx+0x200]
    0x214eedb: jmp    214eee5
    0x214eedd: mov    rdi,rbx
    0x214eee0: call   1e8b7e0 <GameCore::AI::BehaviorTree::BehaviorTree::GetRequestPriority() const@plt>
    0x214eee5: add    rsp,0x10
    0x214eee9: pop    rbx
    0x214eeea: ret
    */
    throw "TODO: reconstruct 0x214eeb0";
}
// XP2 pending 0x1fe4d40
void GameCore::AI::BehaviorTree::BehaviorTree::SetRecruitPriority(GameCore::AI::Control::ControlPriority priority) {
    /* XP2 assembly
    0x1fe4d40: push   rax
    0x1fe4d41: mov    DWORD PTR [rsp+0x4],esi
    0x1fe4d45: add    rdi,0x1f0
    0x1fe4d4c: lea    rsi,[rsp+0x4]
    0x1fe4d51: call   1e26d10 <void CopyAssignment<GameCore::AI::Control::ControlPriority, FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::BehaviorTree::BehaviorTree> >(FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::BehaviorTree::BehaviorTree>&, GameCore::AI::Control::ControlPriority const&)@plt>
    0x1fe4d56: pop    rax
    0x1fe4d57: ret
    */
    throw "TODO: reconstruct 0x1fe4d40";
}
// XP2 pending 0x26d72c0
GameCore::FixedPoint GameCore::AI::BehaviorTree::BehaviorTree::GetPresentValue() const {
    /* XP2 assembly
    0x26d72c0: push   rbx
    0x26d72c1: mov    rbx,rdi
    0x26d72c4: add    rsi,0x218
    0x26d72cb: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x26d72d0: mov    rax,rbx
    0x26d72d3: pop    rbx
    0x26d72d4: ret
    */
    throw "TODO: reconstruct 0x26d72c0";
}
// XP2 pending 0x1fe4d30
void GameCore::AI::BehaviorTree::BehaviorTree::SetPresentValue(GameCore::FixedPoint value) {
    /* XP2 assembly
    0x1fe4d30: add    rdi,0x208
    0x1fe4d37: jmp    1eccbe0 <void CopyAssignment<FixedPointT<8u>, FAutoVariable<FixedPointT<8u>, GameCore::AI::BehaviorTree::BehaviorTree> >(FAutoVariable<FixedPointT<8u>, GameCore::AI::BehaviorTree::BehaviorTree>&, FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x1fe4d30";
}
// XP2 pending 0x26b6fb0
int GameCore::AI::BehaviorTree::BehaviorTree::CreateChildTree(const String::Basic & treeName, const char * tags) {
    /* XP2 assembly
    0x26b6fb0: mov    eax,0xffffffff
    0x26b6fb5: ret
    */
    throw "TODO: reconstruct 0x26b6fb0";
}
// XP2 pending 0x26b6fc0
GameCore::AI::BehaviorTree::BehaviorTree * GameCore::AI::BehaviorTree::BehaviorTree::GetChildTree(int i) {
    /* XP2 assembly
    0x26b6fc0: xor    eax,eax
    0x26b6fc2: ret
    */
    throw "TODO: reconstruct 0x26b6fc0";
}
// XP2 pending 0x26b6fd0
GameCore::AI::BehaviorTree::BehaviorTree & GameCore::AI::BehaviorTree::BehaviorTree::GetNextChild() {
    /* XP2 assembly
    0x26b6fd0: mov    rax,rdi
    0x26b6fd3: ret
    */
    throw "TODO: reconstruct 0x26b6fd0";
}
// XP2 pending 0x26b6fe0
const GameCore::AI::BehaviorTree::Blackboard & GameCore::AI::BehaviorTree::BehaviorTree::GetBlackboard() const {
    /* XP2 assembly
    0x26b6fe0: push   rax
    0x26b6fe1: mov    rdi,QWORD PTR [rdi+0x230]
    0x26b6fe8: call   1f6f5c0 <GameCore::AI::BehaviorTree::Manager::GetBlackboard() const@plt>
    0x26b6fed: pop    rcx
    0x26b6fee: ret
    */
    throw "TODO: reconstruct 0x26b6fe0";
}
// XP2 pending 0x26b6ff0
GameCore::AI::BehaviorTree::Blackboard & GameCore::AI::BehaviorTree::BehaviorTree::EditBlackboard() {
    /* XP2 assembly
    0x26b6ff0: push   rax
    0x26b6ff1: mov    rdi,QWORD PTR [rdi+0x230]
    0x26b6ff8: call   1ebd320 <GameCore::AI::BehaviorTree::Manager::EditBlackboard()@plt>
    0x26b6ffd: pop    rcx
    0x26b6ffe: ret
    */
    throw "TODO: reconstruct 0x26b6ff0";
}
// XP2 pending 0x26dc9a0
void GameCore::AI::BehaviorTree::BehaviorTree::Activate() {
    /* XP2 assembly
    0x26dc9a0: push   rax
    0x26dc9a1: mov    BYTE PTR [rsp+0x7],0x1
    0x26dc9a6: add    rdi,0x130
    0x26dc9ad: lea    rsi,[rsp+0x7]
    0x26dc9b2: call   1f96310 <FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>::operator=(bool&&)@plt>
    0x26dc9b7: pop    rax
    0x26dc9b8: ret
    */
    throw "TODO: reconstruct 0x26dc9a0";
}
// XP2 pending 0x26e5860
bool GameCore::AI::BehaviorTree::BehaviorTree::IsInitialized() const {
    /* XP2 assembly
    0x26e5860: cmp    DWORD PTR [rdi+0xa8],0x0
    0x26e5867: setne  al
    0x26e586a: ret
    */
    throw "TODO: reconstruct 0x26e5860";
}
// XP2 pending 0x26e5970
void GameCore::AI::BehaviorTree::BehaviorTree::MakeTemporary() {
    /* XP2 assembly
    0x26e5970: push   rax
    0x26e5971: mov    BYTE PTR [rsp+0x7],0x1
    0x26e5976: add    rdi,0x148
    0x26e597d: lea    rsi,[rsp+0x7]
    0x26e5982: call   1f96310 <FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>::operator=(bool&&)@plt>
    0x26e5987: pop    rax
    0x26e5988: ret
    */
    throw "TODO: reconstruct 0x26e5970";
}
// XP2 pending 0x1fe5980
void GameCore::AI::BehaviorTree::BehaviorTree::MarkForDestroy() {
    /* XP2 assembly
    0x1fe5980: push   rax
    0x1fe5981: mov    BYTE PTR [rsp+0x7],0x1
    0x1fe5986: add    rdi,0x160
    0x1fe598d: lea    rsi,[rsp+0x7]
    0x1fe5992: call   1f96310 <FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>::operator=(bool&&)@plt>
    0x1fe5997: pop    rax
    0x1fe5998: ret
    */
    throw "TODO: reconstruct 0x1fe5980";
}
// XP2 pending 0x1fcce50
void GameCore::AI::BehaviorTree::BehaviorTree::AssignTrigger(const GameCore::AI::GameModifierAnalysis & trigger) {
    /* XP2 assembly
    0x1fcce50: add    rdi,0x278
    0x1fcce57: jmp    1ef41b0 <void CopyAssignment<GameCore::AI::GameModifierAnalysis, FAutoVariable<GameCore::AI::GameModifierAnalysis, GameCore::AI::BehaviorTree::BehaviorTree> >(FAutoVariable<GameCore::AI::GameModifierAnalysis, GameCore::AI::BehaviorTree::BehaviorTree>&, GameCore::AI::GameModifierAnalysis const&)@plt>
    */
    throw "TODO: reconstruct 0x1fcce50";
}
// XP2 pending 0x1fe5970
const GameCore::AI::GameModifierAnalysis & GameCore::AI::BehaviorTree::BehaviorTree::GetTrigger() const {
    /* XP2 assembly
    0x1fe5970: lea    rax,[rdi+0x288]
    0x1fe5977: ret
    */
    throw "TODO: reconstruct 0x1fe5970";
}
// XP2 pending 0x26b7000
void GameCore::AI::BehaviorTree::BehaviorTree::AssignOperation(GameCore::AI::Operation::Operation * operation) {
    /* XP2 assembly
    0x26b7000: push   rbx
    0x26b7001: sub    rsp,0x10
    0x26b7005: mov    rbx,rdi
    0x26b7008: mov    rdi,rsi
    0x26b700b: call   1e0b8c0 <GameCore::AI::Operation::Operation::GetControlId() const@plt>
    0x26b7010: mov    DWORD PTR [rsp+0xc],eax
    0x26b7014: add    rbx,0x368
    0x26b701b: lea    rsi,[rsp+0xc]
    0x26b7020: mov    rdi,rbx
    0x26b7023: call   1f3a110 <FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>::operator=(unsigned int&&)@plt>
    0x26b7028: add    rsp,0x10
    0x26b702c: pop    rbx
    0x26b702d: ret
    */
    throw "TODO: reconstruct 0x26b7000";
}
// XP2 pending 0x26b7030
const GameCore::AI::Operation::Operation * GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const {
    /* XP2 assembly
    0x26b7030: push   rbx
    0x26b7031: mov    rbx,rdi
    0x26b7034: mov    rdi,QWORD PTR [rbx+0x230]
    0x26b703b: test   rdi,rdi
    0x26b703e: je     26b705c
    0x26b7040: call   1e3e7a0 <GameCore::AI::BehaviorTree::Manager::GetOwner()@plt>
    0x26b7045: mov    rdi,rax
    0x26b7048: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x26b704d: mov    esi,DWORD PTR [rbx+0x378]
    0x26b7053: mov    rdi,rax
    0x26b7056: pop    rbx
    0x26b7057: jmp    1e77280 <GameCore::AI::Military::GetOperation(unsigned int) const@plt>
    0x26b705c: xor    eax,eax
    0x26b705e: pop    rbx
    0x26b705f: ret
    */
    throw "TODO: reconstruct 0x26b7030";
}
// XP2 pending 0x26b6480
GameCore::AI::Operation::Operation * GameCore::AI::BehaviorTree::BehaviorTree::EditOperation() {
    /* XP2 assembly
    0x26b6480: push   rbx
    0x26b6481: mov    rbx,rdi
    0x26b6484: mov    rdi,QWORD PTR [rbx+0x230]
    0x26b648b: test   rdi,rdi
    0x26b648e: je     26b64ac
    0x26b6490: call   1e3e7a0 <GameCore::AI::BehaviorTree::Manager::GetOwner()@plt>
    0x26b6495: mov    rdi,rax
    0x26b6498: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x26b649d: mov    esi,DWORD PTR [rbx+0x378]
    0x26b64a3: mov    rdi,rax
    0x26b64a6: pop    rbx
    0x26b64a7: jmp    1e404a0 <GameCore::AI::Military::EditOperation(unsigned int)@plt>
    0x26b64ac: xor    eax,eax
    0x26b64ae: pop    rbx
    0x26b64af: ret
    */
    throw "TODO: reconstruct 0x26b6480";
}
// XP2 pending 0x26b7060
void GameCore::AI::BehaviorTree::BehaviorTree::ManageContract(GameCore::AI::Control::Handle & contract) {
    /* XP2 assembly
    0x26b7060: push   rbx
    0x26b7061: mov    rbx,rsi
    0x26b7064: add    rdi,0x380
    0x26b706b: call   1f5e390 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b7070: mov    rdi,rax
    0x26b7073: mov    rsi,rbx
    0x26b7076: pop    rbx
    0x26b7077: jmp    1e06740 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::Control::Handle const&)@plt>
    */
    throw "TODO: reconstruct 0x26b7060";
}
// XP2 pending 0x26b7080
GameCore::AI::Control::Handle GameCore::AI::BehaviorTree::BehaviorTree::GetContract(GameCore::IDType id) {
    /* XP2 assembly
    0x26b7080: push   rbp
    0x26b7081: push   r15
    0x26b7083: push   r14
    0x26b7085: push   rbx
    0x26b7086: push   rax
    0x26b7087: mov    r15d,edx
    0x26b708a: mov    rbp,rsi
    0x26b708d: mov    r14,rdi
    0x26b7090: add    rbp,0x390
    0x26b7097: mov    rdi,rbp
    0x26b709a: call   1e9d170 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26b709f: mov    rbx,rax
    0x26b70a2: mov    rdi,rbp
    0x26b70a5: call   1e36600 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26b70aa: mov    rbp,rax
    0x26b70ad: cmp    rbx,rbp
    0x26b70b0: je     26b70de
    0x26b70b2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26b70c0: mov    rdi,rbx
    0x26b70c3: call   1f11440 <GameCore::AI::Control::Handle::operator->() const@plt>
    0x26b70c8: mov    rdi,rax
    0x26b70cb: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x26b70d0: cmp    eax,r15d
    0x26b70d3: je     26b70e8
    0x26b70d5: add    rbx,0x10
    0x26b70d9: cmp    rbp,rbx
    0x26b70dc: jne    26b70c0
    0x26b70de: mov    rdi,r14
    0x26b70e1: call   1ed8370 <GameCore::AI::Control::Handle::Handle()@plt>
    0x26b70e6: jmp    26b70f3
    0x26b70e8: mov    rdi,r14
    0x26b70eb: mov    rsi,rbx
    0x26b70ee: call   1f25230 <GameCore::AI::Control::Handle::Handle(GameCore::AI::Control::Handle const&)@plt>
    0x26b70f3: mov    rax,r14
    0x26b70f6: add    rsp,0x8
    0x26b70fa: pop    rbx
    0x26b70fb: pop    r14
    0x26b70fd: pop    r15
    0x26b70ff: pop    rbp
    0x26b7100: ret
    */
    throw "TODO: reconstruct 0x26b7080";
}
// XP2 pending 0x26b7110
const GameCore::AI::Control::Handle GameCore::AI::BehaviorTree::BehaviorTree::GetContract(GameCore::IDType id) const {
    /* XP2 assembly
    0x26b7110: push   rbp
    0x26b7111: push   r15
    0x26b7113: push   r14
    0x26b7115: push   rbx
    0x26b7116: push   rax
    0x26b7117: mov    r15d,edx
    0x26b711a: mov    rbp,rsi
    0x26b711d: mov    r14,rdi
    0x26b7120: add    rbp,0x390
    0x26b7127: mov    rdi,rbp
    0x26b712a: call   1e9d170 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26b712f: mov    rbx,rax
    0x26b7132: mov    rdi,rbp
    0x26b7135: call   1e36600 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26b713a: mov    rbp,rax
    0x26b713d: cmp    rbx,rbp
    0x26b7140: je     26b716e
    0x26b7142: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26b7150: mov    rdi,rbx
    0x26b7153: call   1f11440 <GameCore::AI::Control::Handle::operator->() const@plt>
    0x26b7158: mov    rdi,rax
    0x26b715b: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x26b7160: cmp    eax,r15d
    0x26b7163: je     26b7178
    0x26b7165: add    rbx,0x10
    0x26b7169: cmp    rbp,rbx
    0x26b716c: jne    26b7150
    0x26b716e: mov    rdi,r14
    0x26b7171: call   1ed8370 <GameCore::AI::Control::Handle::Handle()@plt>
    0x26b7176: jmp    26b7183
    0x26b7178: mov    rdi,r14
    0x26b717b: mov    rsi,rbx
    0x26b717e: call   1f25230 <GameCore::AI::Control::Handle::Handle(GameCore::AI::Control::Handle const&)@plt>
    0x26b7183: mov    rax,r14
    0x26b7186: add    rsp,0x8
    0x26b718a: pop    rbx
    0x26b718b: pop    r14
    0x26b718d: pop    r15
    0x26b718f: pop    rbp
    0x26b7190: ret
    */
    throw "TODO: reconstruct 0x26b7110";
}
// XP2 pending 0x26ddac0
void GameCore::AI::BehaviorTree::BehaviorTree::SetAllowRecruiting(bool allow) {
    /* XP2 assembly
    0x26ddac0: push   rax
    0x26ddac1: mov    BYTE PTR [rsp+0x7],sil
    0x26ddac6: add    rdi,0x178
    0x26ddacd: lea    rsi,[rsp+0x7]
    0x26ddad2: call   1e101b0 <void CopyAssignment<bool, FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree> >(FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>&, bool const&)@plt>
    0x26ddad7: pop    rax
    0x26ddad8: ret
    */
    throw "TODO: reconstruct 0x26ddac0";
}
// XP2 pending 0x2167520
bool GameCore::AI::BehaviorTree::BehaviorTree::CanRecruit() const {
    /* XP2 assembly
    0x2167520: mov    al,BYTE PTR [rdi+0x188]
    0x2167526: ret
    */
    throw "TODO: reconstruct 0x2167520";
}
// XP2 pending 0x26b71a0
void GameCore::AI::BehaviorTree::BehaviorTree::RemoveContract(GameCore::IDType id) {
    /* XP2 assembly
    0x26b71a0: push   r15
    0x26b71a2: push   r14
    0x26b71a4: push   rbx
    0x26b71a5: sub    rsp,0x10
    0x26b71a9: mov    rbx,rdi
    0x26b71ac: mov    DWORD PTR [rsp+0xc],esi
    0x26b71b0: add    rbx,0x380
    0x26b71b7: mov    rdi,rbx
    0x26b71ba: call   1f5e390 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b71bf: mov    r14,rax
    0x26b71c2: mov    rdi,rbx
    0x26b71c5: call   1f5e390 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b71ca: mov    rdi,rax
    0x26b71cd: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26b71d2: mov    r15,rax
    0x26b71d5: mov    rdi,rbx
    0x26b71d8: call   1f5e390 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b71dd: mov    rdi,rax
    0x26b71e0: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26b71e5: lea    rdx,[rsp+0xc]
    0x26b71ea: mov    rdi,r15
    0x26b71ed: mov    rsi,rax
    0x26b71f0: call   26b7220 <GameCore::AI::Control::Handle* std::__1::remove_if<GameCore::AI::Control::Handle*, GameCore::AI::BehaviorTree::BehaviorTree::RemoveContract(unsigned int)::$_0>(GameCore::AI::Control::Handle*, GameCore::AI::Control::Handle*, GameCore::AI::BehaviorTree::BehaviorTree::RemoveContract(unsigned int)::$_0)>
    0x26b71f5: mov    r15,rax
    0x26b71f8: mov    rdi,rbx
    0x26b71fb: call   1f5e390 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b7200: mov    rdi,rax
    0x26b7203: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26b7208: mov    rdi,r14
    0x26b720b: mov    rsi,r15
    0x26b720e: mov    rdx,rax
    0x26b7211: call   1f02870 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::AI::Control::Handle*, GameCore::AI::Control::Handle*)@plt>
    0x26b7216: add    rsp,0x10
    0x26b721a: pop    rbx
    0x26b721b: pop    r14
    0x26b721d: pop    r15
    0x26b721f: ret
    */
    throw "TODO: reconstruct 0x26b71a0";
}
// XP2 pending 0x26e5c20
FAutoArchive & GameCore::AI::BehaviorTree::BehaviorTree::GetAutoArchive() {
    /* XP2 assembly
    0x26e5c20: mov    rax,rdi
    0x26e5c23: ret
    */
    throw "TODO: reconstruct 0x26e5c20";
}
// XP2 pending 0x26b6520
void GameCore::AI::BehaviorTree::BehaviorTree::Reset(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    /* XP2 assembly
    0x26b6520: push   r15
    0x26b6522: push   r14
    0x26b6524: push   r12
    0x26b6526: push   rbx
    0x26b6527: sub    rsp,0x18
    0x26b652b: mov    r15,rdi
    0x26b652e: mov    DWORD PTR [rsp+0xc],esi
    0x26b6532: lea    rdi,[r15+0x1d8]
    0x26b6539: lea    rsi,[rsp+0xc]
    0x26b653e: call   1e5c130 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::BehaviorTree::BehaviorTree>::operator==(GameCore::AI::Control::ControlPriority const&) const@plt>
    0x26b6543: test   al,al
    0x26b6545: je     26b66a4
    0x26b654b: lea    rbx,[r15+0x100]
    0x26b6552: mov    rdi,rbx
    0x26b6555: call   1ec44e0 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b655a: mov    rdi,rax
    0x26b655d: call   1fa7030 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26b6562: mov    r14,rax
    0x26b6565: mov    rdi,rbx
    0x26b6568: call   1ec44e0 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b656d: mov    rdi,rax
    0x26b6570: call   1e7a4d0 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26b6575: sub    rax,r14
    0x26b6578: test   rax,rax
    0x26b657b: jle    26b658a
    0x26b657d: xor    esi,esi
    0x26b657f: mov    rdi,r14
    0x26b6582: mov    rdx,rax
    0x26b6585: call   1f59c70 <memset@plt>
    0x26b658a: mov    BYTE PTR [rsp+0xb],0x0
    0x26b658f: lea    rdi,[r15+0x130]
    0x26b6596: lea    rsi,[rsp+0xb]
    0x26b659b: call   1f96310 <FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>::operator=(bool&&)@plt>
    0x26b65a0: mov    rdi,QWORD PTR [r15+0x230]
    0x26b65a7: test   rdi,rdi
    0x26b65aa: je     26b65b9
    0x26b65ac: call   1ebd320 <GameCore::AI::BehaviorTree::Manager::EditBlackboard()@plt>
    0x26b65b1: mov    rdi,rax
    0x26b65b4: call   1f24a20 <GameCore::AI::BehaviorTree::Blackboard::CleanJobs()@plt>
    0x26b65b9: lea    r14,[r15+0x380]
    0x26b65c0: mov    rdi,r14
    0x26b65c3: call   1f5e390 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b65c8: mov    r12,rax
    0x26b65cb: mov    rdi,r12
    0x26b65ce: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26b65d3: mov    rbx,rax
    0x26b65d6: mov    rdi,r12
    0x26b65d9: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26b65de: mov    r12,rax
    0x26b65e1: cmp    rbx,r12
    0x26b65e4: je     26b6623
    0x26b65e6: cs nop WORD PTR [rax+rax*1+0x0]
    0x26b65f0: xor    esi,esi
    0x26b65f2: mov    rdi,rbx
    0x26b65f5: call   1fa5550 <GameCore::AI::Control::Handle::operator==(GameCore::AI::Control::Contract const*) const@plt>
    0x26b65fa: test   al,al
    0x26b65fc: jne    26b6612
    0x26b65fe: mov    rdi,rbx
    0x26b6601: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x26b6606: mov    rdi,rax
    0x26b6609: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x26b660e: test   eax,eax
    0x26b6610: jne    26b661a
    0x26b6612: mov    rdi,rbx
    0x26b6615: call   1ef7d80 <GameCore::AI::Control::Handle::Release()@plt>
    0x26b661a: add    rbx,0x10
    0x26b661e: cmp    r12,rbx
    0x26b6621: jne    26b65f0
    0x26b6623: mov    rdi,r14
    0x26b6626: call   1f5e390 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b662b: mov    r12,rax
    0x26b662e: mov    rdi,r14
    0x26b6631: call   1f5e390 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b6636: mov    rdi,rax
    0x26b6639: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26b663e: mov    rbx,rax
    0x26b6641: mov    rdi,r14
    0x26b6644: call   1f5e390 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b6649: mov    rdi,rax
    0x26b664c: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26b6651: mov    QWORD PTR [rsp+0x10],0x0
    0x26b665a: lea    rdx,[rsp+0x10]
    0x26b665f: mov    rdi,rbx
    0x26b6662: mov    rsi,rax
    0x26b6665: call   1e27390 <GameCore::AI::Control::Handle* std::__1::remove<GameCore::AI::Control::Handle*, decltype(nullptr)>(GameCore::AI::Control::Handle*, GameCore::AI::Control::Handle*, decltype(nullptr) const&)@plt>
    0x26b666a: mov    rbx,rax
    0x26b666d: mov    rdi,r14
    0x26b6670: call   1f5e390 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b6675: mov    rdi,rax
    0x26b6678: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26b667d: mov    rdi,r12
    0x26b6680: mov    rsi,rbx
    0x26b6683: mov    rdx,rax
    0x26b6686: call   1f02870 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::AI::Control::Handle*, GameCore::AI::Control::Handle*)@plt>
    0x26b668b: mov    BYTE PTR [rsp+0xa],0x0
    0x26b6690: add    r15,0x190
    0x26b6697: lea    rsi,[rsp+0xa]
    0x26b669c: mov    rdi,r15
    0x26b669f: call   1f96310 <FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>::operator=(bool&&)@plt>
    0x26b66a4: add    rsp,0x18
    0x26b66a8: pop    rbx
    0x26b66a9: pop    r12
    0x26b66ab: pop    r14
    0x26b66ad: pop    r15
    0x26b66af: ret
    */
    throw "TODO: reconstruct 0x26b6520";
}
// XP2 pending 0x26b66b0
bool GameCore::AI::BehaviorTree::BehaviorTree::Update(GameCore::AI::Control::ControlPriority priority) {
    /* XP2 assembly
    0x26b66b0: push   rbp
    0x26b66b1: push   r15
    0x26b66b3: push   r14
    0x26b66b5: push   r13
    0x26b66b7: push   r12
    0x26b66b9: push   rbx
    0x26b66ba: sub    rsp,0x28
    0x26b66be: mov    DWORD PTR [rsp+0xc],esi
    0x26b66c2: mov    r13,rdi
    0x26b66c5: mov    bl,0x1
    0x26b66c7: cmp    DWORD PTR [r13+0xa8],0x0
    0x26b66cf: je     26b6877
    0x26b66d5: cmp    QWORD PTR [r13+0x230],0x0
    0x26b66dd: je     26b6877
    0x26b66e3: lea    rdi,[r13+0x1d8]
    0x26b66ea: lea    rsi,[rsp+0xc]
    0x26b66ef: call   1e5c130 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::BehaviorTree::BehaviorTree>::operator==(GameCore::AI::Control::ControlPriority const&) const@plt>
    0x26b66f4: test   al,al
    0x26b66f6: je     26b6877
    0x26b66fc: cmp    BYTE PTR [r13+0x170],0x0
    0x26b6704: jne    26b6877
    0x26b670a: mov    rdi,QWORD PTR [r13+0x230]
    0x26b6711: call   1e3e7a0 <GameCore::AI::BehaviorTree::Manager::GetOwner()@plt>
    0x26b6716: mov    QWORD PTR [rsp+0x20],rax
    0x26b671b: lea    rbx,[r13+0x110]
    0x26b6722: xor    esi,esi
    0x26b6724: mov    rdi,rbx
    0x26b6727: call   1ec9140 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26b672c: cmp    DWORD PTR [rax],0x0
    0x26b672f: je     26b6744
    0x26b6731: xor    esi,esi
    0x26b6733: mov    rdi,rbx
    0x26b6736: call   1ec9140 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26b673b: cmp    DWORD PTR [rax],0x5
    0x26b673e: jne    26b6867
    0x26b6744: mov    QWORD PTR [rsp+0x10],rbx
    0x26b6749: cmp    DWORD PTR [r13+0xa8],0x0
    0x26b6751: je     26b6820
    0x26b6757: lea    r12,[r13+0x100]
    0x26b675e: lea    rax,[r13+0xb0]
    0x26b6765: mov    QWORD PTR [rsp+0x18],rax
    0x26b676a: lea    rbp,[r13+0xd8]
    0x26b6771: xor    r15d,r15d
    0x26b6774: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26b6780: mov    rdi,QWORD PTR [rsp+0x18]
    0x26b6785: call   1f69a70 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b678a: mov    r14d,r15d
    0x26b678d: mov    rdi,rax
    0x26b6790: mov    rsi,r14
    0x26b6793: call   1ea7020 <Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26b6798: mov    rbx,rax
    0x26b679b: mov    rdi,rbp
    0x26b679e: call   1f53bd0 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b67a3: mov    rdi,rax
    0x26b67a6: mov    rsi,r14
    0x26b67a9: call   1e5a490 <Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26b67ae: mov    rdi,r13
    0x26b67b1: mov    esi,r15d
    0x26b67b4: mov    rdx,QWORD PTR [rsp+0x20]
    0x26b67b9: mov    rcx,rbx
    0x26b67bc: mov    r8,rax
    0x26b67bf: call   1f1fab0 <GameCore::AI::BehaviorTree::BehaviorTree::UpdateNode(unsigned int, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::NodeDefinition&, GameCore::AI::BehaviorTree::DecisionState&)@plt>
    0x26b67c4: mov    ebx,eax
    0x26b67c6: mov    rdi,r12
    0x26b67c9: call   1ec44e0 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b67ce: mov    rdi,rax
    0x26b67d1: mov    rsi,r14
    0x26b67d4: call   1e67e00 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26b67d9: mov    DWORD PTR [rax],ebx
    0x26b67db: mov    rdi,QWORD PTR [rsp+0x10]
    0x26b67e0: mov    rsi,r14
    0x26b67e3: call   1ec9140 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26b67e8: cmp    DWORD PTR [rax],0x4
    0x26b67eb: jne    26b6805
    0x26b67ed: mov    rdi,r12
    0x26b67f0: call   1ec44e0 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b67f5: xor    esi,esi
    0x26b67f7: mov    rdi,rax
    0x26b67fa: call   1e67e00 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26b67ff: mov    DWORD PTR [rax],0x4
    0x26b6805: mov    rdi,r13
    0x26b6808: mov    esi,r15d
    0x26b680b: call   1f86110 <GameCore::AI::BehaviorTree::BehaviorTree::Next(unsigned int)@plt>
    0x26b6810: mov    r15d,eax
    0x26b6813: cmp    r15d,DWORD PTR [r13+0xa8]
    0x26b681a: jb     26b6780
    0x26b6820: xor    esi,esi
    0x26b6822: mov    rdi,QWORD PTR [rsp+0x10]
    0x26b6827: call   1ec9140 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26b682c: mov    ebx,DWORD PTR [rax]
    0x26b682e: cmp    ebx,0x5
    0x26b6831: ja     26b683d
    0x26b6833: mov    eax,0x31
    0x26b6838: bt     eax,ebx
    0x26b683b: jb     26b6862
    0x26b683d: mov    esi,DWORD PTR [rsp+0xc]
    0x26b6841: mov    rdi,r13
    0x26b6844: call   1f42dd0 <GameCore::AI::BehaviorTree::BehaviorTree::DoGameCoreActions(GameCore::AI::Control::ControlPriority)@plt>
    0x26b6849: mov    BYTE PTR [rsp+0xb],0x1
    0x26b684e: add    r13,0x190
    0x26b6855: lea    rsi,[rsp+0xb]
    0x26b685a: mov    rdi,r13
    0x26b685d: call   1f96310 <FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>::operator=(bool&&)@plt>
    0x26b6862: cmp    ebx,0x5
    0x26b6865: jmp    26b6874
    0x26b6867: xor    esi,esi
    0x26b6869: mov    rdi,rbx
    0x26b686c: call   1ec9140 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26b6871: cmp    DWORD PTR [rax],0x0
    0x26b6874: setne  bl
    0x26b6877: mov    eax,ebx
    0x26b6879: add    rsp,0x28
    0x26b687d: pop    rbx
    0x26b687e: pop    r12
    0x26b6880: pop    r13
    0x26b6882: pop    r14
    0x26b6884: pop    r15
    0x26b6886: pop    rbp
    0x26b6887: ret
    */
    throw "TODO: reconstruct 0x26b66b0";
}
// XP2 pending 0x26b6a90
void GameCore::AI::BehaviorTree::BehaviorTree::DoGameCoreActions(GameCore::AI::Control::ControlPriority priority) {
    /* XP2 assembly
    0x26b6a90: push   rbp
    0x26b6a91: push   r15
    0x26b6a93: push   r14
    0x26b6a95: push   r13
    0x26b6a97: push   r12
    0x26b6a99: push   rbx
    0x26b6a9a: sub    rsp,0x28
    0x26b6a9e: mov    QWORD PTR [rsp+0x10],rdi
    0x26b6aa3: cmp    DWORD PTR [rdi+0x1e8],esi
    0x26b6aa9: jne    26b6c25
    0x26b6aaf: mov    rax,QWORD PTR [rsp+0x10]
    0x26b6ab4: cmp    BYTE PTR [rax+0x1a0],0x0
    0x26b6abb: jne    26b6c25
    0x26b6ac1: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x26b6ac6: mov    rcx,QWORD PTR [rax]
    0x26b6ac9: mov    esi,0xfb86ecbf
    0x26b6ace: mov    rdi,rax
    0x26b6ad1: call   QWORD PTR [rcx+0x48]
    0x26b6ad4: mov    rax,QWORD PTR [rsp+0x10]
    0x26b6ad9: cmp    DWORD PTR [rax+0xa8],0x0
    0x26b6ae0: je     26b6bc9
    0x26b6ae6: mov    rcx,QWORD PTR [rsp+0x10]
    0x26b6aeb: lea    rax,[rcx+0xb0]
    0x26b6af2: mov    QWORD PTR [rsp+0x20],rax
    0x26b6af7: lea    r12,[rcx+0xc0]
    0x26b6afe: lea    r15,[rcx+0x110]
    0x26b6b05: xor    ebx,ebx
    0x26b6b07: mov    rbp,QWORD PTR [rip+0x145afba]        # 3b11ac8 <GameCore::AI::BehaviorTree::BehaviorTree::s_ExecuteFunctions-0xefce0>
    0x26b6b0e: mov    QWORD PTR [rsp+0x18],r12
    0x26b6b13: mov    r13,QWORD PTR [rsp+0x10]
    0x26b6b18: nop    DWORD PTR [rax+rax*1+0x0]
    0x26b6b20: mov    rdi,r12
    0x26b6b23: mov    rsi,rbx
    0x26b6b26: call   1e71da0 <Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26b6b2b: mov    r14d,DWORD PTR [rax+0x4]
    0x26b6b2f: mov    rdi,rbp
    0x26b6b32: mov    esi,r14d
    0x26b6b35: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b6b3a: cmp    QWORD PTR [rax],0x0
    0x26b6b3e: je     26b6bb1
    0x26b6b40: mov    rdi,r15
    0x26b6b43: mov    rsi,rbx
    0x26b6b46: call   1ec9140 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26b6b4b: cmp    DWORD PTR [rax],0x1
    0x26b6b4e: je     26b6b60
    0x26b6b50: mov    rdi,r15
    0x26b6b53: mov    rsi,rbx
    0x26b6b56: call   1ec9140 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26b6b5b: cmp    DWORD PTR [rax],0x2
    0x26b6b5e: jne    26b6bb1
    0x26b6b60: mov    rdi,rbp
    0x26b6b63: mov    esi,r14d
    0x26b6b66: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b6b6b: mov    r12,QWORD PTR [rax]
    0x26b6b6e: mov    rdi,QWORD PTR [rsp+0x20]
    0x26b6b73: call   1f69a70 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b6b78: mov    rdi,rax
    0x26b6b7b: mov    rsi,rbx
    0x26b6b7e: call   1ea7020 <Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26b6b83: lea    r14,[rax+0x8]
    0x26b6b87: mov    rbp,QWORD PTR [r13+0x230]
    0x26b6b8e: mov    rdi,rbp
    0x26b6b91: call   1e3e7a0 <GameCore::AI::BehaviorTree::Manager::GetOwner()@plt>
    0x26b6b96: mov    rdi,r14
    0x26b6b99: mov    rsi,r13
    0x26b6b9c: mov    rdx,rbp
    0x26b6b9f: mov    rcx,rax
    0x26b6ba2: call   r12
    0x26b6ba5: mov    rbp,QWORD PTR [rip+0x145af1c]        # 3b11ac8 <GameCore::AI::BehaviorTree::BehaviorTree::s_ExecuteFunctions-0xefce0>
    0x26b6bac: mov    r12,QWORD PTR [rsp+0x18]
    0x26b6bb1: add    rbx,0x1
    0x26b6bb5: mov    rax,QWORD PTR [rsp+0x10]
    0x26b6bba: mov    eax,DWORD PTR [rax+0xa8]
    0x26b6bc0: cmp    rbx,rax
    0x26b6bc3: jb     26b6b20
    0x26b6bc9: mov    rax,QWORD PTR [rsp+0x10]
    0x26b6bce: lea    rbx,[rax+0x190]
    0x26b6bd5: cmp    BYTE PTR [rax+0x170],0x0
    0x26b6bdc: jne    26b6c13
    0x26b6bde: mov    rax,QWORD PTR [rsp+0x10]
    0x26b6be3: cmp    BYTE PTR [rax+0x158],0x0
    0x26b6bea: je     26b6c09
    0x26b6bec: mov    rdi,QWORD PTR [rsp+0x10]
    0x26b6bf1: call   1efcea0 <GameCore::AI::BehaviorTree::BehaviorTree::GetActionState() const@plt>
    0x26b6bf6: cmp    eax,0x2
    0x26b6bf9: je     26b6c09
    0x26b6bfb: mov    rdi,QWORD PTR [rsp+0x10]
    0x26b6c00: call   1efcea0 <GameCore::AI::BehaviorTree::BehaviorTree::GetActionState() const@plt>
    0x26b6c05: test   eax,eax
    0x26b6c07: jne    26b6c13
    0x26b6c09: mov    rdi,QWORD PTR [rsp+0x10]
    0x26b6c0e: call   1e81ea0 <GameCore::AI::BehaviorTree::BehaviorTree::ReleaseUnusedUnits()@plt>
    0x26b6c13: mov    BYTE PTR [rsp+0xf],0x1
    0x26b6c18: lea    rsi,[rsp+0xf]
    0x26b6c1d: mov    rdi,rbx
    0x26b6c20: call   1f96310 <FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>::operator=(bool&&)@plt>
    0x26b6c25: add    rsp,0x28
    0x26b6c29: pop    rbx
    0x26b6c2a: pop    r12
    0x26b6c2c: pop    r13
    0x26b6c2e: pop    r14
    0x26b6c30: pop    r15
    0x26b6c32: pop    rbp
    0x26b6c33: ret
    */
    throw "TODO: reconstruct 0x26b6a90";
}
// XP2 pending 0x26b6f50
bool GameCore::AI::BehaviorTree::BehaviorTree::CheckForDestroy(GameCore::AI::Control::ControlPriority priority) {
    /* XP2 assembly
    0x26b6f50: push   rbx
    0x26b6f51: mov    rbx,rdi
    0x26b6f54: cmp    DWORD PTR [rbx+0x1e8],esi
    0x26b6f5a: jne    26b6fa3
    0x26b6f5c: cmp    BYTE PTR [rbx+0x170],0x0
    0x26b6f63: je     26b6f81
    0x26b6f65: mov    rdi,QWORD PTR [rbx+0x230]
    0x26b6f6c: mov    esi,DWORD PTR [rbx+0x1d0]
    0x26b6f72: mov    edx,DWORD PTR [rbx+0x378]
    0x26b6f78: call   1e20c00 <GameCore::AI::BehaviorTree::Manager::DestroyTree(unsigned int, unsigned int)@plt>
    0x26b6f7d: mov    al,0x1
    0x26b6f7f: jmp    26b6fa5
    0x26b6f81: cmp    BYTE PTR [rbx+0x158],0x0
    0x26b6f88: je     26b6fa3
    0x26b6f8a: mov    rdi,rbx
    0x26b6f8d: call   1efcea0 <GameCore::AI::BehaviorTree::BehaviorTree::GetActionState() const@plt>
    0x26b6f92: cmp    eax,0x2
    0x26b6f95: je     26b6fa3
    0x26b6f97: mov    rdi,rbx
    0x26b6f9a: call   1efcea0 <GameCore::AI::BehaviorTree::BehaviorTree::GetActionState() const@plt>
    0x26b6f9f: test   eax,eax
    0x26b6fa1: jne    26b6f65
    0x26b6fa3: xor    eax,eax
    0x26b6fa5: pop    rbx
    0x26b6fa6: ret
    */
    throw "TODO: reconstruct 0x26b6f50";
}
// XP2 pending 0x26b6c40
void GameCore::AI::BehaviorTree::BehaviorTree::ReleaseUnusedUnits() {
    /* XP2 assembly
    0x26b6c40: push   rbp
    0x26b6c41: push   r15
    0x26b6c43: push   r14
    0x26b6c45: push   r13
    0x26b6c47: push   r12
    0x26b6c49: push   rbx
    0x26b6c4a: sub    rsp,0x18
    0x26b6c4e: mov    r14,rdi
    0x26b6c51: mov    rdi,QWORD PTR [r14+0x230]
    0x26b6c58: call   1e3e7a0 <GameCore::AI::BehaviorTree::Manager::GetOwner()@plt>
    0x26b6c5d: mov    r15,rax
    0x26b6c60: mov    rdi,rsp
    0x26b6c63: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26b6c68: mov    rdi,r15
    0x26b6c6b: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26b6c70: test   al,al
    0x26b6c72: jne    26b6d3e
    0x26b6c78: mov    rdi,r15
    0x26b6c7b: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26b6c80: mov    esi,DWORD PTR [r14+0x1b8]
    0x26b6c87: mov    rdx,rsp
    0x26b6c8a: mov    rdi,rax
    0x26b6c8d: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26b6c92: mov    rbp,rsp
    0x26b6c95: mov    rdi,rbp
    0x26b6c98: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26b6c9d: mov    rbx,rax
    0x26b6ca0: mov    rdi,rbp
    0x26b6ca3: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26b6ca8: cmp    rbx,rax
    0x26b6cab: je     26b6d3e
    0x26b6cb1: lea    r12,[r14+0x368]
    0x26b6cb8: mov    r13,rsp
    0x26b6cbb: nop    DWORD PTR [rax+rax*1+0x0]
    0x26b6cc0: mov    rdi,r15
    0x26b6cc3: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26b6cc8: mov    esi,DWORD PTR [rbx]
    0x26b6cca: mov    rdi,rax
    0x26b6ccd: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26b6cd2: mov    rbp,rax
    0x26b6cd5: test   rbp,rbp
    0x26b6cd8: je     26b6d2d
    0x26b6cda: mov    rdi,rbp
    0x26b6cdd: call   1e07700 <GameCore::Unit::IInstance::HasProcessedTurn() const@plt>
    0x26b6ce2: test   al,al
    0x26b6ce4: jne    26b6d2d
    0x26b6ce6: cmp    BYTE PTR [r14+0x188],0x0
    0x26b6cee: je     26b6d20
    0x26b6cf0: mov    rdi,r12
    0x26b6cf3: lea    rsi,[rip+0x84d04a]        # 2f03d44 <GameCore::INVALID_ID>
    0x26b6cfa: call   1ec2a00 <FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>::operator==(unsigned int const&) const@plt>
    0x26b6cff: test   al,al
    0x26b6d01: je     26b6d20
    0x26b6d03: mov    esi,0xffffffff
    0x26b6d08: mov    rdi,rbp
    0x26b6d0b: call   1e67db0 <GameCore::Unit::Instance::SetAiController(unsigned int)@plt>
    0x26b6d10: jmp    26b6d2d
    0x26b6d12: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26b6d20: mov    esi,0x1
    0x26b6d25: mov    rdi,rbp
    0x26b6d28: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26b6d2d: add    rbx,0x4
    0x26b6d31: mov    rdi,r13
    0x26b6d34: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26b6d39: cmp    rbx,rax
    0x26b6d3c: jne    26b6cc0
    0x26b6d3e: mov    rdi,rsp
    0x26b6d41: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26b6d46: add    rsp,0x18
    0x26b6d4a: pop    rbx
    0x26b6d4b: pop    r12
    0x26b6d4d: pop    r13
    0x26b6d4f: pop    r14
    0x26b6d51: pop    r15
    0x26b6d53: pop    rbp
    0x26b6d54: ret
    0x26b6d55: jmp    26b6d57
    0x26b6d57: mov    rbx,rax
    0x26b6d5a: mov    rdi,rsp
    0x26b6d5d: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26b6d62: mov    rdi,rbx
    0x26b6d65: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26b6c40";
}
// XP2 pending 0x26b6d70
GameCore::IdList GameCore::AI::BehaviorTree::BehaviorTree::ReleaseUnits(GameCore::AI::Control::ControlPriority priority, int value, bool steal, GameCore::IDType requestor) {
    /* XP2 assembly
    0x26b6d70: push   rbp
    0x26b6d71: push   r15
    0x26b6d73: push   r14
    0x26b6d75: push   r13
    0x26b6d77: push   r12
    0x26b6d79: push   rbx
    0x26b6d7a: sub    rsp,0x38
    0x26b6d7e: mov    ebp,r9d
    0x26b6d81: mov    r13d,r8d
    0x26b6d84: mov    r15d,ecx
    0x26b6d87: mov    r12d,edx
    0x26b6d8a: mov    rbx,rsi
    0x26b6d8d: mov    r14,rdi
    0x26b6d90: lea    rdi,[rsp+0x8]
    0x26b6d95: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26b6d9a: lea    rdi,[rsp+0x20]
    0x26b6d9f: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26b6da4: mov    rdi,QWORD PTR [rbx+0x230]
    0x26b6dab: test   rdi,rdi
    0x26b6dae: je     26b6eab
    0x26b6db4: call   1e3e7a0 <GameCore::AI::BehaviorTree::Manager::GetOwner()@plt>
    0x26b6db9: test   rax,rax
    0x26b6dbc: je     26b6eba
    0x26b6dc2: cmp    DWORD PTR [rbx+0x1b8],ebp
    0x26b6dc8: je     26b6ef3
    0x26b6dce: mov    rdi,rbx
    0x26b6dd1: call   1f90280 <GameCore::AI::BehaviorTree::BehaviorTree::CanRecruit() const@plt>
    0x26b6dd6: or     al,r13b
    0x26b6dd9: cmp    al,0x1
    0x26b6ddb: jne    26b6ef3
    0x26b6de1: cmp    DWORD PTR [rbx+0x1e8],r12d
    0x26b6de8: jge    26b6ec9
    0x26b6dee: mov    rdi,QWORD PTR [rbx+0x230]
    0x26b6df5: call   1e3e7a0 <GameCore::AI::BehaviorTree::Manager::GetOwner()@plt>
    0x26b6dfa: mov    rdi,rax
    0x26b6dfd: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26b6e02: mov    esi,DWORD PTR [rbx+0x1b8]
    0x26b6e08: lea    rdx,[rsp+0x8]
    0x26b6e0d: mov    rdi,rax
    0x26b6e10: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26b6e15: mov    rdi,QWORD PTR [rbx+0x230]
    0x26b6e1c: call   1e3e7a0 <GameCore::AI::BehaviorTree::Manager::GetOwner()@plt>
    0x26b6e21: mov    rdi,rax
    0x26b6e24: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26b6e29: mov    r15,rax
    0x26b6e2c: lea    rbx,[rsp+0x8]
    0x26b6e31: mov    rdi,rbx
    0x26b6e34: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26b6e39: mov    rbp,rax
    0x26b6e3c: mov    rdi,rbx
    0x26b6e3f: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26b6e44: mov    r13,rax
    0x26b6e47: cmp    rbp,r13
    0x26b6e4a: je     26b6ef3
    0x26b6e50: lea    r12,[rsp+0x20]
    0x26b6e55: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26b6e60: mov    esi,DWORD PTR [rbp+0x0]
    0x26b6e63: mov    rdi,r15
    0x26b6e66: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26b6e6b: mov    rbx,rax
    0x26b6e6e: test   rbx,rbx
    0x26b6e71: je     26b6ea0
    0x26b6e73: mov    rdi,rbx
    0x26b6e76: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26b6e7b: test   al,al
    0x26b6e7d: jne    26b6ea0
    0x26b6e7f: mov    rdi,rbx
    0x26b6e82: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26b6e87: mov    rdi,rax
    0x26b6e8a: call   1f05c80 <GameCore::Formation::Instance::GetUnitCount() const@plt>
    0x26b6e8f: cmp    eax,0x1
    0x26b6e92: jne    26b6ea0
    0x26b6e94: mov    rdi,r12
    0x26b6e97: mov    rsi,rbp
    0x26b6e9a: call   1edbc90 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int const&)@plt>
    0x26b6e9f: nop
    0x26b6ea0: add    rbp,0x4
    0x26b6ea4: cmp    r13,rbp
    0x26b6ea7: jne    26b6e60
    0x26b6ea9: jmp    26b6ef3
    0x26b6eab: lea    rsi,[rsp+0x8]
    0x26b6eb0: mov    rdi,r14
    0x26b6eb3: call   1f13020 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x26b6eb8: jmp    26b6f00
    0x26b6eba: lea    rsi,[rsp+0x8]
    0x26b6ebf: mov    rdi,r14
    0x26b6ec2: call   1f13020 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x26b6ec7: jmp    26b6f00
    0x26b6ec9: mov    rdi,rbx
    0x26b6ecc: call   1f90280 <GameCore::AI::BehaviorTree::BehaviorTree::CanRecruit() const@plt>
    0x26b6ed1: test   al,al
    0x26b6ed3: je     26b6ef3
    0x26b6ed5: cmp    DWORD PTR [rbx+0x1e8],r12d
    0x26b6edc: jne    26b6ef3
    0x26b6ede: lea    rdi,[rbx+0x218]
    0x26b6ee5: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x26b6eea: cmp    eax,r15d
    0x26b6eed: jl     26b6dee
    0x26b6ef3: lea    rsi,[rsp+0x20]
    0x26b6ef8: mov    rdi,r14
    0x26b6efb: call   1f13020 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x26b6f00: lea    rdi,[rsp+0x20]
    0x26b6f05: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26b6f0a: lea    rdi,[rsp+0x8]
    0x26b6f0f: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26b6f14: mov    rax,r14
    0x26b6f17: add    rsp,0x38
    0x26b6f1b: pop    rbx
    0x26b6f1c: pop    r12
    0x26b6f1e: pop    r13
    0x26b6f20: pop    r14
    0x26b6f22: pop    r15
    0x26b6f24: pop    rbp
    0x26b6f25: ret
    0x26b6f26: mov    rbx,rax
    0x26b6f29: jmp    26b6f3c
    0x26b6f2b: jmp    26b6f2f
    0x26b6f2d: jmp    26b6f2f
    0x26b6f2f: mov    rbx,rax
    0x26b6f32: lea    rdi,[rsp+0x20]
    0x26b6f37: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26b6f3c: lea    rdi,[rsp+0x8]
    0x26b6f41: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26b6f46: mov    rdi,rbx
    0x26b6f49: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26b6d70";
}
// XP2 pending 0x26b6300
void GameCore::AI::BehaviorTree::BehaviorTree::InitializeSignals() {
    /* XP2 assembly
    0x26b6300: push   r15
    0x26b6302: push   r14
    0x26b6304: push   rbx
    0x26b6305: sub    rsp,0x40
    0x26b6309: mov    rbx,rdi
    0x26b630c: mov    rdi,QWORD PTR [rbx+0x230]
    0x26b6313: call   1e3e7a0 <GameCore::AI::BehaviorTree::Manager::GetOwner()@plt>
    0x26b6318: mov    rdi,rax
    0x26b631b: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x26b6320: lea    r14,[rax+0x1c8]
    0x26b6327: mov    rdx,QWORD PTR [rip+0x1457152]        # 3b0d480 <GameCore::AI::BehaviorTree::BehaviorTree::ReleaseUnits(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)+0x1456710>
    0x26b632e: lea    r15,[rsp+0x10]
    0x26b6333: xor    ecx,ecx
    0x26b6335: mov    rdi,r15
    0x26b6338: mov    rsi,rbx
    0x26b633b: call   1f744d0 <std::__1::function<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int)> GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))@plt>
    0x26b6340: mov    rdi,rsp
    0x26b6343: mov    rsi,r14
    0x26b6346: mov    rdx,r15
    0x26b6349: call   1fa2050 <GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > > >::Subscribe(std::__1::function<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int)>)@plt>
    0x26b634e: add    rbx,0x238
    0x26b6355: mov    rsi,rsp
    0x26b6358: mov    rdi,rbx
    0x26b635b: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x26b6360: mov    rdi,rsp
    0x26b6363: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26b6368: lea    rdi,[rsp+0x10]
    0x26b636d: call   1e815e0 <std::__1::function<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int)>::~function()@plt>
    0x26b6372: add    rsp,0x40
    0x26b6376: pop    rbx
    0x26b6377: pop    r14
    0x26b6379: pop    r15
    0x26b637b: ret
    0x26b637c: mov    rbx,rax
    0x26b637f: mov    rdi,rsp
    0x26b6382: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26b6387: jmp    26b638c
    0x26b6389: mov    rbx,rax
    0x26b638c: lea    rdi,[rsp+0x10]
    0x26b6391: call   1e815e0 <std::__1::function<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int)>::~function()@plt>
    0x26b6396: mov    rdi,rbx
    0x26b6399: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26b6300";
}
// XP2 pending 0x26b6890
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::BehaviorTree::UpdateNode(unsigned int index, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::NodeDefinition & definition, GameCore::AI::BehaviorTree::DecisionState & decision) {
    /* XP2 assembly
    0x26b6890: push   rbp
    0x26b6891: push   r15
    0x26b6893: push   r14
    0x26b6895: push   r13
    0x26b6897: push   r12
    0x26b6899: push   rbx
    0x26b689a: push   rax
    0x26b689b: mov    r12,r8
    0x26b689e: mov    rbx,rcx
    0x26b68a1: mov    QWORD PTR [rsp],rdx
    0x26b68a5: mov    ebp,esi
    0x26b68a7: mov    r14,rdi
    0x26b68aa: lea    rdi,[r14+0xe8]
    0x26b68b1: mov    r13d,ebp
    0x26b68b4: mov    rsi,r13
    0x26b68b7: call   1e4efe0 <Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26b68bc: mov    esi,DWORD PTR [rax]
    0x26b68be: cmp    esi,ebp
    0x26b68c0: je     26b68d6
    0x26b68c2: lea    rdi,[r14+0x110]
    0x26b68c9: call   1ec9140 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26b68ce: mov    r15b,0x1
    0x26b68d1: cmp    DWORD PTR [rax],0x5
    0x26b68d4: je     26b68d9
    0x26b68d6: xor    r15d,r15d
    0x26b68d9: mov    ebp,0x4
    0x26b68de: mov    eax,DWORD PTR [rbx]
    0x26b68e0: cmp    rax,0x4
    0x26b68e4: ja     26b6a03
    0x26b68ea: lea    rcx,[rip+0x84d43f]        # 2f03d30 <typeinfo name for GameCore::AI::BehaviorTree::BarbarianRecruiter+0x40>
    0x26b68f1: movsxd rax,DWORD PTR [rcx+rax*4]
    0x26b68f5: add    rax,rcx
    0x26b68f8: jmp    rax
    0x26b68fa: mov    esi,DWORD PTR [rbx+0x4]
    0x26b68fd: mov    rdi,QWORD PTR [rip+0x14669d4]        # 3b1d2d8 <GameCore::AI::BehaviorTree::BehaviorTree::s_DecisionUpdateFunctions-0xe44b0>
    0x26b6904: call   1ea7710 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b6909: cmp    QWORD PTR [rax],0x0
    0x26b690d: je     26b6a03
    0x26b6913: mov    esi,DWORD PTR [rbx+0x4]
    0x26b6916: mov    rdi,QWORD PTR [rip+0x14669bb]        # 3b1d2d8 <GameCore::AI::BehaviorTree::BehaviorTree::s_DecisionUpdateFunctions-0xe44b0>
    0x26b691d: call   1ea7710 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b6922: mov    r12,QWORD PTR [rax]
    0x26b6925: add    rbx,0x8
    0x26b6929: lea    rdi,[r14+0x110]
    0x26b6930: mov    rsi,r13
    0x26b6933: call   1ec9140 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26b6938: mov    esi,DWORD PTR [rax]
    0x26b693a: movzx  ebp,r15b
    0x26b693e: mov    rdi,rbx
    0x26b6941: mov    edx,ebp
    0x26b6943: mov    rcx,QWORD PTR [rsp]
    0x26b6947: mov    r8,r14
    0x26b694a: call   r12
    0x26b694d: test   bpl,bpl
    0x26b6950: jmp    26b69fb
    0x26b6955: mov    esi,DWORD PTR [rbx+0x4]
    0x26b6958: mov    rdi,QWORD PTR [rip+0x1463a11]        # 3b1a370 <GameCore::AI::BehaviorTree::BehaviorTree::s_SelectorUpdateFunctions-0xe7398>
    0x26b695f: call   1e3d0e0 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b6964: cmp    QWORD PTR [rax],0x0
    0x26b6968: je     26b6a03
    0x26b696e: mov    esi,DWORD PTR [rbx+0x4]
    0x26b6971: mov    rdi,QWORD PTR [rip+0x14639f8]        # 3b1a370 <GameCore::AI::BehaviorTree::BehaviorTree::s_SelectorUpdateFunctions-0xe7398>
    0x26b6978: call   1e3d0e0 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b697d: add    rbx,0x8
    0x26b6981: mov    rdi,r12
    0x26b6984: mov    rsi,rbx
    0x26b6987: call   QWORD PTR [rax]
    0x26b6989: jmp    26b69f8
    0x26b698b: mov    esi,DWORD PTR [rbx+0x4]
    0x26b698e: mov    rdi,QWORD PTR [rip+0x14559bb]        # 3b0c350 <GameCore::AI::BehaviorTree::BehaviorTree::s_LeafUpdateFunctions-0xf5418>
    0x26b6995: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b699a: cmp    QWORD PTR [rax],0x0
    0x26b699e: je     26b6a03
    0x26b69a0: mov    esi,DWORD PTR [rbx+0x4]
    0x26b69a3: mov    rdi,QWORD PTR [rip+0x14559a6]        # 3b0c350 <GameCore::AI::BehaviorTree::BehaviorTree::s_LeafUpdateFunctions-0xf5418>
    0x26b69aa: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b69af: add    rbx,0x8
    0x26b69b3: mov    rdi,rbx
    0x26b69b6: mov    rsi,QWORD PTR [rsp]
    0x26b69ba: mov    rdx,r14
    0x26b69bd: call   QWORD PTR [rax]
    0x26b69bf: jmp    26b69f8
    0x26b69c1: mov    esi,DWORD PTR [rbx+0x4]
    0x26b69c4: mov    rdi,QWORD PTR [rip+0x1467f3d]        # 3b1e908 <GameCore::AI::BehaviorTree::BehaviorTree::s_DecoratorUpdateFunctions-0xe2e40>
    0x26b69cb: call   1f7fe10 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b69d0: cmp    QWORD PTR [rax],0x0
    0x26b69d4: je     26b6a03
    0x26b69d6: mov    esi,DWORD PTR [rbx+0x4]
    0x26b69d9: mov    rdi,QWORD PTR [rip+0x1467f28]        # 3b1e908 <GameCore::AI::BehaviorTree::BehaviorTree::s_DecoratorUpdateFunctions-0xe2e40>
    0x26b69e0: call   1f7fe10 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b69e5: add    rbx,0x8
    0x26b69e9: mov    rdi,r12
    0x26b69ec: mov    rsi,rbx
    0x26b69ef: mov    rdx,QWORD PTR [rsp]
    0x26b69f3: mov    rcx,r14
    0x26b69f6: call   QWORD PTR [rax]
    0x26b69f8: test   r15b,r15b
    0x26b69fb: mov    ebp,0x5
    0x26b6a00: cmove  ebp,eax
    0x26b6a03: mov    eax,ebp
    0x26b6a05: add    rsp,0x8
    0x26b6a09: pop    rbx
    0x26b6a0a: pop    r12
    0x26b6a0c: pop    r13
    0x26b6a0e: pop    r14
    0x26b6a10: pop    r15
    0x26b6a12: pop    rbp
    0x26b6a13: ret
    */
    throw "TODO: reconstruct 0x26b6890";
}
// XP2 pending 0x26b6a20
unsigned int GameCore::AI::BehaviorTree::BehaviorTree::Next(unsigned int index) {
    /* XP2 assembly
    0x26b6a20: push   rbp
    0x26b6a21: push   r15
    0x26b6a23: push   r14
    0x26b6a25: push   rbx
    0x26b6a26: push   rax
    0x26b6a27: mov    r14d,esi
    0x26b6a2a: mov    rbx,rdi
    0x26b6a2d: lea    rdi,[rbx+0xd8]
    0x26b6a34: call   1f53bd0 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b6a39: mov    ebp,r14d
    0x26b6a3c: mov    rdi,rax
    0x26b6a3f: mov    rsi,rbp
    0x26b6a42: call   1e5a490 <Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26b6a47: mov    r15,rax
    0x26b6a4a: lea    rdi,[rbx+0xc0]
    0x26b6a51: mov    rsi,rbp
    0x26b6a54: call   1e71da0 <Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26b6a59: mov    esi,DWORD PTR [rax+0x4]
    0x26b6a5c: mov    rdi,QWORD PTR [rip+0x145583d]        # 3b0c2a0 <GameCore::AI::BehaviorTree::BehaviorTree::s_NextIndexFunctions-0xf5528>
    0x26b6a63: call   1e72ba0 <GameCore::IndexList<unsigned int (*)(unsigned int, GameCore::AI::BehaviorTree::DecisionState const&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b6a68: mov    edi,r14d
    0x26b6a6b: mov    rsi,r15
    0x26b6a6e: call   QWORD PTR [rax]
    0x26b6a70: mov    ebp,eax
    0x26b6a72: mov    rdi,rbx
    0x26b6a75: mov    esi,r14d
    0x26b6a78: call   1f42f00 <GameCore::AI::BehaviorTree::BehaviorTree::ParentUpdate(unsigned int)@plt>
    0x26b6a7d: cmp    ebp,eax
    0x26b6a7f: cmova  eax,ebp
    0x26b6a82: add    rsp,0x8
    0x26b6a86: pop    rbx
    0x26b6a87: pop    r14
    0x26b6a89: pop    r15
    0x26b6a8b: pop    rbp
    0x26b6a8c: ret
    */
    throw "TODO: reconstruct 0x26b6a20";
}
// XP2 pending 0x26b72b0
unsigned int GameCore::AI::BehaviorTree::BehaviorTree::ParentUpdate(unsigned int index) {
    /* XP2 assembly
    0x26b72b0: push   rbp
    0x26b72b1: push   r15
    0x26b72b3: push   r14
    0x26b72b5: push   r13
    0x26b72b7: push   r12
    0x26b72b9: push   rbx
    0x26b72ba: sub    rsp,0x38
    0x26b72be: mov    ebx,esi
    0x26b72c0: mov    r13,rdi
    0x26b72c3: lea    r14,[r13+0xe8]
    0x26b72ca: mov    r12d,ebx
    0x26b72cd: mov    rdi,r14
    0x26b72d0: mov    rsi,r12
    0x26b72d3: call   1e4efe0 <Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26b72d8: mov    ecx,DWORD PTR [rax]
    0x26b72da: xor    eax,eax
    0x26b72dc: cmp    ecx,ebx
    0x26b72de: jae    26b7448
    0x26b72e4: lea    rax,[r13+0xd8]
    0x26b72eb: mov    QWORD PTR [rsp+0x18],rax
    0x26b72f0: lea    rax,[r13+0xb0]
    0x26b72f7: mov    QWORD PTR [rsp+0x10],rax
    0x26b72fc: lea    rax,[r13+0xc0]
    0x26b7303: mov    QWORD PTR [rsp+0x20],rax
    0x26b7308: lea    rax,[r13+0x100]
    0x26b730f: mov    QWORD PTR [rsp+0x8],rax
    0x26b7314: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26b7320: mov    DWORD PTR [rsp+0x4],ebx
    0x26b7324: mov    r15d,ecx
    0x26b7327: mov    rbx,QWORD PTR [rsp+0x20]
    0x26b732c: mov    rdi,rbx
    0x26b732f: mov    rsi,r15
    0x26b7332: call   1e71da0 <Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26b7337: mov    ebp,DWORD PTR [rax+0x4]
    0x26b733a: mov    rdi,rbx
    0x26b733d: mov    rsi,r15
    0x26b7340: call   1e71da0 <Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26b7345: mov    eax,DWORD PTR [rax]
    0x26b7347: cmp    eax,0x3
    0x26b734a: je     26b7354
    0x26b734c: test   eax,eax
    0x26b734e: jne    26b7442
    0x26b7354: mov    rbx,QWORD PTR [rip+0x14613bd]        # 3b18718 <GameCore::AI::BehaviorTree::BehaviorTree::s_SelectorParentFunctions-0xe9010>
    0x26b735b: mov    rdi,rbx
    0x26b735e: mov    esi,ebp
    0x26b7360: call   1e11aa0 <GameCore::IndexList<unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE&, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::DecisionState&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b7365: cmp    QWORD PTR [rax],0x0
    0x26b7369: je     26b7442
    0x26b736f: mov    rdi,rbx
    0x26b7372: mov    rbx,r14
    0x26b7375: mov    esi,ebp
    0x26b7377: call   1e11aa0 <GameCore::IndexList<unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE&, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::DecisionState&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b737c: mov    rax,QWORD PTR [rax]
    0x26b737f: mov    QWORD PTR [rsp+0x30],rax
    0x26b7384: mov    rbp,QWORD PTR [rsp+0x8]
    0x26b7389: mov    rdi,rbp
    0x26b738c: call   1ec44e0 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b7391: mov    rdi,rax
    0x26b7394: mov    rsi,r15
    0x26b7397: call   1e67e00 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26b739c: mov    QWORD PTR [rsp+0x28],rax
    0x26b73a1: mov    rdi,rbp
    0x26b73a4: call   1ec44e0 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b73a9: mov    rdi,rax
    0x26b73ac: mov    rsi,r12
    0x26b73af: call   1e67e00 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26b73b4: mov    ebp,DWORD PTR [rax]
    0x26b73b6: mov    rdi,QWORD PTR [rsp+0x10]
    0x26b73bb: call   1f69a70 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b73c0: mov    rdi,rax
    0x26b73c3: mov    rsi,r15
    0x26b73c6: call   1ea7020 <Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26b73cb: lea    r14,[rax+0x8]
    0x26b73cf: mov    rdi,QWORD PTR [rsp+0x18]
    0x26b73d4: call   1f53bd0 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b73d9: mov    rdi,rax
    0x26b73dc: mov    rsi,r15
    0x26b73df: call   1e5a490 <Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26b73e4: mov    rdi,QWORD PTR [rsp+0x28]
    0x26b73e9: mov    esi,ebp
    0x26b73eb: mov    edx,DWORD PTR [rsp+0x4]
    0x26b73ef: mov    rcx,r14
    0x26b73f2: mov    r8,rax
    0x26b73f5: call   QWORD PTR [rsp+0x30]
    0x26b73f9: mov    ebp,eax
    0x26b73fb: test   ebp,ebp
    0x26b73fd: je     26b7442
    0x26b73ff: mov    r14,rbx
    0x26b7402: mov    rdi,r14
    0x26b7405: mov    rsi,r12
    0x26b7408: call   1e4efe0 <Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26b740d: mov    esi,DWORD PTR [rax]
    0x26b740f: mov    rdi,r13
    0x26b7412: call   1f42f00 <GameCore::AI::BehaviorTree::BehaviorTree::ParentUpdate(unsigned int)@plt>
    0x26b7417: cmp    ebp,eax
    0x26b7419: ja     26b7446
    0x26b741b: mov    rdi,r14
    0x26b741e: mov    rsi,r12
    0x26b7421: call   1e4efe0 <Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26b7426: mov    r12d,DWORD PTR [rax]
    0x26b7429: mov    rdi,r14
    0x26b742c: mov    rsi,r12
    0x26b742f: call   1e4efe0 <Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26b7434: mov    ecx,DWORD PTR [rax]
    0x26b7436: mov    ebx,r12d
    0x26b7439: cmp    ecx,r12d
    0x26b743c: jb     26b7320
    0x26b7442: xor    eax,eax
    0x26b7444: jmp    26b7448
    0x26b7446: mov    eax,ebp
    0x26b7448: add    rsp,0x38
    0x26b744c: pop    rbx
    0x26b744d: pop    r12
    0x26b744f: pop    r13
    0x26b7451: pop    r14
    0x26b7453: pop    r15
    0x26b7455: pop    rbp
    0x26b7456: ret
    */
    throw "TODO: reconstruct 0x26b72b0";
}
// XP2 pending 0x26b5c20
void GameCore::AI::BehaviorTree::BehaviorTree::SynchronizeDefinitions(FAutoVariableBase * nodeDefs) {
    /* XP2 assembly
    0x26b5c20: push   rbp
    0x26b5c21: push   rbx
    0x26b5c22: push   rax
    0x26b5c23: mov    rax,QWORD PTR [rdi]
    0x26b5c26: call   QWORD PTR [rax+0x58]
    0x26b5c29: mov    rbx,rsp
    0x26b5c2c: mov    rdi,rbx
    0x26b5c2f: mov    rsi,rax
    0x26b5c32: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x26b5c37: mov    rdi,rbx
    0x26b5c3a: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x26b5c3f: mov    ebp,eax
    0x26b5c41: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x26b5c46: mov    rdi,rax
    0x26b5c49: mov    esi,ebp
    0x26b5c4b: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x26b5c50: mov    rdi,rax
    0x26b5c53: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x26b5c58: mov    rbp,rax
    0x26b5c5b: mov    rdi,rbx
    0x26b5c5e: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x26b5c63: mov    rdi,rbp
    0x26b5c66: mov    esi,eax
    0x26b5c68: call   1e00090 <GameCore::AI::BehaviorTree::Manager::FindById(unsigned int)@plt>
    0x26b5c6d: test   rax,rax
    0x26b5c70: je     26b5c7a
    0x26b5c72: mov    rdi,rax
    0x26b5c75: call   1e093e0 <GameCore::AI::BehaviorTree::BehaviorTree::SyncDefsToBlackboard()@plt>
    0x26b5c7a: add    rsp,0x8
    0x26b5c7e: pop    rbx
    0x26b5c7f: pop    rbp
    0x26b5c80: ret
    */
    throw "TODO: reconstruct 0x26b5c20";
}
// XP2 pending 0x26b7460
void GameCore::AI::BehaviorTree::BehaviorTree::SyncDefsToBlackboard() {
    /* XP2 assembly
    0x26b7460: push   rbp
    0x26b7461: push   r15
    0x26b7463: push   r14
    0x26b7465: push   rbx
    0x26b7466: push   rax
    0x26b7467: mov    r14,rdi
    0x26b746a: cmp    QWORD PTR [r14+0x230],0x0
    0x26b7472: je     26b74dc
    0x26b7474: lea    rdi,[r14+0xb0]
    0x26b747b: call   1f69a70 <FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b7480: mov    r15,rax
    0x26b7483: mov    rdi,r15
    0x26b7486: call   1f2df50 <Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26b748b: mov    rbx,rax
    0x26b748e: mov    rdi,r15
    0x26b7491: call   1e210d0 <Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26b7496: mov    r15,rax
    0x26b7499: cmp    rbx,r15
    0x26b749c: je     26b74dc
    0x26b749e: sub    r15,rbx
    0x26b74a1: add    rbx,0x8
    0x26b74a5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26b74b0: mov    ebp,DWORD PTR [rbx-0x4]
    0x26b74b3: mov    rdi,QWORD PTR [r14+0x230]
    0x26b74ba: call   1ebd320 <GameCore::AI::BehaviorTree::Manager::EditBlackboard()@plt>
    0x26b74bf: mov    rdi,rbx
    0x26b74c2: mov    esi,ebp
    0x26b74c4: mov    rdx,rax
    0x26b74c7: call   1f88460 <GameCore::AI::BehaviorTree::NodeData::SyncNodeData(GameCore::AI::BehaviorTree::NODE_TYPE, GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26b74cc: add    rbx,0xb8
    0x26b74d3: add    r15,0xffffffffffffff48
    0x26b74da: jne    26b74b0
    0x26b74dc: add    rsp,0x8
    0x26b74e0: pop    rbx
    0x26b74e1: pop    r14
    0x26b74e3: pop    r15
    0x26b74e5: pop    rbp
    0x26b74e6: ret
    */
    throw "TODO: reconstruct 0x26b7460";
}
// XP2 pending 0x26b74f0
void GameCore::AI::BehaviorTree::BehaviorTree::LogNode(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::BehaviorTree::NodeDefinition & def, const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result) {
    /* XP2 assembly
    0x26b74f0: push   rbp
    0x26b74f1: push   r15
    0x26b74f3: push   r14
    0x26b74f5: push   r13
    0x26b74f7: push   r12
    0x26b74f9: push   rbx
    0x26b74fa: sub    rsp,0x28
    0x26b74fe: mov    r15d,r8d
    0x26b7501: mov    r14,rcx
    0x26b7504: mov    rbx,rdx
    0x26b7507: mov    r12,rsi
    0x26b750a: mov    rbp,rdi
    0x26b750d: test   r12,r12
    0x26b7510: je     26b7618
    0x26b7516: mov    rdi,rsp
    0x26b7519: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x26b751e: call   1f85070 <GameCore::Definitions::GetNodeDefinitionDefinitions()@plt>
    0x26b7523: mov    esi,DWORD PTR [rbx+0x4]
    0x26b7526: mov    rdi,rax
    0x26b7529: call   1f66960 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::At(unsigned int) const@plt>
    0x26b752e: mov    rdi,rax
    0x26b7531: call   1e6f230 <GameCore::Definition::NodeDefinition::GetNodeType() const@plt>
    0x26b7536: test   rax,rax
    0x26b7539: je     26b7610
    0x26b753f: mov    rax,QWORD PTR [r12]
    0x26b7543: mov    rax,QWORD PTR [rax+0x10]
    0x26b7547: mov    QWORD PTR [rsp+0x20],rax
    0x26b754c: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26b7551: mov    rdi,rax
    0x26b7554: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26b7559: mov    DWORD PTR [rsp+0xc],eax
    0x26b755d: mov    rdi,QWORD PTR [rbp+0x230]
    0x26b7564: call   1e3e7a0 <GameCore::AI::BehaviorTree::Manager::GetOwner()@plt>
    0x26b7569: mov    rdi,rax
    0x26b756c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26b7571: mov    DWORD PTR [rsp+0x8],eax
    0x26b7575: lea    rdi,[rbp+0x258]
    0x26b757c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26b7581: mov    QWORD PTR [rsp+0x18],rax
    0x26b7586: lea    rdi,[rbp+0x270]
    0x26b758d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26b7592: mov    QWORD PTR [rsp+0x10],rax
    0x26b7597: call   1f85070 <GameCore::Definitions::GetNodeDefinitionDefinitions()@plt>
    0x26b759c: mov    esi,DWORD PTR [rbx+0x4]
    0x26b759f: mov    rdi,rax
    0x26b75a2: call   1f66960 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::At(unsigned int) const@plt>
    0x26b75a7: mov    rdi,rax
    0x26b75aa: call   1e6f230 <GameCore::Definition::NodeDefinition::GetNodeType() const@plt>
    0x26b75af: mov    r13,rax
    0x26b75b2: mov    esi,DWORD PTR [rbx+0x4]
    0x26b75b5: mov    rdi,QWORD PTR [rip+0x1468c5c]        # 3b20218 <GameCore::AI::BehaviorTree::BehaviorTree::s_LogFunctions-0xe15d0>
    0x26b75bc: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b75c1: mov    rcx,rsp
    0x26b75c4: mov    rdi,r14
    0x26b75c7: mov    esi,r15d
    0x26b75ca: mov    rdx,rbp
    0x26b75cd: call   QWORD PTR [rax]
    0x26b75cf: mov    rbp,rax
    0x26b75d2: movsxd rbx,r15d
    0x26b75d5: lea    r10,[rip+0x13fbdf4]        # 3ab33d0 <GameCore::AI::BehaviorTree::ACTION_STATE_NAMES>
    0x26b75dc: sub    rsp,0x8
    0x26b75e0: lea    rsi,[rip+0x84c89c]        # 2f03e83 <typeinfo name for GameCore::AI::BehaviorTree::BehaviorTreeControlCallbacks+0x133>
    0x26b75e7: mov    eax,0x0
    0x26b75ec: mov    rdi,r12
    0x26b75ef: mov    edx,DWORD PTR [rsp+0x14]
    0x26b75f3: mov    ecx,DWORD PTR [rsp+0x10]
    0x26b75f7: mov    r8,QWORD PTR [rsp+0x20]
    0x26b75fc: mov    r9,QWORD PTR [rsp+0x18]
    0x26b7601: push   rbp
    0x26b7602: push   r13
    0x26b7604: push   QWORD PTR [r10+rbx*8]
    0x26b7608: call   QWORD PTR [rsp+0x40]
    0x26b760c: add    rsp,0x20
    0x26b7610: mov    rdi,rsp
    0x26b7613: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26b7618: add    rsp,0x28
    0x26b761c: pop    rbx
    0x26b761d: pop    r12
    0x26b761f: pop    r13
    0x26b7621: pop    r14
    0x26b7623: pop    r15
    0x26b7625: pop    rbp
    0x26b7626: ret
    0x26b7627: mov    rbx,rax
    0x26b762a: mov    rdi,rsp
    0x26b762d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26b7632: mov    rdi,rbx
    0x26b7635: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26b74f0";
}
// XP2 pending 0x26b8ba0
unsigned int GameCore::AI::BehaviorTree::BehaviorTree::DefaultNextIndexFunction(unsigned int index, const GameCore::AI::BehaviorTree::DecisionState & decision) {
    /* XP2 assembly
    0x26b8ba0: lea    eax,[rdi+0x1]
    0x26b8ba3: ret
    */
    throw "TODO: reconstruct 0x26b8ba0";
}
// XP2 pending 0x26b8bb0
const char * GameCore::AI::BehaviorTree::BehaviorTree::DefaultLogFunction(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE state, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26b8bb0: lea    rax,[rip+0x74419b]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26b8bb7: ret
    */
    throw "TODO: reconstruct 0x26b8bb0";
}
// XP2 pending 0x26b3a60
void GameCore::AI::BehaviorTree::BehaviorTree::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x26b3a60: push   rbp
    0x26b3a61: push   r15
    0x26b3a63: push   r14
    0x26b3a65: push   r12
    0x26b3a67: push   rbx
    0x26b3a68: sub    rsp,0x20
    0x26b3a6c: mov    r14,rsi
    0x26b3a6f: mov    rbx,rdi
    0x26b3a72: call   1f447f0 <GameCore::AI::BehaviorTree::BehaviorTree::Uninitialize()@plt>
    0x26b3a77: lea    rsi,[rsp+0xc]
    0x26b3a7c: mov    rdi,r14
    0x26b3a7f: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x26b3a84: lea    rsi,[rsp+0x1c]
    0x26b3a89: mov    rdi,r14
    0x26b3a8c: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x26b3a91: lea    rsi,[rsp+0x18]
    0x26b3a96: mov    rdi,r14
    0x26b3a99: call   1e592e0 <void Serialization::EnumFromStream<GameCore::PlayerTypes>(Serialization::IStream&, GameCore::PlayerTypes&)@plt>
    0x26b3a9e: mov    edi,DWORD PTR [rsp+0x18]
    0x26b3aa2: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x26b3aa7: mov    r15,rax
    0x26b3aaa: mov    ebp,DWORD PTR [rsp+0x1c]
    0x26b3aae: mov    rdi,r15
    0x26b3ab1: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x26b3ab6: xor    ecx,ecx
    0x26b3ab8: mov    rdi,rbx
    0x26b3abb: mov    esi,ebp
    0x26b3abd: mov    rdx,rax
    0x26b3ac0: call   1e81b50 <GameCore::AI::BehaviorTree::BehaviorTree::Initialize(unsigned int, GameCore::AI::BehaviorTree::Manager&, bool)@plt>
    0x26b3ac5: lea    rbp,[rbx+0x1a8]
    0x26b3acc: mov    rdi,r14
    0x26b3acf: mov    rsi,rbp
    0x26b3ad2: call   1e62c90 <Serialization::IStream& operator>><unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::IStream&, FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>&)@plt>
    0x26b3ad7: lea    rsi,[rip+0x850266]        # 2f03d44 <GameCore::INVALID_ID>
    0x26b3ade: mov    rdi,rbp
    0x26b3ae1: call   1e92ff0 <FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>::operator!=(unsigned int const&) const@plt>
    0x26b3ae6: test   al,al
    0x26b3ae8: je     26b3b1a
    0x26b3aea: mov    rdi,r15
    0x26b3aed: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26b3af2: mov    esi,DWORD PTR [rbx+0x1b8]
    0x26b3af8: mov    rdi,rax
    0x26b3afb: call   1e870d0 <GameCore::AI::Control::Manager::Find(unsigned int)@plt>
    0x26b3b00: test   rax,rax
    0x26b3b03: je     26b3b1a
    0x26b3b05: mov    esi,DWORD PTR [rbx+0x1b8]
    0x26b3b0b: lea    rdx,[rbx+0x220]
    0x26b3b12: mov    rdi,rax
    0x26b3b15: call   1e8be50 <GameCore::AI::Control::Instance::Initialize(unsigned int, GameCore::AI::Control::Callbacks*)@plt>
    0x26b3b1a: lea    rsi,[rbx+0x130]
    0x26b3b21: mov    rdi,r14
    0x26b3b24: call   1f37a50 <Serialization::IStream& operator>><bool, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::IStream&, FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>&)@plt>
    0x26b3b29: lea    rsi,[rbx+0x148]
    0x26b3b30: mov    rdi,r14
    0x26b3b33: call   1f37a50 <Serialization::IStream& operator>><bool, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::IStream&, FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>&)@plt>
    0x26b3b38: lea    rsi,[rbx+0x160]
    0x26b3b3f: mov    rdi,r14
    0x26b3b42: call   1f37a50 <Serialization::IStream& operator>><bool, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::IStream&, FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>&)@plt>
    0x26b3b47: lea    rsi,[rbx+0x178]
    0x26b3b4e: mov    edx,DWORD PTR [rsp+0xc]
    0x26b3b52: mov    DWORD PTR [rsp+0x8],0x2
    0x26b3b5a: mov    BYTE PTR [rsp+0x10],0x1
    0x26b3b5f: lea    rcx,[rsp+0x8]
    0x26b3b64: lea    r8,[rsp+0x10]
    0x26b3b69: mov    rdi,r14
    0x26b3b6c: call   1ec0680 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>, bool>(Serialization::IStream&, FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>&, int, int&&, bool&&)@plt>
    0x26b3b71: lea    rsi,[rbx+0x190]
    0x26b3b78: mov    edx,DWORD PTR [rsp+0xc]
    0x26b3b7c: mov    DWORD PTR [rsp+0x8],0x5
    0x26b3b84: mov    BYTE PTR [rsp+0x10],0x0
    0x26b3b89: lea    rcx,[rsp+0x8]
    0x26b3b8e: lea    r8,[rsp+0x10]
    0x26b3b93: mov    rdi,r14
    0x26b3b96: call   1ec0680 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>, bool>(Serialization::IStream&, FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree>&, int, int&&, bool&&)@plt>
    0x26b3b9b: lea    rsi,[rbx+0x260]
    0x26b3ba2: mov    rdi,r14
    0x26b3ba5: call   1f74a90 <Serialization::IStream& operator>><String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::IStream&, FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree>&)@plt>
    0x26b3baa: lea    rsi,[rbx+0x248]
    0x26b3bb1: mov    rdi,r14
    0x26b3bb4: call   1f74a90 <Serialization::IStream& operator>><String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::IStream&, FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree>&)@plt>
    0x26b3bb9: lea    rdi,[rbx+0x1d8]
    0x26b3bc0: call   1e1b1e0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b3bc5: mov    rdi,r14
    0x26b3bc8: mov    rsi,rax
    0x26b3bcb: call   1fb0a10 <void Serialization::EnumFromStream<GameCore::AI::Control::ControlPriority>(Serialization::IStream&, GameCore::AI::Control::ControlPriority&)@plt>
    0x26b3bd0: lea    rdi,[rbx+0x1f0]
    0x26b3bd7: call   1e1b1e0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b3bdc: mov    rdi,r14
    0x26b3bdf: mov    rsi,rax
    0x26b3be2: call   1fb0a10 <void Serialization::EnumFromStream<GameCore::AI::Control::ControlPriority>(Serialization::IStream&, GameCore::AI::Control::ControlPriority&)@plt>
    0x26b3be7: lea    rsi,[rbx+0x1c0]
    0x26b3bee: mov    rdi,r14
    0x26b3bf1: call   1e62c90 <Serialization::IStream& operator>><unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::IStream&, FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>&)@plt>
    0x26b3bf6: lea    r12,[rbx+0x368]
    0x26b3bfd: mov    rdi,r12
    0x26b3c00: call   1e3ff30 <FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b3c05: mov    edx,DWORD PTR [rsp+0xc]
    0x26b3c09: mov    DWORD PTR [rsp+0x8],0x3
    0x26b3c11: lea    r8,[rip+0x85012c]        # 2f03d44 <GameCore::INVALID_ID>
    0x26b3c18: lea    rcx,[rsp+0x8]
    0x26b3c1d: mov    rdi,r14
    0x26b3c20: mov    rsi,rax
    0x26b3c23: call   1e556a0 <Serialization::IStream& Serialization::ReadVersioned<unsigned int, unsigned int const&>(Serialization::IStream&, unsigned int&, int, int&&, unsigned int const&)@plt>
    0x26b3c28: mov    esi,DWORD PTR [rbx+0x1d0]
    0x26b3c2e: mov    rdi,rbx
    0x26b3c31: call   1f69160 <GameCore::AI::BehaviorTree::BehaviorTree::InitializeTreeId(unsigned int)@plt>
    0x26b3c36: cmp    DWORD PTR [rsp+0xc],0x2
    0x26b3c3b: ja     26b3c78
    0x26b3c3d: mov    rdi,r15
    0x26b3c40: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x26b3c45: mov    esi,DWORD PTR [rbx+0x1b8]
    0x26b3c4b: mov    rdi,rax
    0x26b3c4e: call   1f43200 <GameCore::AI::Military::GetOperationForTree(unsigned int)@plt>
    0x26b3c53: test   rax,rax
    0x26b3c56: je     26b3c62
    0x26b3c58: mov    rdi,rax
    0x26b3c5b: call   1e0b8c0 <GameCore::AI::Operation::Operation::GetControlId() const@plt>
    0x26b3c60: jmp    26b3c67
    0x26b3c62: mov    eax,0xffffffff
    0x26b3c67: mov    DWORD PTR [rsp+0x8],eax
    0x26b3c6b: lea    rsi,[rsp+0x8]
    0x26b3c70: mov    rdi,r12
    0x26b3c73: call   1f3a110 <FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>::operator=(unsigned int&&)@plt>
    0x26b3c78: lea    rdi,[rbx+0x208]
    0x26b3c7f: call   1f1a940 <FAutoVariable<FixedPointT<8u>, GameCore::AI::BehaviorTree::BehaviorTree>::edit()@plt>
    0x26b3c84: mov    rbp,rax
    0x26b3c87: mov    r15d,DWORD PTR [rsp+0xc]
    0x26b3c8c: mov    DWORD PTR [rsp+0x8],0x4
    0x26b3c94: lea    r12,[rsp+0x10]
    0x26b3c99: xor    esi,esi
    0x26b3c9b: mov    rdi,r12
    0x26b3c9e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26b3ca3: lea    rcx,[rsp+0x8]
    0x26b3ca8: mov    rdi,r14
    0x26b3cab: mov    rsi,rbp
    0x26b3cae: mov    edx,r15d
    0x26b3cb1: mov    r8,r12
    0x26b3cb4: call   1e19e40 <Serialization::IStream& Serialization::ReadVersioned<FixedPointT<8u>, FixedPointT<8u> >(Serialization::IStream&, FixedPointT<8u>&, int, int&&, FixedPointT<8u>&&)@plt>
    0x26b3cb9: lea    rsi,[rbx+0x278]
    0x26b3cc0: mov    rdi,r14
    0x26b3cc3: call   1f1d640 <Serialization::IStream& operator>><GameCore::AI::GameModifierAnalysis, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::IStream&, FAutoVariable<GameCore::AI::GameModifierAnalysis, GameCore::AI::BehaviorTree::BehaviorTree>&)@plt>
    0x26b3cc8: lea    rsi,[rbx+0x100]
    0x26b3ccf: mov    rdi,r14
    0x26b3cd2: call   1e7a470 <Serialization::IStream& operator>><Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::IStream&, FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>&)@plt>
    0x26b3cd7: lea    rsi,[rbx+0xd8]
    0x26b3cde: mov    rdi,r14
    0x26b3ce1: call   1f5e7c0 <Serialization::IStream& operator>><Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::IStream&, FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>&)@plt>
    0x26b3ce6: lea    rsi,[rbx+0xb0]
    0x26b3ced: mov    rdi,r14
    0x26b3cf0: call   1e03dc0 <Serialization::IStream& operator>><Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::IStream&, FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>&)@plt>
    0x26b3cf5: mov    rdi,rbx
    0x26b3cf8: call   1e093e0 <GameCore::AI::BehaviorTree::BehaviorTree::SyncDefsToBlackboard()@plt>
    0x26b3cfd: add    rbx,0x380
    0x26b3d04: mov    rdi,r14
    0x26b3d07: mov    rsi,rbx
    0x26b3d0a: call   1ee8fe0 <Serialization::IStream& operator>><Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::IStream&, FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>&)@plt>
    0x26b3d0f: add    rsp,0x20
    0x26b3d13: pop    rbx
    0x26b3d14: pop    r12
    0x26b3d16: pop    r14
    0x26b3d18: pop    r15
    0x26b3d1a: pop    rbp
    0x26b3d1b: ret
    */
    throw "TODO: reconstruct 0x26b3a60";
}
// XP2 pending 0x26b38d0
void GameCore::AI::BehaviorTree::BehaviorTree::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x26b38d0: push   r14
    0x26b38d2: push   rbx
    0x26b38d3: push   rax
    0x26b38d4: mov    rbx,rsi
    0x26b38d7: mov    r14,rdi
    0x26b38da: mov    DWORD PTR [rsp+0x4],0x5
    0x26b38e2: lea    rsi,[rsp+0x4]
    0x26b38e7: mov    rdi,rbx
    0x26b38ea: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26b38ef: lea    rsi,[r14+0x98]
    0x26b38f6: mov    rdi,rbx
    0x26b38f9: call   1e22f20 <Serialization::OStream& operator<< <unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::OStream&, FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b38fe: mov    rdi,QWORD PTR [r14+0x230]
    0x26b3905: call   1e3e7a0 <GameCore::AI::BehaviorTree::Manager::GetOwner()@plt>
    0x26b390a: mov    rdi,rax
    0x26b390d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26b3912: mov    DWORD PTR [rsp],eax
    0x26b3915: mov    rsi,rsp
    0x26b3918: mov    rdi,rbx
    0x26b391b: call   1e8d360 <Serialization::operator<<(Serialization::OStream&, GameCore::PlayerTypes const&)@plt>
    0x26b3920: lea    rsi,[r14+0x1a8]
    0x26b3927: mov    rdi,rbx
    0x26b392a: call   1e22f20 <Serialization::OStream& operator<< <unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::OStream&, FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b392f: lea    rsi,[r14+0x130]
    0x26b3936: mov    rdi,rbx
    0x26b3939: call   1e3ed80 <Serialization::OStream& operator<< <bool, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::OStream&, FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b393e: lea    rsi,[r14+0x148]
    0x26b3945: mov    rdi,rbx
    0x26b3948: call   1e3ed80 <Serialization::OStream& operator<< <bool, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::OStream&, FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b394d: lea    rsi,[r14+0x160]
    0x26b3954: mov    rdi,rbx
    0x26b3957: call   1e3ed80 <Serialization::OStream& operator<< <bool, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::OStream&, FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b395c: lea    rsi,[r14+0x178]
    0x26b3963: mov    rdi,rbx
    0x26b3966: call   1e3ed80 <Serialization::OStream& operator<< <bool, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::OStream&, FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b396b: lea    rsi,[r14+0x190]
    0x26b3972: mov    rdi,rbx
    0x26b3975: call   1e3ed80 <Serialization::OStream& operator<< <bool, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::OStream&, FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b397a: lea    rsi,[r14+0x260]
    0x26b3981: mov    rdi,rbx
    0x26b3984: call   1f57d40 <Serialization::OStream& operator<< <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::OStream&, FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b3989: lea    rsi,[r14+0x248]
    0x26b3990: mov    rdi,rbx
    0x26b3993: call   1f57d40 <Serialization::OStream& operator<< <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::OStream&, FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b3998: lea    rsi,[r14+0x1d8]
    0x26b399f: mov    rdi,rbx
    0x26b39a2: call   1f16dc0 <void Serialization::EnumToStream<FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::BehaviorTree::BehaviorTree> >(Serialization::OStream&, FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b39a7: lea    rsi,[r14+0x1f0]
    0x26b39ae: mov    rdi,rbx
    0x26b39b1: call   1f16dc0 <void Serialization::EnumToStream<FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::BehaviorTree::BehaviorTree> >(Serialization::OStream&, FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b39b6: lea    rsi,[r14+0x1c0]
    0x26b39bd: mov    rdi,rbx
    0x26b39c0: call   1e22f20 <Serialization::OStream& operator<< <unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::OStream&, FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b39c5: lea    rsi,[r14+0x368]
    0x26b39cc: mov    rdi,rbx
    0x26b39cf: call   1e22f20 <Serialization::OStream& operator<< <unsigned int, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::OStream&, FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b39d4: lea    rsi,[r14+0x208]
    0x26b39db: mov    rdi,rbx
    0x26b39de: call   1fb1120 <Serialization::OStream& operator<< <FixedPointT<8u>, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::OStream&, FAutoVariable<FixedPointT<8u>, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b39e3: lea    rsi,[r14+0x278]
    0x26b39ea: mov    rdi,rbx
    0x26b39ed: call   1f518f0 <Serialization::OStream& operator<< <GameCore::AI::GameModifierAnalysis, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::OStream&, FAutoVariable<GameCore::AI::GameModifierAnalysis, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b39f2: lea    rsi,[r14+0x100]
    0x26b39f9: mov    rdi,rbx
    0x26b39fc: call   1f9aff0 <Serialization::OStream& operator<< <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::OStream&, FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b3a01: lea    rsi,[r14+0xd8]
    0x26b3a08: mov    rdi,rbx
    0x26b3a0b: call   1e9a320 <Serialization::OStream& operator<< <Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::OStream&, FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b3a10: lea    rsi,[r14+0xb0]
    0x26b3a17: mov    rdi,rbx
    0x26b3a1a: call   1ed8cd0 <Serialization::OStream& operator<< <Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::OStream&, FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b3a1f: lea    rsi,[r14+0x380]
    0x26b3a26: mov    rdi,rbx
    0x26b3a29: call   1fa6ae0 <Serialization::OStream& operator<< <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree>(Serialization::OStream&, FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::BehaviorTree::BehaviorTree> const&)@plt>
    0x26b3a2e: add    rsp,0x8
    0x26b3a32: pop    rbx
    0x26b3a33: pop    r14
    0x26b3a35: ret
    */
    throw "TODO: reconstruct 0x26b38d0";
}
// XP2 pending 0x26b4600
void GameCore::AI::BehaviorTree::BehaviorTree::InitializeUpdateFunctions() {
    /* XP2 assembly
    0x26b4600: push   rbp
    0x26b4601: push   r15
    0x26b4603: push   r14
    0x26b4605: push   r13
    0x26b4607: push   r12
    0x26b4609: push   rbx
    0x26b460a: push   rax
    0x26b460b: mov    rax,QWORD PTR [rip+0x14524ae]        # 3b06ac0 <GameCore::AI::BehaviorTree::BehaviorTree::s_UpdateFunctionsInitialized-0xfac40>
    0x26b4612: mov    BYTE PTR [rax],0x1
    0x26b4615: mov    QWORD PTR [rsp],0x0
    0x26b461d: mov    r14,QWORD PTR [rip+0x1465d4c]        # 3b1a370 <GameCore::AI::BehaviorTree::BehaviorTree::s_SelectorUpdateFunctions-0xe7398>
    0x26b4624: mov    rsi,rsp
    0x26b4627: mov    rdi,r14
    0x26b462a: call   1fb4540 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::Reset(GameCore::AI::BehaviorTree::ACTION_STATE (* const&)(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&))@plt>
    0x26b462f: mov    QWORD PTR [rsp],0x0
    0x26b4637: mov    rbp,QWORD PTR [rip+0x146a2ca]        # 3b1e908 <GameCore::AI::BehaviorTree::BehaviorTree::s_DecoratorUpdateFunctions-0xe2e40>
    0x26b463e: mov    rsi,rsp
    0x26b4641: mov    rdi,rbp
    0x26b4644: call   1f26f30 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::Reset(GameCore::AI::BehaviorTree::ACTION_STATE (* const&)(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&))@plt>
    0x26b4649: mov    QWORD PTR [rsp],0x0
    0x26b4651: mov    r13,QWORD PTR [rip+0x14640c0]        # 3b18718 <GameCore::AI::BehaviorTree::BehaviorTree::s_SelectorParentFunctions-0xe9010>
    0x26b4658: mov    rsi,rsp
    0x26b465b: mov    rdi,r13
    0x26b465e: call   1f01030 <GameCore::IndexList<unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE&, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::DecisionState&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::Reset(unsigned int (* const&)(GameCore::AI::BehaviorTree::ACTION_STATE&, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::DecisionState&))@plt>
    0x26b4663: mov    QWORD PTR [rsp],0x0
    0x26b466b: mov    rbx,QWORD PTR [rip+0x1457cde]        # 3b0c350 <GameCore::AI::BehaviorTree::BehaviorTree::s_LeafUpdateFunctions-0xf5418>
    0x26b4672: mov    rsi,rsp
    0x26b4675: mov    rdi,rbx
    0x26b4678: call   1e7fd90 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::Reset(GameCore::AI::BehaviorTree::ACTION_STATE (* const&)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&))@plt>
    0x26b467d: mov    QWORD PTR [rsp],0x0
    0x26b4685: mov    rdi,QWORD PTR [rip+0x1468c4c]        # 3b1d2d8 <GameCore::AI::BehaviorTree::BehaviorTree::s_DecisionUpdateFunctions-0xe44b0>
    0x26b468c: mov    rsi,rsp
    0x26b468f: call   1f79ea0 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::Reset(GameCore::AI::BehaviorTree::ACTION_STATE (* const&)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&))@plt>
    0x26b4694: mov    QWORD PTR [rsp],0x0
    0x26b469c: mov    r12,QWORD PTR [rip+0x145d425]        # 3b11ac8 <GameCore::AI::BehaviorTree::BehaviorTree::s_ExecuteFunctions-0xefce0>
    0x26b46a3: mov    rsi,rsp
    0x26b46a6: mov    rdi,r12
    0x26b46a9: call   1ee2f00 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::Reset(void (* const&)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&))@plt>
    0x26b46ae: mov    QWORD PTR [rsp],0x0
    0x26b46b6: mov    rdi,QWORD PTR [rip+0x1457be3]        # 3b0c2a0 <GameCore::AI::BehaviorTree::BehaviorTree::s_NextIndexFunctions-0xf5528>
    0x26b46bd: mov    rsi,rsp
    0x26b46c0: call   1fb1ef0 <GameCore::IndexList<unsigned int (*)(unsigned int, GameCore::AI::BehaviorTree::DecisionState const&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::Reset(unsigned int (* const&)(unsigned int, GameCore::AI::BehaviorTree::DecisionState const&))@plt>
    0x26b46c5: mov    QWORD PTR [rsp],0x0
    0x26b46cd: mov    rdi,QWORD PTR [rip+0x146bb44]        # 3b20218 <GameCore::AI::BehaviorTree::BehaviorTree::s_LogFunctions-0xe15d0>
    0x26b46d4: mov    rsi,rsp
    0x26b46d7: call   1e7b520 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::Reset(char const* (* const&)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&))@plt>
    0x26b46dc: mov    rax,QWORD PTR [rip+0x146470d]        # 3b18df0 <GameCore::AI::BehaviorTree::NT_CONCURRENT-0xe8a28>
    0x26b46e3: mov    esi,DWORD PTR [rax]
    0x26b46e5: mov    rdi,r14
    0x26b46e8: call   1e3d0e0 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b46ed: mov    rcx,QWORD PTR [rip+0x145452c]        # 3b08c20 <GameCore::AI::BehaviorTree::ConcurrentNode::Update(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&)+0x1433ad0>
    0x26b46f4: mov    QWORD PTR [rax],rcx
    0x26b46f7: mov    rax,QWORD PTR [rip+0x146360a]        # 3b17d08 <GameCore::AI::BehaviorTree::NT_PRIORITY-0xe9b14>
    0x26b46fe: mov    esi,DWORD PTR [rax]
    0x26b4700: mov    rdi,r14
    0x26b4703: call   1e3d0e0 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4708: mov    rcx,QWORD PTR [rip+0x1456f99]        # 3b0b6a8 <GameCore::AI::BehaviorTree::PriorityNode::Update(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&)+0x14303d8>
    0x26b470f: mov    QWORD PTR [rax],rcx
    0x26b4712: mov    rax,QWORD PTR [rip+0x1461c6f]        # 3b16388 <GameCore::AI::BehaviorTree::NT_SEQUENCE-0xeb498>
    0x26b4719: mov    esi,DWORD PTR [rax]
    0x26b471b: mov    rdi,r14
    0x26b471e: call   1e3d0e0 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4723: mov    rcx,QWORD PTR [rip+0x146c27e]        # 3b209a8 <GameCore::AI::BehaviorTree::SequenceNode::Update(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&)+0x1443d48>
    0x26b472a: mov    QWORD PTR [rax],rcx
    0x26b472d: mov    rax,QWORD PTR [rip+0x14693dc]        # 3b1db10 <GameCore::AI::BehaviorTree::NT_CONTRACT_DECORATOR-0xe3d8c>
    0x26b4734: mov    esi,DWORD PTR [rax]
    0x26b4736: mov    rdi,rbp
    0x26b4739: call   1f7fe10 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b473e: mov    rcx,QWORD PTR [rip+0x145eb3b]        # 3b13280 <GameCore::AI::BehaviorTree::ContractManagerDecorator::Update(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x14387a0>
    0x26b4745: mov    QWORD PTR [rax],rcx
    0x26b4748: mov    rax,QWORD PTR [rip+0x14639e1]        # 3b18130 <GameCore::AI::BehaviorTree::NT_DIFFICULTY_DECORATOR-0xe9744>
    0x26b474f: mov    esi,DWORD PTR [rax]
    0x26b4751: mov    rdi,rbp
    0x26b4754: call   1f7fe10 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4759: mov    rcx,QWORD PTR [rip+0x1457e00]        # 3b0c560 <GameCore::AI::BehaviorTree::DifficultyDecorator::Update(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1432230>
    0x26b4760: mov    QWORD PTR [rax],rcx
    0x26b4763: mov    rax,QWORD PTR [rip+0x1452c06]        # 3b07370 <GameCore::AI::BehaviorTree::NT_NOT-0xfa4ec>
    0x26b476a: mov    esi,DWORD PTR [rax]
    0x26b476c: mov    rdi,rbp
    0x26b476f: call   1f7fe10 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4774: mov    rcx,QWORD PTR [rip+0x1467e7d]        # 3b1c5f8 <GameCore::AI::BehaviorTree::NotNode::Update(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1442308>
    0x26b477b: mov    QWORD PTR [rax],rcx
    0x26b477e: mov    rax,QWORD PTR [rip+0x145343b]        # 3b07bc0 <GameCore::AI::BehaviorTree::NT_INTERVAL_DECORATOR-0xf9cc8>
    0x26b4785: mov    esi,DWORD PTR [rax]
    0x26b4787: mov    rdi,rbp
    0x26b478a: call   1f7fe10 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b478f: mov    rcx,QWORD PTR [rip+0x14673d2]        # 3b1bb68 <GameCore::AI::BehaviorTree::IntervalDecorator::Update(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1441458>
    0x26b4796: mov    QWORD PTR [rax],rcx
    0x26b4799: mov    rax,QWORD PTR [rip+0x14673e0]        # 3b1bb80 <GameCore::AI::BehaviorTree::NT_PLAYER_ABILITY_DECORATOR-0xe5d98>
    0x26b47a0: mov    esi,DWORD PTR [rax]
    0x26b47a2: mov    rdi,rbp
    0x26b47a5: call   1f7fe10 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b47aa: mov    rcx,QWORD PTR [rip+0x146c13f]        # 3b208f0 <GameCore::AI::BehaviorTree::HasPlayerAbilityDecorator::Update(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1446380>
    0x26b47b1: mov    QWORD PTR [rax],rcx
    0x26b47b4: mov    r14,QWORD PTR [rip+0x1455935]        # 3b0a0f0 <GameCore::AI::BehaviorTree::NT_TURNLIMIT_DECORATOR-0xf77a0>
    0x26b47bb: mov    esi,DWORD PTR [r14]
    0x26b47be: mov    rdi,rbp
    0x26b47c1: call   1f7fe10 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b47c6: mov    rcx,QWORD PTR [rip+0x14612a3]        # 3b15a70 <GameCore::AI::BehaviorTree::TurnLimitDecorator::Update(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x143b270>
    0x26b47cd: mov    QWORD PTR [rax],rcx
    0x26b47d0: mov    r15,QWORD PTR [rip+0x146bd71]        # 3b20548 <GameCore::AI::BehaviorTree::NT_NAVAL_CHOOSE_TARGET-0xe13ac>
    0x26b47d7: mov    esi,DWORD PTR [r15]
    0x26b47da: mov    rdi,rbp
    0x26b47dd: call   1f7fe10 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b47e2: mov    rcx,QWORD PTR [rip+0x1460907]        # 3b150f0 <GameCore::AI::BehaviorTree::NavalChooseTargetDecorator::Update(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x142beb0>
    0x26b47e9: mov    QWORD PTR [rax],rcx
    0x26b47ec: mov    rax,QWORD PTR [rip+0x14645fd]        # 3b18df0 <GameCore::AI::BehaviorTree::NT_CONCURRENT-0xe8a28>
    0x26b47f3: mov    esi,DWORD PTR [rax]
    0x26b47f5: mov    rdi,r13
    0x26b47f8: call   1e11aa0 <GameCore::IndexList<unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE&, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::DecisionState&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b47fd: mov    rcx,QWORD PTR [rip+0x1463aac]        # 3b182b0 <GameCore::AI::BehaviorTree::ConcurrentNode::ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE&, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::DecisionState&)+0x1443150>
    0x26b4804: mov    QWORD PTR [rax],rcx
    0x26b4807: mov    rax,QWORD PTR [rip+0x14634fa]        # 3b17d08 <GameCore::AI::BehaviorTree::NT_PRIORITY-0xe9b14>
    0x26b480e: mov    esi,DWORD PTR [rax]
    0x26b4810: mov    rdi,r13
    0x26b4813: call   1e11aa0 <GameCore::IndexList<unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE&, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::DecisionState&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4818: mov    rcx,QWORD PTR [rip+0x145e609]        # 3b12e28 <GameCore::AI::BehaviorTree::PriorityNode::ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE&, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::DecisionState&)+0x1437b48>
    0x26b481f: mov    QWORD PTR [rax],rcx
    0x26b4822: mov    rax,QWORD PTR [rip+0x1461b5f]        # 3b16388 <GameCore::AI::BehaviorTree::NT_SEQUENCE-0xeb498>
    0x26b4829: mov    esi,DWORD PTR [rax]
    0x26b482b: mov    rdi,r13
    0x26b482e: call   1e11aa0 <GameCore::IndexList<unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE&, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::DecisionState&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4833: mov    rcx,QWORD PTR [rip+0x1455c5e]        # 3b0a498 <GameCore::AI::BehaviorTree::SequenceNode::ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE&, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::DecisionState&)+0x142d818>
    0x26b483a: mov    QWORD PTR [rax],rcx
    0x26b483d: mov    rax,QWORD PTR [rip+0x14692cc]        # 3b1db10 <GameCore::AI::BehaviorTree::NT_CONTRACT_DECORATOR-0xe3d8c>
    0x26b4844: mov    esi,DWORD PTR [rax]
    0x26b4846: mov    rdi,r13
    0x26b4849: call   1e11aa0 <GameCore::IndexList<unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE&, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::DecisionState&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b484e: mov    rcx,QWORD PTR [rip+0x146902b]        # 3b1d880 <GameCore::AI::BehaviorTree::ContractManagerDecorator::ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE&, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::DecisionState&)+0x14428f0>
    0x26b4855: mov    QWORD PTR [rax],rcx
    0x26b4858: mov    rax,QWORD PTR [rip+0x14638d1]        # 3b18130 <GameCore::AI::BehaviorTree::NT_DIFFICULTY_DECORATOR-0xe9744>
    0x26b485f: mov    esi,DWORD PTR [rax]
    0x26b4861: mov    rdi,r13
    0x26b4864: call   1e11aa0 <GameCore::IndexList<unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE&, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::DecisionState&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4869: mov    rcx,QWORD PTR [rip+0x1453bd8]        # 3b08448 <GameCore::AI::BehaviorTree::DifficultyDecorator::ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE&, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::DecisionState&)+0x142df88>
    0x26b4870: mov    QWORD PTR [rax],rcx
    0x26b4873: mov    rax,QWORD PTR [rip+0x1452af6]        # 3b07370 <GameCore::AI::BehaviorTree::NT_NOT-0xfa4ec>
    0x26b487a: mov    esi,DWORD PTR [rax]
    0x26b487c: mov    rdi,r13
    0x26b487f: call   1e11aa0 <GameCore::IndexList<unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE&, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::DecisionState&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4884: mov    rcx,QWORD PTR [rip+0x14535bd]        # 3b07e48 <GameCore::AI::BehaviorTree::NotNode::ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE&, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::DecisionState&)+0x142db48>
    0x26b488b: mov    QWORD PTR [rax],rcx
    0x26b488e: mov    rax,QWORD PTR [rip+0x145332b]        # 3b07bc0 <GameCore::AI::BehaviorTree::NT_INTERVAL_DECORATOR-0xf9cc8>
    0x26b4895: mov    esi,DWORD PTR [rax]
    0x26b4897: mov    rdi,r13
    0x26b489a: call   1e11aa0 <GameCore::IndexList<unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE&, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::DecisionState&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b489f: mov    rcx,QWORD PTR [rip+0x146348a]        # 3b17d30 <GameCore::AI::BehaviorTree::IntervalDecorator::ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE&, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::DecisionState&)+0x143d5b0>
    0x26b48a6: mov    QWORD PTR [rax],rcx
    0x26b48a9: mov    rax,QWORD PTR [rip+0x14672d0]        # 3b1bb80 <GameCore::AI::BehaviorTree::NT_PLAYER_ABILITY_DECORATOR-0xe5d98>
    0x26b48b0: mov    esi,DWORD PTR [rax]
    0x26b48b2: mov    rdi,r13
    0x26b48b5: call   1e11aa0 <GameCore::IndexList<unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE&, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::DecisionState&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b48ba: mov    rcx,QWORD PTR [rip+0x145e22f]        # 3b12af0 <GameCore::AI::BehaviorTree::HasPlayerAbilityDecorator::ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE&, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::DecisionState&)+0x14384c0>
    0x26b48c1: mov    QWORD PTR [rax],rcx
    0x26b48c4: mov    esi,DWORD PTR [r14]
    0x26b48c7: mov    rdi,r13
    0x26b48ca: call   1e11aa0 <GameCore::IndexList<unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE&, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::DecisionState&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b48cf: mov    rcx,QWORD PTR [rip+0x1469202]        # 3b1dad8 <GameCore::AI::BehaviorTree::TurnLimitDecorator::ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE&, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::DecisionState&)+0x1443298>
    0x26b48d6: mov    QWORD PTR [rax],rcx
    0x26b48d9: mov    esi,DWORD PTR [r15]
    0x26b48dc: mov    rdi,r13
    0x26b48df: call   1e11aa0 <GameCore::IndexList<unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE&, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::DecisionState&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b48e4: mov    rcx,QWORD PTR [rip+0x14616b5]        # 3b15fa0 <GameCore::AI::BehaviorTree::NavalChooseTargetDecorator::ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE&, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::DecisionState&)+0x142ca40>
    0x26b48eb: mov    QWORD PTR [rax],rcx
    0x26b48ee: mov    rax,QWORD PTR [rip+0x14553c3]        # 3b09cb8 <GameCore::AI::BehaviorTree::NT_ADDGOALTECH-0xf7b6c>
    0x26b48f5: mov    esi,DWORD PTR [rax]
    0x26b48f7: mov    rdi,rbx
    0x26b48fa: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b48ff: mov    rcx,QWORD PTR [rip+0x1467312]        # 3b1bc18 <GameCore::AI::BehaviorTree::AddGoalTechNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x144bc18>
    0x26b4906: mov    QWORD PTR [rax],rcx
    0x26b4909: mov    rax,QWORD PTR [rip+0x14684d0]        # 3b1cde0 <GameCore::AI::BehaviorTree::NT_ARCHAEOLOGIST_DIG-0xe4b2c>
    0x26b4910: mov    esi,DWORD PTR [rax]
    0x26b4912: mov    rdi,rbx
    0x26b4915: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b491a: mov    rcx,QWORD PTR [rip+0x145bc5f]        # 3b10580 <GameCore::AI::BehaviorTree::ArcheologistDigNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x145eb30>
    0x26b4921: mov    QWORD PTR [rax],rcx
    0x26b4924: mov    rax,QWORD PTR [rip+0x1467a25]        # 3b1c350 <GameCore::AI::BehaviorTree::NT_ARCHAEOLOGIST_DONATE-0xe55c0>
    0x26b492b: mov    esi,DWORD PTR [rax]
    0x26b492d: mov    rdi,rbx
    0x26b4930: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4935: mov    rcx,QWORD PTR [rip+0x1466364]        # 3b1aca0 <GameCore::AI::BehaviorTree::ArchaeologistDonateNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1468f30>
    0x26b493c: mov    QWORD PTR [rax],rcx
    0x26b493f: mov    rax,QWORD PTR [rip+0x1467352]        # 3b1bc98 <GameCore::AI::BehaviorTree::NT_BARBARIAN_SPAWN-0xe5b9c>
    0x26b4946: mov    esi,DWORD PTR [rax]
    0x26b4948: mov    rdi,rbx
    0x26b494b: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4950: mov    rcx,QWORD PTR [rip+0x146b851]        # 3b201a8 <GameCore::AI::BehaviorTree::BarbarianSpawnRateNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x146d188>
    0x26b4957: mov    QWORD PTR [rax],rcx
    0x26b495a: mov    rax,QWORD PTR [rip+0x146924f]        # 3b1dbb0 <GameCore::AI::BehaviorTree::NT_BUILDIMPROVEMENT-0xe3c98>
    0x26b4961: mov    esi,DWORD PTR [rax]
    0x26b4963: mov    rdi,rbx
    0x26b4966: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b496b: mov    rcx,QWORD PTR [rip+0x1452b2e]        # 3b074a0 <GameCore::AI::BehaviorTree::BuildImprovementNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1434160>
    0x26b4972: mov    QWORD PTR [rax],rcx
    0x26b4975: mov    rax,QWORD PTR [rip+0x146bdbc]        # 3b20738 <GameCore::AI::BehaviorTree::NT_BUILDMILITARYIMPROVEMENT-0xe1114>
    0x26b497c: mov    esi,DWORD PTR [rax]
    0x26b497e: mov    rdi,rbx
    0x26b4981: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4986: mov    rcx,QWORD PTR [rip+0x145570b]        # 3b0a098 <GameCore::AI::BehaviorTree::BuildMilitaryImprovementNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1436718>
    0x26b498d: mov    QWORD PTR [rax],rcx
    0x26b4990: mov    rax,QWORD PTR [rip+0x1453239]        # 3b07bd0 <GameCore::AI::BehaviorTree::NT_BUILDPRODUCTION-0xf9c80>
    0x26b4997: mov    esi,DWORD PTR [rax]
    0x26b4999: mov    rdi,rbx
    0x26b499c: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b49a1: mov    rcx,QWORD PTR [rip+0x146cc30]        # 3b215d8 <GameCore::AI::BehaviorTree::BuildProductionNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x144d618>
    0x26b49a8: mov    QWORD PTR [rax],rcx
    0x26b49ab: mov    rax,QWORD PTR [rip+0x14544fe]        # 3b08eb0 <GameCore::AI::BehaviorTree::NT_BUILD_FROM_CITY-0xf8978>
    0x26b49b2: mov    esi,DWORD PTR [rax]
    0x26b49b4: mov    rdi,rbx
    0x26b49b7: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b49bc: mov    rcx,QWORD PTR [rip+0x145efe5]        # 3b139a8 <GameCore::AI::BehaviorTree::BuildFromCityNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1436cd8>
    0x26b49c3: mov    QWORD PTR [rax],rcx
    0x26b49c6: mov    r14,QWORD PTR [rip+0x1465b3b]        # 3b1a508 <GameCore::AI::BehaviorTree::NT_CITY_ATTACK_UNITS-0xe73a8>
    0x26b49cd: mov    esi,DWORD PTR [r14]
    0x26b49d0: mov    rdi,rbx
    0x26b49d3: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b49d8: mov    rcx,QWORD PTR [rip+0x1453069]        # 3b07a48 <GameCore::AI::BehaviorTree::CityAttackUnitsNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1429d08>
    0x26b49df: mov    QWORD PTR [rax],rcx
    0x26b49e2: mov    rax,QWORD PTR [rip+0x145129f]        # 3b05c88 <GameCore::AI::BehaviorTree::NT_CLEAR_PLOT-0xfbbf8>
    0x26b49e9: mov    esi,DWORD PTR [rax]
    0x26b49eb: mov    rdi,rbx
    0x26b49ee: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b49f3: mov    rcx,QWORD PTR [rip+0x14575b6]        # 3b0bfb0 <GameCore::AI::BehaviorTree::ClearPlotNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x142ca50>
    0x26b49fa: mov    QWORD PTR [rax],rcx
    0x26b49fd: mov    rax,QWORD PTR [rip+0x1462c14]        # 3b17618 <GameCore::AI::BehaviorTree::NT_DIPLOMACY-0xea2d8>
    0x26b4a04: mov    esi,DWORD PTR [rax]
    0x26b4a06: mov    rdi,rbx
    0x26b4a09: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4a0e: mov    rcx,QWORD PTR [rip+0x146432b]        # 3b18d40 <GameCore::AI::BehaviorTree::OperationDiplomacy::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x141a880>
    0x26b4a15: mov    QWORD PTR [rax],rcx
    0x26b4a18: mov    rax,QWORD PTR [rip+0x1465211]        # 3b19c30 <GameCore::AI::BehaviorTree::NT_LAUNCH_INQUISITION-0xe7cf0>
    0x26b4a1f: mov    esi,DWORD PTR [rax]
    0x26b4a21: mov    rdi,rbx
    0x26b4a24: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4a29: mov    rcx,QWORD PTR [rip+0x14618d0]        # 3b16300 <GameCore::AI::BehaviorTree::LaunchInquisitionNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x143f9d0>
    0x26b4a30: mov    QWORD PTR [rax],rcx
    0x26b4a33: mov    rax,QWORD PTR [rip+0x1460e16]        # 3b15850 <GameCore::AI::BehaviorTree::NT_MAKE_FORMATION-0xec058>
    0x26b4a3a: mov    esi,DWORD PTR [rax]
    0x26b4a3c: mov    rdi,rbx
    0x26b4a3f: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4a44: mov    rcx,QWORD PTR [rip+0x1459855]        # 3b0e2a0 <GameCore::AI::BehaviorTree::MakeFormationNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1434650>
    0x26b4a4b: mov    QWORD PTR [rax],rcx
    0x26b4a4e: mov    rax,QWORD PTR [rip+0x1466153]        # 3b1aba8 <GameCore::AI::BehaviorTree::NT_OPERATION_MILITARY_FORMATION-0xe6d8c>
    0x26b4a55: mov    esi,DWORD PTR [rax]
    0x26b4a57: mov    rdi,rbx
    0x26b4a5a: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4a5f: mov    rcx,QWORD PTR [rip+0x1458b4a]        # 3b0d5b0 <GameCore::AI::BehaviorTree::OperationMakeFormation::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1410c10>
    0x26b4a66: mov    QWORD PTR [rax],rcx
    0x26b4a69: mov    rax,QWORD PTR [rip+0x14624b8]        # 3b16f28 <GameCore::AI::BehaviorTree::NT_USE_SCRIPTED_COMMAND-0xeaa10>
    0x26b4a70: mov    esi,DWORD PTR [rax]
    0x26b4a72: mov    rdi,rbx
    0x26b4a75: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4a7a: mov    rcx,QWORD PTR [rip+0x145557f]        # 3b0a000 <GameCore::AI::BehaviorTree::UseScriptedCommand::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x140be00>
    0x26b4a81: mov    QWORD PTR [rax],rcx
    0x26b4a84: mov    rax,QWORD PTR [rip+0x14644a5]        # 3b18f30 <GameCore::AI::BehaviorTree::NT_MOVEUNIT-0xe8924>
    0x26b4a8b: mov    esi,DWORD PTR [rax]
    0x26b4a8d: mov    rdi,rbx
    0x26b4a90: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4a95: mov    rcx,QWORD PTR [rip+0x1458a5c]        # 3b0d4f8 <GameCore::AI::BehaviorTree::MoveUnitNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1435378>
    0x26b4a9c: mov    QWORD PTR [rax],rcx
    0x26b4a9f: mov    rax,QWORD PTR [rip+0x146c032]        # 3b20ad8 <GameCore::AI::BehaviorTree::NT_NAVAL_PATROL-0xe0e20>
    0x26b4aa6: mov    esi,DWORD PTR [rax]
    0x26b4aa8: mov    rdi,rbx
    0x26b4aab: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4ab0: mov    rcx,QWORD PTR [rip+0x1455129]        # 3b09be0 <GameCore::AI::BehaviorTree::NavalPatrolNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1420660>
    0x26b4ab7: mov    QWORD PTR [rax],rcx
    0x26b4aba: mov    rax,QWORD PTR [rip+0x145d5a7]        # 3b12068 <GameCore::AI::BehaviorTree::NT_NAVAL_PILLAGE-0xef894>
    0x26b4ac1: mov    esi,DWORD PTR [rax]
    0x26b4ac3: mov    rdi,rbx
    0x26b4ac6: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4acb: mov    rcx,QWORD PTR [rip+0x14553a6]        # 3b09e78 <GameCore::AI::BehaviorTree::NavalPillageNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1420668>
    0x26b4ad2: mov    QWORD PTR [rax],rcx
    0x26b4ad5: mov    rax,QWORD PTR [rip+0x1461a04]        # 3b164e0 <GameCore::AI::BehaviorTree::NT_NOTIFY_OWNER-0xeb350>
    0x26b4adc: mov    esi,DWORD PTR [rax]
    0x26b4ade: mov    rdi,rbx
    0x26b4ae1: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4ae6: mov    rcx,QWORD PTR [rip+0x1467993]        # 3b1c480 <GameCore::AI::BehaviorTree::NotifyOwnerNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x146a0d0>
    0x26b4aed: mov    QWORD PTR [rax],rcx
    0x26b4af0: mov    rax,QWORD PTR [rip+0x14549d9]        # 3b094d0 <GameCore::AI::BehaviorTree::NT_SETTLE_ACTION-0xf83a8>
    0x26b4af7: mov    esi,DWORD PTR [rax]
    0x26b4af9: mov    rdi,rbx
    0x26b4afc: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4b01: mov    rcx,QWORD PTR [rip+0x1451630]        # 3b06138 <GameCore::AI::BehaviorTree::SettleActionNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x142ceb8>
    0x26b4b08: mov    QWORD PTR [rax],rcx
    0x26b4b0b: mov    rax,QWORD PTR [rip+0x14544f6]        # 3b09008 <GameCore::AI::BehaviorTree::NT_OPERATION_MOVE-0xf8834>
    0x26b4b12: mov    esi,DWORD PTR [rax]
    0x26b4b14: mov    rdi,rbx
    0x26b4b17: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4b1c: mov    rcx,QWORD PTR [rip+0x1457ea5]        # 3b0c9c8 <GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x14127f8>
    0x26b4b23: mov    QWORD PTR [rax],rcx
    0x26b4b26: mov    rax,QWORD PTR [rip+0x14526bb]        # 3b071e8 <GameCore::AI::BehaviorTree::NT_OPERATION_ATTACK-0xfa670>
    0x26b4b2d: mov    esi,DWORD PTR [rax]
    0x26b4b2f: mov    rdi,rbx
    0x26b4b32: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4b37: mov    rcx,QWORD PTR [rip+0x1451552]        # 3b06090 <GameCore::AI::BehaviorTree::OperationAttackTarget::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1414030>
    0x26b4b3e: mov    QWORD PTR [rax],rcx
    0x26b4b41: mov    rax,QWORD PTR [rip+0x145f968]        # 3b144b0 <GameCore::AI::BehaviorTree::NT_OPERATION_CHANGE_TARGET-0xed3e4>
    0x26b4b48: mov    esi,DWORD PTR [rax]
    0x26b4b4a: mov    rdi,rbx
    0x26b4b4d: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4b52: mov    rcx,QWORD PTR [rip+0x146305f]        # 3b17bb8 <GameCore::AI::BehaviorTree::OperationChangeTarget::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x141a0f8>
    0x26b4b59: mov    QWORD PTR [rax],rcx
    0x26b4b5c: mov    rax,QWORD PTR [rip+0x1457dbd]        # 3b0c920 <GameCore::AI::BehaviorTree::NT_OPERATION_AIR_ATTACK-0xf4f80>
    0x26b4b63: mov    esi,DWORD PTR [rax]
    0x26b4b65: mov    rdi,rbx
    0x26b4b68: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4b6d: mov    rcx,QWORD PTR [rip+0x146295c]        # 3b174d0 <GameCore::AI::BehaviorTree::OperationAirstrikeCityNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1421ff0>
    0x26b4b74: mov    QWORD PTR [rax],rcx
    0x26b4b77: mov    rax,QWORD PTR [rip+0x145aa9a]        # 3b0f618 <GameCore::AI::BehaviorTree::NT_OPERATION_CITY_ATTACK-0xf228c>
    0x26b4b7e: mov    esi,DWORD PTR [rax]
    0x26b4b80: mov    rdi,rbx
    0x26b4b83: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4b88: mov    rcx,QWORD PTR [rip+0x146d391]        # 3b21f20 <GameCore::AI::BehaviorTree::OperationAttackCityNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x142d060>
    0x26b4b8f: mov    QWORD PTR [rax],rcx
    0x26b4b92: mov    rax,QWORD PTR [rip+0x146b7f7]        # 3b20390 <GameCore::AI::BehaviorTree::NT_OPERATION_GARRISON_CITY-0xe1530>
    0x26b4b99: mov    esi,DWORD PTR [rax]
    0x26b4b9b: mov    rdi,rbx
    0x26b4b9e: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4ba3: mov    rcx,QWORD PTR [rip+0x1466afe]        # 3b1b6a8 <GameCore::AI::BehaviorTree::OperationGarrisonCityNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x14253f8>
    0x26b4baa: mov    QWORD PTR [rax],rcx
    0x26b4bad: mov    rax,QWORD PTR [rip+0x1454694]        # 3b09248 <GameCore::AI::BehaviorTree::NT_OPERATION_LAUNCH_NUKES-0xf86e0>
    0x26b4bb4: mov    esi,DWORD PTR [rax]
    0x26b4bb6: mov    rdi,rbx
    0x26b4bb9: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4bbe: mov    rcx,QWORD PTR [rip+0x146a4a3]        # 3b1f068 <GameCore::AI::BehaviorTree::LaunchNukesNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x142e528>
    0x26b4bc5: mov    QWORD PTR [rax],rcx
    0x26b4bc8: mov    rax,QWORD PTR [rip+0x14640d1]        # 3b18ca0 <GameCore::AI::BehaviorTree::NT_OPERATION_NAVAL_ESCORT-0xe8c74>
    0x26b4bcf: mov    esi,DWORD PTR [rax]
    0x26b4bd1: mov    rdi,rbx
    0x26b4bd4: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4bd9: mov    rcx,QWORD PTR [rip+0x146ae80]        # 3b1fa60 <GameCore::AI::BehaviorTree::OperationNavalEscort::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1422ac0>
    0x26b4be0: mov    QWORD PTR [rax],rcx
    0x26b4be3: mov    rax,QWORD PTR [rip+0x1458306]        # 3b0cef0 <GameCore::AI::BehaviorTree::NT_OPERATION_PILLAGE-0xf49c8>
    0x26b4bea: mov    esi,DWORD PTR [rax]
    0x26b4bec: mov    rdi,rbx
    0x26b4bef: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4bf4: mov    rcx,QWORD PTR [rip+0x14668f5]        # 3b1b4f0 <GameCore::AI::BehaviorTree::OperationPillageCityNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1424b80>
    0x26b4bfb: mov    QWORD PTR [rax],rcx
    0x26b4bfe: mov    rax,QWORD PTR [rip+0x145c793]        # 3b11398 <GameCore::AI::BehaviorTree::NT_OPERATION_PROTECT-0xf04f4>
    0x26b4c05: mov    esi,DWORD PTR [rax]
    0x26b4c07: mov    rdi,rbx
    0x26b4c0a: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4c0f: mov    rcx,QWORD PTR [rip+0x1454752]        # 3b09368 <GameCore::AI::BehaviorTree::OperationProtectUnits::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1416438>
    0x26b4c16: mov    QWORD PTR [rax],rcx
    0x26b4c19: mov    rax,QWORD PTR [rip+0x14646c8]        # 3b192e8 <GameCore::AI::BehaviorTree::NT_OPERATION_SIEGE_CITY-0xe85d4>
    0x26b4c20: mov    esi,DWORD PTR [rax]
    0x26b4c22: mov    rdi,rbx
    0x26b4c25: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4c2a: mov    rcx,QWORD PTR [rip+0x14594bf]        # 3b0e0f0 <GameCore::AI::BehaviorTree::OperationSiegeCityNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1416b20>
    0x26b4c31: mov    QWORD PTR [rax],rcx
    0x26b4c34: mov    rax,QWORD PTR [rip+0x145e02d]        # 3b12c68 <GameCore::AI::BehaviorTree::NT_OPERATION_MOVE_ATTACK-0xeec00>
    0x26b4c3b: mov    esi,DWORD PTR [rax]
    0x26b4c3d: mov    rdi,rbx
    0x26b4c40: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4c45: mov    rcx,QWORD PTR [rip+0x145188c]        # 3b064d8 <GameCore::AI::BehaviorTree::OperationAttackUnits::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1415328>
    0x26b4c4c: mov    QWORD PTR [rax],rcx
    0x26b4c4f: mov    rax,QWORD PTR [rip+0x146ae42]        # 3b1fa98 <GameCore::AI::BehaviorTree::NT_PROTECT_UNIT-0xe1e14>
    0x26b4c56: mov    esi,DWORD PTR [rax]
    0x26b4c58: mov    rdi,rbx
    0x26b4c5b: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4c60: mov    rcx,QWORD PTR [rip+0x1455fb1]        # 3b0ac18 <GameCore::AI::BehaviorTree::ProtectUnitNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1431f48>
    0x26b4c67: mov    QWORD PTR [rax],rcx
    0x26b4c6a: mov    rax,QWORD PTR [rip+0x1467c27]        # 3b1c898 <GameCore::AI::BehaviorTree::NT_PURCHASE_PLOT-0xe4fc8>
    0x26b4c71: mov    esi,DWORD PTR [rax]
    0x26b4c73: mov    rdi,rbx
    0x26b4c76: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4c7b: mov    rcx,QWORD PTR [rip+0x145b4ee]        # 3b10170 <GameCore::AI::BehaviorTree::PurchasePlotNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1430840>
    0x26b4c82: mov    QWORD PTR [rax],rcx
    0x26b4c85: mov    rax,QWORD PTR [rip+0x1462244]        # 3b16ed0 <GameCore::AI::BehaviorTree::NT_SPY_DO_OPERATION-0xeaa34>
    0x26b4c8c: mov    esi,DWORD PTR [rax]
    0x26b4c8e: mov    rdi,rbx
    0x26b4c91: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4c96: mov    rcx,QWORD PTR [rip+0x145318b]        # 3b07e28 <GameCore::AI::BehaviorTree::SpyDoOperationNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1403ff8>
    0x26b4c9d: mov    QWORD PTR [rax],rcx
    0x26b4ca0: mov    rax,QWORD PTR [rip+0x1455d41]        # 3b0a9e8 <GameCore::AI::BehaviorTree::NT_SPY_MOVE_TO_CITY-0xf6f20>
    0x26b4ca7: mov    esi,DWORD PTR [rax]
    0x26b4ca9: mov    rdi,rbx
    0x26b4cac: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4cb1: mov    rcx,QWORD PTR [rip+0x145be00]        # 3b10ab8 <GameCore::AI::BehaviorTree::SpyMoveToCityNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x140d678>
    0x26b4cb8: mov    QWORD PTR [rax],rcx
    0x26b4cbb: mov    rax,QWORD PTR [rip+0x145a466]        # 3b0f128 <GameCore::AI::BehaviorTree::NT_UPGRADE_UNITS-0xf27b4>
    0x26b4cc2: mov    esi,DWORD PTR [rax]
    0x26b4cc4: mov    rdi,rbx
    0x26b4cc7: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4ccc: mov    rcx,QWORD PTR [rip+0x1453d2d]        # 3b08a00 <GameCore::AI::BehaviorTree::UpgradeUnitsNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x142f160>
    0x26b4cd3: mov    QWORD PTR [rax],rcx
    0x26b4cd6: mov    rax,QWORD PTR [rip+0x145c763]        # 3b11440 <GameCore::AI::BehaviorTree::NT_USE_GREAT_PERSON-0xf04a4>
    0x26b4cdd: mov    esi,DWORD PTR [rax]
    0x26b4cdf: mov    rdi,rbx
    0x26b4ce2: call   1e42510 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4ce7: mov    rcx,QWORD PTR [rip+0x1451e2a]        # 3b06b18 <GameCore::AI::BehaviorTree::UseGreatPersonNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x142fcc8>
    0x26b4cee: mov    QWORD PTR [rax],rcx
    0x26b4cf1: mov    rax,QWORD PTR [rip+0x1452540]        # 3b07238 <GameCore::AI::BehaviorTree::NT_BARBARIAN_RAID-0xfa638>
    0x26b4cf8: mov    esi,DWORD PTR [rax]
    0x26b4cfa: mov    rbp,QWORD PTR [rip+0x14685d7]        # 3b1d2d8 <GameCore::AI::BehaviorTree::BehaviorTree::s_DecisionUpdateFunctions-0xe44b0>
    0x26b4d01: mov    rdi,rbp
    0x26b4d04: call   1ea7710 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4d09: mov    rcx,QWORD PTR [rip+0x14696c0]        # 3b1e3d0 <GameCore::AI::BehaviorTree::BarbarianRaidingScoreNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x146b5b0>
    0x26b4d10: mov    QWORD PTR [rax],rcx
    0x26b4d13: mov    rax,QWORD PTR [rip+0x1455d0e]        # 3b0aa28 <GameCore::AI::BehaviorTree::NT_BARBARIAN_RECRUIT-0xf6e5c>
    0x26b4d1a: mov    esi,DWORD PTR [rax]
    0x26b4d1c: mov    rdi,rbp
    0x26b4d1f: call   1ea7710 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4d24: mov    rcx,QWORD PTR [rip+0x14568bd]        # 3b0b5e8 <GameCore::AI::BehaviorTree::BarbarianRecruitNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1458b28>
    0x26b4d2b: mov    QWORD PTR [rax],rcx
    0x26b4d2e: mov    rbx,QWORD PTR [rip+0x1452aeb]        # 3b07820 <GameCore::AI::BehaviorTree::NT_CANCEL_CONTRACT-0xfa0c8>
    0x26b4d35: mov    esi,DWORD PTR [rbx]
    0x26b4d37: mov    rdi,rbp
    0x26b4d3a: call   1ea7710 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4d3f: mov    rcx,QWORD PTR [rip+0x145fdda]        # 3b14b20 <GameCore::AI::BehaviorTree::CancelContractNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1437370>
    0x26b4d46: mov    QWORD PTR [rax],rcx
    0x26b4d49: mov    rax,QWORD PTR [rip+0x146c870]        # 3b215c0 <GameCore::AI::BehaviorTree::NT_CHECK_PLOT-0xe02bc>
    0x26b4d50: mov    esi,DWORD PTR [rax]
    0x26b4d52: mov    rdi,rbp
    0x26b4d55: call   1ea7710 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4d5a: mov    rcx,QWORD PTR [rip+0x1462567]        # 3b172c8 <GameCore::AI::BehaviorTree::CheckPlotNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1438708>
    0x26b4d61: mov    QWORD PTR [rax],rcx
    0x26b4d64: mov    rax,QWORD PTR [rip+0x14693f5]        # 3b1e160 <GameCore::AI::BehaviorTree::NT_CHOOSE_CITY-0xe36e4>
    0x26b4d6b: mov    esi,DWORD PTR [rax]
    0x26b4d6d: mov    rdi,rbp
    0x26b4d70: call   1ea7710 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4d75: mov    rcx,QWORD PTR [rip+0x14677dc]        # 3b1c558 <GameCore::AI::BehaviorTree::ChooseCityForBuildingNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1447ee8>
    0x26b4d7c: mov    QWORD PTR [rax],rcx
    0x26b4d7f: mov    rax,QWORD PTR [rip+0x1460e62]        # 3b15be8 <GameCore::AI::BehaviorTree::NT_CHOOSE_IMPROVEMENT-0xebc84>
    0x26b4d86: mov    esi,DWORD PTR [rax]
    0x26b4d88: mov    rdi,rbp
    0x26b4d8b: call   1ea7710 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4d90: mov    rcx,QWORD PTR [rip+0x14533d1]        # 3b08168 <GameCore::AI::BehaviorTree::ChooseImprovementNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1429c38>
    0x26b4d97: mov    QWORD PTR [rax],rcx
    0x26b4d9a: mov    rax,QWORD PTR [rip+0x14542a7]        # 3b09048 <GameCore::AI::BehaviorTree::NT_CITY_THREATENED-0xf887c>
    0x26b4da1: mov    esi,DWORD PTR [rax]
    0x26b4da3: mov    rdi,rbp
    0x26b4da6: call   1ea7710 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4dab: mov    rcx,QWORD PTR [rip+0x145bb76]        # 3b10928 <GameCore::AI::BehaviorTree::IsCityThreatenedNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x141be48>
    0x26b4db2: mov    QWORD PTR [rax],rcx
    0x26b4db5: mov    rax,QWORD PTR [rip+0x1463c3c]        # 3b189f8 <GameCore::AI::BehaviorTree::NT_CITY_CAN_ALPHA-0xe8ed0>
    0x26b4dbc: mov    esi,DWORD PTR [rax]
    0x26b4dbe: mov    rdi,rbp
    0x26b4dc1: call   1ea7710 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4dc6: mov    rcx,QWORD PTR [rip+0x1457e4b]        # 3b0cc18 <GameCore::AI::BehaviorTree::CanAlphaStrikeCityNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1418058>
    0x26b4dcd: mov    QWORD PTR [rax],rcx
    0x26b4dd0: mov    rax,QWORD PTR [rip+0x1452651]        # 3b07428 <GameCore::AI::BehaviorTree::NT_CITY_BUILD_RAILROAD-0xfa4a4>
    0x26b4dd7: mov    esi,DWORD PTR [rax]
    0x26b4dd9: mov    rdi,rbp
    0x26b4ddc: call   1ea7710 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4de1: mov    rcx,QWORD PTR [rip+0x1455298]        # 3b0a080 <GameCore::AI::BehaviorTree::ChooseRailroadTarget::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1435400>
    0x26b4de8: mov    QWORD PTR [rax],rcx
    0x26b4deb: mov    rax,QWORD PTR [rip+0x1461fde]        # 3b16dd0 <GameCore::AI::BehaviorTree::NT_DECODE_TRIGGER-0xeaa70>
    0x26b4df2: mov    esi,DWORD PTR [rax]
    0x26b4df4: mov    rdi,rbp
    0x26b4df7: call   1ea7710 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4dfc: mov    rcx,QWORD PTR [rip+0x1453bbd]        # 3b089c0 <GameCore::AI::BehaviorTree::DecodeTriggerNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x142d530>
    0x26b4e03: mov    QWORD PTR [rax],rcx
    0x26b4e06: mov    rax,QWORD PTR [rip+0x1463163]        # 3b17f70 <GameCore::AI::BehaviorTree::NT_FIND_TARGETS-0xe9964>
    0x26b4e0d: mov    esi,DWORD PTR [rax]
    0x26b4e0f: mov    rdi,rbp
    0x26b4e12: call   1ea7710 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4e17: mov    rcx,QWORD PTR [rip+0x1453912]        # 3b08730 <GameCore::AI::BehaviorTree::FindTargetsNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1432ab0>
    0x26b4e1e: mov    QWORD PTR [rax],rcx
    0x26b4e21: mov    rax,QWORD PTR [rip+0x14523d8]        # 3b07200 <GameCore::AI::BehaviorTree::NT_HAS_VALID_TARGET-0xfa6d8>
    0x26b4e28: mov    esi,DWORD PTR [rax]
    0x26b4e2a: mov    rdi,rbp
    0x26b4e2d: call   1ea7710 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4e32: mov    rcx,QWORD PTR [rip+0x1452607]        # 3b07440 <GameCore::AI::BehaviorTree::HasValidTargetNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1431250>
    0x26b4e39: mov    QWORD PTR [rax],rcx
    0x26b4e3c: mov    rax,QWORD PTR [rip+0x145b74d]        # 3b10590 <GameCore::AI::BehaviorTree::NT_FINDUNIT-0xf129c>
    0x26b4e43: mov    esi,DWORD PTR [rax]
    0x26b4e45: mov    rdi,rbp
    0x26b4e48: call   1ea7710 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4e4d: mov    rcx,QWORD PTR [rip+0x14572e4]        # 3b0c138 <GameCore::AI::BehaviorTree::FindAvailableUnitNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1436c38>
    0x26b4e54: mov    QWORD PTR [rax],rcx
    0x26b4e57: mov    rax,QWORD PTR [rip+0x146860a]        # 3b1d468 <GameCore::AI::BehaviorTree::NT_HAS_GREAT_PERSON-0xe4478>
    0x26b4e5e: mov    esi,DWORD PTR [rax]
    0x26b4e60: mov    rdi,rbp
    0x26b4e63: call   1ea7710 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4e68: mov    rcx,QWORD PTR [rip+0x1456029]        # 3b0ae98 <GameCore::AI::BehaviorTree::HasGreatPersonNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1434228>
    0x26b4e6f: mov    QWORD PTR [rax],rcx
    0x26b4e72: mov    rax,QWORD PTR [rip+0x145cbef]        # 3b11a68 <GameCore::AI::BehaviorTree::NT_HAS_INQUISITION-0xefeb4>
    0x26b4e79: mov    esi,DWORD PTR [rax]
    0x26b4e7b: mov    rdi,rbp
    0x26b4e7e: call   1ea7710 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4e83: mov    rcx,QWORD PTR [rip+0x146c9b6]        # 3b21840 <GameCore::AI::BehaviorTree::HasInquisitionNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x144af60>
    0x26b4e8a: mov    QWORD PTR [rax],rcx
    0x26b4e8d: mov    rax,QWORD PTR [rip+0x1460f54]        # 3b15de8 <GameCore::AI::BehaviorTree::NT_IS_AT_WAR-0xebae8>
    0x26b4e94: mov    esi,DWORD PTR [rax]
    0x26b4e96: mov    rdi,rbp
    0x26b4e99: call   1ea7710 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4e9e: mov    rcx,QWORD PTR [rip+0x14655ab]        # 3b1a450 <GameCore::AI::BehaviorTree::IsAtWarNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1444100>
    0x26b4ea5: mov    QWORD PTR [rax],rcx
    0x26b4ea8: mov    rax,QWORD PTR [rip+0x1453861]        # 3b08710 <GameCore::AI::BehaviorTree::NT_IS_NEAR_FALLOUT-0xf921c>
    0x26b4eaf: mov    esi,DWORD PTR [rax]
    0x26b4eb1: mov    rdi,rbp
    0x26b4eb4: call   1ea7710 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4eb9: mov    rcx,QWORD PTR [rip+0x14512b8]        # 3b06178 <GameCore::AI::BehaviorTree::IsNearFalloutNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x142fbf8>
    0x26b4ec0: mov    QWORD PTR [rax],rcx
    0x26b4ec3: mov    rax,QWORD PTR [rip+0x145fb66]        # 3b14a30 <GameCore::AI::BehaviorTree::NT_LOCK_UNITS-0xecebc>
    0x26b4eca: mov    esi,DWORD PTR [rax]
    0x26b4ecc: mov    rdi,rbp
    0x26b4ecf: call   1ea7710 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4ed4: mov    rcx,QWORD PTR [rip+0x146285d]        # 3b17738 <GameCore::AI::BehaviorTree::LockUnitsNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1439e38>
    0x26b4edb: mov    QWORD PTR [rax],rcx
    0x26b4ede: mov    rax,QWORD PTR [rip+0x14621c3]        # 3b170a8 <GameCore::AI::BehaviorTree::NT_LUA_SCRIPT-0xea888>
    0x26b4ee5: mov    esi,DWORD PTR [rax]
    0x26b4ee7: mov    rdi,rbp
    0x26b4eea: call   1ea7710 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4eef: mov    rcx,QWORD PTR [rip+0x1452c9a]        # 3b07b90 <GameCore::AI::BehaviorTree::LuaScriptNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1431420>
    0x26b4ef6: mov    QWORD PTR [rax],rcx
    0x26b4ef9: mov    r15,QWORD PTR [rip+0x1459280]        # 3b0e180 <GameCore::AI::BehaviorTree::NT_OPERATION_IS_READY-0xf3718>
    0x26b4f00: mov    esi,DWORD PTR [r15]
    0x26b4f03: mov    rdi,rbp
    0x26b4f06: call   1ea7710 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4f0b: mov    rcx,QWORD PTR [rip+0x1466e0e]        # 3b1bd20 <GameCore::AI::BehaviorTree::OperationIsReadyNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x141d8e0>
    0x26b4f12: mov    QWORD PTR [rax],rcx
    0x26b4f15: mov    r13,QWORD PTR [rip+0x145c1c4]        # 3b110e0 <GameCore::AI::BehaviorTree::NT_RECRUIT_UNITS-0xf0784>
    0x26b4f1c: mov    esi,DWORD PTR [r13+0x0]
    0x26b4f20: mov    rdi,rbp
    0x26b4f23: call   1ea7710 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4f28: mov    rcx,QWORD PTR [rip+0x145a331]        # 3b0f260 <GameCore::AI::BehaviorTree::RecruitUnitsNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1415d10>
    0x26b4f2f: mov    QWORD PTR [rax],rcx
    0x26b4f32: mov    rax,QWORD PTR [rip+0x146ad47]        # 3b1fc80 <GameCore::AI::BehaviorTree::NT_RESERVE_PLOT-0xe1c34>
    0x26b4f39: mov    esi,DWORD PTR [rax]
    0x26b4f3b: mov    rdi,rbp
    0x26b4f3e: call   1ea7710 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4f43: mov    rcx,QWORD PTR [rip+0x145aae6]        # 3b0fa30 <GameCore::AI::BehaviorTree::ReservePlotNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x142fd10>
    0x26b4f4a: mov    QWORD PTR [rax],rcx
    0x26b4f4d: mov    rax,QWORD PTR [rip+0x1455aa4]        # 3b0a9f8 <GameCore::AI::BehaviorTree::NT_RUNTREE-0xf6e40>
    0x26b4f54: mov    esi,DWORD PTR [rax]
    0x26b4f56: mov    rdi,rbp
    0x26b4f59: call   1ea7710 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4f5e: mov    rcx,QWORD PTR [rip+0x145b393]        # 3b102f8 <GameCore::AI::BehaviorTree::RunBehaviorTreeNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1434fc8>
    0x26b4f65: mov    QWORD PTR [rax],rcx
    0x26b4f68: mov    rax,QWORD PTR [rip+0x145d479]        # 3b123e8 <GameCore::AI::BehaviorTree::NT_SPY_CHOOSE_MISSION-0xef518>
    0x26b4f6f: mov    esi,DWORD PTR [rax]
    0x26b4f71: mov    rdi,rbp
    0x26b4f74: call   1ea7710 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4f79: mov    rcx,QWORD PTR [rip+0x1460d58]        # 3b15cd8 <GameCore::AI::BehaviorTree::SpyChooseMissionNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x14116c8>
    0x26b4f80: mov    QWORD PTR [rax],rcx
    0x26b4f83: mov    rax,QWORD PTR [rip+0x145a47e]        # 3b0f408 <GameCore::AI::BehaviorTree::NT_WILL_USE_NUKES-0xf251c>
    0x26b4f8a: mov    esi,DWORD PTR [rax]
    0x26b4f8c: mov    rdi,rbp
    0x26b4f8f: call   1ea7710 <GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4f94: mov    rcx,QWORD PTR [rip+0x1462e2d]        # 3b17dc8 <GameCore::AI::BehaviorTree::WillUseNukesNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)+0x1427318>
    0x26b4f9b: mov    QWORD PTR [rax],rcx
    0x26b4f9e: mov    rax,QWORD PTR [rip+0x1454d13]        # 3b09cb8 <GameCore::AI::BehaviorTree::NT_ADDGOALTECH-0xf7b6c>
    0x26b4fa5: mov    esi,DWORD PTR [rax]
    0x26b4fa7: mov    rdi,r12
    0x26b4faa: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4faf: mov    rcx,QWORD PTR [rip+0x14557da]        # 3b0a790 <GameCore::AI::BehaviorTree::AddGoalTechNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x14398b0>
    0x26b4fb6: mov    QWORD PTR [rax],rcx
    0x26b4fb9: mov    rax,QWORD PTR [rip+0x1467e20]        # 3b1cde0 <GameCore::AI::BehaviorTree::NT_ARCHAEOLOGIST_DIG-0xe4b2c>
    0x26b4fc0: mov    esi,DWORD PTR [rax]
    0x26b4fc2: mov    rdi,r12
    0x26b4fc5: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4fca: mov    rcx,QWORD PTR [rip+0x1451a37]        # 3b06a08 <GameCore::AI::BehaviorTree::ArcheologistDigNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x1454d48>
    0x26b4fd1: mov    QWORD PTR [rax],rcx
    0x26b4fd4: mov    rax,QWORD PTR [rip+0x1467375]        # 3b1c350 <GameCore::AI::BehaviorTree::NT_ARCHAEOLOGIST_DONATE-0xe55c0>
    0x26b4fdb: mov    esi,DWORD PTR [rax]
    0x26b4fdd: mov    rdi,r12
    0x26b4fe0: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b4fe5: mov    rcx,QWORD PTR [rip+0x145d7b4]        # 3b127a0 <GameCore::AI::BehaviorTree::ArchaeologistDonateNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x1460870>
    0x26b4fec: mov    QWORD PTR [rax],rcx
    0x26b4fef: mov    rax,QWORD PTR [rip+0x1466ca2]        # 3b1bc98 <GameCore::AI::BehaviorTree::NT_BARBARIAN_SPAWN-0xe5b9c>
    0x26b4ff6: mov    esi,DWORD PTR [rax]
    0x26b4ff8: mov    rdi,r12
    0x26b4ffb: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5000: mov    rcx,QWORD PTR [rip+0x1460d71]        # 3b15d78 <GameCore::AI::BehaviorTree::BarbarianSpawnRateNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x1462cb8>
    0x26b5007: mov    QWORD PTR [rax],rcx
    0x26b500a: mov    rax,QWORD PTR [rip+0x1468b9f]        # 3b1dbb0 <GameCore::AI::BehaviorTree::NT_BUILDIMPROVEMENT-0xe3c98>
    0x26b5011: mov    esi,DWORD PTR [rax]
    0x26b5013: mov    rdi,r12
    0x26b5016: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b501b: mov    rcx,QWORD PTR [rip+0x1469546]        # 3b1e568 <GameCore::AI::BehaviorTree::BuildImprovementNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x144ad88>
    0x26b5022: mov    QWORD PTR [rax],rcx
    0x26b5025: mov    rax,QWORD PTR [rip+0x146b70c]        # 3b20738 <GameCore::AI::BehaviorTree::NT_BUILDMILITARYIMPROVEMENT-0xe1114>
    0x26b502c: mov    esi,DWORD PTR [rax]
    0x26b502e: mov    rdi,r12
    0x26b5031: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5036: mov    rcx,QWORD PTR [rip+0x1452183]        # 3b071c0 <GameCore::AI::BehaviorTree::BuildMilitaryImprovementNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x14332a0>
    0x26b503d: mov    QWORD PTR [rax],rcx
    0x26b5040: mov    rax,QWORD PTR [rip+0x1452b89]        # 3b07bd0 <GameCore::AI::BehaviorTree::NT_BUILDPRODUCTION-0xf9c80>
    0x26b5047: mov    esi,DWORD PTR [rax]
    0x26b5049: mov    rdi,r12
    0x26b504c: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5051: mov    rcx,QWORD PTR [rip+0x14665d0]        # 3b1b628 <GameCore::AI::BehaviorTree::BuildProductionNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x1447388>
    0x26b5058: mov    QWORD PTR [rax],rcx
    0x26b505b: mov    rax,QWORD PTR [rip+0x1453e4e]        # 3b08eb0 <GameCore::AI::BehaviorTree::NT_BUILD_FROM_CITY-0xf8978>
    0x26b5062: mov    esi,DWORD PTR [rax]
    0x26b5064: mov    rdi,r12
    0x26b5067: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b506c: mov    rcx,QWORD PTR [rip+0x1456ecd]        # 3b0bf40 <GameCore::AI::BehaviorTree::BuildFromCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x142ec80>
    0x26b5073: mov    QWORD PTR [rax],rcx
    0x26b5076: mov    esi,DWORD PTR [rbx]
    0x26b5078: mov    rdi,r12
    0x26b507b: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5080: mov    rcx,QWORD PTR [rip+0x145f5a9]        # 3b14630 <GameCore::AI::BehaviorTree::CancelContractNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x1436da0>
    0x26b5087: mov    QWORD PTR [rax],rcx
    0x26b508a: mov    esi,DWORD PTR [r14]
    0x26b508d: mov    rdi,r12
    0x26b5090: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5095: mov    rcx,QWORD PTR [rip+0x1459c54]        # 3b0ecf0 <GameCore::AI::BehaviorTree::CityAttackUnitsNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x1430da0>
    0x26b509c: mov    QWORD PTR [rax],rcx
    0x26b509f: mov    rax,QWORD PTR [rip+0x1450be2]        # 3b05c88 <GameCore::AI::BehaviorTree::NT_CLEAR_PLOT-0xfbbf8>
    0x26b50a6: mov    esi,DWORD PTR [rax]
    0x26b50a8: mov    rdi,r12
    0x26b50ab: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b50b0: mov    rcx,QWORD PTR [rip+0x1451bd9]        # 3b06c90 <GameCore::AI::BehaviorTree::ClearPlotNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x14274c0>
    0x26b50b7: mov    QWORD PTR [rax],rcx
    0x26b50ba: mov    rax,QWORD PTR [rip+0x1462557]        # 3b17618 <GameCore::AI::BehaviorTree::NT_DIPLOMACY-0xea2d8>
    0x26b50c1: mov    esi,DWORD PTR [rax]
    0x26b50c3: mov    rdi,r12
    0x26b50c6: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b50cb: mov    rcx,QWORD PTR [rip+0x145f9c6]        # 3b14a98 <GameCore::AI::BehaviorTree::OperationDiplomacy::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x1416348>
    0x26b50d2: mov    QWORD PTR [rax],rcx
    0x26b50d5: mov    rax,QWORD PTR [rip+0x1464b54]        # 3b19c30 <GameCore::AI::BehaviorTree::NT_LAUNCH_INQUISITION-0xe7cf0>
    0x26b50dc: mov    esi,DWORD PTR [rax]
    0x26b50de: mov    rdi,r12
    0x26b50e1: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b50e6: mov    rcx,QWORD PTR [rip+0x1464bfb]        # 3b19ce8 <GameCore::AI::BehaviorTree::LaunchInquisitionNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x1443238>
    0x26b50ed: mov    QWORD PTR [rax],rcx
    0x26b50f0: mov    rax,QWORD PTR [rip+0x1460759]        # 3b15850 <GameCore::AI::BehaviorTree::NT_MAKE_FORMATION-0xec058>
    0x26b50f7: mov    esi,DWORD PTR [rax]
    0x26b50f9: mov    rdi,r12
    0x26b50fc: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5101: mov    rcx,QWORD PTR [rip+0x1463170]        # 3b18278 <GameCore::AI::BehaviorTree::MakeFormationNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x143e458>
    0x26b5108: mov    QWORD PTR [rax],rcx
    0x26b510b: mov    rax,QWORD PTR [rip+0x1465a96]        # 3b1aba8 <GameCore::AI::BehaviorTree::NT_OPERATION_MILITARY_FORMATION-0xe6d8c>
    0x26b5112: mov    esi,DWORD PTR [rax]
    0x26b5114: mov    rdi,r12
    0x26b5117: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b511c: mov    rcx,QWORD PTR [rip+0x1464bcd]        # 3b19cf0 <GameCore::AI::BehaviorTree::OperationMakeFormation::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x141d320>
    0x26b5123: mov    QWORD PTR [rax],rcx
    0x26b5126: mov    rax,QWORD PTR [rip+0x1461dfb]        # 3b16f28 <GameCore::AI::BehaviorTree::NT_USE_SCRIPTED_COMMAND-0xeaa10>
    0x26b512d: mov    esi,DWORD PTR [rax]
    0x26b512f: mov    rdi,r12
    0x26b5132: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5137: mov    rcx,QWORD PTR [rip+0x14611aa]        # 3b162e8 <GameCore::AI::BehaviorTree::UseScriptedCommand::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x14180c8>
    0x26b513e: mov    QWORD PTR [rax],rcx
    0x26b5141: mov    rax,QWORD PTR [rip+0x1463de8]        # 3b18f30 <GameCore::AI::BehaviorTree::NT_MOVEUNIT-0xe8924>
    0x26b5148: mov    esi,DWORD PTR [rax]
    0x26b514a: mov    rdi,r12
    0x26b514d: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5152: mov    rcx,QWORD PTR [rip+0x1453aa7]        # 3b08c00 <GameCore::AI::BehaviorTree::MoveUnitNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x1430380>
    0x26b5159: mov    QWORD PTR [rax],rcx
    0x26b515c: mov    rax,QWORD PTR [rip+0x146b975]        # 3b20ad8 <GameCore::AI::BehaviorTree::NT_NAVAL_PATROL-0xe0e20>
    0x26b5163: mov    esi,DWORD PTR [rax]
    0x26b5165: mov    rdi,r12
    0x26b5168: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b516d: mov    rcx,QWORD PTR [rip+0x1452e4c]        # 3b07fc0 <GameCore::AI::BehaviorTree::NavalPatrolNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x141e9b0>
    0x26b5174: mov    QWORD PTR [rax],rcx
    0x26b5177: mov    rax,QWORD PTR [rip+0x145ceea]        # 3b12068 <GameCore::AI::BehaviorTree::NT_NAVAL_PILLAGE-0xef894>
    0x26b517e: mov    esi,DWORD PTR [rax]
    0x26b5180: mov    rdi,r12
    0x26b5183: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5188: mov    rcx,QWORD PTR [rip+0x1455129]        # 3b0a2b8 <GameCore::AI::BehaviorTree::NavalPillageNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x1420a18>
    0x26b518f: mov    QWORD PTR [rax],rcx
    0x26b5192: mov    rax,QWORD PTR [rip+0x1461347]        # 3b164e0 <GameCore::AI::BehaviorTree::NT_NOTIFY_OWNER-0xeb350>
    0x26b5199: mov    esi,DWORD PTR [rax]
    0x26b519b: mov    rdi,r12
    0x26b519e: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b51a3: mov    rcx,QWORD PTR [rip+0x146cb3e]        # 3b21ce8 <GameCore::AI::BehaviorTree::NotifyOwnerNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x146f918>
    0x26b51aa: mov    QWORD PTR [rax],rcx
    0x26b51ad: mov    rax,QWORD PTR [rip+0x145431c]        # 3b094d0 <GameCore::AI::BehaviorTree::NT_SETTLE_ACTION-0xf83a8>
    0x26b51b4: mov    esi,DWORD PTR [rax]
    0x26b51b6: mov    rdi,r12
    0x26b51b9: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b51be: mov    rcx,QWORD PTR [rip+0x146480b]        # 3b199d0 <GameCore::AI::BehaviorTree::SettleActionNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x14403b0>
    0x26b51c5: mov    QWORD PTR [rax],rcx
    0x26b51c8: mov    rax,QWORD PTR [rip+0x1453e39]        # 3b09008 <GameCore::AI::BehaviorTree::NT_OPERATION_MOVE-0xf8834>
    0x26b51cf: mov    esi,DWORD PTR [rax]
    0x26b51d1: mov    rdi,r12
    0x26b51d4: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b51d9: mov    rcx,QWORD PTR [rip+0x1454168]        # 3b09348 <GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x140d868>
    0x26b51e0: mov    QWORD PTR [rax],rcx
    0x26b51e3: mov    rax,QWORD PTR [rip+0x1451ffe]        # 3b071e8 <GameCore::AI::BehaviorTree::NT_OPERATION_ATTACK-0xfa670>
    0x26b51ea: mov    esi,DWORD PTR [rax]
    0x26b51ec: mov    rdi,r12
    0x26b51ef: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b51f4: mov    rcx,QWORD PTR [rip+0x1463b95]        # 3b18d90 <GameCore::AI::BehaviorTree::OperationAttackTarget::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x1426c80>
    0x26b51fb: mov    QWORD PTR [rax],rcx
    0x26b51fe: mov    rax,QWORD PTR [rip+0x145f2ab]        # 3b144b0 <GameCore::AI::BehaviorTree::NT_OPERATION_CHANGE_TARGET-0xed3e4>
    0x26b5205: mov    esi,DWORD PTR [rax]
    0x26b5207: mov    rdi,r12
    0x26b520a: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b520f: mov    rcx,QWORD PTR [rip+0x145bc92]        # 3b10ea8 <GameCore::AI::BehaviorTree::OperationChangeTarget::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x1412cb8>
    0x26b5216: mov    QWORD PTR [rax],rcx
    0x26b5219: mov    rax,QWORD PTR [rip+0x1457700]        # 3b0c920 <GameCore::AI::BehaviorTree::NT_OPERATION_AIR_ATTACK-0xf4f80>
    0x26b5220: mov    esi,DWORD PTR [rax]
    0x26b5222: mov    rdi,r12
    0x26b5225: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b522a: mov    rcx,QWORD PTR [rip+0x146b0c7]        # 3b202f8 <GameCore::AI::BehaviorTree::OperationAirstrikeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x142ad38>
    0x26b5231: mov    QWORD PTR [rax],rcx
    0x26b5234: mov    rax,QWORD PTR [rip+0x145a3dd]        # 3b0f618 <GameCore::AI::BehaviorTree::NT_OPERATION_CITY_ATTACK-0xf228c>
    0x26b523b: mov    esi,DWORD PTR [rax]
    0x26b523d: mov    rdi,r12
    0x26b5240: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5245: mov    rcx,QWORD PTR [rip+0x145764c]        # 3b0c898 <GameCore::AI::BehaviorTree::OperationAttackCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x14178a8>
    0x26b524c: mov    QWORD PTR [rax],rcx
    0x26b524f: mov    rax,QWORD PTR [rip+0x146b13a]        # 3b20390 <GameCore::AI::BehaviorTree::NT_OPERATION_GARRISON_CITY-0xe1530>
    0x26b5256: mov    esi,DWORD PTR [rax]
    0x26b5258: mov    rdi,r12
    0x26b525b: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5260: mov    rcx,QWORD PTR [rip+0x1458739]        # 3b0d9a0 <GameCore::AI::BehaviorTree::OperationGarrisonCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x1417640>
    0x26b5267: mov    QWORD PTR [rax],rcx
    0x26b526a: mov    esi,DWORD PTR [r15]
    0x26b526d: mov    rdi,r12
    0x26b5270: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5275: mov    rcx,QWORD PTR [rip+0x145f53c]        # 3b147b8 <GameCore::AI::BehaviorTree::OperationIsReadyNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x1416308>
    0x26b527c: mov    QWORD PTR [rax],rcx
    0x26b527f: mov    rax,QWORD PTR [rip+0x1453fc2]        # 3b09248 <GameCore::AI::BehaviorTree::NT_OPERATION_LAUNCH_NUKES-0xf86e0>
    0x26b5286: mov    esi,DWORD PTR [rax]
    0x26b5288: mov    rdi,r12
    0x26b528b: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5290: mov    rcx,QWORD PTR [rip+0x14668f1]        # 3b1bb88 <GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x142af58>
    0x26b5297: mov    QWORD PTR [rax],rcx
    0x26b529a: mov    rax,QWORD PTR [rip+0x14639ff]        # 3b18ca0 <GameCore::AI::BehaviorTree::NT_OPERATION_NAVAL_ESCORT-0xe8c74>
    0x26b52a1: mov    esi,DWORD PTR [rax]
    0x26b52a3: mov    rdi,r12
    0x26b52a6: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b52ab: mov    rcx,QWORD PTR [rip+0x145cc3e]        # 3b11ef0 <GameCore::AI::BehaviorTree::OperationNavalEscort::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x1414b80>
    0x26b52b2: mov    QWORD PTR [rax],rcx
    0x26b52b5: mov    rax,QWORD PTR [rip+0x1457c34]        # 3b0cef0 <GameCore::AI::BehaviorTree::NT_OPERATION_PILLAGE-0xf49c8>
    0x26b52bc: mov    esi,DWORD PTR [rax]
    0x26b52be: mov    rdi,r12
    0x26b52c1: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b52c6: mov    rcx,QWORD PTR [rip+0x145b8bb]        # 3b10b88 <GameCore::AI::BehaviorTree::OperationPillageCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x141a0f8>
    0x26b52cd: mov    QWORD PTR [rax],rcx
    0x26b52d0: mov    rax,QWORD PTR [rip+0x145c0c1]        # 3b11398 <GameCore::AI::BehaviorTree::NT_OPERATION_PROTECT-0xf04f4>
    0x26b52d7: mov    esi,DWORD PTR [rax]
    0x26b52d9: mov    rdi,r12
    0x26b52dc: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b52e1: mov    rcx,QWORD PTR [rip+0x146cc28]        # 3b21f10 <GameCore::AI::BehaviorTree::OperationProtectUnits::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x142edd0>
    0x26b52e8: mov    QWORD PTR [rax],rcx
    0x26b52eb: mov    rax,QWORD PTR [rip+0x1463ff6]        # 3b192e8 <GameCore::AI::BehaviorTree::NT_OPERATION_SIEGE_CITY-0xe85d4>
    0x26b52f2: mov    esi,DWORD PTR [rax]
    0x26b52f4: mov    rdi,r12
    0x26b52f7: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b52fc: mov    rcx,QWORD PTR [rip+0x146671d]        # 3b1ba20 <GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x1424390>
    0x26b5303: mov    QWORD PTR [rax],rcx
    0x26b5306: mov    rax,QWORD PTR [rip+0x145d95b]        # 3b12c68 <GameCore::AI::BehaviorTree::NT_OPERATION_MOVE_ATTACK-0xeec00>
    0x26b530d: mov    esi,DWORD PTR [rax]
    0x26b530f: mov    rdi,r12
    0x26b5312: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5317: mov    rcx,QWORD PTR [rip+0x146126a]        # 3b16588 <GameCore::AI::BehaviorTree::OperationAttackUnits::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x1425288>
    0x26b531e: mov    QWORD PTR [rax],rcx
    0x26b5321: mov    rax,QWORD PTR [rip+0x146a770]        # 3b1fa98 <GameCore::AI::BehaviorTree::NT_PROTECT_UNIT-0xe1e14>
    0x26b5328: mov    esi,DWORD PTR [rax]
    0x26b532a: mov    rdi,r12
    0x26b532d: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5332: mov    rcx,QWORD PTR [rip+0x145349f]        # 3b087d8 <GameCore::AI::BehaviorTree::ProtectUnitNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x142f8a8>
    0x26b5339: mov    QWORD PTR [rax],rcx
    0x26b533c: mov    rax,QWORD PTR [rip+0x1467555]        # 3b1c898 <GameCore::AI::BehaviorTree::NT_PURCHASE_PLOT-0xe4fc8>
    0x26b5343: mov    esi,DWORD PTR [rax]
    0x26b5345: mov    rdi,r12
    0x26b5348: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b534d: mov    rcx,QWORD PTR [rip+0x146c62c]        # 3b21980 <GameCore::AI::BehaviorTree::PurchasePlotNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x1441e10>
    0x26b5354: mov    QWORD PTR [rax],rcx
    0x26b5357: mov    esi,DWORD PTR [r13+0x0]
    0x26b535b: mov    rdi,r12
    0x26b535e: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5363: mov    rcx,QWORD PTR [rip+0x145da66]        # 3b12dd0 <GameCore::AI::BehaviorTree::RecruitUnitsNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x1419230>
    0x26b536a: mov    QWORD PTR [rax],rcx
    0x26b536d: mov    rax,QWORD PTR [rip+0x1461b5c]        # 3b16ed0 <GameCore::AI::BehaviorTree::NT_SPY_DO_OPERATION-0xeaa34>
    0x26b5374: mov    esi,DWORD PTR [rax]
    0x26b5376: mov    rdi,r12
    0x26b5379: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b537e: mov    rcx,QWORD PTR [rip+0x1462f3b]        # 3b182c0 <GameCore::AI::BehaviorTree::SpyDoOperationNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x1414020>
    0x26b5385: mov    QWORD PTR [rax],rcx
    0x26b5388: mov    rax,QWORD PTR [rip+0x1455659]        # 3b0a9e8 <GameCore::AI::BehaviorTree::NT_SPY_MOVE_TO_CITY-0xf6f20>
    0x26b538f: mov    esi,DWORD PTR [rax]
    0x26b5391: mov    rdi,r12
    0x26b5394: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5399: mov    rcx,QWORD PTR [rip+0x14582a8]        # 3b0d648 <GameCore::AI::BehaviorTree::SpyMoveToCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x1409d78>
    0x26b53a0: mov    QWORD PTR [rax],rcx
    0x26b53a3: mov    rax,QWORD PTR [rip+0x1459d7e]        # 3b0f128 <GameCore::AI::BehaviorTree::NT_UPGRADE_UNITS-0xf27b4>
    0x26b53aa: mov    esi,DWORD PTR [rax]
    0x26b53ac: mov    rdi,r12
    0x26b53af: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b53b4: mov    rcx,QWORD PTR [rip+0x1467905]        # 3b1ccc0 <GameCore::AI::BehaviorTree::UpgradeUnitsNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x1443390>
    0x26b53bb: mov    QWORD PTR [rax],rcx
    0x26b53be: mov    rax,QWORD PTR [rip+0x145c07b]        # 3b11440 <GameCore::AI::BehaviorTree::NT_USE_GREAT_PERSON-0xf04a4>
    0x26b53c5: mov    esi,DWORD PTR [rax]
    0x26b53c7: mov    rdi,r12
    0x26b53ca: call   1f5b9b0 <GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b53cf: mov    rcx,QWORD PTR [rip+0x1459d22]        # 3b0f0f8 <GameCore::AI::BehaviorTree::UseGreatPersonNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)+0x1438298>
    0x26b53d6: mov    QWORD PTR [rax],rcx
    0x26b53d9: mov    rdi,QWORD PTR [rip+0x1456ec0]        # 3b0c2a0 <GameCore::AI::BehaviorTree::BehaviorTree::s_NextIndexFunctions-0xf5528>
    0x26b53e0: call   1f186a0 <GameCore::IndexList<unsigned int (*)(unsigned int, GameCore::AI::BehaviorTree::DecisionState const&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::get() const@plt>
    0x26b53e5: mov    rdi,rax
    0x26b53e8: call   1e90430 <Types::Vector<unsigned int (*)(unsigned int, GameCore::AI::BehaviorTree::DecisionState const&), Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b53ed: test   eax,eax
    0x26b53ef: je     26b5441
    0x26b53f1: xor    ebx,ebx
    0x26b53f3: mov    rbp,QWORD PTR [rip+0x1456ea6]        # 3b0c2a0 <GameCore::AI::BehaviorTree::BehaviorTree::s_NextIndexFunctions-0xf5528>
    0x26b53fa: mov    r15,QWORD PTR [rip+0x1469c9f]        # 3b1f0a0 <GameCore::AI::BehaviorTree::BehaviorTree::DefaultNextIndexFunction(unsigned int, GameCore::AI::BehaviorTree::DecisionState const&)+0x1466500>
    0x26b5401: mov    r14,QWORD PTR [rip+0x146ae10]        # 3b20218 <GameCore::AI::BehaviorTree::BehaviorTree::s_LogFunctions-0xe15d0>
    0x26b5408: mov    r12,QWORD PTR [rip+0x1469501]        # 3b1e910 <GameCore::AI::BehaviorTree::BehaviorTree::DefaultLogFunction(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x1465d60>
    0x26b540f: nop
    0x26b5410: mov    rdi,rbp
    0x26b5413: mov    esi,ebx
    0x26b5415: call   1e72ba0 <GameCore::IndexList<unsigned int (*)(unsigned int, GameCore::AI::BehaviorTree::DecisionState const&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b541a: mov    QWORD PTR [rax],r15
    0x26b541d: mov    rdi,r14
    0x26b5420: mov    esi,ebx
    0x26b5422: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5427: mov    QWORD PTR [rax],r12
    0x26b542a: add    ebx,0x1
    0x26b542d: mov    rdi,rbp
    0x26b5430: call   1f186a0 <GameCore::IndexList<unsigned int (*)(unsigned int, GameCore::AI::BehaviorTree::DecisionState const&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::get() const@plt>
    0x26b5435: mov    rdi,rax
    0x26b5438: call   1e90430 <Types::Vector<unsigned int (*)(unsigned int, GameCore::AI::BehaviorTree::DecisionState const&), Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b543d: cmp    ebx,eax
    0x26b543f: jb     26b5410
    0x26b5441: mov    r14,QWORD PTR [rip+0x1462ce8]        # 3b18130 <GameCore::AI::BehaviorTree::NT_DIFFICULTY_DECORATOR-0xe9744>
    0x26b5448: mov    esi,DWORD PTR [r14]
    0x26b544b: mov    rbx,QWORD PTR [rip+0x1456e4e]        # 3b0c2a0 <GameCore::AI::BehaviorTree::BehaviorTree::s_NextIndexFunctions-0xf5528>
    0x26b5452: mov    rdi,rbx
    0x26b5455: call   1e72ba0 <GameCore::IndexList<unsigned int (*)(unsigned int, GameCore::AI::BehaviorTree::DecisionState const&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b545a: mov    rcx,QWORD PTR [rip+0x14625df]        # 3b17a40 <GameCore::AI::BehaviorTree::DifficultyDecorator::Next(unsigned int, GameCore::AI::BehaviorTree::DecisionState const&)+0x143d720>
    0x26b5461: mov    QWORD PTR [rax],rcx
    0x26b5464: mov    r15,QWORD PTR [rip+0x1452755]        # 3b07bc0 <GameCore::AI::BehaviorTree::NT_INTERVAL_DECORATOR-0xf9cc8>
    0x26b546b: mov    esi,DWORD PTR [r15]
    0x26b546e: mov    rdi,rbx
    0x26b5471: call   1e72ba0 <GameCore::IndexList<unsigned int (*)(unsigned int, GameCore::AI::BehaviorTree::DecisionState const&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5476: mov    rcx,QWORD PTR [rip+0x145fdc3]        # 3b15240 <GameCore::AI::BehaviorTree::IntervalDecorator::Next(unsigned int, GameCore::AI::BehaviorTree::DecisionState const&)+0x143ab40>
    0x26b547d: mov    QWORD PTR [rax],rcx
    0x26b5480: mov    r12,QWORD PTR [rip+0x146b0c1]        # 3b20548 <GameCore::AI::BehaviorTree::NT_NAVAL_CHOOSE_TARGET-0xe13ac>
    0x26b5487: mov    esi,DWORD PTR [r12]
    0x26b548b: mov    rdi,rbx
    0x26b548e: call   1e72ba0 <GameCore::IndexList<unsigned int (*)(unsigned int, GameCore::AI::BehaviorTree::DecisionState const&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5493: mov    rcx,QWORD PTR [rip+0x1459e8e]        # 3b0f328 <GameCore::AI::BehaviorTree::NavalChooseTargetDecorator::Next(unsigned int, GameCore::AI::BehaviorTree::DecisionState const&)+0x14260f8>
    0x26b549a: mov    QWORD PTR [rax],rcx
    0x26b549d: mov    rbp,QWORD PTR [rip+0x146866c]        # 3b1db10 <GameCore::AI::BehaviorTree::NT_CONTRACT_DECORATOR-0xe3d8c>
    0x26b54a4: mov    esi,DWORD PTR [rbp+0x0]
    0x26b54a7: mov    rdi,rbx
    0x26b54aa: call   1e72ba0 <GameCore::IndexList<unsigned int (*)(unsigned int, GameCore::AI::BehaviorTree::DecisionState const&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b54af: mov    rcx,QWORD PTR [rip+0x145e5ca]        # 3b13a80 <GameCore::AI::BehaviorTree::ContractManagerDecorator::Next(unsigned int, GameCore::AI::BehaviorTree::DecisionState const&)+0x1439100>
    0x26b54b6: mov    QWORD PTR [rax],rcx
    0x26b54b9: mov    rax,QWORD PTR [rip+0x1460ec8]        # 3b16388 <GameCore::AI::BehaviorTree::NT_SEQUENCE-0xeb498>
    0x26b54c0: mov    esi,DWORD PTR [rax]
    0x26b54c2: mov    rdi,rbx
    0x26b54c5: call   1e72ba0 <GameCore::IndexList<unsigned int (*)(unsigned int, GameCore::AI::BehaviorTree::DecisionState const&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b54ca: mov    rcx,QWORD PTR [rip+0x1461cbf]        # 3b17190 <GameCore::AI::BehaviorTree::SequenceNode::Next(unsigned int, GameCore::AI::BehaviorTree::DecisionState const&)+0x143a520>
    0x26b54d1: mov    QWORD PTR [rax],rcx
    0x26b54d4: mov    rax,QWORD PTR [rip+0x14547dd]        # 3b09cb8 <GameCore::AI::BehaviorTree::NT_ADDGOALTECH-0xf7b6c>
    0x26b54db: mov    esi,DWORD PTR [rax]
    0x26b54dd: mov    rbx,QWORD PTR [rip+0x146ad34]        # 3b20218 <GameCore::AI::BehaviorTree::BehaviorTree::s_LogFunctions-0xe15d0>
    0x26b54e4: mov    rdi,rbx
    0x26b54e7: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b54ec: mov    rcx,QWORD PTR [rip+0x1452135]        # 3b07628 <GameCore::AI::BehaviorTree::AddGoalTechNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x1436978>
    0x26b54f3: mov    QWORD PTR [rax],rcx
    0x26b54f6: mov    rax,QWORD PTR [rip+0x14678e3]        # 3b1cde0 <GameCore::AI::BehaviorTree::NT_ARCHAEOLOGIST_DIG-0xe4b2c>
    0x26b54fd: mov    esi,DWORD PTR [rax]
    0x26b54ff: mov    rdi,rbx
    0x26b5502: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5507: mov    rcx,QWORD PTR [rip+0x145b8fa]        # 3b10e08 <GameCore::AI::BehaviorTree::ArcheologistDigNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x145f1a8>
    0x26b550e: mov    QWORD PTR [rax],rcx
    0x26b5511: mov    rax,QWORD PTR [rip+0x1466e38]        # 3b1c350 <GameCore::AI::BehaviorTree::NT_ARCHAEOLOGIST_DONATE-0xe55c0>
    0x26b5518: mov    esi,DWORD PTR [rax]
    0x26b551a: mov    rdi,rbx
    0x26b551d: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5522: mov    rcx,QWORD PTR [rip+0x145ecaf]        # 3b141d8 <GameCore::AI::BehaviorTree::ArchaeologistDonateNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x14622d8>
    0x26b5529: mov    QWORD PTR [rax],rcx
    0x26b552c: mov    rax,QWORD PTR [rip+0x1451d05]        # 3b07238 <GameCore::AI::BehaviorTree::NT_BARBARIAN_RAID-0xfa638>
    0x26b5533: mov    esi,DWORD PTR [rax]
    0x26b5535: mov    rdi,rbx
    0x26b5538: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b553d: mov    rcx,QWORD PTR [rip+0x145831c]        # 3b0d860 <GameCore::AI::BehaviorTree::BarbarianRaidingScoreNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x145a8f0>
    0x26b5544: mov    QWORD PTR [rax],rcx
    0x26b5547: mov    rax,QWORD PTR [rip+0x14554da]        # 3b0aa28 <GameCore::AI::BehaviorTree::NT_BARBARIAN_RECRUIT-0xf6e5c>
    0x26b554e: mov    esi,DWORD PTR [rax]
    0x26b5550: mov    rdi,rbx
    0x26b5553: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5558: mov    rcx,QWORD PTR [rip+0x145ffd9]        # 3b15538 <GameCore::AI::BehaviorTree::BarbarianRecruitNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x1462778>
    0x26b555f: mov    QWORD PTR [rax],rcx
    0x26b5562: mov    rax,QWORD PTR [rip+0x146672f]        # 3b1bc98 <GameCore::AI::BehaviorTree::NT_BARBARIAN_SPAWN-0xe5b9c>
    0x26b5569: mov    esi,DWORD PTR [rax]
    0x26b556b: mov    rdi,rbx
    0x26b556e: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5573: mov    rcx,QWORD PTR [rip+0x146a77e]        # 3b1fcf8 <GameCore::AI::BehaviorTree::BarbarianSpawnRateNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x146ccb8>
    0x26b557a: mov    QWORD PTR [rax],rcx
    0x26b557d: mov    rax,QWORD PTR [rip+0x146862c]        # 3b1dbb0 <GameCore::AI::BehaviorTree::NT_BUILDIMPROVEMENT-0xe3c98>
    0x26b5584: mov    esi,DWORD PTR [rax]
    0x26b5586: mov    rdi,rbx
    0x26b5589: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b558e: mov    rcx,QWORD PTR [rip+0x146b473]        # 3b20a08 <GameCore::AI::BehaviorTree::BuildImprovementNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x144d2b8>
    0x26b5595: mov    QWORD PTR [rax],rcx
    0x26b5598: mov    rax,QWORD PTR [rip+0x146b199]        # 3b20738 <GameCore::AI::BehaviorTree::NT_BUILDMILITARYIMPROVEMENT-0xe1114>
    0x26b559f: mov    esi,DWORD PTR [rax]
    0x26b55a1: mov    rdi,rbx
    0x26b55a4: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b55a9: mov    rcx,QWORD PTR [rip+0x1462ce8]        # 3b18298 <GameCore::AI::BehaviorTree::BuildMilitaryImprovementNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x14443f8>
    0x26b55b0: mov    QWORD PTR [rax],rcx
    0x26b55b3: mov    rax,QWORD PTR [rip+0x1452616]        # 3b07bd0 <GameCore::AI::BehaviorTree::NT_BUILDPRODUCTION-0xf9c80>
    0x26b55ba: mov    esi,DWORD PTR [rax]
    0x26b55bc: mov    rdi,rbx
    0x26b55bf: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b55c4: mov    rcx,QWORD PTR [rip+0x145ccbd]        # 3b12288 <GameCore::AI::BehaviorTree::BuildProductionNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x143e058>
    0x26b55cb: mov    QWORD PTR [rax],rcx
    0x26b55ce: mov    rax,QWORD PTR [rip+0x14538db]        # 3b08eb0 <GameCore::AI::BehaviorTree::NT_BUILD_FROM_CITY-0xf8978>
    0x26b55d5: mov    esi,DWORD PTR [rax]
    0x26b55d7: mov    rdi,rbx
    0x26b55da: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b55df: mov    rcx,QWORD PTR [rip+0x1458a22]        # 3b0e008 <GameCore::AI::BehaviorTree::BuildFromCityNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x1430f58>
    0x26b55e6: mov    QWORD PTR [rax],rcx
    0x26b55e9: mov    rax,QWORD PTR [rip+0x1452230]        # 3b07820 <GameCore::AI::BehaviorTree::NT_CANCEL_CONTRACT-0xfa0c8>
    0x26b55f0: mov    esi,DWORD PTR [rax]
    0x26b55f2: mov    rdi,rbx
    0x26b55f5: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b55fa: mov    rcx,QWORD PTR [rip+0x145eaef]        # 3b140f0 <GameCore::AI::BehaviorTree::CancelContractNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x1436920>
    0x26b5601: mov    QWORD PTR [rax],rcx
    0x26b5604: mov    rax,QWORD PTR [rip+0x146bfb5]        # 3b215c0 <GameCore::AI::BehaviorTree::NT_CHECK_PLOT-0xe02bc>
    0x26b560b: mov    esi,DWORD PTR [rax]
    0x26b560d: mov    rdi,rbx
    0x26b5610: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5615: mov    rcx,QWORD PTR [rip+0x146b0d4]        # 3b206f0 <GameCore::AI::BehaviorTree::CheckPlotNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x1441240>
    0x26b561c: mov    QWORD PTR [rax],rcx
    0x26b561f: mov    rax,QWORD PTR [rip+0x14605c2]        # 3b15be8 <GameCore::AI::BehaviorTree::NT_CHOOSE_IMPROVEMENT-0xebc84>
    0x26b5626: mov    esi,DWORD PTR [rax]
    0x26b5628: mov    rdi,rbx
    0x26b562b: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5630: mov    rcx,QWORD PTR [rip+0x1465ff9]        # 3b1b630 <GameCore::AI::BehaviorTree::ChooseImprovementNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x143cc90>
    0x26b5637: mov    QWORD PTR [rax],rcx
    0x26b563a: mov    rax,QWORD PTR [rip+0x1464ec7]        # 3b1a508 <GameCore::AI::BehaviorTree::NT_CITY_ATTACK_UNITS-0xe73a8>
    0x26b5641: mov    esi,DWORD PTR [rax]
    0x26b5643: mov    rdi,rbx
    0x26b5646: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b564b: mov    rcx,QWORD PTR [rip+0x145d6f6]        # 3b12d48 <GameCore::AI::BehaviorTree::CityAttackUnitsNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x1434e68>
    0x26b5652: mov    QWORD PTR [rax],rcx
    0x26b5655: mov    rax,QWORD PTR [rip+0x14539ec]        # 3b09048 <GameCore::AI::BehaviorTree::NT_CITY_THREATENED-0xf887c>
    0x26b565c: mov    esi,DWORD PTR [rax]
    0x26b565e: mov    rdi,rbx
    0x26b5661: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5666: mov    rcx,QWORD PTR [rip+0x14560bb]        # 3b0b728 <GameCore::AI::BehaviorTree::IsCityThreatenedNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x1416b88>
    0x26b566d: mov    QWORD PTR [rax],rcx
    0x26b5670: mov    rax,QWORD PTR [rip+0x1463381]        # 3b189f8 <GameCore::AI::BehaviorTree::NT_CITY_CAN_ALPHA-0xe8ed0>
    0x26b5677: mov    esi,DWORD PTR [rax]
    0x26b5679: mov    rdi,rbx
    0x26b567c: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5681: mov    rcx,QWORD PTR [rip+0x1458198]        # 3b0d820 <GameCore::AI::BehaviorTree::CanAlphaStrikeCityNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x1418980>
    0x26b5688: mov    QWORD PTR [rax],rcx
    0x26b568b: mov    rax,QWORD PTR [rip+0x1451d96]        # 3b07428 <GameCore::AI::BehaviorTree::NT_CITY_BUILD_RAILROAD-0xfa4a4>
    0x26b5692: mov    esi,DWORD PTR [rax]
    0x26b5694: mov    rdi,rbx
    0x26b5697: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b569c: mov    rcx,QWORD PTR [rip+0x1457ebd]        # 3b0d560 <GameCore::AI::BehaviorTree::ChooseRailroadTarget::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x1438710>
    0x26b56a3: mov    QWORD PTR [rax],rcx
    0x26b56a6: mov    rax,QWORD PTR [rip+0x14505db]        # 3b05c88 <GameCore::AI::BehaviorTree::NT_CLEAR_PLOT-0xfbbf8>
    0x26b56ad: mov    esi,DWORD PTR [rax]
    0x26b56af: mov    rdi,rbx
    0x26b56b2: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b56b7: mov    rcx,QWORD PTR [rip+0x1459d72]        # 3b0f430 <GameCore::AI::BehaviorTree::ClearPlotNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x142fca0>
    0x26b56be: mov    QWORD PTR [rax],rcx
    0x26b56c1: mov    rax,QWORD PTR [rip+0x1461708]        # 3b16dd0 <GameCore::AI::BehaviorTree::NT_DECODE_TRIGGER-0xeaa70>
    0x26b56c8: mov    esi,DWORD PTR [rax]
    0x26b56ca: mov    rdi,rbx
    0x26b56cd: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b56d2: mov    rcx,QWORD PTR [rip+0x145152f]        # 3b06c08 <GameCore::AI::BehaviorTree::DecodeTriggerNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x142a568>
    0x26b56d9: mov    QWORD PTR [rax],rcx
    0x26b56dc: mov    rax,QWORD PTR [rip+0x1461f35]        # 3b17618 <GameCore::AI::BehaviorTree::NT_DIPLOMACY-0xea2d8>
    0x26b56e3: mov    esi,DWORD PTR [rax]
    0x26b56e5: mov    rdi,rbx
    0x26b56e8: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b56ed: mov    rcx,QWORD PTR [rip+0x1457d44]        # 3b0d438 <GameCore::AI::BehaviorTree::OperationDiplomacy::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x140ede8>
    0x26b56f4: mov    QWORD PTR [rax],rcx
    0x26b56f7: mov    rax,QWORD PTR [rip+0x1462872]        # 3b17f70 <GameCore::AI::BehaviorTree::NT_FIND_TARGETS-0xe9964>
    0x26b56fe: mov    esi,DWORD PTR [rax]
    0x26b5700: mov    rdi,rbx
    0x26b5703: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5708: mov    rcx,QWORD PTR [rip+0x1459ef1]        # 3b0f600 <GameCore::AI::BehaviorTree::FindTargetsNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x1439420>
    0x26b570f: mov    QWORD PTR [rax],rcx
    0x26b5712: mov    rax,QWORD PTR [rip+0x1451ae7]        # 3b07200 <GameCore::AI::BehaviorTree::NT_HAS_VALID_TARGET-0xfa6d8>
    0x26b5719: mov    esi,DWORD PTR [rax]
    0x26b571b: mov    rdi,rbx
    0x26b571e: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5723: mov    rcx,QWORD PTR [rip+0x14672ae]        # 3b1c9d8 <GameCore::AI::BehaviorTree::HasValidTargetNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x1446698>
    0x26b572a: mov    QWORD PTR [rax],rcx
    0x26b572d: mov    rax,QWORD PTR [rip+0x145ae5c]        # 3b10590 <GameCore::AI::BehaviorTree::NT_FINDUNIT-0xf129c>
    0x26b5734: mov    esi,DWORD PTR [rax]
    0x26b5736: mov    rdi,rbx
    0x26b5739: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b573e: mov    rcx,QWORD PTR [rip+0x146b20b]        # 3b20950 <GameCore::AI::BehaviorTree::FindAvailableUnitNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x144adb0>
    0x26b5745: mov    QWORD PTR [rax],rcx
    0x26b5748: mov    rax,QWORD PTR [rip+0x1460699]        # 3b15de8 <GameCore::AI::BehaviorTree::NT_IS_AT_WAR-0xebae8>
    0x26b574f: mov    esi,DWORD PTR [rax]
    0x26b5751: mov    rdi,rbx
    0x26b5754: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5759: mov    rcx,QWORD PTR [rip+0x1453640]        # 3b08da0 <GameCore::AI::BehaviorTree::IsAtWarNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x1432850>
    0x26b5760: mov    QWORD PTR [rax],rcx
    0x26b5763: mov    rax,QWORD PTR [rip+0x1452fa6]        # 3b08710 <GameCore::AI::BehaviorTree::NT_IS_NEAR_FALLOUT-0xf921c>
    0x26b576a: mov    esi,DWORD PTR [rax]
    0x26b576c: mov    rdi,rbx
    0x26b576f: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5774: mov    rcx,QWORD PTR [rip+0x1452e1d]        # 3b08598 <GameCore::AI::BehaviorTree::IsNearFalloutNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x1431e38>
    0x26b577b: mov    QWORD PTR [rax],rcx
    0x26b577e: mov    rax,QWORD PTR [rip+0x1461923]        # 3b170a8 <GameCore::AI::BehaviorTree::NT_LUA_SCRIPT-0xea888>
    0x26b5785: mov    esi,DWORD PTR [rax]
    0x26b5787: mov    rdi,rbx
    0x26b578a: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b578f: mov    rcx,QWORD PTR [rip+0x1465c82]        # 3b1b418 <GameCore::AI::BehaviorTree::LuaScriptNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x1444b48>
    0x26b5796: mov    QWORD PTR [rax],rcx
    0x26b5799: mov    esi,DWORD PTR [r13+0x0]
    0x26b579d: mov    rdi,rbx
    0x26b57a0: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b57a5: mov    rcx,QWORD PTR [rip+0x146583c]        # 3b1afe8 <GameCore::AI::BehaviorTree::RecruitUnitsNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x14214d8>
    0x26b57ac: mov    QWORD PTR [rax],rcx
    0x26b57af: mov    rax,QWORD PTR [rip+0x14689aa]        # 3b1e160 <GameCore::AI::BehaviorTree::NT_CHOOSE_CITY-0xe36e4>
    0x26b57b6: mov    esi,DWORD PTR [rax]
    0x26b57b8: mov    rdi,rbx
    0x26b57bb: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b57c0: mov    rcx,QWORD PTR [rip+0x1466ea1]        # 3b1c668 <GameCore::AI::BehaviorTree::ChooseCityForBuildingNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x1447b58>
    0x26b57c7: mov    QWORD PTR [rax],rcx
    0x26b57ca: mov    rax,QWORD PTR [rip+0x145f25f]        # 3b14a30 <GameCore::AI::BehaviorTree::NT_LOCK_UNITS-0xecebc>
    0x26b57d1: mov    esi,DWORD PTR [rax]
    0x26b57d3: mov    rdi,rbx
    0x26b57d6: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b57db: mov    rcx,QWORD PTR [rip+0x14687a6]        # 3b1df88 <GameCore::AI::BehaviorTree::LockUnitsNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x14405c8>
    0x26b57e2: mov    QWORD PTR [rax],rcx
    0x26b57e5: mov    rax,QWORD PTR [rip+0x14653bc]        # 3b1aba8 <GameCore::AI::BehaviorTree::NT_OPERATION_MILITARY_FORMATION-0xe6d8c>
    0x26b57ec: mov    esi,DWORD PTR [rax]
    0x26b57ee: mov    rdi,rbx
    0x26b57f1: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b57f6: mov    rcx,QWORD PTR [rip+0x14635eb]        # 3b18de8 <GameCore::AI::BehaviorTree::OperationMakeFormation::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x141c428>
    0x26b57fd: mov    QWORD PTR [rax],rcx
    0x26b5800: mov    rax,QWORD PTR [rip+0x1461721]        # 3b16f28 <GameCore::AI::BehaviorTree::NT_USE_SCRIPTED_COMMAND-0xeaa10>
    0x26b5807: mov    esi,DWORD PTR [rax]
    0x26b5809: mov    rdi,rbx
    0x26b580c: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5811: mov    rcx,QWORD PTR [rip+0x14608f8]        # 3b16110 <GameCore::AI::BehaviorTree::UseScriptedCommand::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x1417f00>
    0x26b5818: mov    QWORD PTR [rax],rcx
    0x26b581b: mov    esi,DWORD PTR [r12]
    0x26b581f: mov    rdi,rbx
    0x26b5822: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5827: mov    rcx,QWORD PTR [rip+0x1457da2]        # 3b0d5d0 <GameCore::AI::BehaviorTree::NavalChooseTargetDecorator::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x1424060>
    0x26b582e: mov    QWORD PTR [rax],rcx
    0x26b5831: mov    rax,QWORD PTR [rip+0x146b2a0]        # 3b20ad8 <GameCore::AI::BehaviorTree::NT_NAVAL_PATROL-0xe0e20>
    0x26b5838: mov    esi,DWORD PTR [rax]
    0x26b583a: mov    rdi,rbx
    0x26b583d: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5842: mov    rcx,QWORD PTR [rip+0x146427f]        # 3b19ac8 <GameCore::AI::BehaviorTree::NavalPatrolNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x14304c8>
    0x26b5849: mov    QWORD PTR [rax],rcx
    0x26b584c: mov    rax,QWORD PTR [rip+0x145c815]        # 3b12068 <GameCore::AI::BehaviorTree::NT_NAVAL_PILLAGE-0xef894>
    0x26b5853: mov    esi,DWORD PTR [rax]
    0x26b5855: mov    rdi,rbx
    0x26b5858: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b585d: mov    rcx,QWORD PTR [rip+0x145aee4]        # 3b10748 <GameCore::AI::BehaviorTree::NavalPillageNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x1426eb8>
    0x26b5864: mov    QWORD PTR [rax],rcx
    0x26b5867: mov    rax,QWORD PTR [rip+0x1460c72]        # 3b164e0 <GameCore::AI::BehaviorTree::NT_NOTIFY_OWNER-0xeb350>
    0x26b586e: mov    esi,DWORD PTR [rax]
    0x26b5870: mov    rdi,rbx
    0x26b5873: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5878: mov    rcx,QWORD PTR [rip+0x1467531]        # 3b1cdb0 <GameCore::AI::BehaviorTree::NotifyOwnerNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x146a9f0>
    0x26b587f: mov    QWORD PTR [rax],rcx
    0x26b5882: mov    rax,QWORD PTR [rip+0x145377f]        # 3b09008 <GameCore::AI::BehaviorTree::NT_OPERATION_MOVE-0xf8834>
    0x26b5889: mov    esi,DWORD PTR [rax]
    0x26b588b: mov    rdi,rbx
    0x26b588e: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5893: mov    rcx,QWORD PTR [rip+0x146529e]        # 3b1ab38 <GameCore::AI::BehaviorTree::OperationMoveNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x141f218>
    0x26b589a: mov    QWORD PTR [rax],rcx
    0x26b589d: mov    rax,QWORD PTR [rip+0x1451944]        # 3b071e8 <GameCore::AI::BehaviorTree::NT_OPERATION_ATTACK-0xfa670>
    0x26b58a4: mov    esi,DWORD PTR [rax]
    0x26b58a6: mov    rdi,rbx
    0x26b58a9: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b58ae: mov    rcx,QWORD PTR [rip+0x1462df3]        # 3b186a8 <GameCore::AI::BehaviorTree::OperationAttackTarget::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x14265a8>
    0x26b58b5: mov    QWORD PTR [rax],rcx
    0x26b58b8: mov    rax,QWORD PTR [rip+0x145ebf1]        # 3b144b0 <GameCore::AI::BehaviorTree::NT_OPERATION_CHANGE_TARGET-0xed3e4>
    0x26b58bf: mov    esi,DWORD PTR [rax]
    0x26b58c1: mov    rdi,rbx
    0x26b58c4: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b58c9: mov    rcx,QWORD PTR [rip+0x14603a0]        # 3b15c70 <GameCore::AI::BehaviorTree::OperationChangeTarget::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x1417ad0>
    0x26b58d0: mov    QWORD PTR [rax],rcx
    0x26b58d3: mov    rax,QWORD PTR [rip+0x1457046]        # 3b0c920 <GameCore::AI::BehaviorTree::NT_OPERATION_AIR_ATTACK-0xf4f80>
    0x26b58da: mov    esi,DWORD PTR [rax]
    0x26b58dc: mov    rdi,rbx
    0x26b58df: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b58e4: mov    rcx,QWORD PTR [rip+0x14558dd]        # 3b0b1c8 <GameCore::AI::BehaviorTree::OperationAirstrikeCityNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x1415c38>
    0x26b58eb: mov    QWORD PTR [rax],rcx
    0x26b58ee: mov    rax,QWORD PTR [rip+0x1459d23]        # 3b0f618 <GameCore::AI::BehaviorTree::NT_OPERATION_CITY_ATTACK-0xf228c>
    0x26b58f5: mov    esi,DWORD PTR [rax]
    0x26b58f7: mov    rdi,rbx
    0x26b58fa: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b58ff: mov    rcx,QWORD PTR [rip+0x145472a]        # 3b0a030 <GameCore::AI::BehaviorTree::OperationAttackCityNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x1415050>
    0x26b5906: mov    QWORD PTR [rax],rcx
    0x26b5909: mov    rax,QWORD PTR [rip+0x1458870]        # 3b0e180 <GameCore::AI::BehaviorTree::NT_OPERATION_IS_READY-0xf3718>
    0x26b5910: mov    esi,DWORD PTR [rax]
    0x26b5912: mov    rdi,rbx
    0x26b5915: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b591a: mov    rcx,QWORD PTR [rip+0x146c2f7]        # 3b21c18 <GameCore::AI::BehaviorTree::OperationIsReadyNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x14237a8>
    0x26b5921: mov    QWORD PTR [rax],rcx
    0x26b5924: mov    rax,QWORD PTR [rip+0x146aa65]        # 3b20390 <GameCore::AI::BehaviorTree::NT_OPERATION_GARRISON_CITY-0xe1530>
    0x26b592b: mov    esi,DWORD PTR [rax]
    0x26b592d: mov    rdi,rbx
    0x26b5930: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5935: mov    rcx,QWORD PTR [rip+0x14615d4]        # 3b16f10 <GameCore::AI::BehaviorTree::OperationGarrisonCityNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x1420bc0>
    0x26b593c: mov    QWORD PTR [rax],rcx
    0x26b593f: mov    rax,QWORD PTR [rip+0x1453902]        # 3b09248 <GameCore::AI::BehaviorTree::NT_OPERATION_LAUNCH_NUKES-0xf86e0>
    0x26b5946: mov    esi,DWORD PTR [rax]
    0x26b5948: mov    rdi,rbx
    0x26b594b: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5950: mov    rcx,QWORD PTR [rip+0x1462c61]        # 3b185b8 <GameCore::AI::BehaviorTree::LaunchNukesNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x1427998>
    0x26b5957: mov    QWORD PTR [rax],rcx
    0x26b595a: mov    rax,QWORD PTR [rip+0x146333f]        # 3b18ca0 <GameCore::AI::BehaviorTree::NT_OPERATION_NAVAL_ESCORT-0xe8c74>
    0x26b5961: mov    esi,DWORD PTR [rax]
    0x26b5963: mov    rdi,rbx
    0x26b5966: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b596b: mov    rcx,QWORD PTR [rip+0x1454146]        # 3b09ab8 <GameCore::AI::BehaviorTree::OperationNavalEscort::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x140c778>
    0x26b5972: mov    QWORD PTR [rax],rcx
    0x26b5975: mov    rax,QWORD PTR [rip+0x1457574]        # 3b0cef0 <GameCore::AI::BehaviorTree::NT_OPERATION_PILLAGE-0xf49c8>
    0x26b597c: mov    esi,DWORD PTR [rax]
    0x26b597e: mov    rdi,rbx
    0x26b5981: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5986: mov    rcx,QWORD PTR [rip+0x146c1fb]        # 3b21b88 <GameCore::AI::BehaviorTree::OperationPillageCityNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x142b108>
    0x26b598d: mov    QWORD PTR [rax],rcx
    0x26b5990: mov    rax,QWORD PTR [rip+0x145ba01]        # 3b11398 <GameCore::AI::BehaviorTree::NT_OPERATION_PROTECT-0xf04f4>
    0x26b5997: mov    esi,DWORD PTR [rax]
    0x26b5999: mov    rdi,rbx
    0x26b599c: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b59a1: mov    rcx,QWORD PTR [rip+0x145d0c8]        # 3b12a70 <GameCore::AI::BehaviorTree::OperationProtectUnits::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x141f940>
    0x26b59a8: mov    QWORD PTR [rax],rcx
    0x26b59ab: mov    rax,QWORD PTR [rip+0x1463936]        # 3b192e8 <GameCore::AI::BehaviorTree::NT_OPERATION_SIEGE_CITY-0xe85d4>
    0x26b59b2: mov    esi,DWORD PTR [rax]
    0x26b59b4: mov    rdi,rbx
    0x26b59b7: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b59bc: mov    rcx,QWORD PTR [rip+0x145dea5]        # 3b13868 <GameCore::AI::BehaviorTree::OperationSiegeCityNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x141c1e8>
    0x26b59c3: mov    QWORD PTR [rax],rcx
    0x26b59c6: mov    rax,QWORD PTR [rip+0x145d29b]        # 3b12c68 <GameCore::AI::BehaviorTree::NT_OPERATION_MOVE_ATTACK-0xeec00>
    0x26b59cd: mov    esi,DWORD PTR [rax]
    0x26b59cf: mov    rdi,rbx
    0x26b59d2: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b59d7: mov    rcx,QWORD PTR [rip+0x1465efa]        # 3b1b8d8 <GameCore::AI::BehaviorTree::OperationAttackUnits::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x142a5e8>
    0x26b59de: mov    QWORD PTR [rax],rcx
    0x26b59e1: mov    rax,QWORD PTR [rip+0x1467a80]        # 3b1d468 <GameCore::AI::BehaviorTree::NT_HAS_GREAT_PERSON-0xe4478>
    0x26b59e8: mov    esi,DWORD PTR [rax]
    0x26b59ea: mov    rdi,rbx
    0x26b59ed: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b59f2: mov    rcx,QWORD PTR [rip+0x1464e17]        # 3b1a810 <GameCore::AI::BehaviorTree::HasGreatPersonNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x1443a30>
    0x26b59f9: mov    QWORD PTR [rax],rcx
    0x26b59fc: mov    rax,QWORD PTR [rip+0x145c065]        # 3b11a68 <GameCore::AI::BehaviorTree::NT_HAS_INQUISITION-0xefeb4>
    0x26b5a03: mov    esi,DWORD PTR [rax]
    0x26b5a05: mov    rdi,rbx
    0x26b5a08: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5a0d: mov    rcx,QWORD PTR [rip+0x1456eec]        # 3b0c900 <GameCore::AI::BehaviorTree::HasInquisitionNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x1436000>
    0x26b5a14: mov    QWORD PTR [rax],rcx
    0x26b5a17: mov    rax,QWORD PTR [rip+0x1464212]        # 3b19c30 <GameCore::AI::BehaviorTree::NT_LAUNCH_INQUISITION-0xe7cf0>
    0x26b5a1e: mov    esi,DWORD PTR [rax]
    0x26b5a20: mov    rdi,rbx
    0x26b5a23: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5a28: mov    rcx,QWORD PTR [rip+0x1457d71]        # 3b0d7a0 <GameCore::AI::BehaviorTree::LaunchInquisitionNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x1436b50>
    0x26b5a2f: mov    QWORD PTR [rax],rcx
    0x26b5a32: mov    rax,QWORD PTR [rip+0x145fe17]        # 3b15850 <GameCore::AI::BehaviorTree::NT_MAKE_FORMATION-0xec058>
    0x26b5a39: mov    esi,DWORD PTR [rax]
    0x26b5a3b: mov    rdi,rbx
    0x26b5a3e: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5a43: mov    rcx,QWORD PTR [rip+0x14650c6]        # 3b1ab10 <GameCore::AI::BehaviorTree::MakeFormationNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x1440d10>
    0x26b5a4a: mov    QWORD PTR [rax],rcx
    0x26b5a4d: mov    rax,QWORD PTR [rip+0x14634dc]        # 3b18f30 <GameCore::AI::BehaviorTree::NT_MOVEUNIT-0xe8924>
    0x26b5a54: mov    esi,DWORD PTR [rax]
    0x26b5a56: mov    rdi,rbx
    0x26b5a59: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5a5e: mov    rcx,QWORD PTR [rip+0x1454553]        # 3b09fb8 <GameCore::AI::BehaviorTree::MoveUnitNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x14317a8>
    0x26b5a65: mov    QWORD PTR [rax],rcx
    0x26b5a68: mov    rax,QWORD PTR [rip+0x146a029]        # 3b1fa98 <GameCore::AI::BehaviorTree::NT_PROTECT_UNIT-0xe1e14>
    0x26b5a6f: mov    esi,DWORD PTR [rax]
    0x26b5a71: mov    rdi,rbx
    0x26b5a74: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5a79: mov    rcx,QWORD PTR [rip+0x1468e70]        # 3b1e8f0 <GameCore::AI::BehaviorTree::ProtectUnitNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x1445a10>
    0x26b5a80: mov    QWORD PTR [rax],rcx
    0x26b5a83: mov    rax,QWORD PTR [rip+0x146a1f6]        # 3b1fc80 <GameCore::AI::BehaviorTree::NT_RESERVE_PLOT-0xe1c34>
    0x26b5a8a: mov    esi,DWORD PTR [rax]
    0x26b5a8c: mov    rdi,rbx
    0x26b5a8f: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5a94: mov    rcx,QWORD PTR [rip+0x1450ced]        # 3b06788 <GameCore::AI::BehaviorTree::ReservePlotNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x1426768>
    0x26b5a9b: mov    QWORD PTR [rax],rcx
    0x26b5a9e: mov    rax,QWORD PTR [rip+0x1454f53]        # 3b0a9f8 <GameCore::AI::BehaviorTree::NT_RUNTREE-0xf6e40>
    0x26b5aa5: mov    esi,DWORD PTR [rax]
    0x26b5aa7: mov    rdi,rbx
    0x26b5aaa: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5aaf: mov    rcx,QWORD PTR [rip+0x146abca]        # 3b20680 <GameCore::AI::BehaviorTree::RunBehaviorTreeNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x1445280>
    0x26b5ab6: mov    QWORD PTR [rax],rcx
    0x26b5ab9: mov    rax,QWORD PTR [rip+0x1453a10]        # 3b094d0 <GameCore::AI::BehaviorTree::NT_SETTLE_ACTION-0xf83a8>
    0x26b5ac0: mov    esi,DWORD PTR [rax]
    0x26b5ac2: mov    rdi,rbx
    0x26b5ac5: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5aca: mov    rcx,QWORD PTR [rip+0x14641d7]        # 3b19ca8 <GameCore::AI::BehaviorTree::SettleActionNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x14406d8>
    0x26b5ad1: mov    QWORD PTR [rax],rcx
    0x26b5ad4: mov    rax,QWORD PTR [rip+0x145c90d]        # 3b123e8 <GameCore::AI::BehaviorTree::NT_SPY_CHOOSE_MISSION-0xef518>
    0x26b5adb: mov    esi,DWORD PTR [rax]
    0x26b5add: mov    rdi,rbx
    0x26b5ae0: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5ae5: mov    rcx,QWORD PTR [rip+0x145cbbc]        # 3b126a8 <GameCore::AI::BehaviorTree::SpyChooseMissionNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x140de28>
    0x26b5aec: mov    QWORD PTR [rax],rcx
    0x26b5aef: mov    rax,QWORD PTR [rip+0x14613da]        # 3b16ed0 <GameCore::AI::BehaviorTree::NT_SPY_DO_OPERATION-0xeaa34>
    0x26b5af6: mov    esi,DWORD PTR [rax]
    0x26b5af8: mov    rdi,rbx
    0x26b5afb: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5b00: mov    rcx,QWORD PTR [rip+0x145ce31]        # 3b12938 <GameCore::AI::BehaviorTree::SpyDoOperationNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x140e6f8>
    0x26b5b07: mov    QWORD PTR [rax],rcx
    0x26b5b0a: mov    rax,QWORD PTR [rip+0x1454ed7]        # 3b0a9e8 <GameCore::AI::BehaviorTree::NT_SPY_MOVE_TO_CITY-0xf6f20>
    0x26b5b11: mov    esi,DWORD PTR [rax]
    0x26b5b13: mov    rdi,rbx
    0x26b5b16: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5b1b: mov    rcx,QWORD PTR [rip+0x1469b06]        # 3b1f628 <GameCore::AI::BehaviorTree::SpyMoveToCityNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x141bdc8>
    0x26b5b22: mov    QWORD PTR [rax],rcx
    0x26b5b25: mov    esi,DWORD PTR [r14]
    0x26b5b28: mov    rdi,rbx
    0x26b5b2b: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5b30: mov    rcx,QWORD PTR [rip+0x1459751]        # 3b0f288 <GameCore::AI::BehaviorTree::DifficultyDecorator::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x1434db8>
    0x26b5b37: mov    QWORD PTR [rax],rcx
    0x26b5b3a: mov    esi,DWORD PTR [r15]
    0x26b5b3d: mov    rdi,rbx
    0x26b5b40: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5b45: mov    rcx,QWORD PTR [rip+0x145ad34]        # 3b10880 <GameCore::AI::BehaviorTree::IntervalDecorator::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x14360c0>
    0x26b5b4c: mov    QWORD PTR [rax],rcx
    0x26b5b4f: mov    rax,QWORD PTR [rip+0x146602a]        # 3b1bb80 <GameCore::AI::BehaviorTree::NT_PLAYER_ABILITY_DECORATOR-0xe5d98>
    0x26b5b56: mov    esi,DWORD PTR [rax]
    0x26b5b58: mov    rdi,rbx
    0x26b5b5b: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5b60: mov    rcx,QWORD PTR [rip+0x14538c1]        # 3b09428 <GameCore::AI::BehaviorTree::HasPlayerAbilityDecorator::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x142ede8>
    0x26b5b67: mov    QWORD PTR [rax],rcx
    0x26b5b6a: mov    rax,QWORD PTR [rip+0x145457f]        # 3b0a0f0 <GameCore::AI::BehaviorTree::NT_TURNLIMIT_DECORATOR-0xf77a0>
    0x26b5b71: mov    esi,DWORD PTR [rax]
    0x26b5b73: mov    rdi,rbx
    0x26b5b76: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5b7b: mov    rcx,QWORD PTR [rip+0x145443e]        # 3b09fc0 <GameCore::AI::BehaviorTree::TurnLimitDecorator::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x142f6a0>
    0x26b5b82: mov    QWORD PTR [rax],rcx
    0x26b5b85: mov    esi,DWORD PTR [rbp+0x0]
    0x26b5b88: mov    rdi,rbx
    0x26b5b8b: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5b90: mov    rcx,QWORD PTR [rip+0x145b691]        # 3b11228 <GameCore::AI::BehaviorTree::ContractManagerDecorator::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x1436238>
    0x26b5b97: mov    QWORD PTR [rax],rcx
    0x26b5b9a: mov    rax,QWORD PTR [rip+0x1466cf7]        # 3b1c898 <GameCore::AI::BehaviorTree::NT_PURCHASE_PLOT-0xe4fc8>
    0x26b5ba1: mov    esi,DWORD PTR [rax]
    0x26b5ba3: mov    rdi,rbx
    0x26b5ba6: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5bab: mov    rcx,QWORD PTR [rip+0x14524ae]        # 3b08060 <GameCore::AI::BehaviorTree::PurchasePlotNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x1428640>
    0x26b5bb2: mov    QWORD PTR [rax],rcx
    0x26b5bb5: mov    rax,QWORD PTR [rip+0x145956c]        # 3b0f128 <GameCore::AI::BehaviorTree::NT_UPGRADE_UNITS-0xf27b4>
    0x26b5bbc: mov    esi,DWORD PTR [rax]
    0x26b5bbe: mov    rdi,rbx
    0x26b5bc1: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5bc6: mov    rcx,QWORD PTR [rip+0x1461dfb]        # 3b179c8 <GameCore::AI::BehaviorTree::UpgradeUnitsNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x143e0a8>
    0x26b5bcd: mov    QWORD PTR [rax],rcx
    0x26b5bd0: mov    rax,QWORD PTR [rip+0x145b869]        # 3b11440 <GameCore::AI::BehaviorTree::NT_USE_GREAT_PERSON-0xf04a4>
    0x26b5bd7: mov    esi,DWORD PTR [rax]
    0x26b5bd9: mov    rdi,rbx
    0x26b5bdc: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5be1: mov    rcx,QWORD PTR [rip+0x145c780]        # 3b12368 <GameCore::AI::BehaviorTree::UseGreatPersonNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x143b338>
    0x26b5be8: mov    QWORD PTR [rax],rcx
    0x26b5beb: mov    rax,QWORD PTR [rip+0x1459816]        # 3b0f408 <GameCore::AI::BehaviorTree::NT_WILL_USE_NUKES-0xf251c>
    0x26b5bf2: mov    esi,DWORD PTR [rax]
    0x26b5bf4: mov    rdi,rbx
    0x26b5bf7: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b5bfc: mov    rcx,QWORD PTR [rip+0x145e82d]        # 3b14430 <GameCore::AI::BehaviorTree::WillUseNukesNode::Log(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&)+0x1423920>
    0x26b5c03: mov    QWORD PTR [rax],rcx
    0x26b5c06: add    rsp,0x8
    0x26b5c0a: pop    rbx
    0x26b5c0b: pop    r12
    0x26b5c0d: pop    r13
    0x26b5c0f: pop    r14
    0x26b5c11: pop    r15
    0x26b5c13: pop    rbp
    0x26b5c14: ret
    */
    throw "TODO: reconstruct 0x26b4600";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BehaviorTreeControlCallbacks
// XP2 pending 0x26b3d20
GameCore::AI::BehaviorTree::BehaviorTreeControlCallbacks::BehaviorTreeControlCallbacks(GameCore::AI::BehaviorTree::BehaviorTree * tree) {
    /* XP2 assembly
    0x26b3d20: push   r14
    0x26b3d22: push   rbx
    0x26b3d23: push   rax
    0x26b3d24: mov    r14,rsi
    0x26b3d27: mov    rbx,rdi
    0x26b3d2a: call   1e42e50 <GameCore::AI::Control::Callbacks::Callbacks()@plt>
    0x26b3d2f: mov    rax,QWORD PTR [rip+0x1455972]        # 3b096a8 <vtable for GameCore::AI::BehaviorTree::BehaviorTreeControlCallbacks+0x562f8>
    0x26b3d36: add    rax,0x10
    0x26b3d3a: mov    QWORD PTR [rbx],rax
    0x26b3d3d: mov    QWORD PTR [rbx+0x8],r14
    0x26b3d41: add    rsp,0x8
    0x26b3d45: pop    rbx
    0x26b3d46: pop    r14
    0x26b3d48: ret
    */
    throw "TODO: reconstruct 0x26b3d20";
}
// XP2 pending 0x26b3d50
const String::Basic & GameCore::AI::BehaviorTree::BehaviorTreeControlCallbacks::GetName() const {
    /* XP2 assembly
    0x26b3d50: push   rax
    0x26b3d51: mov    rdi,QWORD PTR [rdi+0x8]
    0x26b3d55: call   1e57830 <GameCore::AI::BehaviorTree::BehaviorTree::GetTreeName() const@plt>
    0x26b3d5a: pop    rcx
    0x26b3d5b: ret
    */
    throw "TODO: reconstruct 0x26b3d50";
}
#endif // XP2 scaffold
