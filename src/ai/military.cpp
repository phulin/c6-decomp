
#if 0 // XP2 scaffold
// GameCore::AI::Military
// XP2 pending 0x2146900
GameCore::AI::Military::Military() {
    /* XP2 assembly
    0x2146900: push   rbp
    0x2146901: push   r15
    0x2146903: push   r14
    0x2146905: push   r13
    0x2146907: push   r12
    0x2146909: push   rbx
    0x214690a: sub    rsp,0x128
    0x2146911: mov    rbx,rdi
    0x2146914: lea    rsi,[rip+0xce4901]        # 2e2b21c <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x5c>
    0x214691b: lea    rdi,[rsp+0x18]
    0x2146920: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2146925: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x214692a: lea    rdx,[rsp+0x18]
    0x214692f: mov    rdi,rbx
    0x2146932: mov    rsi,rbx
    0x2146935: mov    rcx,rax
    0x2146938: call   1efef80 <FAutoArchiveClassContainer<GameCore::AI::Military>::FAutoArchiveClassContainer(GameCore::AI::Military&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x214693d: lea    rdi,[rsp+0x18]
    0x2146942: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2146947: mov    QWORD PTR [rbx+0x98],0x0
    0x2146952: lea    rsi,[rip+0xcb5f63]        # 2dfc8bc <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0xec>
    0x2146959: lea    rdi,[rsp+0x18]
    0x214695e: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2146963: lea    r14,[rbx+0xa0]
    0x214696a: mov    DWORD PTR [rsp+0x10],0x2
    0x2146972: lea    rsi,[rsp+0x18]
    0x2146977: lea    rcx,[rsp+0x10]
    0x214697c: xor    r8d,r8d
    0x214697f: mov    rdi,r14
    0x2146982: mov    rdx,rbx
    0x2146985: call   1f56eb0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Military>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::AI::Control::ControlPriority&&, bool)@plt>
    0x214698a: lea    rdi,[rsp+0x18]
    0x214698f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2146994: lea    rbp,[rbx+0xb8]
    0x214699b: mov    rdi,rbp
    0x214699e: mov    QWORD PTR [rsp+0x120],r14
    0x21469a6: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x21469ab: lea    r15,[rbx+0xc8]
    0x21469b2: mov    rdi,r15
    0x21469b5: mov    QWORD PTR [rsp+0x118],rbp
    0x21469bd: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x21469c2: lea    r12,[rbx+0xd8]
    0x21469c9: mov    rdi,r12
    0x21469cc: mov    QWORD PTR [rsp+0x110],r15
    0x21469d4: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x21469d9: lea    r13,[rbx+0xe8]
    0x21469e0: mov    rdi,r13
    0x21469e3: mov    QWORD PTR [rsp+0x108],r12
    0x21469eb: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x21469f0: lea    rdi,[rbx+0xf8]
    0x21469f7: mov    QWORD PTR [rsp+0xf8],rdi
    0x21469ff: mov    QWORD PTR [rsp+0x100],r13
    0x2146a07: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2146a0c: lea    rdi,[rbx+0x108]
    0x2146a13: mov    QWORD PTR [rsp+0xf0],rdi
    0x2146a1b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2146a20: lea    rdi,[rbx+0x118]
    0x2146a27: mov    QWORD PTR [rsp+0xe8],rdi
    0x2146a2f: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2146a34: mov    BYTE PTR [rbx+0x128],0x0
    0x2146a3b: lea    rdi,[rbx+0x130]
    0x2146a42: mov    QWORD PTR [rsp+0xe0],rdi
    0x2146a4a: call   1f157b0 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2146a4f: lea    rsi,[rip+0xce47d3]        # 2e2b229 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x69>
    0x2146a56: lea    rdi,[rsp+0x18]
    0x2146a5b: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2146a60: lea    rdi,[rbx+0x148]
    0x2146a67: lea    rsi,[rsp+0x18]
    0x2146a6c: mov    QWORD PTR [rsp+0xd8],rdi
    0x2146a74: mov    rdx,rbx
    0x2146a77: call   1e028e0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2146a7c: lea    rdi,[rsp+0x18]
    0x2146a81: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2146a86: lea    rsi,[rip+0xce47b4]        # 2e2b241 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x81>
    0x2146a8d: lea    rdi,[rsp+0x18]
    0x2146a92: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2146a97: lea    rdi,[rbx+0x170]
    0x2146a9e: lea    rsi,[rsp+0x18]
    0x2146aa3: mov    QWORD PTR [rsp+0xd0],rdi
    0x2146aab: mov    rdx,rbx
    0x2146aae: call   1e028e0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2146ab3: lea    rdi,[rsp+0x18]
    0x2146ab8: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2146abd: lea    rsi,[rip+0xce4794]        # 2e2b258 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x98>
    0x2146ac4: lea    rdi,[rsp+0x18]
    0x2146ac9: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2146ace: lea    rdi,[rbx+0x198]
    0x2146ad5: lea    rsi,[rsp+0x18]
    0x2146ada: mov    QWORD PTR [rsp+0xc8],rdi
    0x2146ae2: mov    rdx,rbx
    0x2146ae5: call   1e028e0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2146aea: lea    rdi,[rsp+0x18]
    0x2146aef: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2146af4: lea    rdi,[rbx+0x1c0]
    0x2146afb: mov    QWORD PTR [rsp+0xc0],rdi
    0x2146b03: call   1f086d0 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::RecycledIDContainer()@plt>
    0x2146b08: lea    rdi,[rbx+0x208]
    0x2146b0f: mov    QWORD PTR [rsp+0xb8],rdi
    0x2146b17: call   1f44be0 <Types::Vector<GameCore::AI::Operation::OperationEvaluator, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2146b1c: lea    rsi,[rip+0xce474d]        # 2e2b270 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0xb0>
    0x2146b23: lea    rdi,[rsp+0x18]
    0x2146b28: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2146b2d: lea    rdi,[rbx+0x220]
    0x2146b34: mov    DWORD PTR [rsp+0x10],0x0
    0x2146b3c: lea    rsi,[rsp+0x18]
    0x2146b41: lea    rcx,[rsp+0x10]
    0x2146b46: xor    r8d,r8d
    0x2146b49: mov    QWORD PTR [rsp+0xb0],rdi
    0x2146b51: mov    rdx,rbx
    0x2146b54: call   1f65800 <FAutoVariable<int, GameCore::AI::Military>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2146b59: lea    rdi,[rsp+0x18]
    0x2146b5e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2146b63: lea    rsi,[rip+0xce471f]        # 2e2b289 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0xc9>
    0x2146b6a: lea    rdi,[rsp+0x18]
    0x2146b6f: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2146b74: lea    rdi,[rbx+0x238]
    0x2146b7b: mov    DWORD PTR [rsp+0x10],0x0
    0x2146b83: lea    rsi,[rsp+0x18]
    0x2146b88: lea    rcx,[rsp+0x10]
    0x2146b8d: xor    r8d,r8d
    0x2146b90: mov    QWORD PTR [rsp+0xa8],rdi
    0x2146b98: mov    rdx,rbx
    0x2146b9b: call   1f65800 <FAutoVariable<int, GameCore::AI::Military>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2146ba0: lea    rdi,[rsp+0x18]
    0x2146ba5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2146baa: lea    rsi,[rip+0xce46f0]        # 2e2b2a1 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0xe1>
    0x2146bb1: lea    rdi,[rsp+0x18]
    0x2146bb6: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2146bbb: lea    rdi,[rbx+0x250]
    0x2146bc2: mov    DWORD PTR [rsp+0x10],0x0
    0x2146bca: lea    rsi,[rsp+0x18]
    0x2146bcf: lea    rcx,[rsp+0x10]
    0x2146bd4: xor    r8d,r8d
    0x2146bd7: mov    QWORD PTR [rsp+0xa0],rdi
    0x2146bdf: mov    rdx,rbx
    0x2146be2: call   1f65800 <FAutoVariable<int, GameCore::AI::Military>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2146be7: lea    rdi,[rsp+0x18]
    0x2146bec: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2146bf1: lea    rsi,[rip+0xce46c1]        # 2e2b2b9 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0xf9>
    0x2146bf8: lea    rdi,[rsp+0x18]
    0x2146bfd: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2146c02: lea    rdi,[rbx+0x268]
    0x2146c09: mov    BYTE PTR [rsp+0x10],0x0
    0x2146c0e: lea    rsi,[rsp+0x18]
    0x2146c13: lea    rcx,[rsp+0x10]
    0x2146c18: xor    r8d,r8d
    0x2146c1b: mov    QWORD PTR [rsp+0x98],rdi
    0x2146c23: mov    rdx,rbx
    0x2146c26: call   1ed8670 <FAutoVariable<bool, GameCore::AI::Military>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x2146c2b: lea    rdi,[rsp+0x18]
    0x2146c30: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2146c35: lea    rsi,[rip+0xce468c]        # 2e2b2c8 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x108>
    0x2146c3c: lea    rdi,[rsp+0x18]
    0x2146c41: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2146c46: lea    rdi,[rbx+0x280]
    0x2146c4d: lea    rsi,[rsp+0x18]
    0x2146c52: mov    QWORD PTR [rsp+0x90],rdi
    0x2146c5a: mov    rdx,rbx
    0x2146c5d: call   1e028e0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2146c62: lea    rdi,[rsp+0x18]
    0x2146c67: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2146c6c: lea    rsi,[rip+0xce4668]        # 2e2b2db <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x11b>
    0x2146c73: lea    rdi,[rsp+0x18]
    0x2146c78: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2146c7d: lea    rdi,[rbx+0x2a8]
    0x2146c84: lea    rsi,[rsp+0x18]
    0x2146c89: mov    QWORD PTR [rsp+0x88],rdi
    0x2146c91: mov    rdx,rbx
    0x2146c94: call   1f1b8c0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >, GameCore::AI::Military>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2146c99: lea    rdi,[rsp+0x18]
    0x2146c9e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2146ca3: lea    rsi,[rip+0xce464c]        # 2e2b2f6 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x136>
    0x2146caa: lea    rdi,[rsp+0x18]
    0x2146caf: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2146cb4: lea    rdi,[rbx+0x3e0]
    0x2146cbb: lea    rsi,[rsp+0x18]
    0x2146cc0: mov    QWORD PTR [rsp+0x80],rdi
    0x2146cc8: mov    rdx,rbx
    0x2146ccb: call   1ebd2d0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2146cd0: lea    rdi,[rsp+0x18]
    0x2146cd5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2146cda: lea    rsi,[rip+0xce462e]        # 2e2b30f <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x14f>
    0x2146ce1: lea    rdi,[rsp+0x18]
    0x2146ce6: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2146ceb: lea    rdi,[rbx+0x408]
    0x2146cf2: lea    rsi,[rsp+0x18]
    0x2146cf7: mov    QWORD PTR [rsp+0x78],rdi
    0x2146cfc: mov    rdx,rbx
    0x2146cff: call   1ebd2d0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2146d04: lea    rdi,[rsp+0x18]
    0x2146d09: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2146d0e: lea    rsi,[rip+0xcbad2b]        # 2e01a40 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x210>
    0x2146d15: lea    rdi,[rsp+0x18]
    0x2146d1a: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2146d1f: lea    rdi,[rbx+0x430]
    0x2146d26: lea    rsi,[rsp+0x18]
    0x2146d2b: mov    QWORD PTR [rsp+0x70],rdi
    0x2146d30: mov    rdx,rbx
    0x2146d33: call   1ebd2d0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2146d38: lea    rdi,[rsp+0x18]
    0x2146d3d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2146d42: lea    rsi,[rip+0xce45e0]        # 2e2b329 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x169>
    0x2146d49: lea    rdi,[rsp+0x18]
    0x2146d4e: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2146d53: lea    rdi,[rbx+0x458]
    0x2146d5a: lea    rsi,[rsp+0x18]
    0x2146d5f: mov    QWORD PTR [rsp+0x68],rdi
    0x2146d64: mov    rdx,rbx
    0x2146d67: call   1f29ea0 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void>, GameCore::AI::Military>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2146d6c: lea    rdi,[rsp+0x18]
    0x2146d71: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2146d76: lea    rsi,[rip+0xce45c2]        # 2e2b33f <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x17f>
    0x2146d7d: lea    rdi,[rsp+0x18]
    0x2146d82: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2146d87: lea    rdi,[rsp+0x10]
    0x2146d8c: xor    esi,esi
    0x2146d8e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2146d93: lea    rdi,[rbx+0x488]
    0x2146d9a: lea    rsi,[rsp+0x18]
    0x2146d9f: lea    rcx,[rsp+0x10]
    0x2146da4: xor    r8d,r8d
    0x2146da7: mov    QWORD PTR [rsp+0x60],rdi
    0x2146dac: mov    rdx,rbx
    0x2146daf: call   1fb7990 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Military>::FAutoVariable(AutoVariableString const&, FAutoArchive&, FixedPointT<8u>&&, bool)@plt>
    0x2146db4: lea    rdi,[rsp+0x18]
    0x2146db9: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2146dbe: lea    rsi,[rip+0xce4592]        # 2e2b357 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x197>
    0x2146dc5: lea    rdi,[rsp+0x18]
    0x2146dca: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2146dcf: lea    rdi,[rbx+0x4a0]
    0x2146dd6: mov    DWORD PTR [rsp+0x10],0x0
    0x2146dde: lea    rsi,[rsp+0x18]
    0x2146de3: lea    rcx,[rsp+0x10]
    0x2146de8: xor    r8d,r8d
    0x2146deb: mov    QWORD PTR [rsp+0x58],rdi
    0x2146df0: mov    rdx,rbx
    0x2146df3: call   1f65800 <FAutoVariable<int, GameCore::AI::Military>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2146df8: lea    rdi,[rsp+0x18]
    0x2146dfd: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2146e02: lea    rsi,[rip+0xce4564]        # 2e2b36d <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x1ad>
    0x2146e09: lea    rdi,[rsp+0x18]
    0x2146e0e: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2146e13: lea    rdi,[rbx+0x4b8]
    0x2146e1a: mov    DWORD PTR [rsp+0x10],0x1
    0x2146e22: lea    rsi,[rsp+0x18]
    0x2146e27: lea    rcx,[rsp+0x10]
    0x2146e2c: xor    r8d,r8d
    0x2146e2f: mov    QWORD PTR [rsp+0x50],rdi
    0x2146e34: mov    rdx,rbx
    0x2146e37: call   1f65800 <FAutoVariable<int, GameCore::AI::Military>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2146e3c: lea    rdi,[rsp+0x18]
    0x2146e41: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2146e46: lea    rsi,[rip+0xce453b]        # 2e2b388 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x1c8>
    0x2146e4d: lea    rdi,[rsp+0x18]
    0x2146e52: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2146e57: lea    rdi,[rbx+0x4d0]
    0x2146e5e: mov    DWORD PTR [rsp+0x10],0x0
    0x2146e66: lea    rsi,[rsp+0x18]
    0x2146e6b: lea    rcx,[rsp+0x10]
    0x2146e70: xor    r8d,r8d
    0x2146e73: mov    QWORD PTR [rsp+0x48],rdi
    0x2146e78: mov    rdx,rbx
    0x2146e7b: call   1f65800 <FAutoVariable<int, GameCore::AI::Military>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2146e80: lea    rdi,[rsp+0x18]
    0x2146e85: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2146e8a: lea    rsi,[rip+0xce450a]        # 2e2b39b <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x1db>
    0x2146e91: lea    rdi,[rsp+0x18]
    0x2146e96: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2146e9b: lea    rdi,[rbx+0x4e8]
    0x2146ea2: mov    DWORD PTR [rsp+0x10],0x0
    0x2146eaa: lea    rsi,[rsp+0x18]
    0x2146eaf: lea    rcx,[rsp+0x10]
    0x2146eb4: xor    r8d,r8d
    0x2146eb7: mov    QWORD PTR [rsp+0x40],rdi
    0x2146ebc: mov    rdx,rbx
    0x2146ebf: call   1f65800 <FAutoVariable<int, GameCore::AI::Military>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2146ec4: lea    rdi,[rsp+0x18]
    0x2146ec9: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2146ece: lea    rsi,[rip+0xce44de]        # 2e2b3b3 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x1f3>
    0x2146ed5: lea    rdi,[rsp+0x18]
    0x2146eda: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2146edf: lea    rdi,[rbx+0x500]
    0x2146ee6: lea    rsi,[rsp+0x18]
    0x2146eeb: mov    QWORD PTR [rsp+0x38],rdi
    0x2146ef0: mov    rdx,rbx
    0x2146ef3: call   1ebd2d0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2146ef8: lea    rdi,[rsp+0x18]
    0x2146efd: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2146f02: lea    rsi,[rip+0xce44bd]        # 2e2b3c6 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x206>
    0x2146f09: lea    rdi,[rsp+0x18]
    0x2146f0e: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2146f13: lea    r14,[rbx+0x528]
    0x2146f1a: lea    rsi,[rsp+0x18]
    0x2146f1f: mov    rdi,r14
    0x2146f22: mov    rdx,rbx
    0x2146f25: call   1ebd2d0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2146f2a: lea    rdi,[rsp+0x18]
    0x2146f2f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2146f34: lea    r15,[rbx+0x550]
    0x2146f3b: mov    rdi,r15
    0x2146f3e: call   1e09360 <Types::Vector<GameCore::AI::MilitaryDefense, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2146f43: lea    rsi,[rip+0xce4490]        # 2e2b3da <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x21a>
    0x2146f4a: lea    rdi,[rsp+0x18]
    0x2146f4f: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2146f54: lea    r12,[rbx+0x568]
    0x2146f5b: mov    BYTE PTR [rsp+0x10],0x1
    0x2146f60: lea    rsi,[rsp+0x18]
    0x2146f65: lea    rcx,[rsp+0x10]
    0x2146f6a: xor    r8d,r8d
    0x2146f6d: mov    rdi,r12
    0x2146f70: mov    rdx,rbx
    0x2146f73: call   1ed8670 <FAutoVariable<bool, GameCore::AI::Military>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x2146f78: lea    rdi,[rsp+0x18]
    0x2146f7d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2146f82: lea    rsi,[rip+0xce4469]        # 2e2b3f2 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x232>
    0x2146f89: lea    rdi,[rsp+0x18]
    0x2146f8e: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2146f93: lea    r13,[rbx+0x580]
    0x2146f9a: lea    rsi,[rsp+0x18]
    0x2146f9f: mov    rdi,r13
    0x2146fa2: mov    rdx,rbx
    0x2146fa5: call   1e826a0 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 1u, 0u> >, GameCore::AI::Military>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2146faa: lea    rdi,[rsp+0x18]
    0x2146faf: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2146fb4: lea    rsi,[rip+0xce444b]        # 2e2b406 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x246>
    0x2146fbb: lea    rdi,[rsp+0x18]
    0x2146fc0: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2146fc5: lea    rbp,[rbx+0x5f8]
    0x2146fcc: lea    rsi,[rsp+0x18]
    0x2146fd1: mov    rdi,rbp
    0x2146fd4: mov    rdx,rbx
    0x2146fd7: call   1e826a0 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 1u, 0u> >, GameCore::AI::Military>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2146fdc: lea    rdi,[rsp+0x18]
    0x2146fe1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2146fe6: lea    rsi,[rip+0xce4428]        # 2e2b415 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x255>
    0x2146fed: lea    rdi,[rsp+0x18]
    0x2146ff2: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2146ff7: lea    rdi,[rbx+0x670]
    0x2146ffe: mov    DWORD PTR [rsp+0x10],0xffffffff
    0x2147006: lea    rsi,[rsp+0x18]
    0x214700b: lea    rcx,[rsp+0x10]
    0x2147010: xor    r8d,r8d
    0x2147013: mov    rdx,rbx
    0x2147016: call   1f74310 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Military>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::TechTypes&&, bool)@plt>
    0x214701b: lea    rdi,[rsp+0x18]
    0x2147020: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2147025: add    rsp,0x128
    0x214702c: pop    rbx
    0x214702d: pop    r12
    0x214702f: pop    r13
    0x2147031: pop    r14
    0x2147033: pop    r15
    0x2147035: pop    rbp
    0x2147036: ret
    0x2147037: mov    QWORD PTR [rsp+0x8],rax
    0x214703c: lea    rdi,[rsp+0x18]
    0x2147041: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2147046: jmp    214704d
    0x2147048: mov    QWORD PTR [rsp+0x8],rax
    0x214704d: mov    rdi,rbp
    0x2147050: call   1e83a50 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 1u, 0u> >, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x2147055: jmp    214706d
    0x2147057: mov    QWORD PTR [rsp+0x8],rax
    0x214705c: lea    rdi,[rsp+0x18]
    0x2147061: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2147066: jmp    214706d
    0x2147068: mov    QWORD PTR [rsp+0x8],rax
    0x214706d: mov    rdi,r13
    0x2147070: call   1e83a50 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 1u, 0u> >, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x2147075: jmp    214708d
    0x2147077: mov    QWORD PTR [rsp+0x8],rax
    0x214707c: lea    rdi,[rsp+0x18]
    0x2147081: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2147086: jmp    214708d
    0x2147088: mov    QWORD PTR [rsp+0x8],rax
    0x214708d: mov    rdi,r12
    0x2147090: call   1eee5f0 <FAutoVariable<bool, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x2147095: mov    rdi,r15
    0x2147098: call   1e39990 <Types::Vector<GameCore::AI::MilitaryDefense, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x214709d: mov    rdi,r14
    0x21470a0: call   1faf690 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x21470a5: mov    rdi,QWORD PTR [rsp+0x38]
    0x21470aa: call   1faf690 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x21470af: mov    rdi,QWORD PTR [rsp+0x40]
    0x21470b4: call   1f1cb80 <FAutoVariable<int, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x21470b9: mov    rdi,QWORD PTR [rsp+0x48]
    0x21470be: call   1f1cb80 <FAutoVariable<int, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x21470c3: mov    rdi,QWORD PTR [rsp+0x50]
    0x21470c8: call   1f1cb80 <FAutoVariable<int, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x21470cd: mov    rdi,QWORD PTR [rsp+0x58]
    0x21470d2: call   1f1cb80 <FAutoVariable<int, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x21470d7: mov    rdi,QWORD PTR [rsp+0x60]
    0x21470dc: call   1ec9380 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x21470e1: mov    rdi,QWORD PTR [rsp+0x68]
    0x21470e6: call   1f47620 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void>, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x21470eb: mov    rdi,QWORD PTR [rsp+0x70]
    0x21470f0: call   1faf690 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x21470f5: mov    rdi,QWORD PTR [rsp+0x78]
    0x21470fa: call   1faf690 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x21470ff: mov    rdi,QWORD PTR [rsp+0x80]
    0x2147107: call   1faf690 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x214710c: mov    rdi,QWORD PTR [rsp+0x88]
    0x2147114: call   1e0e500 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x2147119: mov    rdi,QWORD PTR [rsp+0x90]
    0x2147121: call   1f4dcf0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x2147126: mov    rdi,QWORD PTR [rsp+0x98]
    0x214712e: call   1eee5f0 <FAutoVariable<bool, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x2147133: mov    rdi,QWORD PTR [rsp+0xa0]
    0x214713b: call   1f1cb80 <FAutoVariable<int, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x2147140: mov    rdi,QWORD PTR [rsp+0xa8]
    0x2147148: call   1f1cb80 <FAutoVariable<int, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x214714d: mov    rdi,QWORD PTR [rsp+0xb0]
    0x2147155: call   1f1cb80 <FAutoVariable<int, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x214715a: mov    rdi,QWORD PTR [rsp+0xb8]
    0x2147162: call   1e47b10 <Types::Vector<GameCore::AI::Operation::OperationEvaluator, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2147167: mov    rdi,QWORD PTR [rsp+0xc0]
    0x214716f: call   1e7deb0 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::~RecycledIDContainer()@plt>
    0x2147174: mov    rdi,QWORD PTR [rsp+0xc8]
    0x214717c: call   1f4dcf0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x2147181: mov    rdi,QWORD PTR [rsp+0xd0]
    0x2147189: call   1f4dcf0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x214718e: mov    rdi,QWORD PTR [rsp+0xd8]
    0x2147196: call   1f4dcf0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x214719b: mov    rdi,QWORD PTR [rsp+0xe0]
    0x21471a3: call   1ed7350 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21471a8: mov    rdi,QWORD PTR [rsp+0xe8]
    0x21471b0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21471b5: mov    rdi,QWORD PTR [rsp+0xf0]
    0x21471bd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21471c2: mov    rdi,QWORD PTR [rsp+0xf8]
    0x21471ca: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21471cf: mov    rdi,QWORD PTR [rsp+0x100]
    0x21471d7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21471dc: mov    rdi,QWORD PTR [rsp+0x108]
    0x21471e4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21471e9: mov    rdi,QWORD PTR [rsp+0x110]
    0x21471f1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21471f6: mov    rdi,QWORD PTR [rsp+0x118]
    0x21471fe: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2147203: mov    rdi,QWORD PTR [rsp+0x120]
    0x214720b: call   1e8c0f0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x2147210: mov    rdi,rbx
    0x2147213: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2147218: mov    rdi,QWORD PTR [rsp+0x8]
    0x214721d: call   1f76d40 <_Unwind_Resume@plt>
    0x2147222: mov    QWORD PTR [rsp+0x8],rax
    0x2147227: lea    rdi,[rsp+0x18]
    0x214722c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2147231: jmp    2147095
    0x2147236: mov    QWORD PTR [rsp+0x8],rax
    0x214723b: jmp    2147095
    0x2147240: mov    QWORD PTR [rsp+0x8],rax
    0x2147245: jmp    214709d
    0x214724a: mov    QWORD PTR [rsp+0x8],rax
    0x214724f: lea    rdi,[rsp+0x18]
    0x2147254: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2147259: jmp    21470a5
    0x214725e: mov    QWORD PTR [rsp+0x8],rax
    0x2147263: jmp    21470a5
    0x2147268: mov    QWORD PTR [rsp+0x8],rax
    0x214726d: lea    rdi,[rsp+0x18]
    0x2147272: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2147277: jmp    21470af
    0x214727c: mov    QWORD PTR [rsp+0x8],rax
    0x2147281: jmp    21470af
    0x2147286: mov    QWORD PTR [rsp+0x8],rax
    0x214728b: lea    rdi,[rsp+0x18]
    0x2147290: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2147295: jmp    21470b9
    0x214729a: mov    QWORD PTR [rsp+0x8],rax
    0x214729f: jmp    21470b9
    0x21472a4: mov    QWORD PTR [rsp+0x8],rax
    0x21472a9: lea    rdi,[rsp+0x18]
    0x21472ae: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21472b3: jmp    21470c3
    0x21472b8: mov    QWORD PTR [rsp+0x8],rax
    0x21472bd: jmp    21470c3
    0x21472c2: mov    QWORD PTR [rsp+0x8],rax
    0x21472c7: lea    rdi,[rsp+0x18]
    0x21472cc: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21472d1: jmp    21470cd
    0x21472d6: mov    QWORD PTR [rsp+0x8],rax
    0x21472db: jmp    21470cd
    0x21472e0: mov    QWORD PTR [rsp+0x8],rax
    0x21472e5: lea    rdi,[rsp+0x18]
    0x21472ea: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21472ef: jmp    21470d7
    0x21472f4: mov    QWORD PTR [rsp+0x8],rax
    0x21472f9: jmp    21470d7
    0x21472fe: mov    QWORD PTR [rsp+0x8],rax
    0x2147303: jmp    21470e1
    0x2147308: mov    QWORD PTR [rsp+0x8],rax
    0x214730d: lea    rdi,[rsp+0x18]
    0x2147312: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2147317: jmp    21470eb
    0x214731c: mov    QWORD PTR [rsp+0x8],rax
    0x2147321: jmp    21470eb
    0x2147326: mov    QWORD PTR [rsp+0x8],rax
    0x214732b: lea    rdi,[rsp+0x18]
    0x2147330: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2147335: jmp    21470f5
    0x214733a: mov    QWORD PTR [rsp+0x8],rax
    0x214733f: jmp    21470f5
    0x2147344: mov    QWORD PTR [rsp+0x8],rax
    0x2147349: lea    rdi,[rsp+0x18]
    0x214734e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2147353: jmp    21470ff
    0x2147358: mov    QWORD PTR [rsp+0x8],rax
    0x214735d: jmp    21470ff
    0x2147362: mov    QWORD PTR [rsp+0x8],rax
    0x2147367: lea    rdi,[rsp+0x18]
    0x214736c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2147371: jmp    214710c
    0x2147376: mov    QWORD PTR [rsp+0x8],rax
    0x214737b: jmp    214710c
    0x2147380: mov    QWORD PTR [rsp+0x8],rax
    0x2147385: lea    rdi,[rsp+0x18]
    0x214738a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x214738f: jmp    2147119
    0x2147394: mov    QWORD PTR [rsp+0x8],rax
    0x2147399: jmp    2147119
    0x214739e: mov    QWORD PTR [rsp+0x8],rax
    0x21473a3: lea    rdi,[rsp+0x18]
    0x21473a8: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21473ad: jmp    2147126
    0x21473b2: mov    QWORD PTR [rsp+0x8],rax
    0x21473b7: jmp    2147126
    0x21473bc: mov    QWORD PTR [rsp+0x8],rax
    0x21473c1: lea    rdi,[rsp+0x18]
    0x21473c6: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21473cb: jmp    2147133
    0x21473d0: mov    QWORD PTR [rsp+0x8],rax
    0x21473d5: jmp    2147133
    0x21473da: mov    QWORD PTR [rsp+0x8],rax
    0x21473df: lea    rdi,[rsp+0x18]
    0x21473e4: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21473e9: jmp    2147140
    0x21473ee: mov    QWORD PTR [rsp+0x8],rax
    0x21473f3: jmp    2147140
    0x21473f8: mov    QWORD PTR [rsp+0x8],rax
    0x21473fd: lea    rdi,[rsp+0x18]
    0x2147402: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2147407: jmp    214714d
    0x214740c: mov    QWORD PTR [rsp+0x8],rax
    0x2147411: jmp    214714d
    0x2147416: mov    QWORD PTR [rsp+0x8],rax
    0x214741b: lea    rdi,[rsp+0x18]
    0x2147420: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2147425: jmp    214715a
    0x214742a: mov    QWORD PTR [rsp+0x8],rax
    0x214742f: jmp    214715a
    0x2147434: mov    QWORD PTR [rsp+0x8],rax
    0x2147439: jmp    2147167
    0x214743e: mov    QWORD PTR [rsp+0x8],rax
    0x2147443: jmp    2147174
    0x2147448: mov    QWORD PTR [rsp+0x8],rax
    0x214744d: lea    rdi,[rsp+0x18]
    0x2147452: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2147457: jmp    2147181
    0x214745c: mov    QWORD PTR [rsp+0x8],rax
    0x2147461: jmp    2147181
    0x2147466: mov    QWORD PTR [rsp+0x8],rax
    0x214746b: lea    rdi,[rsp+0x18]
    0x2147470: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2147475: jmp    214718e
    0x214747a: mov    QWORD PTR [rsp+0x8],rax
    0x214747f: jmp    214718e
    0x2147484: mov    QWORD PTR [rsp+0x8],rax
    0x2147489: lea    rdi,[rsp+0x18]
    0x214748e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2147493: jmp    214719b
    0x2147498: mov    QWORD PTR [rsp+0x8],rax
    0x214749d: jmp    214719b
    0x21474a2: mov    QWORD PTR [rsp+0x8],rax
    0x21474a7: jmp    21471a8
    0x21474ac: mov    QWORD PTR [rsp+0x8],rax
    0x21474b1: jmp    21471b5
    0x21474b6: mov    QWORD PTR [rsp+0x8],rax
    0x21474bb: jmp    21471c2
    0x21474c0: mov    QWORD PTR [rsp+0x8],rax
    0x21474c5: jmp    21471cf
    0x21474ca: mov    QWORD PTR [rsp+0x8],rax
    0x21474cf: jmp    21471dc
    0x21474d4: mov    QWORD PTR [rsp+0x8],rax
    0x21474d9: jmp    21471e9
    0x21474de: mov    QWORD PTR [rsp+0x8],rax
    0x21474e3: jmp    21471f6
    0x21474e8: mov    QWORD PTR [rsp+0x8],rax
    0x21474ed: jmp    2147203
    0x21474f2: mov    QWORD PTR [rsp+0x8],rax
    0x21474f7: lea    rdi,[rsp+0x18]
    0x21474fc: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2147501: jmp    2147210
    0x2147506: mov    QWORD PTR [rsp+0x8],rax
    0x214750b: jmp    2147210
    0x2147510: mov    QWORD PTR [rsp+0x8],rax
    0x2147515: lea    rdi,[rsp+0x18]
    0x214751a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x214751f: jmp    21470e1
    0x2147524: mov    QWORD PTR [rsp+0x8],rax
    0x2147529: lea    rdi,[rsp+0x18]
    0x214752e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2147533: mov    rdi,QWORD PTR [rsp+0x8]
    0x2147538: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2146900";
}
// XP2 pending 0x2147540
GameCore::AI::Military::~Military() {
    /* XP2 assembly
    0x2147540: push   rbx
    0x2147541: mov    rbx,rdi
    0x2147544: lea    rdi,[rbx+0x670]
    0x214754b: call   1f25ca0 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x2147550: lea    rdi,[rbx+0x5f8]
    0x2147557: call   1e83a50 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 1u, 0u> >, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x214755c: lea    rdi,[rbx+0x580]
    0x2147563: call   1e83a50 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 1u, 0u> >, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x2147568: lea    rdi,[rbx+0x568]
    0x214756f: call   1eee5f0 <FAutoVariable<bool, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x2147574: lea    rdi,[rbx+0x550]
    0x214757b: call   1e39990 <Types::Vector<GameCore::AI::MilitaryDefense, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2147580: lea    rdi,[rbx+0x528]
    0x2147587: call   1faf690 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x214758c: lea    rdi,[rbx+0x500]
    0x2147593: call   1faf690 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x2147598: lea    rdi,[rbx+0x4e8]
    0x214759f: call   1f1cb80 <FAutoVariable<int, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x21475a4: lea    rdi,[rbx+0x4d0]
    0x21475ab: call   1f1cb80 <FAutoVariable<int, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x21475b0: lea    rdi,[rbx+0x4b8]
    0x21475b7: call   1f1cb80 <FAutoVariable<int, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x21475bc: lea    rdi,[rbx+0x4a0]
    0x21475c3: call   1f1cb80 <FAutoVariable<int, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x21475c8: lea    rdi,[rbx+0x488]
    0x21475cf: call   1ec9380 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x21475d4: lea    rdi,[rbx+0x458]
    0x21475db: call   1f47620 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void>, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x21475e0: lea    rdi,[rbx+0x430]
    0x21475e7: call   1faf690 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x21475ec: lea    rdi,[rbx+0x408]
    0x21475f3: call   1faf690 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x21475f8: lea    rdi,[rbx+0x3e0]
    0x21475ff: call   1faf690 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x2147604: lea    rdi,[rbx+0x2a8]
    0x214760b: call   1e0e500 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x2147610: lea    rdi,[rbx+0x280]
    0x2147617: call   1f4dcf0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x214761c: lea    rdi,[rbx+0x268]
    0x2147623: call   1eee5f0 <FAutoVariable<bool, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x2147628: lea    rdi,[rbx+0x250]
    0x214762f: call   1f1cb80 <FAutoVariable<int, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x2147634: lea    rdi,[rbx+0x238]
    0x214763b: call   1f1cb80 <FAutoVariable<int, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x2147640: lea    rdi,[rbx+0x220]
    0x2147647: call   1f1cb80 <FAutoVariable<int, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x214764c: lea    rdi,[rbx+0x208]
    0x2147653: call   1e47b10 <Types::Vector<GameCore::AI::Operation::OperationEvaluator, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2147658: lea    rdi,[rbx+0x1c0]
    0x214765f: call   1e7deb0 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::~RecycledIDContainer()@plt>
    0x2147664: lea    rdi,[rbx+0x198]
    0x214766b: call   1f4dcf0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x2147670: lea    rdi,[rbx+0x170]
    0x2147677: call   1f4dcf0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x214767c: lea    rdi,[rbx+0x148]
    0x2147683: call   1f4dcf0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x2147688: lea    rdi,[rbx+0x130]
    0x214768f: call   1ed7350 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2147694: lea    rdi,[rbx+0x118]
    0x214769b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21476a0: lea    rdi,[rbx+0x108]
    0x21476a7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21476ac: lea    rdi,[rbx+0xf8]
    0x21476b3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21476b8: lea    rdi,[rbx+0xe8]
    0x21476bf: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21476c4: lea    rdi,[rbx+0xd8]
    0x21476cb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21476d0: lea    rdi,[rbx+0xc8]
    0x21476d7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21476dc: lea    rdi,[rbx+0xb8]
    0x21476e3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21476e8: lea    rdi,[rbx+0xa0]
    0x21476ef: call   1e8c0f0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Military>::~FAutoVariable()@plt>
    0x21476f4: mov    rdi,rbx
    0x21476f7: pop    rbx
    0x21476f8: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    throw "TODO: reconstruct 0x2147540";
}
// XP2 pending 0x2147700
void GameCore::AI::Military::Initialize(GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x2147700: push   r14
    0x2147702: push   rbx
    0x2147703: push   rax
    0x2147704: mov    rbx,rdi
    0x2147707: mov    QWORD PTR [rbx+0x98],rsi
    0x214770e: call   1f34680 <GameCore::AI::Military::InitArchive()@plt>
    0x2147713: mov    rsi,QWORD PTR [rbx+0x98]
    0x214771a: mov    rdi,rbx
    0x214771d: call   1f714b0 <GameCore::AI::Military::InitializeLists(GameCore::Player::Instance const*)@plt>
    0x2147722: lea    rdi,[rbx+0x1c0]
    0x2147729: call   1ec5130 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::Clear()@plt>
    0x214772e: lea    rdi,[rbx+0x208]
    0x2147735: call   1e75c40 <Types::Vector<GameCore::AI::Operation::OperationEvaluator, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x214773a: lea    rdi,[rbx+0x2a8]
    0x2147741: call   1e78750 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x2147746: mov    DWORD PTR [rsp],0x0
    0x214774d: mov    rdx,rsp
    0x2147750: mov    esi,0x40
    0x2147755: mov    rdi,rax
    0x2147758: call   1ef3840 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x214775d: lea    rdi,[rbx+0x280]
    0x2147764: call   1e58f20 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x2147769: mov    rdi,rax
    0x214776c: call   1e730f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2147771: mov    DWORD PTR [rsp],0x0
    0x2147778: lea    rdi,[rbx+0x220]
    0x214777f: mov    rsi,rsp
    0x2147782: call   1f1e840 <FAutoVariable<int, GameCore::AI::Military>::operator=(int&&)@plt>
    0x2147787: mov    DWORD PTR [rsp],0x0
    0x214778e: lea    rdi,[rbx+0x238]
    0x2147795: mov    rsi,rsp
    0x2147798: call   1f1e840 <FAutoVariable<int, GameCore::AI::Military>::operator=(int&&)@plt>
    0x214779d: mov    DWORD PTR [rsp],0x0
    0x21477a4: lea    rdi,[rbx+0x250]
    0x21477ab: mov    rsi,rsp
    0x21477ae: call   1f1e840 <FAutoVariable<int, GameCore::AI::Military>::operator=(int&&)@plt>
    0x21477b3: mov    BYTE PTR [rsp],0x0
    0x21477b7: lea    rdi,[rbx+0x268]
    0x21477be: mov    rsi,rsp
    0x21477c1: call   1e48c50 <FAutoVariable<bool, GameCore::AI::Military>::operator=(bool&&)@plt>
    0x21477c6: mov    r14,rsp
    0x21477c9: xor    esi,esi
    0x21477cb: mov    rdi,r14
    0x21477ce: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21477d3: lea    rdi,[rbx+0x488]
    0x21477da: mov    rsi,r14
    0x21477dd: call   1eed9e0 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Military>::operator=(FixedPointT<8u>&&)@plt>
    0x21477e2: mov    DWORD PTR [rsp],0x0
    0x21477e9: lea    rdi,[rbx+0x4a0]
    0x21477f0: mov    rsi,rsp
    0x21477f3: call   1f1e840 <FAutoVariable<int, GameCore::AI::Military>::operator=(int&&)@plt>
    0x21477f8: mov    rdi,QWORD PTR [rbx+0x98]
    0x21477ff: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2147804: movzx  eax,al
    0x2147807: mov    DWORD PTR [rsp],eax
    0x214780a: lea    rdi,[rbx+0x4b8]
    0x2147811: mov    rsi,rsp
    0x2147814: call   1f1e840 <FAutoVariable<int, GameCore::AI::Military>::operator=(int&&)@plt>
    0x2147819: mov    DWORD PTR [rsp],0x0
    0x2147820: lea    rdi,[rbx+0x4d0]
    0x2147827: mov    rsi,rsp
    0x214782a: call   1f1e840 <FAutoVariable<int, GameCore::AI::Military>::operator=(int&&)@plt>
    0x214782f: mov    DWORD PTR [rsp],0x0
    0x2147836: lea    rdi,[rbx+0x4e8]
    0x214783d: mov    rsi,rsp
    0x2147840: call   1f1e840 <FAutoVariable<int, GameCore::AI::Military>::operator=(int&&)@plt>
    0x2147845: mov    BYTE PTR [rsp],0x1
    0x2147849: lea    rdi,[rbx+0x568]
    0x2147850: mov    rsi,rsp
    0x2147853: call   1e48c50 <FAutoVariable<bool, GameCore::AI::Military>::operator=(bool&&)@plt>
    0x2147858: mov    DWORD PTR [rsp],0xffffffff
    0x214785f: add    rbx,0x670
    0x2147866: mov    rsi,rsp
    0x2147869: mov    rdi,rbx
    0x214786c: call   1e64590 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Military>::operator=(GameCore::TechTypes&&)@plt>
    0x2147871: add    rsp,0x8
    0x2147875: pop    rbx
    0x2147876: pop    r14
    0x2147878: ret
    */
    throw "TODO: reconstruct 0x2147700";
}
// XP2 pending 0x214d2b0
void GameCore::AI::Military::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    /* XP2 assembly
    0x214d2b0: push   rbp
    0x214d2b1: push   r15
    0x214d2b3: push   r14
    0x214d2b5: push   r12
    0x214d2b7: push   rbx
    0x214d2b8: mov    r14d,esi
    0x214d2bb: mov    rbx,rdi
    0x214d2be: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x214d2c3: mov    rdi,rax
    0x214d2c6: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x214d2cb: mov    r15,rax
    0x214d2ce: mov    rdi,r15
    0x214d2d1: call   1e02760 <GameCore::AI::GlobalAi::GetOperationsHandler()@plt>
    0x214d2d6: mov    r12,rax
    0x214d2d9: lea    rdi,[rbx+0x148]
    0x214d2e0: call   1e58f20 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x214d2e5: mov    rbp,rax
    0x214d2e8: mov    rdi,QWORD PTR [rbx+0x98]
    0x214d2ef: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x214d2f4: mov    rdi,r12
    0x214d2f7: mov    rsi,rbp
    0x214d2fa: mov    edx,r14d
    0x214d2fd: mov    ecx,eax
    0x214d2ff: call   1ee0eb0 <GameCore::AI::Lists::Handler<int>::ExecuteAgendaQuery(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::AgendaTypes, GameCore::HandicapTypes)@plt>
    0x214d304: mov    rdi,r15
    0x214d307: call   1ee0ec0 <GameCore::AI::GlobalAi::GetPerWarOperationsHandler()@plt>
    0x214d30c: mov    r12,rax
    0x214d30f: lea    rdi,[rbx+0x170]
    0x214d316: call   1e58f20 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x214d31b: mov    rbp,rax
    0x214d31e: mov    rdi,QWORD PTR [rbx+0x98]
    0x214d325: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x214d32a: mov    rdi,r12
    0x214d32d: mov    rsi,rbp
    0x214d330: mov    edx,r14d
    0x214d333: mov    ecx,eax
    0x214d335: call   1ee0eb0 <GameCore::AI::Lists::Handler<int>::ExecuteAgendaQuery(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::AgendaTypes, GameCore::HandicapTypes)@plt>
    0x214d33a: mov    rdi,r15
    0x214d33d: call   1e6bbe0 <GameCore::AI::GlobalAi::GetUnitPreferenceHandler()@plt>
    0x214d342: mov    r12,rax
    0x214d345: lea    rdi,[rbx+0x3e0]
    0x214d34c: call   1f5a200 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x214d351: mov    rbp,rax
    0x214d354: mov    rdi,QWORD PTR [rbx+0x98]
    0x214d35b: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x214d360: mov    rdi,r12
    0x214d363: mov    rsi,rbp
    0x214d366: mov    edx,r14d
    0x214d369: mov    ecx,eax
    0x214d36b: call   1e259e0 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::ExecuteAgendaQuery(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::AgendaTypes, GameCore::HandicapTypes)@plt>
    0x214d370: mov    rdi,r15
    0x214d373: call   1f59070 <GameCore::AI::GlobalAi::GetScoutUseHandler()@plt>
    0x214d378: mov    r15,rax
    0x214d37b: lea    rdi,[rbx+0x458]
    0x214d382: call   1e21170 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void>, GameCore::AI::Military>::edit()@plt>
    0x214d387: mov    rdi,rax
    0x214d38a: call   1ec7540 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void>::edit()@plt>
    0x214d38f: mov    rbp,rax
    0x214d392: mov    rdi,QWORD PTR [rbx+0x98]
    0x214d399: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x214d39e: mov    rdi,r15
    0x214d3a1: mov    rsi,rbp
    0x214d3a4: mov    edx,r14d
    0x214d3a7: mov    ecx,eax
    0x214d3a9: call   1e259e0 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::ExecuteAgendaQuery(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::AgendaTypes, GameCore::HandicapTypes)@plt>
    0x214d3ae: cmp    r14d,0xffffffff
    0x214d3b2: je     214d3f6
    0x214d3b4: call   1ef1980 <GameCore::Definitions::GetAgendaDefinitions()@plt>
    0x214d3b9: mov    rdi,rax
    0x214d3bc: mov    esi,r14d
    0x214d3bf: call   1eeb8a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::At(unsigned int) const@plt>
    0x214d3c4: mov    rbp,rax
    0x214d3c7: mov    rdi,rbp
    0x214d3ca: call   1f2f490 <GameCore::Definition::Agenda::GetAgendaType() const@plt>
    0x214d3cf: mov    rdi,rbp
    0x214d3d2: call   1ec0790 <GameCore::Definition::Agenda::GetOperationList() const@plt>
    0x214d3d7: test   rax,rax
    0x214d3da: je     214d3f6
    0x214d3dc: add    rbx,0x130
    0x214d3e3: mov    rdi,rax
    0x214d3e6: mov    rsi,rbx
    0x214d3e9: pop    rbx
    0x214d3ea: pop    r12
    0x214d3ec: pop    r14
    0x214d3ee: pop    r15
    0x214d3f0: pop    rbp
    0x214d3f1: jmp    1e02f10 <GameCore::AI::Operation::Operation::ModifyDefinitionList(char const*, Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x214d3f6: pop    rbx
    0x214d3f7: pop    r12
    0x214d3f9: pop    r14
    0x214d3fb: pop    r15
    0x214d3fd: pop    rbp
    0x214d3fe: ret
    */
    throw "TODO: reconstruct 0x214d2b0";
}
// XP2 pending 0x2147880
void GameCore::AI::Military::Uninitialize() {
    /* XP2 assembly
    0x2147880: push   r15
    0x2147882: push   r14
    0x2147884: push   r12
    0x2147886: push   rbx
    0x2147887: sub    rsp,0x18
    0x214788b: mov    r15,rdi
    0x214788e: mov    esi,0xffffffff
    0x2147893: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x2147898: lea    r14,[r15+0x1c0]
    0x214789f: mov    rdi,r14
    0x21478a2: call   1f5ce80 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::begin()@plt>
    0x21478a7: mov    QWORD PTR [rsp+0x10],rax
    0x21478ac: mov    rdi,r14
    0x21478af: call   1e40930 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::end()@plt>
    0x21478b4: mov    QWORD PTR [rsp+0x8],rax
    0x21478b9: lea    rdi,[rsp+0x10]
    0x21478be: lea    rsi,[rsp+0x8]
    0x21478c3: call   1f19710 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator const&)@plt>
    0x21478c8: test   al,al
    0x21478ca: je     2147907
    0x21478cc: lea    rbx,[rsp+0x10]
    0x21478d1: lea    r12,[rsp+0x8]
    0x21478d6: cs nop WORD PTR [rax+rax*1+0x0]
    0x21478e0: mov    rdi,rbx
    0x21478e3: call   1f9c010 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator*()@plt>
    0x21478e8: mov    rdi,rax
    0x21478eb: call   1e22b60 <GameCore::AI::Operation::Operation::Uninitialize()@plt>
    0x21478f0: mov    rdi,rbx
    0x21478f3: call   1e7bbd0 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator++()@plt>
    0x21478f8: mov    rdi,rbx
    0x21478fb: mov    rsi,r12
    0x21478fe: call   1f19710 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator const&)@plt>
    0x2147903: test   al,al
    0x2147905: jne    21478e0
    0x2147907: mov    rdi,r14
    0x214790a: call   1ec5130 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::Clear()@plt>
    0x214790f: lea    rdi,[r15+0x208]
    0x2147916: call   1e75c40 <Types::Vector<GameCore::AI::Operation::OperationEvaluator, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x214791b: lea    rdi,[r15+0x148]
    0x2147922: call   1e58f20 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x2147927: mov    rdi,rax
    0x214792a: call   1e730f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x214792f: lea    rdi,[r15+0x170]
    0x2147936: call   1e58f20 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x214793b: mov    rdi,rax
    0x214793e: call   1e730f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2147943: lea    rdi,[r15+0x198]
    0x214794a: call   1e58f20 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x214794f: mov    rdi,rax
    0x2147952: call   1e730f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2147957: mov    rdi,QWORD PTR [r15+0x98]
    0x214795e: test   rdi,rdi
    0x2147961: je     2147a40
    0x2147967: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x214796c: lea    rdi,[rax+0x1f8]
    0x2147973: lea    rsi,[r15+0xb8]
    0x214797a: call   1e2fe60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x214797f: mov    rdi,QWORD PTR [r15+0x98]
    0x2147986: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x214798b: lea    rdi,[rax+0x1e0]
    0x2147992: lea    rsi,[r15+0xc8]
    0x2147999: call   1e51620 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x214799e: mov    rdi,QWORD PTR [r15+0x98]
    0x21479a5: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21479aa: lea    rdi,[rax+0x258]
    0x21479b1: lea    rsi,[r15+0xd8]
    0x21479b8: call   1f5abb0 <GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x21479bd: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21479c2: mov    rdi,rax
    0x21479c5: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x21479ca: lea    rdi,[rax+0x900]
    0x21479d1: lea    rsi,[r15+0xe8]
    0x21479d8: call   1f0cb50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x21479dd: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21479e2: mov    rdi,rax
    0x21479e5: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x21479ea: lea    rdi,[rax+0x2d0]
    0x21479f1: lea    rsi,[r15+0xf8]
    0x21479f8: call   1eaff50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x21479fd: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2147a02: mov    rdi,rax
    0x2147a05: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2147a0a: lea    rdi,[rax+0x1878]
    0x2147a11: lea    rsi,[r15+0x108]
    0x2147a18: call   1ee52a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x2147a1d: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2147a22: mov    rdi,rax
    0x2147a25: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2147a2a: lea    rdi,[rax+0x1890]
    0x2147a31: add    r15,0x118
    0x2147a38: mov    rsi,r15
    0x2147a3b: call   1ee52a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x2147a40: add    rsp,0x18
    0x2147a44: pop    rbx
    0x2147a45: pop    r12
    0x2147a47: pop    r14
    0x2147a49: pop    r15
    0x2147a4b: ret
    */
    throw "TODO: reconstruct 0x2147880";
}
// XP2 pending 0x2147a50
GameCore::AI::Operation::Operation * GameCore::AI::Military::StartMilitaryOperation(uint opHash, GameCore::PlotCoord target, bool allowInvalidStart) {
    /* XP2 assembly
    0x2147a50: push   rbp
    0x2147a51: push   r15
    0x2147a53: push   r14
    0x2147a55: push   r13
    0x2147a57: push   r12
    0x2147a59: push   rbx
    0x2147a5a: sub    rsp,0x38
    0x2147a5e: mov    DWORD PTR [rsp+0x14],ecx
    0x2147a62: mov    r12,rdx
    0x2147a65: mov    r13d,esi
    0x2147a68: mov    r14,rdi
    0x2147a6b: mov    rdi,QWORD PTR [r14+0x98]
    0x2147a72: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2147a77: test   al,al
    0x2147a79: jne    2147d27
    0x2147a7f: mov    rdi,QWORD PTR [r14+0x98]
    0x2147a86: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2147a8b: mov    rdi,rax
    0x2147a8e: call   1e4d620 <GameCore::Player::Diplomacy::NumMajorCivWars() const@plt>
    0x2147a93: mov    DWORD PTR [rsp+0x28],eax
    0x2147a97: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2147a9c: mov    rcx,QWORD PTR [rax]
    0x2147a9f: mov    rdi,rax
    0x2147aa2: mov    rsi,r12
    0x2147aa5: call   QWORD PTR [rcx+0x78]
    0x2147aa8: test   rax,rax
    0x2147aab: je     2147abb
    0x2147aad: mov    rdi,rax
    0x2147ab0: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2147ab5: mov    DWORD PTR [rsp+0x18],eax
    0x2147ab9: jmp    2147ac3
    0x2147abb: mov    DWORD PTR [rsp+0x18],0xffffffff
    0x2147ac3: lea    rbp,[r14+0x208]
    0x2147aca: mov    rdi,rbp
    0x2147acd: call   1ef2a10 <Types::Vector<GameCore::AI::Operation::OperationEvaluator, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2147ad2: mov    rbx,rax
    0x2147ad5: mov    rdi,rbp
    0x2147ad8: call   1e50380 <Types::Vector<GameCore::AI::Operation::OperationEvaluator, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2147add: mov    r15,rax
    0x2147ae0: cmp    rbx,r15
    0x2147ae3: je     2147d27
    0x2147ae9: mov    QWORD PTR [rsp+0x30],r12
    0x2147aee: mov    QWORD PTR [rsp+0x20],r14
    0x2147af3: lea    rbp,[r14+0x1c0]
    0x2147afa: xor    r14d,r14d
    0x2147afd: jmp    2147b10
    0x2147aff: test   r12,r12
    0x2147b02: jne    2147b8d
    0x2147b08: jmp    2147b65
    0x2147b0a: nop    WORD PTR [rax+rax*1+0x0]
    0x2147b10: mov    rdi,rbx
    0x2147b13: call   1e31fa0 <GameCore::AI::Operation::OperationEvaluator::GetRunningOperation() const@plt>
    0x2147b18: mov    rdi,rbp
    0x2147b1b: mov    esi,eax
    0x2147b1d: call   1ed03b0 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::Find(unsigned int) const@plt>
    0x2147b22: mov    r12,rax
    0x2147b25: test   r12,r12
    0x2147b28: je     2147b80
    0x2147b2a: mov    rdi,rbx
    0x2147b2d: call   1e4a560 <GameCore::AI::Operation::OperationEvaluator::GetOp() const@plt>
    0x2147b32: test   rax,rax
    0x2147b35: je     2147b8d
    0x2147b37: mov    rdi,rbx
    0x2147b3a: call   1e4a560 <GameCore::AI::Operation::OperationEvaluator::GetOp() const@plt>
    0x2147b3f: cmp    DWORD PTR [rax+0x20],r13d
    0x2147b43: jne    2147b8d
    0x2147b45: mov    rdi,rbx
    0x2147b48: call   1ec3850 <GameCore::AI::Operation::OperationEvaluator::GetEnemy() const@plt>
    0x2147b4d: cmp    eax,0xffffffff
    0x2147b50: je     2147aff
    0x2147b52: mov    rdi,rbx
    0x2147b55: call   1ec3850 <GameCore::AI::Operation::OperationEvaluator::GetEnemy() const@plt>
    0x2147b5a: test   r12,r12
    0x2147b5d: jne    2147b8d
    0x2147b5f: cmp    eax,DWORD PTR [rsp+0x18]
    0x2147b63: jne    2147b8d
    0x2147b65: cmp    BYTE PTR [rsp+0x14],0x0
    0x2147b6a: jne    2147b9f
    0x2147b6c: mov    rdi,rbx
    0x2147b6f: call   1ec0c90 <GameCore::AI::Operation::OperationEvaluator::IsValid() const@plt>
    0x2147b74: test   al,al
    0x2147b76: je     2147b8d
    0x2147b78: jmp    2147b9f
    0x2147b7a: nop    WORD PTR [rax+rax*1+0x0]
    0x2147b80: mov    rdi,rbx
    0x2147b83: call   1e31fa0 <GameCore::AI::Operation::OperationEvaluator::GetRunningOperation() const@plt>
    0x2147b88: cmp    eax,0xffffffff
    0x2147b8b: je     2147b2a
    0x2147b8d: add    rbx,0x70
    0x2147b91: cmp    r15,rbx
    0x2147b94: jne    2147b10
    0x2147b9a: jmp    2147d2a
    0x2147b9f: mov    rdi,rbx
    0x2147ba2: call   1e4a560 <GameCore::AI::Operation::OperationEvaluator::GetOp() const@plt>
    0x2147ba7: movsxd r14,DWORD PTR [rax+0x24]
    0x2147bab: test   r14,r14
    0x2147bae: js     2147bfb
    0x2147bb0: mov    r13,QWORD PTR [rsp+0x20]
    0x2147bb5: lea    rdi,[r13+0x1a8]
    0x2147bbc: mov    rsi,r14
    0x2147bbf: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2147bc4: mov    r15d,DWORD PTR [rax]
    0x2147bc7: lea    rdi,[r13+0x158]
    0x2147bce: mov    rsi,r14
    0x2147bd1: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2147bd6: mov    r12d,DWORD PTR [rax]
    0x2147bd9: lea    rdi,[r13+0x180]
    0x2147be0: mov    rsi,r14
    0x2147be3: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2147be8: mov    ecx,DWORD PTR [rsp+0x28]
    0x2147bec: imul   ecx,DWORD PTR [rax]
    0x2147bef: add    ecx,r12d
    0x2147bf2: cmp    r15d,ecx
    0x2147bf5: jge    2147d27
    0x2147bfb: mov    QWORD PTR [rsp+0x8],0x0
    0x2147c04: lea    rsi,[rsp+0x8]
    0x2147c09: mov    rdi,rbp
    0x2147c0c: call   1e7b650 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::Add(GameCore::AI::Operation::Operation**)@plt>
    0x2147c11: mov    r15d,eax
    0x2147c14: mov    r12,QWORD PTR [rsp+0x8]
    0x2147c19: test   r12,r12
    0x2147c1c: je     2147d1c
    0x2147c22: mov    rax,QWORD PTR [rsp+0x20]
    0x2147c27: mov    rax,QWORD PTR [rax+0x98]
    0x2147c2e: mov    QWORD PTR [rsp+0x18],rax
    0x2147c33: mov    rdi,rbx
    0x2147c36: call   1e4a560 <GameCore::AI::Operation::OperationEvaluator::GetOp() const@plt>
    0x2147c3b: mov    QWORD PTR [rsp+0x28],rax
    0x2147c40: mov    r13,QWORD PTR [rsp+0x30]
    0x2147c45: mov    rdi,r13
    0x2147c48: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2147c4d: test   al,al
    0x2147c4f: jne    2147c5c
    0x2147c51: mov    rdi,rbx
    0x2147c54: call   1f61340 <GameCore::AI::Operation::OperationEvaluator::GetTarget() const@plt>
    0x2147c59: mov    r13,rax
    0x2147c5c: mov    rdi,rbx
    0x2147c5f: call   1e770a0 <GameCore::AI::Operation::OperationEvaluator::GetRally() const@plt>
    0x2147c64: mov    QWORD PTR [rsp],rax
    0x2147c68: mov    r8d,0xffffffff
    0x2147c6e: mov    rdi,r12
    0x2147c71: mov    rsi,QWORD PTR [rsp+0x18]
    0x2147c76: mov    edx,r15d
    0x2147c79: mov    rcx,QWORD PTR [rsp+0x28]
    0x2147c7e: mov    r9,r13
    0x2147c81: call   1e0cfa0 <GameCore::AI::Operation::Operation::Initialize(GameCore::Player::Instance*, unsigned int, GameCore::AI::Operation::OperationDef const&, GameCore::PlayerTypes, GameCore::PlotCoord const&, GameCore::PlotCoord const&)@plt>
    0x2147c86: test   al,al
    0x2147c88: je     2147d1c
    0x2147c8e: test   r14d,r14d
    0x2147c91: js     2147cb2
    0x2147c93: mov    rdi,QWORD PTR [rsp+0x20]
    0x2147c98: add    rdi,0x198
    0x2147c9f: call   1e58f20 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x2147ca4: mov    rdi,rax
    0x2147ca7: mov    rsi,r14
    0x2147caa: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2147caf: add    DWORD PTR [rax],0x1
    0x2147cb2: cmp    BYTE PTR [rsp+0x14],0x0
    0x2147cb7: je     2147d15
    0x2147cb9: mov    rdi,QWORD PTR [rsp+0x8]
    0x2147cbe: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x2147cc3: mov    rdi,rax
    0x2147cc6: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2147ccb: test   al,al
    0x2147ccd: jne    2147d15
    0x2147ccf: mov    rbp,QWORD PTR [rsp+0x8]
    0x2147cd4: mov    rdi,rbp
    0x2147cd7: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x2147cdc: mov    r14,rax
    0x2147cdf: mov    rdi,rbp
    0x2147ce2: call   1e04980 <GameCore::AI::Operation::Operation::GetCombatStrength() const@plt>
    0x2147ce7: mov    rdi,rbx
    0x2147cea: mov    rsi,r14
    0x2147ced: mov    edx,eax
    0x2147cef: mov    rcx,rbp
    0x2147cf2: call   1f25ec0 <GameCore::AI::Operation::OperationEvaluator::SetBackupTargetSearch(GameCore::PlotCoord const&, int, GameCore::AI::Operation::Operation*)@plt>
    0x2147cf7: mov    rax,QWORD PTR [rbx]
    0x2147cfa: xor    esi,esi
    0x2147cfc: mov    rdi,rbx
    0x2147cff: call   QWORD PTR [rax+0x10]
    0x2147d02: mov    rdi,rbp
    0x2147d05: mov    rsi,rbx
    0x2147d08: call   1ec9fa0 <GameCore::AI::Operation::Operation::SetBackupTarget(GameCore::AI::Operation::OperationEvaluator const&)@plt>
    0x2147d0d: mov    rdi,rbp
    0x2147d10: call   1f11b50 <GameCore::AI::Operation::Operation::SwitchToBackupTarget()@plt>
    0x2147d15: mov    r14,QWORD PTR [rsp+0x8]
    0x2147d1a: jmp    2147d2a
    0x2147d1c: mov    rdi,rbp
    0x2147d1f: mov    esi,r15d
    0x2147d22: call   1e05320 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::Remove(unsigned int)@plt>
    0x2147d27: xor    r14d,r14d
    0x2147d2a: mov    rax,r14
    0x2147d2d: add    rsp,0x38
    0x2147d31: pop    rbx
    0x2147d32: pop    r12
    0x2147d34: pop    r13
    0x2147d36: pop    r14
    0x2147d38: pop    r15
    0x2147d3a: pop    rbp
    0x2147d3b: ret
    */
    throw "TODO: reconstruct 0x2147a50";
}
// XP2 pending 0x2147d40
GameCore::AI::Operation::Operation * GameCore::AI::Military::StartMilitaryOperation(const GameCore::AI::Operation::OperationDef & op, GameCore::PlayerTypes enemy, const GameCore::PlotCoord & target, const GameCore::PlotCoord & rally) {
    /* XP2 assembly
    0x2147d40: push   rbp
    0x2147d41: push   r15
    0x2147d43: push   r14
    0x2147d45: push   r13
    0x2147d47: push   r12
    0x2147d49: push   rbx
    0x2147d4a: sub    rsp,0x28
    0x2147d4e: mov    r13,r8
    0x2147d51: mov    r15,rcx
    0x2147d54: mov    r12d,edx
    0x2147d57: mov    r14,rsi
    0x2147d5a: mov    rbx,rdi
    0x2147d5d: mov    rdi,QWORD PTR [rbx+0x98]
    0x2147d64: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2147d69: test   al,al
    0x2147d6b: jne    2147e52
    0x2147d71: mov    rdi,QWORD PTR [rbx+0x98]
    0x2147d78: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2147d7d: mov    rdi,rax
    0x2147d80: call   1e4d620 <GameCore::Player::Diplomacy::NumMajorCivWars() const@plt>
    0x2147d85: mov    ebp,eax
    0x2147d87: movsxd rsi,DWORD PTR [r14+0x24]
    0x2147d8b: test   rsi,rsi
    0x2147d8e: js     2147de7
    0x2147d90: lea    rdi,[rbx+0x1a8]
    0x2147d97: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2147d9c: mov    DWORD PTR [rsp+0x1c],r12d
    0x2147da1: mov    QWORD PTR [rsp+0x20],r13
    0x2147da6: mov    r13,r15
    0x2147da9: mov    r15d,DWORD PTR [rax]
    0x2147dac: lea    rdi,[rbx+0x158]
    0x2147db3: movsxd rsi,DWORD PTR [r14+0x24]
    0x2147db7: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2147dbc: mov    r12d,DWORD PTR [rax]
    0x2147dbf: lea    rdi,[rbx+0x180]
    0x2147dc6: movsxd rsi,DWORD PTR [r14+0x24]
    0x2147dca: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2147dcf: imul   ebp,DWORD PTR [rax]
    0x2147dd2: add    ebp,r12d
    0x2147dd5: cmp    r15d,ebp
    0x2147dd8: mov    r15,r13
    0x2147ddb: mov    r13,QWORD PTR [rsp+0x20]
    0x2147de0: mov    r12d,DWORD PTR [rsp+0x1c]
    0x2147de5: jge    2147e52
    0x2147de7: mov    QWORD PTR [rsp+0x10],0x0
    0x2147df0: lea    rdi,[rbx+0x1c0]
    0x2147df7: lea    rsi,[rsp+0x10]
    0x2147dfc: call   1e7b650 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::Add(GameCore::AI::Operation::Operation**)@plt>
    0x2147e01: mov    rdi,QWORD PTR [rsp+0x10]
    0x2147e06: test   rdi,rdi
    0x2147e09: je     2147e4b
    0x2147e0b: mov    rsi,QWORD PTR [rbx+0x98]
    0x2147e12: mov    QWORD PTR [rsp],r13
    0x2147e16: mov    edx,eax
    0x2147e18: mov    rcx,r14
    0x2147e1b: mov    r8d,r12d
    0x2147e1e: mov    r9,r15
    0x2147e21: call   1e0cfa0 <GameCore::AI::Operation::Operation::Initialize(GameCore::Player::Instance*, unsigned int, GameCore::AI::Operation::OperationDef const&, GameCore::PlayerTypes, GameCore::PlotCoord const&, GameCore::PlotCoord const&)@plt>
    0x2147e26: cmp    DWORD PTR [r14+0x24],0x0
    0x2147e2b: js     2147e4b
    0x2147e2d: add    rbx,0x198
    0x2147e34: mov    rdi,rbx
    0x2147e37: call   1e58f20 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x2147e3c: movsxd rsi,DWORD PTR [r14+0x24]
    0x2147e40: mov    rdi,rax
    0x2147e43: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2147e48: add    DWORD PTR [rax],0x1
    0x2147e4b: mov    rax,QWORD PTR [rsp+0x10]
    0x2147e50: jmp    2147e54
    0x2147e52: xor    eax,eax
    0x2147e54: add    rsp,0x28
    0x2147e58: pop    rbx
    0x2147e59: pop    r12
    0x2147e5b: pop    r13
    0x2147e5d: pop    r14
    0x2147e5f: pop    r15
    0x2147e61: pop    rbp
    0x2147e62: ret
    */
    throw "TODO: reconstruct 0x2147d40";
}
// XP2 pending 0x2147e70
GameCore::AI::Operation::Operation * GameCore::AI::Military::StartEmergencyOperation(uint operationTypeHash, const String::Basic & targetType, GameCore::PlayerTypes enemy, const GameCore::PlotCoord & target, const GameCore::PlotCoord & rally) {
    /* XP2 assembly
    0x2147e70: push   rbp
    0x2147e71: push   r15
    0x2147e73: push   r14
    0x2147e75: push   r13
    0x2147e77: push   r12
    0x2147e79: push   rbx
    0x2147e7a: sub    rsp,0x128
    0x2147e81: mov    r14,r9
    0x2147e84: mov    rbp,r8
    0x2147e87: mov    ebx,ecx
    0x2147e89: mov    r13,rdx
    0x2147e8c: mov    r15d,esi
    0x2147e8f: mov    r12,rdi
    0x2147e92: mov    rdi,QWORD PTR [r12+0x98]
    0x2147e9a: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2147e9f: test   al,al
    0x2147ea1: je     2147eaa
    0x2147ea3: xor    eax,eax
    0x2147ea5: jmp    2148212
    0x2147eaa: mov    QWORD PTR [rsp+0x38],r14
    0x2147eaf: lea    r14,[rsp+0x40]
    0x2147eb4: mov    rdi,r14
    0x2147eb7: mov    rsi,rbp
    0x2147eba: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2147ebf: xor    edx,edx
    0x2147ec1: xor    r8d,r8d
    0x2147ec4: mov    rdi,r12
    0x2147ec7: mov    DWORD PTR [rsp+0x1c],ebx
    0x2147ecb: mov    esi,ebx
    0x2147ecd: mov    rcx,r14
    0x2147ed0: call   1ec3430 <GameCore::AI::Military::HasActiveOperationAgainst(GameCore::PlayerTypes, bool, GameCore::PlotCoord, int) const@plt>
    0x2147ed5: test   al,al
    0x2147ed7: mov    QWORD PTR [rsp+0x28],rbp
    0x2147edc: je     2147f75
    0x2147ee2: lea    rbx,[r12+0x1c0]
    0x2147eea: mov    rdi,rbx
    0x2147eed: call   1f5ce80 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::begin()@plt>
    0x2147ef2: mov    QWORD PTR [rsp+0x48],rax
    0x2147ef7: mov    rdi,rbx
    0x2147efa: call   1e40930 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::end()@plt>
    0x2147eff: mov    QWORD PTR [rsp+0x8],rax
    0x2147f04: lea    rdi,[rsp+0x48]
    0x2147f09: lea    rsi,[rsp+0x8]
    0x2147f0e: call   1f19710 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator const&)@plt>
    0x2147f13: test   al,al
    0x2147f15: je     2147f70
    0x2147f17: lea    rbp,[rsp+0x48]
    0x2147f1c: lea    r14,[rsp+0x8]
    0x2147f21: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2147f30: mov    rdi,rbp
    0x2147f33: call   1f9c010 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator*()@plt>
    0x2147f38: mov    rbx,rax
    0x2147f3b: mov    rdi,rbx
    0x2147f3e: call   1f45910 <GameCore::AI::Operation::Operation::IsActive() const@plt>
    0x2147f43: test   al,al
    0x2147f45: je     2147f59
    0x2147f47: mov    rdi,rbx
    0x2147f4a: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x2147f4f: cmp    eax,DWORD PTR [rsp+0x1c]
    0x2147f53: je     2148224
    0x2147f59: mov    rdi,rbp
    0x2147f5c: call   1e7bbd0 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator++()@plt>
    0x2147f61: mov    rdi,rbp
    0x2147f64: mov    rsi,r14
    0x2147f67: call   1f19710 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator const&)@plt>
    0x2147f6c: test   al,al
    0x2147f6e: jne    2147f30
    0x2147f70: mov    rbp,QWORD PTR [rsp+0x28]
    0x2147f75: mov    rdi,QWORD PTR [r12+0x98]
    0x2147f7d: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2147f82: mov    rdi,rax
    0x2147f85: call   1f135f0 <GameCore::Player::Units::GetCount() const@plt>
    0x2147f8a: mov    DWORD PTR [rsp+0x18],eax
    0x2147f8e: mov    rdi,rbp
    0x2147f91: call   1f66370 <GameCore::City::CManager::GetCityAt(GameCore::PlotCoord const&)@plt>
    0x2147f96: mov    QWORD PTR [rsp+0x30],rax
    0x2147f9b: mov    rbp,r12
    0x2147f9e: lea    rbx,[r12+0x130]
    0x2147fa6: mov    rdi,rbx
    0x2147fa9: call   1f23ad0 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2147fae: mov    r14,rax
    0x2147fb1: mov    rdi,rbx
    0x2147fb4: call   1ee66f0 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2147fb9: mov    r12,rax
    0x2147fbc: cmp    r14,r12
    0x2147fbf: je     2148204
    0x2147fc5: xor    eax,eax
    0x2147fc7: mov    QWORD PTR [rsp+0x10],rax
    0x2147fcc: mov    ebx,0xffffffff
    0x2147fd1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2147fe0: cmp    DWORD PTR [r14+0x24],r15d
    0x2147fe4: jne    21480c0
    0x2147fea: lea    rdi,[r14+0x8]
    0x2147fee: mov    rsi,r13
    0x2147ff1: call   1f4ec60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator==(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&) const@plt>
    0x2147ff6: test   al,al
    0x2147ff8: je     21480c0
    0x2147ffe: cmp    BYTE PTR [r14+0x79],0x0
    0x2148003: je     2148025
    0x2148005: mov    rdi,QWORD PTR [rbp+0x98]
    0x214800c: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2148011: mov    rdi,rax
    0x2148014: mov    esi,DWORD PTR [rsp+0x1c]
    0x2148018: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x214801d: test   al,al
    0x214801f: je     21480c0
    0x2148025: cmp    BYTE PTR [r14+0x7a],0x0
    0x214802a: je     2148044
    0x214802c: mov    rdi,QWORD PTR [rbp+0x98]
    0x2148033: call   1f63ed0 <GameCore::Player::Instance::GetWMDs() const@plt>
    0x2148038: mov    rdi,rax
    0x214803b: call   1f8fe50 <GameCore::Player::WMDs::GetAllWMDCounts() const@plt>
    0x2148040: test   eax,eax
    0x2148042: jle    21480c0
    0x2148044: cmp    QWORD PTR [rsp+0x30],0x0
    0x214804a: je     214806a
    0x214804c: mov    rdi,QWORD PTR [rsp+0x30]
    0x2148051: call   1e3de70 <GameCore::City::Instance::GetDistrict() const@plt>
    0x2148056: mov    rdi,rax
    0x2148059: call   1f4cc70 <GameCore::District::Instance::HasWalls() const@plt>
    0x214805e: cmp    DWORD PTR [r14+0x2c],0x0
    0x2148063: setne  cl
    0x2148066: xor    cl,al
    0x2148068: jne    21480c0
    0x214806a: cmp    QWORD PTR [rsp+0x10],0x0
    0x2148070: je     214809c
    0x2148072: mov    eax,DWORD PTR [r14+0x7c]
    0x2148076: cmp    DWORD PTR [rsp+0x18],eax
    0x214807a: jge    2148092
    0x214807c: test   ebx,ebx
    0x214807e: js     21480c0
    0x2148080: cmp    DWORD PTR [rsp+0x18],eax
    0x2148084: jge    21480c0
    0x2148086: mov    rcx,QWORD PTR [rsp+0x10]
    0x214808b: cmp    eax,DWORD PTR [rcx+0x7c]
    0x214808e: jl     214809c
    0x2148090: jmp    21480c0
    0x2148092: mov    rcx,QWORD PTR [rsp+0x10]
    0x2148097: cmp    eax,DWORD PTR [rcx+0x7c]
    0x214809a: jle    21480c0
    0x214809c: mov    ebx,DWORD PTR [r14+0x7c]
    0x21480a0: cmp    DWORD PTR [rsp+0x18],ebx
    0x21480a4: mov    eax,0xffffffff
    0x21480a9: cmovge ebx,eax
    0x21480ac: mov    rax,r14
    0x21480af: mov    QWORD PTR [rsp+0x10],rax
    0x21480b4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21480c0: sub    r14,0xffffffffffffff80
    0x21480c4: cmp    r12,r14
    0x21480c7: jne    2147fe0
    0x21480cd: mov    QWORD PTR [rsp+0x8],0x0
    0x21480d6: cmp    QWORD PTR [rsp+0x10],0x0
    0x21480dc: mov    r14,rbp
    0x21480df: je     214820d
    0x21480e5: lea    rsi,[rsp+0x8]
    0x21480ea: lea    rdi,[r14+0x1c0]
    0x21480f1: call   1e7b650 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::Add(GameCore::AI::Operation::Operation**)@plt>
    0x21480f6: mov    rdi,QWORD PTR [rsp+0x8]
    0x21480fb: test   rdi,rdi
    0x21480fe: je     214820d
    0x2148104: mov    rsi,QWORD PTR [r14+0x98]
    0x214810b: mov    rcx,QWORD PTR [rsp+0x38]
    0x2148110: mov    QWORD PTR [rsp],rcx
    0x2148114: mov    edx,eax
    0x2148116: mov    rcx,QWORD PTR [rsp+0x10]
    0x214811b: mov    r8d,DWORD PTR [rsp+0x1c]
    0x2148120: mov    r9,QWORD PTR [rsp+0x28]
    0x2148125: call   1e0cfa0 <GameCore::AI::Operation::Operation::Initialize(GameCore::Player::Instance*, unsigned int, GameCore::AI::Operation::OperationDef const&, GameCore::PlayerTypes, GameCore::PlotCoord const&, GameCore::PlotCoord const&)@plt>
    0x214812a: mov    rdi,QWORD PTR [rsp+0x8]
    0x214812f: mov    esi,0x1
    0x2148134: call   1f66f00 <GameCore::AI::Operation::Operation::SetIsEmergency(bool)@plt>
    0x2148139: mov    rdi,QWORD PTR [r14+0x98]
    0x2148140: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x2148145: mov    rbx,rax
    0x2148148: mov    rdi,QWORD PTR [rsp+0x8]
    0x214814d: call   1e654a0 <GameCore::AI::Operation::Operation::GetTreeManagerId() const@plt>
    0x2148152: mov    rdi,rbx
    0x2148155: mov    esi,eax
    0x2148157: call   1e00090 <GameCore::AI::BehaviorTree::Manager::FindById(unsigned int)@plt>
    0x214815c: mov    rbp,rax
    0x214815f: test   rbp,rbp
    0x2148162: je     21481d4
    0x2148164: lea    rbx,[rsp+0x48]
    0x2148169: mov    rdi,rbx
    0x214816c: call   1eb9b30 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis()@plt>
    0x2148171: mov    DWORD PTR [rsp+0x50],0x3e8
    0x2148179: mov    rdi,rbp
    0x214817c: mov    rsi,rbx
    0x214817f: call   1e487e0 <GameCore::AI::BehaviorTree::BehaviorTree::AssignTrigger(GameCore::AI::GameModifierAnalysis const&)@plt>
    0x2148184: lea    rsi,[rip+0xce3350]        # 2e2b4db <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x31b>
    0x214818b: lea    rdi,[rsp+0x20]
    0x2148190: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2148195: lea    rsi,[rsp+0x20]
    0x214819a: mov    rdi,rbp
    0x214819d: call   1eb44c0 <GameCore::AI::BehaviorTree::BehaviorTree::ChangeOwnerName(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21481a2: lea    rdi,[rsp+0x20]
    0x21481a7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21481ac: mov    rdi,rbp
    0x21481af: call   1e5edf0 <GameCore::AI::BehaviorTree::BehaviorTree::GetRecruitPriority() const@plt>
    0x21481b4: add    eax,0x1
    0x21481b7: cmp    eax,0x5
    0x21481ba: mov    esi,0x4
    0x21481bf: cmovl  esi,eax
    0x21481c2: mov    rdi,rbp
    0x21481c5: call   1e434b0 <GameCore::AI::BehaviorTree::BehaviorTree::SetRecruitPriority(GameCore::AI::Control::ControlPriority)@plt>
    0x21481ca: lea    rdi,[rsp+0x48]
    0x21481cf: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21481d4: mov    rax,QWORD PTR [rsp+0x10]
    0x21481d9: cmp    DWORD PTR [rax+0x24],0x0
    0x21481dd: js     214820d
    0x21481df: add    r14,0x198
    0x21481e6: mov    rdi,r14
    0x21481e9: call   1e58f20 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x21481ee: mov    rcx,QWORD PTR [rsp+0x10]
    0x21481f3: movsxd rsi,DWORD PTR [rcx+0x24]
    0x21481f7: mov    rdi,rax
    0x21481fa: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21481ff: add    DWORD PTR [rax],0x1
    0x2148202: jmp    214820d
    0x2148204: mov    QWORD PTR [rsp+0x8],0x0
    0x214820d: mov    rax,QWORD PTR [rsp+0x8]
    0x2148212: add    rsp,0x128
    0x2148219: pop    rbx
    0x214821a: pop    r12
    0x214821c: pop    r13
    0x214821e: pop    r14
    0x2148220: pop    r15
    0x2148222: pop    rbp
    0x2148223: ret
    0x2148224: mov    rdi,rbx
    0x2148227: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x214822c: mov    rdi,rax
    0x214822f: mov    rsi,QWORD PTR [rsp+0x28]
    0x2148234: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x2148239: test   al,al
    0x214823b: je     2147ea3
    0x2148241: mov    esi,0x1
    0x2148246: mov    rdi,rbx
    0x2148249: call   1f66f00 <GameCore::AI::Operation::Operation::SetIsEmergency(bool)@plt>
    0x214824e: mov    rdi,QWORD PTR [r12+0x98]
    0x2148256: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x214825b: mov    rbp,rax
    0x214825e: mov    rdi,rbx
    0x2148261: call   1e654a0 <GameCore::AI::Operation::Operation::GetTreeManagerId() const@plt>
    0x2148266: mov    rdi,rbp
    0x2148269: mov    esi,eax
    0x214826b: call   1e00090 <GameCore::AI::BehaviorTree::Manager::FindById(unsigned int)@plt>
    0x2148270: mov    rbx,rax
    0x2148273: test   rbx,rbx
    0x2148276: je     2147ea3
    0x214827c: lea    rsi,[rip+0xce3258]        # 2e2b4db <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x31b>
    0x2148283: lea    rbp,[rsp+0x20]
    0x2148288: mov    rdi,rbp
    0x214828b: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2148290: mov    rdi,rbx
    0x2148293: mov    rsi,rbp
    0x2148296: call   1eb44c0 <GameCore::AI::BehaviorTree::BehaviorTree::ChangeOwnerName(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x214829b: lea    rdi,[rsp+0x20]
    0x21482a0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21482a5: mov    esi,0x4
    0x21482aa: mov    rdi,rbx
    0x21482ad: call   1e434b0 <GameCore::AI::BehaviorTree::BehaviorTree::SetRecruitPriority(GameCore::AI::Control::ControlPriority)@plt>
    0x21482b2: jmp    2147ea3
    0x21482b7: mov    rbx,rax
    0x21482ba: lea    rdi,[rsp+0x20]
    0x21482bf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21482c4: mov    rdi,rbx
    0x21482c7: call   1f76d40 <_Unwind_Resume@plt>
    0x21482cc: jmp    21482e1
    0x21482ce: jmp    21482e1
    0x21482d0: mov    rbx,rax
    0x21482d3: lea    rdi,[rsp+0x20]
    0x21482d8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21482dd: jmp    21482e4
    0x21482df: jmp    21482e1
    0x21482e1: mov    rbx,rax
    0x21482e4: lea    rdi,[rsp+0x48]
    0x21482e9: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21482ee: mov    rdi,rbx
    0x21482f1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2147e70";
}
// XP2 pending 0x2148410
const GameCore::AI::Operation::Operation * GameCore::AI::Military::GetOperation(GameCore::IDType id) const {
    /* XP2 assembly
    0x2148410: push   rbp
    0x2148411: push   rbx
    0x2148412: push   rax
    0x2148413: mov    ebp,esi
    0x2148415: add    rdi,0x1c0
    0x214841c: call   1ed03b0 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::Find(unsigned int) const@plt>
    0x2148421: mov    rbx,rax
    0x2148424: test   rbx,rbx
    0x2148427: je     2148437
    0x2148429: mov    rdi,rbx
    0x214842c: call   1e0b8c0 <GameCore::AI::Operation::Operation::GetControlId() const@plt>
    0x2148431: cmp    eax,ebp
    0x2148433: je     2148437
    0x2148435: xor    ebx,ebx
    0x2148437: mov    rax,rbx
    0x214843a: add    rsp,0x8
    0x214843e: pop    rbx
    0x214843f: pop    rbp
    0x2148440: ret
    */
    throw "TODO: reconstruct 0x2148410";
}
// XP2 pending 0x2148450
GameCore::AI::Operation::Operation * GameCore::AI::Military::EditOperation(GameCore::IDType id) {
    /* XP2 assembly
    0x2148450: push   rbp
    0x2148451: push   rbx
    0x2148452: push   rax
    0x2148453: mov    ebp,esi
    0x2148455: add    rdi,0x1c0
    0x214845c: call   1ed03b0 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::Find(unsigned int) const@plt>
    0x2148461: mov    rbx,rax
    0x2148464: test   rbx,rbx
    0x2148467: je     2148477
    0x2148469: mov    rdi,rbx
    0x214846c: call   1e0b8c0 <GameCore::AI::Operation::Operation::GetControlId() const@plt>
    0x2148471: cmp    eax,ebp
    0x2148473: je     2148477
    0x2148475: xor    ebx,ebx
    0x2148477: mov    rax,rbx
    0x214847a: add    rsp,0x8
    0x214847e: pop    rbx
    0x214847f: pop    rbp
    0x2148480: ret
    */
    throw "TODO: reconstruct 0x2148450";
}
// XP2 pending 0x2148300
bool GameCore::AI::Military::HasActiveOperationAgainst(GameCore::PlayerTypes player, bool mustBeReady, GameCore::PlotCoord location, int range) const {
    /* XP2 assembly
    0x2148300: push   rbp
    0x2148301: push   r15
    0x2148303: push   r14
    0x2148305: push   r13
    0x2148307: push   r12
    0x2148309: push   rbx
    0x214830a: sub    rsp,0x18
    0x214830e: mov    DWORD PTR [rsp],r8d
    0x2148312: mov    r12,rcx
    0x2148315: mov    DWORD PTR [rsp+0x4],edx
    0x2148319: mov    r13d,esi
    0x214831c: mov    rbx,rdi
    0x214831f: add    rbx,0x1c0
    0x2148326: mov    rdi,rbx
    0x2148329: call   1ecb910 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::begin() const@plt>
    0x214832e: mov    QWORD PTR [rsp+0x10],rax
    0x2148333: mov    rdi,rbx
    0x2148336: call   1f50010 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::end() const@plt>
    0x214833b: mov    QWORD PTR [rsp+0x8],rax
    0x2148340: lea    rdi,[rsp+0x10]
    0x2148345: lea    rsi,[rsp+0x8]
    0x214834a: call   1edbe30 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::const_iterator const&)@plt>
    0x214834f: test   al,al
    0x2148351: je     21483fb
    0x2148357: lea    rbx,[rsp+0x10]
    0x214835c: lea    rbp,[rsp+0x8]
    0x2148361: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2148370: mov    rdi,rbx
    0x2148373: call   1e8f560 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2148378: mov    r14,rax
    0x214837b: mov    rdi,r14
    0x214837e: call   1f45910 <GameCore::AI::Operation::Operation::IsActive() const@plt>
    0x2148383: test   al,al
    0x2148385: je     21483e0
    0x2148387: mov    rdi,r14
    0x214838a: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x214838f: cmp    eax,r13d
    0x2148392: jne    21483e0
    0x2148394: cmp    BYTE PTR [rsp+0x4],0x0
    0x2148399: je     21483a7
    0x214839b: mov    rdi,r14
    0x214839e: call   1e58290 <GameCore::AI::Operation::Operation::IsReady() const@plt>
    0x21483a3: test   al,al
    0x21483a5: je     21483e0
    0x21483a7: mov    rdi,r12
    0x21483aa: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x21483af: test   al,al
    0x21483b1: je     214840c
    0x21483b3: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21483b8: mov    r15,rax
    0x21483bb: mov    rdi,r14
    0x21483be: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x21483c3: mov    rdi,r15
    0x21483c6: mov    rsi,r12
    0x21483c9: mov    rdx,rax
    0x21483cc: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x21483d1: cmp    eax,DWORD PTR [rsp]
    0x21483d4: jle    214840c
    0x21483d6: cs nop WORD PTR [rax+rax*1+0x0]
    0x21483e0: mov    rdi,rbx
    0x21483e3: call   1e30650 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::const_iterator::operator++()@plt>
    0x21483e8: mov    rdi,rbx
    0x21483eb: mov    rsi,rbp
    0x21483ee: call   1edbe30 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::const_iterator const&)@plt>
    0x21483f3: test   al,al
    0x21483f5: jne    2148370
    0x21483fb: xor    eax,eax
    0x21483fd: add    rsp,0x18
    0x2148401: pop    rbx
    0x2148402: pop    r12
    0x2148404: pop    r13
    0x2148406: pop    r14
    0x2148408: pop    r15
    0x214840a: pop    rbp
    0x214840b: ret
    0x214840c: mov    al,0x1
    0x214840e: jmp    21483fd
    */
    throw "TODO: reconstruct 0x2148300";
}
// XP2 pending 0x2148490
bool GameCore::AI::Military::IsActivelyTargeting(const GameCore::PlotCoord & location) const {
    /* XP2 assembly
    0x2148490: push   r15
    0x2148492: push   r14
    0x2148494: push   r12
    0x2148496: push   rbx
    0x2148497: sub    rsp,0x18
    0x214849b: mov    r14,rsi
    0x214849e: mov    rbx,rdi
    0x21484a1: add    rbx,0x1c0
    0x21484a8: mov    rdi,rbx
    0x21484ab: call   1ecb910 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::begin() const@plt>
    0x21484b0: mov    QWORD PTR [rsp+0x10],rax
    0x21484b5: mov    rdi,rbx
    0x21484b8: call   1f50010 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::end() const@plt>
    0x21484bd: mov    QWORD PTR [rsp+0x8],rax
    0x21484c2: lea    rdi,[rsp+0x10]
    0x21484c7: lea    rsi,[rsp+0x8]
    0x21484cc: call   1edbe30 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::const_iterator const&)@plt>
    0x21484d1: test   al,al
    0x21484d3: je     2148525
    0x21484d5: lea    r12,[rsp+0x10]
    0x21484da: lea    r15,[rsp+0x8]
    0x21484df: nop
    0x21484e0: mov    rdi,r12
    0x21484e3: call   1e8f560 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21484e8: mov    rbx,rax
    0x21484eb: mov    rdi,rbx
    0x21484ee: call   1f45910 <GameCore::AI::Operation::Operation::IsActive() const@plt>
    0x21484f3: test   al,al
    0x21484f5: je     214850e
    0x21484f7: mov    rdi,rbx
    0x21484fa: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x21484ff: mov    rdi,rax
    0x2148502: mov    rsi,r14
    0x2148505: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x214850a: test   al,al
    0x214850c: jne    2148533
    0x214850e: mov    rdi,r12
    0x2148511: call   1e30650 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::const_iterator::operator++()@plt>
    0x2148516: mov    rdi,r12
    0x2148519: mov    rsi,r15
    0x214851c: call   1edbe30 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::const_iterator const&)@plt>
    0x2148521: test   al,al
    0x2148523: jne    21484e0
    0x2148525: xor    eax,eax
    0x2148527: add    rsp,0x18
    0x214852b: pop    rbx
    0x214852c: pop    r12
    0x214852e: pop    r14
    0x2148530: pop    r15
    0x2148532: ret
    0x2148533: mov    al,0x1
    0x2148535: jmp    2148527
    */
    throw "TODO: reconstruct 0x2148490";
}
// XP2 pending 0x2148540
void GameCore::AI::Military::EndOperationsAgainst(GameCore::PlayerTypes player) {
    /* XP2 assembly
    0x2148540: push   rbp
    0x2148541: push   r15
    0x2148543: push   r14
    0x2148545: push   r12
    0x2148547: push   rbx
    0x2148548: sub    rsp,0x10
    0x214854c: mov    r15d,esi
    0x214854f: mov    r14,rdi
    0x2148552: lea    rbx,[r14+0x1c0]
    0x2148559: mov    rdi,rbx
    0x214855c: call   1f5ce80 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::begin()@plt>
    0x2148561: mov    QWORD PTR [rsp+0x8],rax
    0x2148566: mov    rdi,rbx
    0x2148569: call   1e40930 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::end()@plt>
    0x214856e: mov    QWORD PTR [rsp],rax
    0x2148572: lea    rdi,[rsp+0x8]
    0x2148577: mov    rsi,rsp
    0x214857a: call   1f19710 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator const&)@plt>
    0x214857f: test   al,al
    0x2148581: je     21485d3
    0x2148583: lea    rbx,[rsp+0x8]
    0x2148588: mov    r12,rsp
    0x214858b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2148590: mov    rdi,rbx
    0x2148593: call   1f9c010 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator*()@plt>
    0x2148598: mov    rbp,rax
    0x214859b: mov    rdi,rbp
    0x214859e: call   1f45910 <GameCore::AI::Operation::Operation::IsActive() const@plt>
    0x21485a3: test   al,al
    0x21485a5: je     21485bc
    0x21485a7: mov    rdi,rbp
    0x21485aa: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x21485af: cmp    eax,r15d
    0x21485b2: jne    21485bc
    0x21485b4: mov    rdi,rbp
    0x21485b7: call   1e22b60 <GameCore::AI::Operation::Operation::Uninitialize()@plt>
    0x21485bc: mov    rdi,rbx
    0x21485bf: call   1e7bbd0 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator++()@plt>
    0x21485c4: mov    rdi,rbx
    0x21485c7: mov    rsi,r12
    0x21485ca: call   1f19710 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator const&)@plt>
    0x21485cf: test   al,al
    0x21485d1: jne    2148590
    0x21485d3: add    r14,0x580
    0x21485da: mov    rdi,r14
    0x21485dd: call   1eb6440 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x21485e2: movsxd rsi,r15d
    0x21485e5: mov    rdi,rax
    0x21485e8: call   1f19210 <Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x21485ed: mov    BYTE PTR [rax],0x0
    0x21485f0: add    rsp,0x10
    0x21485f4: pop    rbx
    0x21485f5: pop    r12
    0x21485f7: pop    r14
    0x21485f9: pop    r15
    0x21485fb: pop    rbp
    0x21485fc: ret
    */
    throw "TODO: reconstruct 0x2148540";
}
// XP2 pending 0x2148600
void GameCore::AI::Military::EndNonwarOperations() {
    /* XP2 assembly
    0x2148600: push   r15
    0x2148602: push   r14
    0x2148604: push   r13
    0x2148606: push   r12
    0x2148608: push   rbx
    0x2148609: sub    rsp,0x10
    0x214860d: mov    r14,rdi
    0x2148610: lea    rbx,[r14+0x1c0]
    0x2148617: mov    rdi,rbx
    0x214861a: call   1f5ce80 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::begin()@plt>
    0x214861f: mov    QWORD PTR [rsp+0x8],rax
    0x2148624: mov    rdi,rbx
    0x2148627: call   1e40930 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::end()@plt>
    0x214862c: mov    QWORD PTR [rsp],rax
    0x2148630: lea    rdi,[rsp+0x8]
    0x2148635: mov    rsi,rsp
    0x2148638: call   1f19710 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator const&)@plt>
    0x214863d: test   al,al
    0x214863f: je     21486db
    0x2148645: lea    r12,[rsp+0x8]
    0x214864a: mov    r15,rsp
    0x214864d: nop    DWORD PTR [rax]
    0x2148650: mov    rdi,r12
    0x2148653: call   1f9c010 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator*()@plt>
    0x2148658: mov    rbx,rax
    0x214865b: mov    rdi,rbx
    0x214865e: call   1f45910 <GameCore::AI::Operation::Operation::IsActive() const@plt>
    0x2148663: test   al,al
    0x2148665: je     21486c0
    0x2148667: mov    rdi,rbx
    0x214866a: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x214866f: cmp    eax,0xffffffff
    0x2148672: je     21486c0
    0x2148674: mov    rdi,rbx
    0x2148677: call   1e58290 <GameCore::AI::Operation::Operation::IsReady() const@plt>
    0x214867c: test   al,al
    0x214867e: jne    21486c0
    0x2148680: mov    rdi,QWORD PTR [r14+0x98]
    0x2148687: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x214868c: mov    r13,rax
    0x214868f: mov    rdi,rbx
    0x2148692: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x2148697: mov    rdi,r13
    0x214869a: mov    esi,eax
    0x214869c: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x21486a1: test   al,al
    0x21486a3: jne    21486c0
    0x21486a5: mov    rdi,rbx
    0x21486a8: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x21486ad: cmp    DWORD PTR [rax+0x40],0x3
    0x21486b1: jg     21486c0
    0x21486b3: mov    rdi,rbx
    0x21486b6: call   1e22b60 <GameCore::AI::Operation::Operation::Uninitialize()@plt>
    0x21486bb: nop    DWORD PTR [rax+rax*1+0x0]
    0x21486c0: mov    rdi,r12
    0x21486c3: call   1e7bbd0 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator++()@plt>
    0x21486c8: mov    rdi,r12
    0x21486cb: mov    rsi,r15
    0x21486ce: call   1f19710 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator const&)@plt>
    0x21486d3: test   al,al
    0x21486d5: jne    2148650
    0x21486db: add    rsp,0x10
    0x21486df: pop    rbx
    0x21486e0: pop    r12
    0x21486e2: pop    r13
    0x21486e4: pop    r14
    0x21486e6: pop    r15
    0x21486e8: ret
    */
    throw "TODO: reconstruct 0x2148600";
}
// XP2 pending 0x21486f0
void GameCore::AI::Military::EndOperation(GameCore::IDType id) {
    /* XP2 assembly
    0x21486f0: push   rbp
    0x21486f1: push   r15
    0x21486f3: push   r14
    0x21486f5: push   rbx
    0x21486f6: push   rax
    0x21486f7: mov    r15d,esi
    0x21486fa: mov    rbx,rdi
    0x21486fd: lea    r14,[rbx+0x1c0]
    0x2148704: mov    rdi,r14
    0x2148707: call   1ed03b0 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::Find(unsigned int) const@plt>
    0x214870c: mov    rbp,rax
    0x214870f: test   rbp,rbp
    0x2148712: je     2148764
    0x2148714: mov    rdi,rbp
    0x2148717: call   1e0b8c0 <GameCore::AI::Operation::Operation::GetControlId() const@plt>
    0x214871c: cmp    eax,r15d
    0x214871f: jne    2148764
    0x2148721: mov    rdi,rbp
    0x2148724: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x2148729: movsxd rbp,DWORD PTR [rax+0x24]
    0x214872d: test   rbp,rbp
    0x2148730: js     214874f
    0x2148732: add    rbx,0x198
    0x2148739: mov    rdi,rbx
    0x214873c: call   1e58f20 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x2148741: mov    rdi,rax
    0x2148744: mov    rsi,rbp
    0x2148747: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x214874c: add    DWORD PTR [rax],0xffffffff
    0x214874f: mov    rdi,r14
    0x2148752: mov    esi,r15d
    0x2148755: add    rsp,0x8
    0x2148759: pop    rbx
    0x214875a: pop    r14
    0x214875c: pop    r15
    0x214875e: pop    rbp
    0x214875f: jmp    1e05320 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::Remove(unsigned int)@plt>
    0x2148764: add    rsp,0x8
    0x2148768: pop    rbx
    0x2148769: pop    r14
    0x214876b: pop    r15
    0x214876d: pop    rbp
    0x214876e: ret
    */
    throw "TODO: reconstruct 0x21486f0";
}
// XP2 pending 0x2148770
GameCore::FixedPoint GameCore::AI::Military::GetOperationAdvantage(GameCore::FixedPoint multiplier, const GameCore::Player::Instance * enemy, GameCore::FixedPoint enemyStrength) const {
    /* XP2 assembly
    0x2148770: push   rbp
    0x2148771: push   r15
    0x2148773: push   r14
    0x2148775: push   r13
    0x2148777: push   r12
    0x2148779: push   rbx
    0x214877a: sub    rsp,0x28
    0x214877e: mov    r13,r8
    0x2148781: mov    r12,rcx
    0x2148784: mov    r15,rdx
    0x2148787: mov    rbx,rsi
    0x214878a: mov    r14,rdi
    0x214878d: lea    rbp,[rsp+0x10]
    0x2148792: mov    esi,0xfffffffb
    0x2148797: mov    rdi,rbp
    0x214879a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x214879f: mov    rdi,r15
    0x21487a2: mov    rsi,rbp
    0x21487a5: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x21487aa: test   al,al
    0x21487ac: je     21487be
    0x21487ae: mov    rdi,r14
    0x21487b1: mov    rsi,r13
    0x21487b4: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x21487b9: jmp    2148861
    0x21487be: mov    rdi,QWORD PTR [rbx+0x98]
    0x21487c5: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21487ca: mov    rdi,rax
    0x21487cd: call   1e57970 <GameCore::Player::Stats::GetMaxMeleeStrengthTrained() const@plt>
    0x21487d2: lea    rbx,[rsp+0x10]
    0x21487d7: mov    rdi,rbx
    0x21487da: mov    esi,eax
    0x21487dc: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21487e1: test   r12,r12
    0x21487e4: je     2148804
    0x21487e6: mov    rdi,r12
    0x21487e9: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21487ee: mov    rdi,rax
    0x21487f1: call   1e57970 <GameCore::Player::Stats::GetMaxMeleeStrengthTrained() const@plt>
    0x21487f6: lea    rdi,[rsp+0x8]
    0x21487fb: mov    esi,eax
    0x21487fd: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2148802: jmp    2148813
    0x2148804: lea    rdi,[rsp+0x8]
    0x2148809: lea    rsi,[rsp+0x10]
    0x214880e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2148813: lea    rbp,[rsp+0x8]
    0x2148818: mov    rdi,rbp
    0x214881b: mov    rsi,rbx
    0x214881e: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2148823: test   al,al
    0x2148825: cmovne rbx,rbp
    0x2148829: lea    rbp,[rsp+0x20]
    0x214882e: mov    rdi,rbp
    0x2148831: mov    rsi,rbx
    0x2148834: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2148839: lea    rbx,[rsp+0x18]
    0x214883e: xor    esi,esi
    0x2148840: mov    rdi,rbx
    0x2148843: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2148848: mov    rdi,r15
    0x214884b: mov    rsi,rbx
    0x214884e: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2148853: mov    rdi,r14
    0x2148856: mov    rsi,r15
    0x2148859: mov    rdx,rbp
    0x214885c: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x2148861: mov    rax,r14
    0x2148864: add    rsp,0x28
    0x2148868: pop    rbx
    0x2148869: pop    r12
    0x214886b: pop    r13
    0x214886d: pop    r14
    0x214886f: pop    r15
    0x2148871: pop    rbp
    0x2148872: ret
    */
    throw "TODO: reconstruct 0x2148770";
}
// XP2 pending 0x2148880
GameCore::FixedPoint GameCore::AI::Military::GetUnitPreference(GameCore::UnitPromotionClassTypes unitClass) const {
    /* XP2 assembly
    0x2148880: push   rbp
    0x2148881: push   r15
    0x2148883: push   r14
    0x2148885: push   r13
    0x2148887: push   r12
    0x2148889: push   rbx
    0x214888a: sub    rsp,0x18
    0x214888e: mov    ebp,edx
    0x2148890: mov    r15,rsi
    0x2148893: mov    r14,rdi
    0x2148896: lea    rbx,[rsp+0x10]
    0x214889b: mov    esi,0x1
    0x21488a0: mov    rdi,rbx
    0x21488a3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21488a8: cmp    ebp,0xffffffff
    0x21488ab: je     214893e
    0x21488b1: lea    r12,[r15+0x3f0]
    0x21488b8: mov    rdi,r12
    0x21488bb: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21488c0: cmp    eax,ebp
    0x21488c2: jbe    214893e
    0x21488c4: mov    r13d,ebp
    0x21488c7: mov    rdi,r12
    0x21488ca: mov    rsi,r13
    0x21488cd: call   1f8eb80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x21488d2: mov    rbp,rax
    0x21488d5: lea    rdi,[rsp+0x8]
    0x21488da: xor    esi,esi
    0x21488dc: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21488e1: mov    rdi,rbp
    0x21488e4: lea    rsi,[rsp+0x8]
    0x21488e9: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x21488ee: test   al,al
    0x21488f0: je     21488fe
    0x21488f2: xor    esi,esi
    0x21488f4: mov    rdi,r14
    0x21488f7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21488fc: jmp    214896f
    0x21488fe: mov    rdi,r12
    0x2148901: mov    rsi,r13
    0x2148904: call   1f8eb80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x2148909: mov    rbp,rax
    0x214890c: add    r15,0x418
    0x2148913: mov    rdi,r15
    0x2148916: mov    rsi,r13
    0x2148919: call   1f8eb80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x214891e: lea    r15,[rsp+0x8]
    0x2148923: mov    rdi,r15
    0x2148926: mov    rsi,rbp
    0x2148929: mov    rdx,rax
    0x214892c: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2148931: lea    rdi,[rsp+0x10]
    0x2148936: mov    rsi,r15
    0x2148939: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x214893e: lea    rbp,[rsp+0x8]
    0x2148943: movss  xmm0,DWORD PTR [rip+0xcc2485]        # 2e0add0 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x30>
    0x214894b: mov    rdi,rbp
    0x214894e: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2148953: mov    rdi,rbx
    0x2148956: mov    rsi,rbp
    0x2148959: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x214895e: test   al,al
    0x2148960: cmovne rbx,rbp
    0x2148964: mov    rdi,r14
    0x2148967: mov    rsi,rbx
    0x214896a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x214896f: mov    rax,r14
    0x2148972: add    rsp,0x18
    0x2148976: pop    rbx
    0x2148977: pop    r12
    0x2148979: pop    r13
    0x214897b: pop    r14
    0x214897d: pop    r15
    0x214897f: pop    rbp
    0x2148980: ret
    */
    throw "TODO: reconstruct 0x2148880";
}
// XP2 pending 0x2127f10
GameCore::FixedPoint GameCore::AI::Military::PseudoYieldBonus(GameCore::PseudoYieldTypes yield) const {
    /* XP2 assembly
    0x2127f10: push   rbx
    0x2127f11: mov    rbx,rdi
    0x2127f14: lea    rdi,[rsi+0x440]
    0x2127f1b: movsxd rsi,edx
    0x2127f1e: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2127f23: mov    rdi,rbx
    0x2127f26: mov    rsi,rax
    0x2127f29: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2127f2e: mov    rax,rbx
    0x2127f31: pop    rbx
    0x2127f32: ret
    */
    throw "TODO: reconstruct 0x2127f10";
}
// XP2 pending 0x210f9d0
Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::Military::GetScoutUses() {
    /* XP2 assembly
    0x210f9d0: push   rax
    0x210f9d1: add    rdi,0x458
    0x210f9d8: call   1e21170 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void>, GameCore::AI::Military>::edit()@plt>
    0x210f9dd: mov    rdi,rax
    0x210f9e0: pop    rax
    0x210f9e1: jmp    1ec7540 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void>::edit()@plt>
    */
    throw "TODO: reconstruct 0x210f9d0";
}
// XP2 pending 0x2148990
bool GameCore::AI::Military::NeedsMoreMilitary() const {
    /* XP2 assembly
    0x2148990: cmp    QWORD PTR [rdi+0x98],0x0
    0x2148998: je     21489ba
    0x214899a: mov    ecx,DWORD PTR [rdi+0x230]
    0x21489a0: lea    edx,[rcx+0x14]
    0x21489a3: mov    al,0x1
    0x21489a5: cmp    edx,DWORD PTR [rdi+0x248]
    0x21489ab: jl     21489b9
    0x21489ad: add    ecx,0x3c
    0x21489b0: cmp    ecx,DWORD PTR [rdi+0x260]
    0x21489b6: setl   al
    0x21489b9: ret
    0x21489ba: xor    eax,eax
    0x21489bc: ret
    */
    throw "TODO: reconstruct 0x2148990";
}
// XP2 pending 0x1fe4a80
bool GameCore::AI::Military::IsOnWarFooting() const {
    /* XP2 assembly
    0x1fe4a80: mov    al,BYTE PTR [rdi+0x278]
    0x1fe4a86: ret
    */
    throw "TODO: reconstruct 0x1fe4a80";
}
// XP2 pending 0x21d6320
GameCore::TechTypes GameCore::AI::Military::GetDesiredTech() const {
    /* XP2 assembly
    0x21d6320: mov    eax,DWORD PTR [rdi+0x680]
    0x21d6326: ret
    */
    throw "TODO: reconstruct 0x21d6320";
}
// XP2 pending 0x206df40
int GameCore::AI::Military::GetRegionalStrengthOf(GameCore::PlayerTypes player) const {
    /* XP2 assembly
    0x206df40: push   rax
    0x206df41: add    rdi,0x2b8
    0x206df48: movsxd rsi,esi
    0x206df4b: call   1f65a60 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >::operator[](unsigned long) const@plt>
    0x206df50: mov    eax,DWORD PTR [rax]
    0x206df52: pop    rcx
    0x206df53: ret
    */
    throw "TODO: reconstruct 0x206df40";
}
// XP2 pending 0x206da10
bool GameCore::AI::Military::HasAnalyzedForces() const {
    /* XP2 assembly
    0x206da10: mov    al,BYTE PTR [rdi+0x128]
    0x206da16: ret
    */
    throw "TODO: reconstruct 0x206da10";
}
// XP2 pending 0x2702c10
const Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::Military::GetLevyCosts() const {
    /* XP2 assembly
    0x2702c10: lea    rax,[rdi+0x510]
    0x2702c17: ret
    */
    throw "TODO: reconstruct 0x2702c10";
}
// XP2 pending 0x2702c20
const Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::Military::GetLevyValues() const {
    /* XP2 assembly
    0x2702c20: lea    rax,[rdi+0x538]
    0x2702c27: ret
    */
    throw "TODO: reconstruct 0x2702c20";
}
// XP2 pending 0x21490f0
void GameCore::AI::Military::WarUpdateOps() {
    /* XP2 assembly
    0x21490f0: push   r15
    0x21490f2: push   r14
    0x21490f4: push   rbx
    0x21490f5: sub    rsp,0x10
    0x21490f9: mov    rbx,rdi
    0x21490fc: add    rbx,0x1c0
    0x2149103: mov    rdi,rbx
    0x2149106: call   1f5ce80 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::begin()@plt>
    0x214910b: mov    QWORD PTR [rsp+0x8],rax
    0x2149110: mov    rdi,rbx
    0x2149113: call   1e40930 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::end()@plt>
    0x2149118: mov    QWORD PTR [rsp],rax
    0x214911c: lea    rdi,[rsp+0x8]
    0x2149121: mov    rsi,rsp
    0x2149124: call   1f19710 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator const&)@plt>
    0x2149129: test   al,al
    0x214912b: je     2149185
    0x214912d: lea    r15,[rsp+0x8]
    0x2149132: mov    r14,rsp
    0x2149135: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2149140: mov    rdi,r15
    0x2149143: call   1f9c010 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator*()@plt>
    0x2149148: mov    rbx,rax
    0x214914b: mov    rdi,rbx
    0x214914e: call   1f45910 <GameCore::AI::Operation::Operation::IsActive() const@plt>
    0x2149153: test   al,al
    0x2149155: je     214916e
    0x2149157: mov    rdi,rbx
    0x214915a: call   1e30340 <GameCore::AI::Operation::Operation::UpdateEnemyInfo()@plt>
    0x214915f: xor    esi,esi
    0x2149161: mov    edx,0x1
    0x2149166: mov    rdi,rbx
    0x2149169: call   1ed2380 <GameCore::AI::Operation::Operation::UpdateUnits(bool, bool)@plt>
    0x214916e: mov    rdi,r15
    0x2149171: call   1e7bbd0 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator++()@plt>
    0x2149176: mov    rdi,r15
    0x2149179: mov    rsi,r14
    0x214917c: call   1f19710 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator const&)@plt>
    0x2149181: test   al,al
    0x2149183: jne    2149140
    0x2149185: add    rsp,0x10
    0x2149189: pop    rbx
    0x214918a: pop    r14
    0x214918c: pop    r15
    0x214918e: ret
    */
    throw "TODO: reconstruct 0x21490f0";
}
// XP2 pending 0x21143c0
Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::Military::GetAllowedOperationTypes() {
    /* XP2 assembly
    0x21143c0: add    rdi,0x148
    0x21143c7: jmp    1e58f20 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    */
    throw "TODO: reconstruct 0x21143c0";
}
// XP2 pending 0x214c670
GameCore::AI::Operation::Operation * GameCore::AI::Military::GetOperationForTree(GameCore::IDType treeId) {
    /* XP2 assembly
    0x214c670: push   rbp
    0x214c671: push   r15
    0x214c673: push   r14
    0x214c675: push   rbx
    0x214c676: sub    rsp,0x18
    0x214c67a: mov    r15d,esi
    0x214c67d: mov    rbx,rdi
    0x214c680: cmp    r15d,0xffffffff
    0x214c684: je     214c6ff
    0x214c686: add    rbx,0x1c0
    0x214c68d: mov    rdi,rbx
    0x214c690: call   1f5ce80 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::begin()@plt>
    0x214c695: mov    QWORD PTR [rsp+0x10],rax
    0x214c69a: mov    rdi,rbx
    0x214c69d: call   1e40930 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::end()@plt>
    0x214c6a2: mov    QWORD PTR [rsp+0x8],rax
    0x214c6a7: lea    rdi,[rsp+0x10]
    0x214c6ac: lea    rsi,[rsp+0x8]
    0x214c6b1: call   1f19710 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator const&)@plt>
    0x214c6b6: test   al,al
    0x214c6b8: je     214c6ff
    0x214c6ba: lea    rbx,[rsp+0x10]
    0x214c6bf: lea    r14,[rsp+0x8]
    0x214c6c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x214c6d0: mov    rdi,rbx
    0x214c6d3: call   1f9c010 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator*()@plt>
    0x214c6d8: mov    rbp,rax
    0x214c6db: mov    rdi,rbp
    0x214c6de: call   1ef1700 <GameCore::AI::Operation::Operation::GetTreeControlId() const@plt>
    0x214c6e3: cmp    eax,r15d
    0x214c6e6: je     214c701
    0x214c6e8: mov    rdi,rbx
    0x214c6eb: call   1e7bbd0 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator++()@plt>
    0x214c6f0: mov    rdi,rbx
    0x214c6f3: mov    rsi,r14
    0x214c6f6: call   1f19710 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator const&)@plt>
    0x214c6fb: test   al,al
    0x214c6fd: jne    214c6d0
    0x214c6ff: xor    ebp,ebp
    0x214c701: mov    rax,rbp
    0x214c704: add    rsp,0x18
    0x214c708: pop    rbx
    0x214c709: pop    r14
    0x214c70b: pop    r15
    0x214c70d: pop    rbp
    0x214c70e: ret
    */
    throw "TODO: reconstruct 0x214c670";
}
// XP2 pending 0x208e970
const RecycledIDContainer<GameCore::AI::Operation::Operation, 8, 16> & GameCore::AI::Military::GetAllOperations() const {
    /* XP2 assembly
    0x208e970: lea    rax,[rdi+0x1c0]
    0x208e977: ret
    */
    throw "TODO: reconstruct 0x208e970";
}
// XP2 pending 0x2149d00
void GameCore::AI::Military::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    /* XP2 assembly
    0x2149d00: push   rbp
    0x2149d01: push   r15
    0x2149d03: push   r14
    0x2149d05: push   r13
    0x2149d07: push   r12
    0x2149d09: push   rbx
    0x2149d0a: sub    rsp,0x78
    0x2149d0e: mov    ebx,edx
    0x2149d10: mov    r14,rdi
    0x2149d13: mov    DWORD PTR [rsp+0xc],esi
    0x2149d17: lea    rdi,[r14+0xa0]
    0x2149d1e: lea    rsi,[rsp+0xc]
    0x2149d23: call   1e3cb80 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Military>::operator==(GameCore::AI::Control::ControlPriority const&) const@plt>
    0x2149d28: test   al,al
    0x2149d2a: je     214a095
    0x2149d30: test   bl,bl
    0x2149d32: je     214a095
    0x2149d38: mov    rdi,r14
    0x2149d3b: call   1fb6ad0 <GameCore::AI::Military::UpdateOps()@plt>
    0x2149d40: mov    rdi,r14
    0x2149d43: call   1e62130 <GameCore::AI::Military::UpgradeUnits()@plt>
    0x2149d48: call   1e202e0 <GameCore::Emergency::Manager::Get()@plt>
    0x2149d4d: mov    rbx,rax
    0x2149d50: lea    rdi,[rsp+0x48]
    0x2149d55: call   1ed1080 <Types::Vector<GameCore::Emergency::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2149d5a: mov    rdi,QWORD PTR [r14+0x98]
    0x2149d61: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2149d66: lea    rsi,[rsp+0x48]
    0x2149d6b: mov    rdi,rbx
    0x2149d6e: mov    edx,eax
    0x2149d70: call   1f4e200 <GameCore::Emergency::Manager::GetPlayersEmergencies(Types::Vector<GameCore::Emergency::Instance const*, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::PlayerTypes) const@plt>
    0x2149d75: lea    rbp,[rsp+0x48]
    0x2149d7a: mov    rdi,rbp
    0x2149d7d: call   1f020b0 <Types::Vector<GameCore::Emergency::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2149d82: mov    rbx,rax
    0x2149d85: mov    rdi,rbp
    0x2149d88: call   1f06490 <Types::Vector<GameCore::Emergency::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2149d8d: mov    r15,rax
    0x2149d90: cmp    rbx,r15
    0x2149d93: je     2149f0d
    0x2149d99: nop    DWORD PTR [rax+0x0]
    0x2149da0: mov    r13,QWORD PTR [rbx]
    0x2149da3: mov    rdi,r13
    0x2149da6: call   1ef9450 <GameCore::Emergency::Instance::IsActive() const@plt>
    0x2149dab: test   al,al
    0x2149dad: je     2149f00
    0x2149db3: mov    rdi,r13
    0x2149db6: call   1e0c960 <GameCore::Emergency::Instance::GetTarget() const@plt>
    0x2149dbb: mov    ebp,eax
    0x2149dbd: mov    rdi,QWORD PTR [r14+0x98]
    0x2149dc4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2149dc9: cmp    ebp,eax
    0x2149dcb: je     2149f00
    0x2149dd1: call   1f1b9a0 <GameCore::Definitions::GetEmergencyAllianceDefinitions()@plt>
    0x2149dd6: mov    rbp,rax
    0x2149dd9: mov    rdi,r13
    0x2149ddc: call   1f7b130 <GameCore::Emergency::Instance::GetType() const@plt>
    0x2149de1: mov    rdi,rbp
    0x2149de4: mov    esi,eax
    0x2149de6: call   1e71cf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::At(unsigned int) const@plt>
    0x2149deb: mov    rdi,rax
    0x2149dee: call   1f95a50 <GameCore::Definition::EmergencyAlliance::IsWarOnTarget() const@plt>
    0x2149df3: test   al,al
    0x2149df5: je     2149f00
    0x2149dfb: xor    esi,esi
    0x2149dfd: mov    rdi,r13
    0x2149e00: call   1ec6dd0 <GameCore::Emergency::Instance::GetData(GameCore::Emergency::Instance::DataTypes) const@plt>
    0x2149e05: test   rax,rax
    0x2149e08: je     2149f00
    0x2149e0e: mov    edi,DWORD PTR [rax]
    0x2149e10: call   1f7df10 <GameCore::City::CManager::GetCityAt(unsigned int)@plt>
    0x2149e15: mov    r12,rax
    0x2149e18: test   r12,r12
    0x2149e1b: je     2149f00
    0x2149e21: mov    rdi,r12
    0x2149e24: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2149e29: mov    ebp,eax
    0x2149e2b: mov    rdi,r13
    0x2149e2e: call   1e0c960 <GameCore::Emergency::Instance::GetTarget() const@plt>
    0x2149e33: cmp    ebp,eax
    0x2149e35: jne    2149f00
    0x2149e3b: mov    rdi,r13
    0x2149e3e: call   1e0c960 <GameCore::Emergency::Instance::GetTarget() const@plt>
    0x2149e43: mov    ebp,eax
    0x2149e45: mov    rdi,r12
    0x2149e48: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2149e4d: lea    rcx,[rsp+0x40]
    0x2149e52: mov    rdi,rcx
    0x2149e55: mov    rsi,rax
    0x2149e58: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2149e5d: xor    edx,edx
    0x2149e5f: xor    r8d,r8d
    0x2149e62: mov    rdi,r14
    0x2149e65: mov    esi,ebp
    0x2149e67: lea    rcx,[rsp+0x40]
    0x2149e6c: call   1ec3430 <GameCore::AI::Military::HasActiveOperationAgainst(GameCore::PlayerTypes, bool, GameCore::PlotCoord, int) const@plt>
    0x2149e71: test   al,al
    0x2149e73: jne    2149f00
    0x2149e79: call   1ed3bd0 <GameCore::Definitions::GetAiOperationTypeDefinitions()@plt>
    0x2149e7e: mov    rbp,rax
    0x2149e81: lea    rdi,[rip+0xcba1f4]        # 2e0407c <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x4dc>
    0x2149e88: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2149e8d: mov    rdi,rbp
    0x2149e90: mov    esi,eax
    0x2149e92: call   1e1dd60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::Find(unsigned int) const@plt>
    0x2149e97: test   rax,rax
    0x2149e9a: je     2149f00
    0x2149e9c: mov    rdi,rax
    0x2149e9f: call   1f05b50 <GameCore::Definition::AiOperationType::GetValue() const@plt>
    0x2149ea4: mov    ebp,eax
    0x2149ea6: lea    rdi,[rsp+0x28]
    0x2149eab: lea    rsi,[rip+0xe322cf]        # 2f7c181 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x911>
    0x2149eb2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2149eb7: mov    DWORD PTR [rsp+0x8],ebp
    0x2149ebb: mov    rdi,r13
    0x2149ebe: call   1e0c960 <GameCore::Emergency::Instance::GetTarget() const@plt>
    0x2149ec3: mov    r13d,eax
    0x2149ec6: mov    rdi,r12
    0x2149ec9: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2149ece: mov    rbp,rax
    0x2149ed1: mov    rdi,r12
    0x2149ed4: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2149ed9: mov    rdi,r14
    0x2149edc: mov    esi,DWORD PTR [rsp+0x8]
    0x2149ee0: lea    rdx,[rsp+0x28]
    0x2149ee5: mov    ecx,r13d
    0x2149ee8: mov    r8,rbp
    0x2149eeb: mov    r9,rax
    0x2149eee: call   1ec1480 <GameCore::AI::Military::StartEmergencyOperation(unsigned int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, GameCore::PlayerTypes, GameCore::PlotCoord const&, GameCore::PlotCoord const&)@plt>
    0x2149ef3: lea    rdi,[rsp+0x28]
    0x2149ef8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2149efd: nop    DWORD PTR [rax]
    0x2149f00: add    rbx,0x8
    0x2149f04: cmp    r15,rbx
    0x2149f07: jne    2149da0
    0x2149f0d: mov    rdi,QWORD PTR [r14+0x98]
    0x2149f14: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2149f19: test   al,al
    0x2149f1b: jne    214a08b
    0x2149f21: mov    rdi,QWORD PTR [r14+0x98]
    0x2149f28: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x2149f2d: mov    rbx,rax
    0x2149f30: mov    rdi,rbx
    0x2149f33: call   1f21ba0 <GameCore::Player::Units::begin()@plt>
    0x2149f38: mov    QWORD PTR [rsp+0x20],rax
    0x2149f3d: mov    rdi,rbx
    0x2149f40: call   1fb4c90 <GameCore::Player::Units::end()@plt>
    0x2149f45: mov    QWORD PTR [rsp+0x18],rax
    0x2149f4a: lea    rdi,[rsp+0x20]
    0x2149f4f: lea    rsi,[rsp+0x18]
    0x2149f54: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x2149f59: test   al,al
    0x2149f5b: je     214a08b
    0x2149f61: mov    rax,QWORD PTR [rip+0x19c3468]        # 3b0d3d0 <String::Base<(String::Encoding)1>::EmptyString>
    0x2149f68: mov    r12,QWORD PTR [rax]
    0x2149f6b: lea    rbp,[rsp+0x20]
    0x2149f70: mov    rbx,QWORD PTR [rip+0x19d26d1]        # 3b1c648 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)+0x1b37408>
    0x2149f77: lea    r15,[rsp+0x18]
    0x2149f7c: nop    DWORD PTR [rax+0x0]
    0x2149f80: mov    rdi,rbp
    0x2149f83: call   1e522b0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x2149f88: mov    r13,rax
    0x2149f8b: mov    rdi,r13
    0x2149f8e: call   1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x2149f93: test   al,al
    0x2149f95: je     214a070
    0x2149f9b: mov    rdi,r13
    0x2149f9e: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x2149fa3: mov    rdi,rax
    0x2149fa6: call   1f5d1b0 <GameCore::Unit::Experience::GetLevel() const@plt>
    0x2149fab: cmp    eax,0x3
    0x2149fae: jl     214a070
    0x2149fb4: mov    rdi,r13
    0x2149fb7: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x2149fbc: mov    rdi,rax
    0x2149fbf: call   1f24320 <GameCore::Unit::Experience::GetVeteranName() const@plt>
    0x2149fc4: mov    rdi,rax
    0x2149fc7: mov    rsi,r12
    0x2149fca: call   1f01440 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::operator==(char const*) const@plt>
    0x2149fcf: test   al,al
    0x2149fd1: je     214a070
    0x2149fd7: mov    rdi,rsp
    0x2149fda: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2149fdf: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2149fe4: xor    ecx,ecx
    0x2149fe6: lea    rdi,[rsp+0x28]
    0x2149feb: mov    rsi,rax
    0x2149fee: mov    r14,rbx
    0x2149ff1: mov    rdx,rbx
    0x2149ff4: call   1f03f80 <fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short> fastdelegate::MakeDelegate<GameCore::Game::Instance, GameCore::Game::Instance, unsigned short, char const*, unsigned short>(GameCore::Game::Instance*, unsigned short (GameCore::Game::Instance::*)(unsigned short, char const*))@plt>
    0x2149ff9: call   1e922f0 <GameCore::Game::NameManager::Edit()@plt>
    0x2149ffe: mov    rbx,rax
    0x214a001: lea    rdi,[rsp+0x60]
    0x214a006: lea    rsi,[rsp+0x28]
    0x214a00b: call   1e16b10 <fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>::FastDelegate2(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short> const&)@plt>
    0x214a010: mov    rdi,rbx
    0x214a013: mov    rsi,r13
    0x214a016: mov    rdx,rsp
    0x214a019: lea    rcx,[rsp+0x60]
    0x214a01e: call   1e00730 <GameCore::Game::NameManager::GenerateUnitName(GameCore::Unit::Instance const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&, fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>)@plt>
    0x214a023: test   al,al
    0x214a025: je     214a05f
    0x214a027: mov    rdi,r13
    0x214a02a: call   1f402a0 <GameCore::Unit::Instance::EditExperience()@plt>
    0x214a02f: mov    rbx,rax
    0x214a032: mov    rdi,rsp
    0x214a035: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x214a03a: lea    rdi,[rsp+0x10]
    0x214a03f: mov    rsi,rax
    0x214a042: call   1ef59a0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT(char const*)@plt>
    0x214a047: mov    rdi,rbx
    0x214a04a: lea    rbx,[rsp+0x10]
    0x214a04f: mov    rsi,rbx
    0x214a052: call   1e67a60 <GameCore::Unit::Experience::SetVeteranName(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>)@plt>
    0x214a057: mov    rdi,rbx
    0x214a05a: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x214a05f: mov    rdi,rsp
    0x214a062: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x214a067: mov    rbx,r14
    0x214a06a: nop    WORD PTR [rax+rax*1+0x0]
    0x214a070: mov    rdi,rbp
    0x214a073: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x214a078: mov    rdi,rbp
    0x214a07b: mov    rsi,r15
    0x214a07e: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x214a083: test   al,al
    0x214a085: jne    2149f80
    0x214a08b: lea    rdi,[rsp+0x48]
    0x214a090: call   1fac630 <Types::Vector<GameCore::Emergency::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x214a095: add    rsp,0x78
    0x214a099: pop    rbx
    0x214a09a: pop    r12
    0x214a09c: pop    r13
    0x214a09e: pop    r14
    0x214a0a0: pop    r15
    0x214a0a2: pop    rbp
    0x214a0a3: ret
    0x214a0a4: jmp    214a0e1
    0x214a0a6: jmp    214a0e1
    0x214a0a8: jmp    214a0e1
    0x214a0aa: jmp    214a0e1
    0x214a0ac: mov    rbx,rax
    0x214a0af: lea    rdi,[rsp+0x10]
    0x214a0b4: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x214a0b9: jmp    214a0d1
    0x214a0bb: mov    rbx,rax
    0x214a0be: lea    rdi,[rsp+0x28]
    0x214a0c3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x214a0c8: jmp    214a0e4
    0x214a0ca: jmp    214a0e1
    0x214a0cc: jmp    214a0e1
    0x214a0ce: mov    rbx,rax
    0x214a0d1: mov    rdi,rsp
    0x214a0d4: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x214a0d9: jmp    214a0e4
    0x214a0db: jmp    214a0e1
    0x214a0dd: jmp    214a0e1
    0x214a0df: jmp    214a0e1
    0x214a0e1: mov    rbx,rax
    0x214a0e4: lea    rdi,[rsp+0x48]
    0x214a0e9: call   1fac630 <Types::Vector<GameCore::Emergency::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x214a0ee: mov    rdi,rbx
    0x214a0f1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2149d00";
}
// XP2 pending 0x214c710
void GameCore::AI::Military::PrepareForWarWith(GameCore::PlayerTypes player, bool prepare) {
    /* XP2 assembly
    0x214c710: push   rbp
    0x214c711: push   r14
    0x214c713: push   rbx
    0x214c714: mov    r14d,edx
    0x214c717: mov    ebp,esi
    0x214c719: mov    rbx,rdi
    0x214c71c: test   r14d,r14d
    0x214c71f: je     214c757
    0x214c721: lea    rdi,[rbx+0x590]
    0x214c728: movsxd rsi,ebp
    0x214c72b: call   1e54f50 <Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 1u, 0u> >::at(unsigned long) const@plt>
    0x214c730: cmp    BYTE PTR [rax],0x0
    0x214c733: jne    214c757
    0x214c735: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x214c73a: mov    rdi,rax
    0x214c73d: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x214c742: lea    rdi,[rax+0x1068]
    0x214c749: mov    rsi,QWORD PTR [rbx+0x98]
    0x214c750: mov    edx,ebp
    0x214c752: call   1f9a470 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const&, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Player::Instance const&, GameCore::PlayerTypes)@plt>
    0x214c757: add    rbx,0x580
    0x214c75e: mov    rdi,rbx
    0x214c761: call   1eb6440 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x214c766: movsxd rsi,ebp
    0x214c769: mov    rdi,rax
    0x214c76c: call   1f19210 <Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x214c771: mov    BYTE PTR [rax],r14b
    0x214c774: pop    rbx
    0x214c775: pop    r14
    0x214c777: pop    rbp
    0x214c778: ret
    */
    throw "TODO: reconstruct 0x214c710";
}
// XP2 pending 0x208e930
bool GameCore::AI::Military::IsPreparingForWarWith(GameCore::PlayerTypes player) const {
    /* XP2 assembly
    0x208e930: push   rax
    0x208e931: add    rdi,0x590
    0x208e938: movsxd rsi,esi
    0x208e93b: call   1fb1c30 <Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 1u, 0u> >::operator[](unsigned long) const@plt>
    0x208e940: mov    al,BYTE PTR [rax]
    0x208e942: pop    rcx
    0x208e943: ret
    */
    throw "TODO: reconstruct 0x208e930";
}
// XP2 pending 0x214c780
bool GameCore::AI::Military::HasOperationAgainst(GameCore::PlayerTypes player, bool mustBeReady, int unitRange, GameCore::AI::Operation::OPERATION_POINTS position) const {
    /* XP2 assembly
    0x214c780: push   rbp
    0x214c781: push   r15
    0x214c783: push   r14
    0x214c785: push   r13
    0x214c787: push   r12
    0x214c789: push   rbx
    0x214c78a: sub    rsp,0x38
    0x214c78e: mov    DWORD PTR [rsp+0x8],r8d
    0x214c793: mov    DWORD PTR [rsp+0xc],ecx
    0x214c797: mov    r13d,edx
    0x214c79a: mov    ebx,esi
    0x214c79c: mov    r14,rdi
    0x214c79f: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x214c7a4: mov    QWORD PTR [rsp+0x28],rax
    0x214c7a9: lea    rbp,[r14+0x1c0]
    0x214c7b0: mov    rdi,rbp
    0x214c7b3: call   1ecb910 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::begin() const@plt>
    0x214c7b8: mov    QWORD PTR [rsp+0x18],rax
    0x214c7bd: mov    rdi,rbp
    0x214c7c0: call   1f50010 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::end() const@plt>
    0x214c7c5: mov    QWORD PTR [rsp+0x10],rax
    0x214c7ca: lea    rdi,[rsp+0x18]
    0x214c7cf: lea    rsi,[rsp+0x10]
    0x214c7d4: call   1edbe30 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::const_iterator const&)@plt>
    0x214c7d9: test   al,al
    0x214c7db: je     214c847
    0x214c7dd: lea    rbp,[rsp+0x18]
    0x214c7e2: lea    r15,[rsp+0x10]
    0x214c7e7: nop    WORD PTR [rax+rax*1+0x0]
    0x214c7f0: mov    rdi,rbp
    0x214c7f3: call   1e8f560 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::const_iterator::operator*() const@plt>
    0x214c7f8: mov    r12,rax
    0x214c7fb: mov    rdi,r12
    0x214c7fe: call   1f45910 <GameCore::AI::Operation::Operation::IsActive() const@plt>
    0x214c803: test   al,al
    0x214c805: je     214c830
    0x214c807: mov    rdi,r12
    0x214c80a: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x214c80f: cmp    eax,ebx
    0x214c811: jne    214c830
    0x214c813: test   r13b,r13b
    0x214c816: je     214c85c
    0x214c818: mov    rdi,r12
    0x214c81b: call   1e58290 <GameCore::AI::Operation::Operation::IsReady() const@plt>
    0x214c820: test   al,al
    0x214c822: je     214c830
    0x214c824: mov    rdi,r12
    0x214c827: call   1f769d0 <GameCore::AI::Operation::Operation::IsWarReady() const@plt>
    0x214c82c: test   al,al
    0x214c82e: jne    214c85c
    0x214c830: mov    rdi,rbp
    0x214c833: call   1e30650 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::const_iterator::operator++()@plt>
    0x214c838: mov    rdi,rbp
    0x214c83b: mov    rsi,r15
    0x214c83e: call   1edbe30 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::const_iterator const&)@plt>
    0x214c843: test   al,al
    0x214c845: jne    214c7f0
    0x214c847: xor    r13d,r13d
    0x214c84a: mov    eax,r13d
    0x214c84d: add    rsp,0x38
    0x214c851: pop    rbx
    0x214c852: pop    r12
    0x214c854: pop    r13
    0x214c856: pop    r14
    0x214c858: pop    r15
    0x214c85a: pop    rbp
    0x214c85b: ret
    0x214c85c: mov    r13b,0x1
    0x214c85f: cmp    DWORD PTR [rsp+0x8],0xffffffff
    0x214c864: je     214c84a
    0x214c866: mov    rdi,r12
    0x214c869: call   1e00fd0 <GameCore::AI::Operation::Operation::begin() const@plt>
    0x214c86e: mov    r15,rax
    0x214c871: mov    rdi,r12
    0x214c874: call   1f57870 <GameCore::AI::Operation::Operation::end() const@plt>
    0x214c879: mov    QWORD PTR [rsp+0x20],rax
    0x214c87e: cmp    r15,rax
    0x214c881: je     214c847
    0x214c883: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x214c890: mov    rdi,r15
    0x214c893: mov    esi,DWORD PTR [rsp+0x8]
    0x214c897: call   1eafe00 <GameCore::AI::Operation::OperationTeam::GetOpPosition(GameCore::AI::Operation::OPERATION_POINTS) const@plt>
    0x214c89c: lea    rdi,[rsp+0x30]
    0x214c8a1: mov    rsi,rax
    0x214c8a4: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x214c8a9: mov    rdi,r15
    0x214c8ac: call   1e68370 <GameCore::AI::Operation::OperationTeam::begin() const@plt>
    0x214c8b1: mov    rbx,rax
    0x214c8b4: mov    rdi,r15
    0x214c8b7: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x214c8bc: mov    r12,rax
    0x214c8bf: cmp    rbx,r12
    0x214c8c2: je     214c927
    0x214c8c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x214c8d0: mov    rdi,QWORD PTR [r14+0x98]
    0x214c8d7: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x214c8dc: mov    esi,DWORD PTR [rbx]
    0x214c8de: mov    rdi,rax
    0x214c8e1: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x214c8e6: mov    rbp,rax
    0x214c8e9: test   rbp,rbp
    0x214c8ec: je     214c91e
    0x214c8ee: mov    rdi,rbp
    0x214c8f1: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x214c8f6: test   al,al
    0x214c8f8: jne    214c91e
    0x214c8fa: mov    rdi,rbp
    0x214c8fd: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x214c902: mov    rdi,QWORD PTR [rsp+0x28]
    0x214c907: lea    rsi,[rsp+0x30]
    0x214c90c: mov    rdx,rax
    0x214c90f: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x214c914: cmp    eax,DWORD PTR [rsp+0xc]
    0x214c918: jle    214c84a
    0x214c91e: add    rbx,0x4
    0x214c922: cmp    r12,rbx
    0x214c925: jne    214c8d0
    0x214c927: add    r15,0x118
    0x214c92e: cmp    r15,QWORD PTR [rsp+0x20]
    0x214c933: jne    214c890
    0x214c939: jmp    214c847
    */
    throw "TODO: reconstruct 0x214c780";
}
// XP2 pending 0x2c9ff00
void GameCore::AI::Military::AllowUnitConstruction(bool allow) {
    /* XP2 assembly
    0x2c9ff00: push   rax
    0x2c9ff01: mov    BYTE PTR [rsp+0x7],sil
    0x2c9ff06: add    rdi,0x568
    0x2c9ff0d: lea    rsi,[rsp+0x7]
    0x2c9ff12: call   1e2d2a0 <void CopyAssignment<bool, FAutoVariable<bool, GameCore::AI::Military> >(FAutoVariable<bool, GameCore::AI::Military>&, bool const&)@plt>
    0x2c9ff17: pop    rax
    0x2c9ff18: ret
    */
    throw "TODO: reconstruct 0x2c9ff00";
}
// XP2 pending 0x1fe2650
bool GameCore::AI::Military::CanConstructUnits() const {
    /* XP2 assembly
    0x1fe2650: mov    al,BYTE PTR [rdi+0x578]
    0x1fe2656: ret
    */
    throw "TODO: reconstruct 0x1fe2650";
}
// XP2 pending 0x214c940
void GameCore::AI::Military::SetRival(GameCore::PlayerTypes rival) {
    /* XP2 assembly
    0x214c940: push   rbx
    0x214c941: mov    ebx,esi
    0x214c943: cmp    ebx,0xffffffff
    0x214c946: je     214c962
    0x214c948: add    rdi,0x5f8
    0x214c94f: call   1eb6440 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x214c954: movsxd rsi,ebx
    0x214c957: mov    rdi,rax
    0x214c95a: call   1f19210 <Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x214c95f: mov    BYTE PTR [rax],0x1
    0x214c962: pop    rbx
    0x214c963: ret
    */
    throw "TODO: reconstruct 0x214c940";
}
// XP2 pending 0x214c970
GameCore::IDType GameCore::AI::Military::StartScriptedOperationWithTargetAndRally(const char * operationName, GameCore::PlayerTypes enemy, int targetPlotIndex, int rallyPlotIndex) {
    /* XP2 assembly
    0x214c970: push   rbp
    0x214c971: push   r15
    0x214c973: push   r14
    0x214c975: push   r13
    0x214c977: push   r12
    0x214c979: push   rbx
    0x214c97a: sub    rsp,0x148
    0x214c981: mov    r14d,r8d
    0x214c984: mov    ebx,ecx
    0x214c986: mov    QWORD PTR [rsp+0x20],rsi
    0x214c98b: mov    r12,rdi
    0x214c98e: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x214c993: mov    rcx,QWORD PTR [rax]
    0x214c996: mov    rdi,rax
    0x214c999: mov    esi,ebx
    0x214c99b: call   QWORD PTR [rcx+0x48]
    0x214c99e: test   rax,rax
    0x214c9a1: mov    QWORD PTR [rsp+0x30],rax
    0x214c9a6: je     214c9b7
    0x214c9a8: lea    rdi,[rsp+0x8]
    0x214c9ad: mov    rsi,rax
    0x214c9b0: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x214c9b5: jmp    214c9c1
    0x214c9b7: lea    rdi,[rsp+0x8]
    0x214c9bc: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x214c9c1: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x214c9c6: mov    rcx,QWORD PTR [rax]
    0x214c9c9: mov    rdi,rax
    0x214c9cc: mov    esi,r14d
    0x214c9cf: call   QWORD PTR [rcx+0x48]
    0x214c9d2: test   rax,rax
    0x214c9d5: je     214c9e6
    0x214c9d7: lea    rdi,[rsp+0x28]
    0x214c9dc: mov    rsi,rax
    0x214c9df: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x214c9e4: jmp    214c9f0
    0x214c9e6: lea    rdi,[rsp+0x28]
    0x214c9eb: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x214c9f0: mov    rdi,QWORD PTR [r12+0x98]
    0x214c9f8: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x214c9fd: mov    rbp,rax
    0x214ca00: mov    rdi,rbp
    0x214ca03: mov    esi,ebx
    0x214ca05: call   1f29c80 <GameCore::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x214ca0a: test   al,al
    0x214ca0c: je     214ca21
    0x214ca0e: mov    rdi,rbp
    0x214ca11: mov    esi,r14d
    0x214ca14: call   1f29c80 <GameCore::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x214ca19: test   al,al
    0x214ca1b: jne    214cb76
    0x214ca21: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x214ca26: mov    rdi,rax
    0x214ca29: call   1fb0c90 <GameCore::Game::Instance::EditMap()@plt>
    0x214ca2e: mov    rdi,rax
    0x214ca31: call   1e8baf0 <GameCore::Map::Instance::EditPlayerVisibility()@plt>
    0x214ca36: mov    r13,rax
    0x214ca39: mov    rdi,QWORD PTR [r12+0x98]
    0x214ca41: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x214ca46: mov    r15d,eax
    0x214ca49: mov    DWORD PTR [rsp+0x1c],r14d
    0x214ca4e: lea    r14,[rsp+0x60]
    0x214ca53: mov    rdi,r14
    0x214ca56: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x214ca5b: mov    ecx,0x1
    0x214ca60: mov    r8d,0xffffffff
    0x214ca66: mov    r9d,0x0
    0x214ca6c: mov    rdi,r13
    0x214ca6f: mov    esi,r15d
    0x214ca72: mov    edx,ebx
    0x214ca74: mov    r15d,ebx
    0x214ca77: push   r14
    0x214ca79: push   0x1
    0x214ca7b: push   0xffffffffffffffff
    0x214ca7d: push   0x0
    0x214ca7f: call   1eb4310 <GameCore::Map::Player::Visibility::Manager::ChangeVisibilityCount(GameCore::PlayerTypes, int, int, GameCore::HiddenVisibilityTypes, bool, bool, int, int, GameCore::Player::ComponentID)@plt>
    0x214ca84: add    rsp,0x20
    0x214ca88: mov    rdi,QWORD PTR [r12+0x98]
    0x214ca90: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x214ca95: mov    ebx,eax
    0x214ca97: lea    rbp,[rsp+0x58]
    0x214ca9c: mov    rdi,rbp
    0x214ca9f: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x214caa4: mov    ecx,0x1
    0x214caa9: mov    r8d,0xffffffff
    0x214caaf: mov    r9d,0x0
    0x214cab5: mov    rdi,r13
    0x214cab8: mov    esi,ebx
    0x214caba: mov    r14d,DWORD PTR [rsp+0x1c]
    0x214cabf: mov    edx,r14d
    0x214cac2: push   rbp
    0x214cac3: push   0x1
    0x214cac5: push   0xffffffffffffffff
    0x214cac7: push   0x0
    0x214cac9: call   1eb4310 <GameCore::Map::Player::Visibility::Manager::ChangeVisibilityCount(GameCore::PlayerTypes, int, int, GameCore::HiddenVisibilityTypes, bool, bool, int, int, GameCore::Player::ComponentID)@plt>
    0x214cace: add    rsp,0x20
    0x214cad2: mov    rdi,QWORD PTR [r12+0x98]
    0x214cada: call   1f84000 <GameCore::Player::Instance::EditTargets()@plt>
    0x214cadf: mov    esi,0x4
    0x214cae4: mov    rdi,rax
    0x214cae7: call   1fb9088 <GameCore::AI::Targets::UpdateKnowledgeBase(GameCore::AI::Control::ControlPriority)@plt>
    0x214caec: mov    rdi,QWORD PTR [r12+0x98]
    0x214caf4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x214caf9: mov    ebx,eax
    0x214cafb: lea    rbp,[rsp+0x50]
    0x214cb00: mov    rdi,rbp
    0x214cb03: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x214cb08: mov    ecx,0xffffffff
    0x214cb0d: mov    r8d,0xffffffff
    0x214cb13: mov    r9d,0x0
    0x214cb19: mov    rdi,r13
    0x214cb1c: mov    esi,ebx
    0x214cb1e: mov    edx,r15d
    0x214cb21: push   rbp
    0x214cb22: push   0x1
    0x214cb24: push   0xffffffffffffffff
    0x214cb26: push   0x0
    0x214cb28: call   1eb4310 <GameCore::Map::Player::Visibility::Manager::ChangeVisibilityCount(GameCore::PlayerTypes, int, int, GameCore::HiddenVisibilityTypes, bool, bool, int, int, GameCore::Player::ComponentID)@plt>
    0x214cb2d: add    rsp,0x20
    0x214cb31: mov    rdi,QWORD PTR [r12+0x98]
    0x214cb39: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x214cb3e: mov    ebx,eax
    0x214cb40: lea    rbp,[rsp+0x48]
    0x214cb45: mov    rdi,rbp
    0x214cb48: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x214cb4d: mov    ecx,0xffffffff
    0x214cb52: mov    r8d,0xffffffff
    0x214cb58: mov    r9d,0x0
    0x214cb5e: mov    rdi,r13
    0x214cb61: mov    esi,ebx
    0x214cb63: mov    edx,r14d
    0x214cb66: push   rbp
    0x214cb67: push   0x1
    0x214cb69: push   0xffffffffffffffff
    0x214cb6b: push   0x0
    0x214cb6d: call   1eb4310 <GameCore::Map::Player::Visibility::Manager::ChangeVisibilityCount(GameCore::PlayerTypes, int, int, GameCore::HiddenVisibilityTypes, bool, bool, int, int, GameCore::Player::ComponentID)@plt>
    0x214cb72: add    rsp,0x20
    0x214cb76: mov    rdi,QWORD PTR [rsp+0x20]
    0x214cb7b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x214cb80: mov    ebx,eax
    0x214cb82: lea    rbp,[rsp+0x40]
    0x214cb87: lea    rsi,[rsp+0x8]
    0x214cb8c: mov    rdi,rbp
    0x214cb8f: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x214cb94: mov    ecx,0x1
    0x214cb99: mov    rdi,r12
    0x214cb9c: mov    esi,ebx
    0x214cb9e: mov    rdx,rbp
    0x214cba1: call   1f5b0d0 <GameCore::AI::Military::StartMilitaryOperation(unsigned int, GameCore::PlotCoord, bool)@plt>
    0x214cba6: mov    rbp,rax
    0x214cba9: test   rbp,rbp
    0x214cbac: jne    214cc03
    0x214cbae: mov    rdi,r12
    0x214cbb1: call   1eaafe0 <GameCore::AI::Military::EvaluateNewOps()@plt>
    0x214cbb6: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x214cbbb: mov    rdi,rax
    0x214cbbe: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x214cbc3: mov    rdi,rax
    0x214cbc6: call   1f4b450 <GameCore::AI::GlobalAi::WaitForJobs()@plt>
    0x214cbcb: mov    rdi,QWORD PTR [rsp+0x20]
    0x214cbd0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x214cbd5: mov    ebx,eax
    0x214cbd7: lea    rbp,[rsp+0x38]
    0x214cbdc: lea    rsi,[rsp+0x8]
    0x214cbe1: mov    rdi,rbp
    0x214cbe4: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x214cbe9: mov    ecx,0x1
    0x214cbee: mov    rdi,r12
    0x214cbf1: mov    esi,ebx
    0x214cbf3: mov    rdx,rbp
    0x214cbf6: call   1f5b0d0 <GameCore::AI::Military::StartMilitaryOperation(unsigned int, GameCore::PlotCoord, bool)@plt>
    0x214cbfb: mov    rbp,rax
    0x214cbfe: test   rbp,rbp
    0x214cc01: je     214cc35
    0x214cc03: lea    rsi,[rsp+0x8]
    0x214cc08: lea    rdx,[rsp+0x28]
    0x214cc0d: mov    rdi,rbp
    0x214cc10: call   1efebb0 <GameCore::AI::Operation::Operation::SetTargetAndRallyPoints(GameCore::PlotCoord const&, GameCore::PlotCoord const&)@plt>
    0x214cc15: mov    rdi,rbp
    0x214cc18: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x214cc1d: cmp    eax,0xffffffff
    0x214cc20: jne    214cc4c
    0x214cc22: mov    rdi,QWORD PTR [rsp+0x30]
    0x214cc27: test   rdi,rdi
    0x214cc2a: je     214cc3f
    0x214cc2c: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x214cc31: mov    esi,eax
    0x214cc33: jmp    214cc44
    0x214cc35: mov    eax,0xffffffff
    0x214cc3a: jmp    214ccd8
    0x214cc3f: mov    esi,0xffffffff
    0x214cc44: mov    rdi,rbp
    0x214cc47: call   1f441e0 <GameCore::AI::Operation::Operation::SetEnemyPlayer(GameCore::PlayerTypes)@plt>
    0x214cc4c: mov    rdi,rbp
    0x214cc4f: call   1f28410 <GameCore::AI::Operation::Operation::ForceReadiness()@plt>
    0x214cc54: mov    rdi,QWORD PTR [r12+0x98]
    0x214cc5c: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x214cc61: mov    rbx,rax
    0x214cc64: mov    rdi,rbp
    0x214cc67: call   1e654a0 <GameCore::AI::Operation::Operation::GetTreeManagerId() const@plt>
    0x214cc6c: mov    rdi,rbx
    0x214cc6f: mov    esi,eax
    0x214cc71: call   1e00090 <GameCore::AI::BehaviorTree::Manager::FindById(unsigned int)@plt>
    0x214cc76: mov    rbx,rax
    0x214cc79: test   rbx,rbx
    0x214cc7c: je     214ccd0
    0x214cc7e: lea    r14,[rsp+0x68]
    0x214cc83: mov    rdi,r14
    0x214cc86: call   1eb9b30 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis()@plt>
    0x214cc8b: mov    DWORD PTR [rsp+0x70],0x3e8
    0x214cc93: mov    rdi,rbx
    0x214cc96: mov    rsi,r14
    0x214cc99: call   1e487e0 <GameCore::AI::BehaviorTree::BehaviorTree::AssignTrigger(GameCore::AI::GameModifierAnalysis const&)@plt>
    0x214cc9e: lea    rsi,[rip+0xcde944]        # 2e2b5e9 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x429>
    0x214cca5: lea    rdi,[rsp+0x10]
    0x214ccaa: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x214ccaf: lea    rsi,[rsp+0x10]
    0x214ccb4: mov    rdi,rbx
    0x214ccb7: call   1eb44c0 <GameCore::AI::BehaviorTree::BehaviorTree::ChangeOwnerName(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x214ccbc: lea    rdi,[rsp+0x10]
    0x214ccc1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x214ccc6: lea    rdi,[rsp+0x68]
    0x214cccb: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x214ccd0: mov    rdi,rbp
    0x214ccd3: call   1e0b8c0 <GameCore::AI::Operation::Operation::GetControlId() const@plt>
    0x214ccd8: add    rsp,0x148
    0x214ccdf: pop    rbx
    0x214cce0: pop    r12
    0x214cce2: pop    r13
    0x214cce4: pop    r14
    0x214cce6: pop    r15
    0x214cce8: pop    rbp
    0x214cce9: ret
    0x214ccea: mov    rbx,rax
    0x214cced: lea    rdi,[rsp+0x10]
    0x214ccf2: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x214ccf7: jmp    214ccfe
    0x214ccf9: jmp    214ccfb
    0x214ccfb: mov    rbx,rax
    0x214ccfe: lea    rdi,[rsp+0x68]
    0x214cd03: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x214cd08: mov    rdi,rbx
    0x214cd0b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x214c970";
}
// XP2 pending 0x214cd10
GameCore::IDType GameCore::AI::Military::StartScriptedOperation(const char * operationName, GameCore::PlayerTypes enemy) {
    /* XP2 assembly
    0x214cd10: push   r15
    0x214cd12: push   r14
    0x214cd14: push   r12
    0x214cd16: push   rbx
    0x214cd17: sub    rsp,0xf8
    0x214cd1e: mov    r15,rsi
    0x214cd21: mov    r14,rdi
    0x214cd24: mov    rdi,r15
    0x214cd27: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x214cd2c: mov    ebx,eax
    0x214cd2e: lea    r12,[rsp+0x10]
    0x214cd33: mov    rdi,r12
    0x214cd36: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x214cd3b: mov    ecx,0x1
    0x214cd40: mov    rdi,r14
    0x214cd43: mov    esi,ebx
    0x214cd45: mov    rdx,r12
    0x214cd48: call   1f5b0d0 <GameCore::AI::Military::StartMilitaryOperation(unsigned int, GameCore::PlotCoord, bool)@plt>
    0x214cd4d: mov    r12,rax
    0x214cd50: test   r12,r12
    0x214cd53: jne    214cda7
    0x214cd55: mov    rdi,r14
    0x214cd58: call   1eaafe0 <GameCore::AI::Military::EvaluateNewOps()@plt>
    0x214cd5d: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x214cd62: mov    rdi,rax
    0x214cd65: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x214cd6a: mov    rdi,rax
    0x214cd6d: call   1f4b450 <GameCore::AI::GlobalAi::WaitForJobs()@plt>
    0x214cd72: mov    rdi,r15
    0x214cd75: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x214cd7a: mov    ebx,eax
    0x214cd7c: lea    r15,[rsp+0x8]
    0x214cd81: mov    rdi,r15
    0x214cd84: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x214cd89: mov    ecx,0x1
    0x214cd8e: mov    rdi,r14
    0x214cd91: mov    esi,ebx
    0x214cd93: mov    rdx,r15
    0x214cd96: call   1f5b0d0 <GameCore::AI::Military::StartMilitaryOperation(unsigned int, GameCore::PlotCoord, bool)@plt>
    0x214cd9b: mov    r12,rax
    0x214cd9e: test   r12,r12
    0x214cda1: je     214ce3b
    0x214cda7: mov    rdi,r12
    0x214cdaa: call   1f28410 <GameCore::AI::Operation::Operation::ForceReadiness()@plt>
    0x214cdaf: mov    rdi,QWORD PTR [r14+0x98]
    0x214cdb6: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x214cdbb: mov    rbx,rax
    0x214cdbe: mov    rdi,r12
    0x214cdc1: call   1e654a0 <GameCore::AI::Operation::Operation::GetTreeManagerId() const@plt>
    0x214cdc6: mov    rdi,rbx
    0x214cdc9: mov    esi,eax
    0x214cdcb: call   1e00090 <GameCore::AI::BehaviorTree::Manager::FindById(unsigned int)@plt>
    0x214cdd0: mov    r14,rax
    0x214cdd3: test   r14,r14
    0x214cdd6: je     214ce24
    0x214cdd8: lea    rbx,[rsp+0x18]
    0x214cddd: mov    rdi,rbx
    0x214cde0: call   1eb9b30 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis()@plt>
    0x214cde5: mov    DWORD PTR [rsp+0x20],0x3e8
    0x214cded: mov    rdi,r14
    0x214cdf0: mov    rsi,rbx
    0x214cdf3: call   1e487e0 <GameCore::AI::BehaviorTree::BehaviorTree::AssignTrigger(GameCore::AI::GameModifierAnalysis const&)@plt>
    0x214cdf8: lea    rsi,[rip+0xcde7ea]        # 2e2b5e9 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x429>
    0x214cdff: mov    rdi,rsp
    0x214ce02: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x214ce07: mov    rsi,rsp
    0x214ce0a: mov    rdi,r14
    0x214ce0d: call   1eb44c0 <GameCore::AI::BehaviorTree::BehaviorTree::ChangeOwnerName(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x214ce12: mov    rdi,rsp
    0x214ce15: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x214ce1a: lea    rdi,[rsp+0x18]
    0x214ce1f: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x214ce24: mov    rdi,r12
    0x214ce27: call   1e0b8c0 <GameCore::AI::Operation::Operation::GetControlId() const@plt>
    0x214ce2c: add    rsp,0xf8
    0x214ce33: pop    rbx
    0x214ce34: pop    r12
    0x214ce36: pop    r14
    0x214ce38: pop    r15
    0x214ce3a: ret
    0x214ce3b: mov    eax,0xffffffff
    0x214ce40: jmp    214ce2c
    0x214ce42: mov    rbx,rax
    0x214ce45: mov    rdi,rsp
    0x214ce48: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x214ce4d: jmp    214ce54
    0x214ce4f: jmp    214ce51
    0x214ce51: mov    rbx,rax
    0x214ce54: lea    rdi,[rsp+0x18]
    0x214ce59: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x214ce5e: mov    rdi,rbx
    0x214ce61: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x214cd10";
}
// XP2 pending 0x214ce70
void GameCore::AI::Military::SetScriptedTargetAndRally(GameCore::IDType operationId, int targetPlotIndex, int rallyPlotIndex) {
    /* XP2 assembly
    0x214ce70: push   rbp
    0x214ce71: push   r15
    0x214ce73: push   r14
    0x214ce75: push   r13
    0x214ce77: push   r12
    0x214ce79: push   rbx
    0x214ce7a: sub    rsp,0x48
    0x214ce7e: mov    r13d,ecx
    0x214ce81: mov    r12d,edx
    0x214ce84: mov    r14d,esi
    0x214ce87: mov    rbp,rdi
    0x214ce8a: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x214ce8f: mov    rcx,QWORD PTR [rax]
    0x214ce92: mov    rdi,rax
    0x214ce95: mov    esi,r12d
    0x214ce98: call   QWORD PTR [rcx+0x48]
    0x214ce9b: test   rax,rax
    0x214ce9e: mov    QWORD PTR [rsp+0x20],rax
    0x214cea3: lea    rdi,[rsp+0x18]
    0x214cea8: je     214ceb4
    0x214ceaa: mov    rsi,rax
    0x214cead: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x214ceb2: jmp    214ceb9
    0x214ceb4: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x214ceb9: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x214cebe: mov    rcx,QWORD PTR [rax]
    0x214cec1: mov    rdi,rax
    0x214cec4: mov    esi,r13d
    0x214cec7: call   QWORD PTR [rcx+0x48]
    0x214ceca: lea    rdi,[rsp+0x10]
    0x214cecf: test   rax,rax
    0x214ced2: je     214cede
    0x214ced4: mov    rsi,rax
    0x214ced7: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x214cedc: jmp    214cee3
    0x214cede: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x214cee3: mov    rdi,QWORD PTR [rbp+0x98]
    0x214ceea: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x214ceef: mov    rbx,rax
    0x214cef2: mov    rdi,rbx
    0x214cef5: mov    esi,r12d
    0x214cef8: call   1f29c80 <GameCore::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x214cefd: test   al,al
    0x214ceff: je     214cf14
    0x214cf01: mov    rdi,rbx
    0x214cf04: mov    esi,r13d
    0x214cf07: call   1f29c80 <GameCore::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x214cf0c: test   al,al
    0x214cf0e: jne    214d06c
    0x214cf14: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x214cf19: mov    rdi,rax
    0x214cf1c: call   1fb0c90 <GameCore::Game::Instance::EditMap()@plt>
    0x214cf21: mov    rdi,rax
    0x214cf24: call   1e8baf0 <GameCore::Map::Instance::EditPlayerVisibility()@plt>
    0x214cf29: mov    ebx,r12d
    0x214cf2c: mov    DWORD PTR [rsp+0x8],ebx
    0x214cf30: mov    r12,rax
    0x214cf33: mov    rdi,QWORD PTR [rbp+0x98]
    0x214cf3a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x214cf3f: mov    DWORD PTR [rsp+0xc],r14d
    0x214cf44: mov    r14d,eax
    0x214cf47: lea    r15,[rsp+0x40]
    0x214cf4c: mov    rdi,r15
    0x214cf4f: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x214cf54: mov    ecx,0x1
    0x214cf59: mov    r8d,0xffffffff
    0x214cf5f: mov    r9d,0x0
    0x214cf65: mov    rdi,r12
    0x214cf68: mov    esi,r14d
    0x214cf6b: mov    edx,ebx
    0x214cf6d: push   r15
    0x214cf6f: push   0x1
    0x214cf71: push   0xffffffffffffffff
    0x214cf73: push   0x0
    0x214cf75: call   1eb4310 <GameCore::Map::Player::Visibility::Manager::ChangeVisibilityCount(GameCore::PlayerTypes, int, int, GameCore::HiddenVisibilityTypes, bool, bool, int, int, GameCore::Player::ComponentID)@plt>
    0x214cf7a: add    rsp,0x20
    0x214cf7e: mov    rdi,QWORD PTR [rbp+0x98]
    0x214cf85: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x214cf8a: mov    ebx,eax
    0x214cf8c: lea    r14,[rsp+0x38]
    0x214cf91: mov    rdi,r14
    0x214cf94: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x214cf99: mov    ecx,0x1
    0x214cf9e: mov    r8d,0xffffffff
    0x214cfa4: mov    r9d,0x0
    0x214cfaa: mov    rdi,r12
    0x214cfad: mov    esi,ebx
    0x214cfaf: mov    edx,r13d
    0x214cfb2: push   r14
    0x214cfb4: push   0x1
    0x214cfb6: push   0xffffffffffffffff
    0x214cfb8: push   0x0
    0x214cfba: call   1eb4310 <GameCore::Map::Player::Visibility::Manager::ChangeVisibilityCount(GameCore::PlayerTypes, int, int, GameCore::HiddenVisibilityTypes, bool, bool, int, int, GameCore::Player::ComponentID)@plt>
    0x214cfbf: add    rsp,0x20
    0x214cfc3: mov    rdi,QWORD PTR [rbp+0x98]
    0x214cfca: call   1f84000 <GameCore::Player::Instance::EditTargets()@plt>
    0x214cfcf: mov    esi,0x4
    0x214cfd4: mov    rdi,rax
    0x214cfd7: call   1fb9088 <GameCore::AI::Targets::UpdateKnowledgeBase(GameCore::AI::Control::ControlPriority)@plt>
    0x214cfdc: mov    rdi,QWORD PTR [rbp+0x98]
    0x214cfe3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x214cfe8: mov    ebx,eax
    0x214cfea: lea    r14,[rsp+0x30]
    0x214cfef: mov    rdi,r14
    0x214cff2: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x214cff7: mov    ecx,0xffffffff
    0x214cffc: mov    r8d,0xffffffff
    0x214d002: mov    r9d,0x0
    0x214d008: mov    rdi,r12
    0x214d00b: mov    esi,ebx
    0x214d00d: mov    edx,DWORD PTR [rsp+0x8]
    0x214d011: push   r14
    0x214d013: push   0x1
    0x214d015: push   0xffffffffffffffff
    0x214d017: push   0x0
    0x214d019: call   1eb4310 <GameCore::Map::Player::Visibility::Manager::ChangeVisibilityCount(GameCore::PlayerTypes, int, int, GameCore::HiddenVisibilityTypes, bool, bool, int, int, GameCore::Player::ComponentID)@plt>
    0x214d01e: add    rsp,0x20
    0x214d022: mov    rdi,QWORD PTR [rbp+0x98]
    0x214d029: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x214d02e: mov    ebx,eax
    0x214d030: lea    r14,[rsp+0x28]
    0x214d035: mov    rdi,r14
    0x214d038: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x214d03d: mov    ecx,0xffffffff
    0x214d042: mov    r8d,0xffffffff
    0x214d048: mov    r9d,0x0
    0x214d04e: mov    rdi,r12
    0x214d051: mov    esi,ebx
    0x214d053: mov    edx,r13d
    0x214d056: push   r14
    0x214d058: mov    r14d,DWORD PTR [rsp+0x14]
    0x214d05d: push   0x1
    0x214d05f: push   0xffffffffffffffff
    0x214d061: push   0x0
    0x214d063: call   1eb4310 <GameCore::Map::Player::Visibility::Manager::ChangeVisibilityCount(GameCore::PlayerTypes, int, int, GameCore::HiddenVisibilityTypes, bool, bool, int, int, GameCore::Player::ComponentID)@plt>
    0x214d068: add    rsp,0x20
    0x214d06c: add    rbp,0x1c0
    0x214d073: mov    rdi,rbp
    0x214d076: mov    esi,r14d
    0x214d079: call   1ed03b0 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::Find(unsigned int) const@plt>
    0x214d07e: mov    rbx,rax
    0x214d081: test   rbx,rbx
    0x214d084: je     214d0c5
    0x214d086: lea    rsi,[rsp+0x18]
    0x214d08b: lea    rdx,[rsp+0x10]
    0x214d090: mov    rdi,rbx
    0x214d093: call   1efebb0 <GameCore::AI::Operation::Operation::SetTargetAndRallyPoints(GameCore::PlotCoord const&, GameCore::PlotCoord const&)@plt>
    0x214d098: mov    rdi,rbx
    0x214d09b: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x214d0a0: cmp    eax,0xffffffff
    0x214d0a3: jne    214d0c5
    0x214d0a5: mov    rdi,QWORD PTR [rsp+0x20]
    0x214d0aa: test   rdi,rdi
    0x214d0ad: je     214d0b8
    0x214d0af: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x214d0b4: mov    esi,eax
    0x214d0b6: jmp    214d0bd
    0x214d0b8: mov    esi,0xffffffff
    0x214d0bd: mov    rdi,rbx
    0x214d0c0: call   1f441e0 <GameCore::AI::Operation::Operation::SetEnemyPlayer(GameCore::PlayerTypes)@plt>
    0x214d0c5: add    rsp,0x48
    0x214d0c9: pop    rbx
    0x214d0ca: pop    r12
    0x214d0cc: pop    r13
    0x214d0ce: pop    r14
    0x214d0d0: pop    r15
    0x214d0d2: pop    rbp
    0x214d0d3: ret
    */
    throw "TODO: reconstruct 0x214ce70";
}
// XP2 pending 0x214d0e0
void GameCore::AI::Military::SetScriptedOperationReady(GameCore::IDType operationId) {
    /* XP2 assembly
    0x214d0e0: push   rax
    0x214d0e1: add    rdi,0x1c0
    0x214d0e8: call   1ed03b0 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::Find(unsigned int) const@plt>
    0x214d0ed: test   rax,rax
    0x214d0f0: je     214d0fb
    0x214d0f2: mov    rdi,rax
    0x214d0f5: pop    rax
    0x214d0f6: jmp    1f28410 <GameCore::AI::Operation::Operation::ForceReadiness()@plt>
    0x214d0fb: pop    rax
    0x214d0fc: ret
    */
    throw "TODO: reconstruct 0x214d0e0";
}
// XP2 pending 0x214d100
void GameCore::AI::Military::AddUnitToScriptedOperation(GameCore::IDType operationId, GameCore::IDType unitId) {
    /* XP2 assembly
    0x214d100: push   rbp
    0x214d101: push   r14
    0x214d103: push   rbx
    0x214d104: mov    r14d,edx
    0x214d107: mov    rbp,rdi
    0x214d10a: lea    rdi,[rbp+0x1c0]
    0x214d111: call   1ed03b0 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::Find(unsigned int) const@plt>
    0x214d116: mov    rbx,rax
    0x214d119: mov    rdi,QWORD PTR [rbp+0x98]
    0x214d120: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x214d125: mov    rdi,rax
    0x214d128: mov    esi,r14d
    0x214d12b: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x214d130: test   rbx,rbx
    0x214d133: je     214d147
    0x214d135: test   rax,rax
    0x214d138: je     214d147
    0x214d13a: xor    edx,edx
    0x214d13c: mov    rdi,rbx
    0x214d13f: mov    rsi,rax
    0x214d142: call   1ed2800 <GameCore::AI::Operation::Operation::AssignToTeam(GameCore::Unit::Instance*, unsigned int)@plt>
    0x214d147: pop    rbx
    0x214d148: pop    r14
    0x214d14a: pop    rbp
    0x214d14b: ret
    */
    throw "TODO: reconstruct 0x214d100";
}
// XP2 pending 0x214d150
void GameCore::AI::Military::ScriptForceUpdateTargets() {
    /* XP2 assembly
    0x214d150: push   rax
    0x214d151: mov    rdi,QWORD PTR [rdi+0x98]
    0x214d158: call   1f84000 <GameCore::Player::Instance::EditTargets()@plt>
    0x214d15d: mov    rdi,rax
    0x214d160: pop    rax
    0x214d161: jmp    1ec0450 <GameCore::AI::Targets::CollectTargets()@plt>
    */
    throw "TODO: reconstruct 0x214d150";
}
// XP2 pending 0x214d170
FAutoArchive * GameCore::AI::Military::CreateOperation(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData) {
    /* XP2 assembly
    0x214d170: push   r15
    0x214d172: push   r14
    0x214d174: push   rbx
    0x214d175: sub    rsp,0x10
    0x214d179: mov    r14,rsi
    0x214d17c: call   1eb8360 <FAutoArchiveHeader::GetID() const@plt>
    0x214d181: lea    r15,[rsp+0x8]
    0x214d186: mov    rdi,r15
    0x214d189: mov    rsi,rax
    0x214d18c: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x214d191: mov    rdi,r15
    0x214d194: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x214d199: mov    edi,eax
    0x214d19b: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x214d1a0: mov    rdi,rax
    0x214d1a3: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x214d1a8: lea    rbx,[rax+0x1c0]
    0x214d1af: mov    rdi,r15
    0x214d1b2: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x214d1b7: mov    rdi,rbx
    0x214d1ba: mov    esi,eax
    0x214d1bc: call   1e3c5a0 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::AddAt(unsigned int)@plt>
    0x214d1c1: mov    rbx,rax
    0x214d1c4: test   rbx,rbx
    0x214d1c7: je     214d1ee
    0x214d1c9: mov    rdi,rbx
    0x214d1cc: call   1fab9c0 <GameCore::AI::Operation::Operation::GetAutoArchive()@plt>
    0x214d1d1: mov    rdi,rax
    0x214d1d4: mov    rsi,r14
    0x214d1d7: call   1f9a130 <FAutoArchive::load(Serialization::IStream&)@plt>
    0x214d1dc: mov    rdi,rbx
    0x214d1df: call   1f4ca70 <GameCore::AI::Operation::Operation::InitializeTeamDefs()@plt>
    0x214d1e4: mov    rdi,rbx
    0x214d1e7: call   1fab9c0 <GameCore::AI::Operation::Operation::GetAutoArchive()@plt>
    0x214d1ec: jmp    214d1f0
    0x214d1ee: xor    eax,eax
    0x214d1f0: add    rsp,0x10
    0x214d1f4: pop    rbx
    0x214d1f5: pop    r14
    0x214d1f7: pop    r15
    0x214d1f9: ret
    */
    throw "TODO: reconstruct 0x214d170";
}
// XP2 pending 0x214d200
bool GameCore::AI::Military::DestroyOperation(FAutoArchiveHeader & destroyArchive) {
    /* XP2 assembly
    0x214d200: push   r14
    0x214d202: push   rbx
    0x214d203: push   rax
    0x214d204: call   1eb8360 <FAutoArchiveHeader::GetID() const@plt>
    0x214d209: mov    r14,rsp
    0x214d20c: mov    rdi,r14
    0x214d20f: mov    rsi,rax
    0x214d212: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x214d217: mov    rdi,r14
    0x214d21a: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x214d21f: mov    edi,eax
    0x214d221: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x214d226: mov    rdi,rax
    0x214d229: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x214d22e: mov    rbx,rax
    0x214d231: add    rbx,0x1c0
    0x214d238: mov    rdi,r14
    0x214d23b: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x214d240: mov    rdi,rbx
    0x214d243: mov    esi,eax
    0x214d245: call   1ed03b0 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::Find(unsigned int) const@plt>
    0x214d24a: test   rax,rax
    0x214d24d: je     214d265
    0x214d24f: mov    rdi,rsp
    0x214d252: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x214d257: mov    rdi,rbx
    0x214d25a: mov    esi,eax
    0x214d25c: call   1e05320 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::Remove(unsigned int)@plt>
    0x214d261: mov    al,0x1
    0x214d263: jmp    214d267
    0x214d265: xor    eax,eax
    0x214d267: add    rsp,0x8
    0x214d26b: pop    rbx
    0x214d26c: pop    r14
    0x214d26e: ret
    */
    throw "TODO: reconstruct 0x214d200";
}
// XP2 pending 0x2146360
void GameCore::AI::Military::InitArchive() {
    /* XP2 assembly
    0x2146360: push   r14
    0x2146362: push   rbx
    0x2146363: push   rax
    0x2146364: mov    rbx,rdi
    0x2146367: mov    rdi,QWORD PTR [rbx+0x98]
    0x214636e: call   1f76070 <GameCore::Player::Instance::IsParticipant() const@plt>
    0x2146373: test   al,al
    0x2146375: je     21463a7
    0x2146377: mov    rdi,QWORD PTR [rbx+0x98]
    0x214637e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2146383: mov    r14,rsp
    0x2146386: xor    edx,edx
    0x2146388: mov    ecx,0x37
    0x214638d: mov    rdi,r14
    0x2146390: mov    esi,eax
    0x2146392: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x2146397: mov    rdi,r14
    0x214639a: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x214639f: mov    rdi,rbx
    0x21463a2: mov    rsi,rax
    0x21463a5: jmp    21463af
    0x21463a7: mov    esi,0xffffffff
    0x21463ac: mov    rdi,rbx
    0x21463af: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x21463b4: mov    rdi,rbx
    0x21463b7: call   1f2dd40 <FAutoArchive::getHeader()@plt>
    0x21463bc: mov    esi,0x4
    0x21463c1: mov    rdi,rax
    0x21463c4: call   1f89570 <FAutoArchiveHeader::SetPriority(unsigned char)@plt>
    0x21463c9: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21463ce: mov    rbx,QWORD PTR [rax]
    0x21463d1: lea    rdx,[rip+0xce522c]        # 2e2b604 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x444>
    0x21463d8: lea    r8,[rip+0xce5048]        # 2e2b427 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x267>
    0x21463df: mov    esi,0xad8594cc
    0x21463e4: xor    ecx,ecx
    0x21463e6: mov    rdi,rax
    0x21463e9: call   QWORD PTR [rbx+0x40]
    0x21463ec: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21463f1: mov    rbx,rax
    0x21463f4: mov    rax,QWORD PTR [rbx]
    0x21463f7: mov    r14,QWORD PTR [rax+0x28]
    0x21463fb: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2146400: mov    rcx,QWORD PTR [rax]
    0x2146403: mov    esi,0x10b39140
    0x2146408: mov    rdi,rax
    0x214640b: call   QWORD PTR [rcx+0x20]
    0x214640e: movzx  edx,al
    0x2146411: mov    esi,0xad8594cc
    0x2146416: mov    rdi,rbx
    0x2146419: call   r14
    0x214641c: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2146421: mov    rbx,QWORD PTR [rax]
    0x2146424: lea    rdx,[rip+0xce5219]        # 2e2b644 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x484>
    0x214642b: lea    r8,[rip+0xce5079]        # 2e2b4ab <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x2eb>
    0x2146432: mov    esi,0x54e4b54b
    0x2146437: xor    ecx,ecx
    0x2146439: mov    rdi,rax
    0x214643c: call   QWORD PTR [rbx+0x40]
    0x214643f: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2146444: mov    rbx,rax
    0x2146447: mov    rax,QWORD PTR [rbx]
    0x214644a: mov    r14,QWORD PTR [rax+0x28]
    0x214644e: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2146453: mov    rcx,QWORD PTR [rax]
    0x2146456: mov    esi,0x54e4b54b
    0x214645b: mov    rdi,rax
    0x214645e: call   QWORD PTR [rcx+0x20]
    0x2146461: movzx  edx,al
    0x2146464: mov    esi,0x54e4b54b
    0x2146469: mov    rdi,rbx
    0x214646c: call   r14
    0x214646f: add    rsp,0x8
    0x2146473: pop    rbx
    0x2146474: pop    r14
    0x2146476: ret
    */
    throw "TODO: reconstruct 0x2146360";
}
// XP2 pending 0x2145be0
void GameCore::AI::Military::InitializeLists(const GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x2145be0: push   rbp
    0x2145be1: push   r15
    0x2145be3: push   r14
    0x2145be5: push   r13
    0x2145be7: push   r12
    0x2145be9: push   rbx
    0x2145bea: sub    rsp,0x188
    0x2145bf1: mov    r14,rsi
    0x2145bf4: mov    r15,rdi
    0x2145bf7: mov    BYTE PTR [r15+0x128],0x0
    0x2145bff: mov    rdi,r14
    0x2145c02: call   1f7cfc0 <GameCore::AI::GlobalAi::HasAiPersonality(GameCore::Player::Instance const*)@plt>
    0x2145c07: test   al,al
    0x2145c09: je     2145fcb
    0x2145c0f: mov    rdi,r14
    0x2145c12: call   1f82820 <GameCore::AI::GlobalAi::GetLeaderType(GameCore::Player::Instance const*)@plt>
    0x2145c17: mov    ebx,eax
    0x2145c19: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2145c1e: mov    rdi,rax
    0x2145c21: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2145c26: mov    rbp,rax
    0x2145c29: cmp    ebx,0xffffffff
    0x2145c2c: je     2145db6
    0x2145c32: call   1f50f90 <GameCore::Definitions::GetLeaderDefinitions()@plt>
    0x2145c37: mov    rdi,rax
    0x2145c3a: mov    esi,ebx
    0x2145c3c: call   1f8e8b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::At(unsigned int) const@plt>
    0x2145c41: mov    rbx,rax
    0x2145c44: mov    rdi,rbx
    0x2145c47: call   1e61160 <GameCore::Definition::Leader::GetLeaderType() const@plt>
    0x2145c4c: mov    QWORD PTR [rsp+0x18],rax
    0x2145c51: mov    rdi,rbp
    0x2145c54: call   1e02760 <GameCore::AI::GlobalAi::GetOperationsHandler()@plt>
    0x2145c59: mov    QWORD PTR [rsp+0x10],rax
    0x2145c5e: lea    rdi,[r15+0x148]
    0x2145c65: call   1e58f20 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x2145c6a: mov    r12,rax
    0x2145c6d: mov    rdi,r14
    0x2145c70: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x2145c75: mov    r13d,eax
    0x2145c78: mov    rdi,r14
    0x2145c7b: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x2145c80: mov    rdi,QWORD PTR [rsp+0x10]
    0x2145c85: mov    rsi,r12
    0x2145c88: mov    r12,QWORD PTR [rsp+0x18]
    0x2145c8d: mov    rdx,r12
    0x2145c90: mov    ecx,r13d
    0x2145c93: mov    r8d,eax
    0x2145c96: call   1eb4050 <GameCore::AI::Lists::Handler<int>::ExecuteLeaderQuery(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x2145c9b: mov    rdi,rbp
    0x2145c9e: mov    r13,rbp
    0x2145ca1: mov    QWORD PTR [rsp+0x28],r13
    0x2145ca6: call   1ee0ec0 <GameCore::AI::GlobalAi::GetPerWarOperationsHandler()@plt>
    0x2145cab: mov    QWORD PTR [rsp+0x10],rax
    0x2145cb0: lea    rdi,[r15+0x170]
    0x2145cb7: call   1e58f20 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x2145cbc: mov    QWORD PTR [rsp+0x20],rax
    0x2145cc1: mov    rdi,r14
    0x2145cc4: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x2145cc9: mov    ebp,eax
    0x2145ccb: mov    rdi,r14
    0x2145cce: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x2145cd3: mov    rdi,QWORD PTR [rsp+0x10]
    0x2145cd8: mov    rsi,QWORD PTR [rsp+0x20]
    0x2145cdd: mov    rdx,r12
    0x2145ce0: mov    ecx,ebp
    0x2145ce2: mov    r8d,eax
    0x2145ce5: call   1eb4050 <GameCore::AI::Lists::Handler<int>::ExecuteLeaderQuery(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x2145cea: mov    rdi,r13
    0x2145ced: call   1e6bbe0 <GameCore::AI::GlobalAi::GetUnitPreferenceHandler()@plt>
    0x2145cf2: mov    QWORD PTR [rsp+0x10],rax
    0x2145cf7: lea    rdi,[r15+0x3e0]
    0x2145cfe: call   1f5a200 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x2145d03: mov    r13,rax
    0x2145d06: mov    rdi,r14
    0x2145d09: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x2145d0e: mov    ebp,eax
    0x2145d10: mov    rdi,r14
    0x2145d13: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x2145d18: mov    rdi,QWORD PTR [rsp+0x10]
    0x2145d1d: mov    rsi,r13
    0x2145d20: mov    rdx,r12
    0x2145d23: mov    ecx,ebp
    0x2145d25: mov    r8d,eax
    0x2145d28: call   1ef7e20 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::ExecuteLeaderQuery(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x2145d2d: mov    rdi,QWORD PTR [rsp+0x28]
    0x2145d32: call   1f59070 <GameCore::AI::GlobalAi::GetScoutUseHandler()@plt>
    0x2145d37: mov    r12,rax
    0x2145d3a: lea    rdi,[r15+0x458]
    0x2145d41: call   1e21170 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void>, GameCore::AI::Military>::edit()@plt>
    0x2145d46: mov    rdi,rax
    0x2145d49: call   1ec7540 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void>::edit()@plt>
    0x2145d4e: mov    r13,rax
    0x2145d51: mov    rdi,r14
    0x2145d54: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x2145d59: mov    ebp,eax
    0x2145d5b: mov    rdi,r14
    0x2145d5e: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x2145d63: mov    rdi,r12
    0x2145d66: mov    rsi,r13
    0x2145d69: mov    rdx,QWORD PTR [rsp+0x18]
    0x2145d6e: mov    ecx,ebp
    0x2145d70: mov    r8d,eax
    0x2145d73: call   1ef7e20 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::ExecuteLeaderQuery(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x2145d78: lea    r14,[rip+0xce5876]        # 2e2b5f5 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x435>
    0x2145d7f: test   rbx,rbx
    0x2145d82: je     2145e86
    0x2145d88: nop    DWORD PTR [rax+rax*1+0x0]
    0x2145d90: mov    rdi,rbx
    0x2145d93: call   1e857b0 <GameCore::Definition::Leader::GetOperationList() const@plt>
    0x2145d98: mov    rdi,rbx
    0x2145d9b: test   rax,rax
    0x2145d9e: jne    2145e7e
    0x2145da4: call   1e6ce50 <GameCore::Definition::Leader::GetInheritLeaderReference() const@plt>
    0x2145da9: mov    rbx,rax
    0x2145dac: test   rbx,rbx
    0x2145daf: jne    2145d90
    0x2145db1: jmp    2145e86
    0x2145db6: lea    rdi,[r15+0x148]
    0x2145dbd: call   1e58f20 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x2145dc2: mov    rbx,rax
    0x2145dc5: call   1ed3bd0 <GameCore::Definitions::GetAiOperationTypeDefinitions()@plt>
    0x2145dca: mov    rdi,rax
    0x2145dcd: call   1f5a900 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::GetCount() const@plt>
    0x2145dd2: mov    DWORD PTR [rsp],0x0
    0x2145dd9: mov    rdx,rsp
    0x2145ddc: mov    rdi,rbx
    0x2145ddf: mov    esi,eax
    0x2145de1: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x2145de6: lea    rdi,[r15+0x170]
    0x2145ded: call   1e58f20 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x2145df2: mov    rbx,rax
    0x2145df5: call   1ed3bd0 <GameCore::Definitions::GetAiOperationTypeDefinitions()@plt>
    0x2145dfa: mov    rdi,rax
    0x2145dfd: call   1f5a900 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::GetCount() const@plt>
    0x2145e02: mov    DWORD PTR [rsp],0x0
    0x2145e09: mov    rdx,rsp
    0x2145e0c: mov    rdi,rbx
    0x2145e0f: mov    esi,eax
    0x2145e11: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x2145e16: lea    rdi,[r15+0x3e0]
    0x2145e1d: call   1f5a200 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x2145e22: mov    rbx,rax
    0x2145e25: call   1f1f8f0 <GameCore::Definitions::GetUnitPromotionClassDefinitions()@plt>
    0x2145e2a: mov    rdi,rax
    0x2145e2d: call   1f36d50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>::GetCount() const@plt>
    0x2145e32: mov    ebp,eax
    0x2145e34: mov    r14,rsp
    0x2145e37: xor    esi,esi
    0x2145e39: mov    rdi,r14
    0x2145e3c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2145e41: mov    rdi,rbx
    0x2145e44: mov    esi,ebp
    0x2145e46: mov    rdx,r14
    0x2145e49: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x2145e4e: lea    rdi,[r15+0x458]
    0x2145e55: call   1e21170 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void>, GameCore::AI::Military>::edit()@plt>
    0x2145e5a: mov    rbx,rax
    0x2145e5d: mov    rbp,rsp
    0x2145e60: xor    esi,esi
    0x2145e62: mov    rdi,rbp
    0x2145e65: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2145e6a: mov    rdi,rbx
    0x2145e6d: mov    rsi,rbp
    0x2145e70: call   1f0dd00 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void>::Reset(FixedPointT<8u> const&)@plt>
    0x2145e75: lea    r14,[rip+0xce5779]        # 2e2b5f5 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x435>
    0x2145e7c: jmp    2145e86
    0x2145e7e: call   1e857b0 <GameCore::Definition::Leader::GetOperationList() const@plt>
    0x2145e83: mov    r14,rax
    0x2145e86: lea    rsi,[r15+0x130]
    0x2145e8d: mov    rdi,r14
    0x2145e90: call   1f7e1e0 <GameCore::AI::Operation::Operation::InitializeDefinitionList(char const*, Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x2145e95: lea    rdi,[r15+0x198]
    0x2145e9c: call   1e58f20 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x2145ea1: mov    rbx,rax
    0x2145ea4: lea    rdi,[r15+0x158]
    0x2145eab: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2145eb0: mov    DWORD PTR [rsp],0x0
    0x2145eb7: mov    rdx,rsp
    0x2145eba: mov    rdi,rbx
    0x2145ebd: mov    esi,eax
    0x2145ebf: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x2145ec4: lea    rdi,[r15+0x408]
    0x2145ecb: call   1f5a200 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x2145ed0: mov    rbx,rax
    0x2145ed3: lea    rdi,[r15+0x3f0]
    0x2145eda: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2145edf: mov    ebp,eax
    0x2145ee1: mov    r14,rsp
    0x2145ee4: xor    esi,esi
    0x2145ee6: mov    rdi,r14
    0x2145ee9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2145eee: mov    rdi,rbx
    0x2145ef1: mov    esi,ebp
    0x2145ef3: mov    rdx,r14
    0x2145ef6: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x2145efb: lea    rdi,[r15+0x430]
    0x2145f02: call   1f5a200 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x2145f07: mov    rbx,rax
    0x2145f0a: call   1e3cf10 <GameCore::Definitions::GetPseudoYieldDefinitions()@plt>
    0x2145f0f: mov    rdi,rax
    0x2145f12: call   1f47810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::GetCount() const@plt>
    0x2145f17: mov    ebp,eax
    0x2145f19: mov    r14,rsp
    0x2145f1c: xor    esi,esi
    0x2145f1e: mov    rdi,r14
    0x2145f21: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2145f26: mov    rdi,rbx
    0x2145f29: mov    esi,ebp
    0x2145f2b: mov    rdx,r14
    0x2145f2e: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x2145f33: lea    rdi,[r15+0x5f8]
    0x2145f3a: call   1eb6440 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x2145f3f: mov    BYTE PTR [rsp],0x0
    0x2145f43: mov    rdx,rsp
    0x2145f46: mov    esi,0x40
    0x2145f4b: mov    rdi,rax
    0x2145f4e: call   1f883a0 <Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 1u, 0u> >::assign(unsigned int, bool const&)@plt>
    0x2145f53: lea    rdi,[r15+0x580]
    0x2145f5a: call   1eb6440 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x2145f5f: mov    BYTE PTR [rsp],0x0
    0x2145f63: mov    rdx,rsp
    0x2145f66: mov    esi,0x40
    0x2145f6b: mov    rdi,rax
    0x2145f6e: call   1f883a0 <Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 1u, 0u> >::assign(unsigned int, bool const&)@plt>
    0x2145f73: lea    rdi,[r15+0x500]
    0x2145f7a: call   1f5a200 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x2145f7f: mov    rbx,rax
    0x2145f82: mov    rbp,rsp
    0x2145f85: xor    esi,esi
    0x2145f87: mov    rdi,rbp
    0x2145f8a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2145f8f: mov    esi,0x40
    0x2145f94: mov    rdi,rbx
    0x2145f97: mov    rdx,rbp
    0x2145f9a: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x2145f9f: lea    rdi,[r15+0x528]
    0x2145fa6: call   1f5a200 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x2145fab: mov    rbx,rax
    0x2145fae: mov    rbp,rsp
    0x2145fb1: xor    esi,esi
    0x2145fb3: mov    rdi,rbp
    0x2145fb6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2145fbb: mov    esi,0x40
    0x2145fc0: mov    rdi,rbx
    0x2145fc3: mov    rdx,rbp
    0x2145fc6: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x2145fcb: mov    rdi,QWORD PTR [r15+0x98]
    0x2145fd2: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2145fd7: lea    rbx,[rax+0x1f8]
    0x2145fde: mov    rdx,QWORD PTR [rip+0x19da973]        # 3b20958 <GameCore::AI::Military::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x19d6c58>
    0x2145fe5: lea    rbp,[rsp+0x150]
    0x2145fed: xor    ecx,ecx
    0x2145fef: mov    rdi,rbp
    0x2145ff2: mov    rsi,r15
    0x2145ff5: call   1efdb70 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Military, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Military*, void (GameCore::AI::Military::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x2145ffa: mov    rdi,rsp
    0x2145ffd: mov    rsi,rbx
    0x2146000: mov    rdx,rbp
    0x2146003: call   1e24950 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>)@plt>
    0x2146008: lea    rdi,[r15+0xb8]
    0x214600f: mov    rsi,rsp
    0x2146012: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2146017: mov    rdi,rsp
    0x214601a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x214601f: lea    rdi,[rsp+0x150]
    0x2146027: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x214602c: mov    rdi,QWORD PTR [r15+0x98]
    0x2146033: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2146038: lea    rbx,[rax+0x1e0]
    0x214603f: lea    rbp,[rsp+0x120]
    0x2146047: mov    rdi,rbp
    0x214604a: mov    rsi,r15
    0x214604d: call   214d270 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::function<GameCore::AI::Military::InitializeLists(GameCore::Player::Instance const*)::$_3, void>(GameCore::AI::Military::InitializeLists(GameCore::Player::Instance const*)::$_3)>
    0x2146052: mov    rdi,rsp
    0x2146055: mov    rsi,rbx
    0x2146058: mov    rdx,rbp
    0x214605b: call   1e488c0 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::Subscribe(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>)@plt>
    0x2146060: lea    rdi,[r15+0xc8]
    0x2146067: mov    rsi,rsp
    0x214606a: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x214606f: mov    rdi,rsp
    0x2146072: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2146077: lea    rdi,[rsp+0x120]
    0x214607f: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2146084: mov    rdi,QWORD PTR [r15+0x98]
    0x214608b: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2146090: lea    rbx,[rax+0x258]
    0x2146097: mov    rdx,QWORD PTR [rip+0x19d18d2]        # 3b17970 <GameCore::AI::Military::UpdateOffTurn(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)+0x19cd870>
    0x214609e: lea    rbp,[rsp+0xf0]
    0x21460a6: xor    ecx,ecx
    0x21460a8: mov    rdi,rbp
    0x21460ab: mov    rsi,r15
    0x21460ae: call   1e1fcb0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)> GameCore::Message::Slot<GameCore::AI::Military, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Military*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Military::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))@plt>
    0x21460b3: mov    rdi,rsp
    0x21460b6: mov    rsi,rbx
    0x21460b9: mov    rdx,rbp
    0x21460bc: call   1e1e000 <GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::Subscribe(std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>)@plt>
    0x21460c1: lea    rdi,[r15+0xd8]
    0x21460c8: mov    rsi,rsp
    0x21460cb: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x21460d0: mov    rdi,rsp
    0x21460d3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21460d8: lea    rdi,[rsp+0xf0]
    0x21460e0: call   1e862c0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::~function()@plt>
    0x21460e5: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21460ea: mov    rdi,rax
    0x21460ed: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x21460f2: lea    rbx,[rax+0x900]
    0x21460f9: lea    rbp,[rsp+0xc0]
    0x2146101: mov    rdi,rbp
    0x2146104: mov    rsi,r15
    0x2146107: call   214d290 <std::__1::function<void (GameCore::Player::Instance*)>::function<GameCore::AI::Military::InitializeLists(GameCore::Player::Instance const*)::$_4, void>(GameCore::AI::Military::InitializeLists(GameCore::Player::Instance const*)::$_4)>
    0x214610c: mov    rdi,rsp
    0x214610f: mov    rsi,rbx
    0x2146112: mov    rdx,rbp
    0x2146115: call   1f5dc00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*)>)@plt>
    0x214611a: lea    rdi,[r15+0xe8]
    0x2146121: mov    rsi,rsp
    0x2146124: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2146129: mov    rdi,rsp
    0x214612c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2146131: lea    rdi,[rsp+0xc0]
    0x2146139: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x214613e: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2146143: mov    rdi,rax
    0x2146146: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x214614b: lea    rbx,[rax+0x2d0]
    0x2146152: mov    rdx,QWORD PTR [rip+0x19c92f7]        # 3b0f450 <GameCore::AI::Military::OnCityConquered(GameCore::PlayerTypes, GameCore::City::Instance const*)+0x19c63b0>
    0x2146159: lea    rbp,[rsp+0x90]
    0x2146161: xor    ecx,ecx
    0x2146163: mov    rdi,rbp
    0x2146166: mov    rsi,r15
    0x2146169: call   1f7a430 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)> GameCore::Message::Slot<GameCore::AI::Military, void, GameCore::PlayerTypes, GameCore::City::Instance const*>(GameCore::AI::Military*, void (GameCore::AI::Military::*)(GameCore::PlayerTypes, GameCore::City::Instance const*))@plt>
    0x214616e: mov    rdi,rsp
    0x2146171: mov    rsi,rbx
    0x2146174: mov    rdx,rbp
    0x2146177: call   1f79220 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>)@plt>
    0x214617c: lea    rdi,[r15+0xf8]
    0x2146183: mov    rsi,rsp
    0x2146186: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x214618b: mov    rdi,rsp
    0x214618e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2146193: lea    rdi,[rsp+0x90]
    0x214619b: call   1f964a0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::~function()@plt>
    0x21461a0: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21461a5: mov    rdi,rax
    0x21461a8: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x21461ad: lea    rbx,[rax+0x1878]
    0x21461b4: mov    rdx,QWORD PTR [rip+0x19dab7d]        # 3b20d38 <GameCore::AI::Military::OnPlayerConnectionChanged(GameCore::PlayerTypes)+0x19d7d48>
    0x21461bb: lea    rbp,[rsp+0x60]
    0x21461c0: xor    ecx,ecx
    0x21461c2: mov    rdi,rbp
    0x21461c5: mov    rsi,r15
    0x21461c8: call   1ef7ce0 <std::__1::function<void (GameCore::PlayerTypes)> GameCore::Message::Slot<GameCore::AI::Military, void, GameCore::PlayerTypes>(GameCore::AI::Military*, void (GameCore::AI::Military::*)(GameCore::PlayerTypes))@plt>
    0x21461cd: mov    rdi,rsp
    0x21461d0: mov    rsi,rbx
    0x21461d3: mov    rdx,rbp
    0x21461d6: call   1e6d6e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes)>)@plt>
    0x21461db: lea    rdi,[r15+0x108]
    0x21461e2: mov    rsi,rsp
    0x21461e5: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x21461ea: mov    rdi,rsp
    0x21461ed: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21461f2: lea    rdi,[rsp+0x60]
    0x21461f7: call   1f141e0 <std::__1::function<void (GameCore::PlayerTypes)>::~function()@plt>
    0x21461fc: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2146201: mov    rdi,rax
    0x2146204: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2146209: lea    rbx,[rax+0x1890]
    0x2146210: mov    rdx,QWORD PTR [rip+0x19dab21]        # 3b20d38 <GameCore::AI::Military::OnPlayerConnectionChanged(GameCore::PlayerTypes)+0x19d7d48>
    0x2146217: lea    rbp,[rsp+0x30]
    0x214621c: xor    ecx,ecx
    0x214621e: mov    rdi,rbp
    0x2146221: mov    rsi,r15
    0x2146224: call   1ef7ce0 <std::__1::function<void (GameCore::PlayerTypes)> GameCore::Message::Slot<GameCore::AI::Military, void, GameCore::PlayerTypes>(GameCore::AI::Military*, void (GameCore::AI::Military::*)(GameCore::PlayerTypes))@plt>
    0x2146229: mov    rdi,rsp
    0x214622c: mov    rsi,rbx
    0x214622f: mov    rdx,rbp
    0x2146232: call   1e6d6e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes)>)@plt>
    0x2146237: add    r15,0x118
    0x214623e: mov    rsi,rsp
    0x2146241: mov    rdi,r15
    0x2146244: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2146249: mov    rdi,rsp
    0x214624c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2146251: lea    rdi,[rsp+0x30]
    0x2146256: call   1f141e0 <std::__1::function<void (GameCore::PlayerTypes)>::~function()@plt>
    0x214625b: add    rsp,0x188
    0x2146262: pop    rbx
    0x2146263: pop    r12
    0x2146265: pop    r13
    0x2146267: pop    r14
    0x2146269: pop    r15
    0x214626b: pop    rbp
    0x214626c: ret
    0x214626d: mov    rbx,rax
    0x2146270: mov    rdi,rsp
    0x2146273: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2146278: jmp    214627d
    0x214627a: mov    rbx,rax
    0x214627d: lea    rdi,[rsp+0x30]
    0x2146282: jmp    2146299
    0x2146284: mov    rbx,rax
    0x2146287: mov    rdi,rsp
    0x214628a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x214628f: jmp    2146294
    0x2146291: mov    rbx,rax
    0x2146294: lea    rdi,[rsp+0x60]
    0x2146299: call   1f141e0 <std::__1::function<void (GameCore::PlayerTypes)>::~function()@plt>
    0x214629e: mov    rdi,rbx
    0x21462a1: call   1f76d40 <_Unwind_Resume@plt>
    0x21462a6: mov    rbx,rax
    0x21462a9: mov    rdi,rsp
    0x21462ac: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21462b1: jmp    21462b6
    0x21462b3: mov    rbx,rax
    0x21462b6: lea    rdi,[rsp+0x90]
    0x21462be: call   1f964a0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::~function()@plt>
    0x21462c3: mov    rdi,rbx
    0x21462c6: call   1f76d40 <_Unwind_Resume@plt>
    0x21462cb: mov    rbx,rax
    0x21462ce: mov    rdi,rsp
    0x21462d1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21462d6: jmp    21462db
    0x21462d8: mov    rbx,rax
    0x21462db: lea    rdi,[rsp+0xc0]
    0x21462e3: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x21462e8: mov    rdi,rbx
    0x21462eb: call   1f76d40 <_Unwind_Resume@plt>
    0x21462f0: mov    rbx,rax
    0x21462f3: mov    rdi,rsp
    0x21462f6: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21462fb: jmp    2146300
    0x21462fd: mov    rbx,rax
    0x2146300: lea    rdi,[rsp+0xf0]
    0x2146308: call   1e862c0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::~function()@plt>
    0x214630d: mov    rdi,rbx
    0x2146310: call   1f76d40 <_Unwind_Resume@plt>
    0x2146315: mov    rbx,rax
    0x2146318: mov    rdi,rsp
    0x214631b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2146320: jmp    2146325
    0x2146322: mov    rbx,rax
    0x2146325: lea    rdi,[rsp+0x120]
    0x214632d: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2146332: mov    rdi,rbx
    0x2146335: call   1f76d40 <_Unwind_Resume@plt>
    0x214633a: mov    rbx,rax
    0x214633d: mov    rdi,rsp
    0x2146340: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2146345: jmp    214634a
    0x2146347: mov    rbx,rax
    0x214634a: lea    rdi,[rsp+0x150]
    0x2146352: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x2146357: mov    rdi,rbx
    0x214635a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2145be0";
}
// XP2 pending 0x214a100
GameCore::AI::OffTurnProcessingStatus GameCore::AI::Military::UpdateOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue) {
    /* XP2 assembly
    0x214a100: push   rbp
    0x214a101: push   r15
    0x214a103: push   r14
    0x214a105: push   r13
    0x214a107: push   r12
    0x214a109: push   rbx
    0x214a10a: sub    rsp,0x48
    0x214a10e: mov    r14,rsi
    0x214a111: xor    ebp,ebp
    0x214a113: mov    QWORD PTR [rsp],rdi
    0x214a117: cmp    BYTE PTR [rdi+0x128],0x0
    0x214a11e: jne    214a34b
    0x214a124: mov    rax,QWORD PTR [rsp]
    0x214a128: mov    rdi,QWORD PTR [rax+0x98]
    0x214a12f: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x214a134: mov    rdi,rax
    0x214a137: call   1f64340 <GameCore::AI::GrandStrategic::IsDoneOffTurn() const@plt>
    0x214a13c: test   al,al
    0x214a13e: je     214a34b
    0x214a144: mov    rax,QWORD PTR [rsp]
    0x214a148: mov    rdi,QWORD PTR [rax+0x98]
    0x214a14f: call   1f0a220 <GameCore::Player::Instance::GetCultureAI()@plt>
    0x214a154: mov    rdi,rax
    0x214a157: call   1e22ff0 <GameCore::AI::CultureAi::HasAnalyzedPolicyTree() const@plt>
    0x214a15c: test   al,al
    0x214a15e: jne    214a178
    0x214a160: mov    rax,QWORD PTR [rsp]
    0x214a164: mov    rdi,QWORD PTR [rax+0x98]
    0x214a16b: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x214a170: test   al,al
    0x214a172: je     214a34b
    0x214a178: mov    QWORD PTR [rsp+0x10],r14
    0x214a17d: mov    rax,QWORD PTR [rsp]
    0x214a181: mov    rdi,QWORD PTR [rax+0x98]
    0x214a188: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x214a18d: test   al,al
    0x214a18f: jne    214a1a5
    0x214a191: mov    rbx,QWORD PTR [rsp]
    0x214a195: mov    rdi,rbx
    0x214a198: call   1f9edb0 <GameCore::AI::Military::AnalyzeForces()@plt>
    0x214a19d: mov    rdi,rbx
    0x214a1a0: call   1e31e10 <GameCore::AI::Military::AnalyzeDefenses()@plt>
    0x214a1a5: mov    rbx,QWORD PTR [rsp]
    0x214a1a9: mov    rdi,rbx
    0x214a1ac: call   1eaafe0 <GameCore::AI::Military::EvaluateNewOps()@plt>
    0x214a1b1: lea    rdi,[rbx+0x528]
    0x214a1b8: mov    QWORD PTR [rsp+0x28],rdi
    0x214a1bd: call   1f5a200 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x214a1c2: mov    rbp,rax
    0x214a1c5: lea    r14,[rsp+0x8]
    0x214a1ca: xor    esi,esi
    0x214a1cc: mov    rdi,r14
    0x214a1cf: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x214a1d4: mov    esi,0x40
    0x214a1d9: mov    rdi,rbp
    0x214a1dc: mov    rdx,r14
    0x214a1df: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x214a1e4: mov    rdi,QWORD PTR [rbx+0x98]
    0x214a1eb: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x214a1f0: lea    rdi,[rsp+0x8]
    0x214a1f5: mov    rsi,rax
    0x214a1f8: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x214a1fd: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x214a202: mov    rbp,rax
    0x214a205: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x214a20a: mov    rdi,rax
    0x214a20d: call   1ea8f60 <GameCore::Game::GlobalParameters::LEVY_MILITARY_TURN_DURATION() const@plt>
    0x214a212: mov    rdi,rbp
    0x214a215: mov    esi,eax
    0x214a217: call   1dff6e0 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(int)@plt>
    0x214a21c: mov    r13d,eax
    0x214a21f: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x214a224: mov    rdi,rax
    0x214a227: call   1ed2ea0 <GameCore::Player::Manager::GetAliveMinorIDs() const@plt>
    0x214a22c: mov    r14,rax
    0x214a22f: mov    rdi,r14
    0x214a232: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x214a237: mov    rbp,rax
    0x214a23a: mov    rdi,r14
    0x214a23d: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x214a242: cmp    rbp,rax
    0x214a245: je     214a334
    0x214a24b: mov    rcx,QWORD PTR [rsp]
    0x214a24f: lea    rcx,[rcx+0x500]
    0x214a256: mov    QWORD PTR [rsp+0x20],rcx
    0x214a25b: mov    QWORD PTR [rsp+0x18],rax
    0x214a260: mov    rbx,QWORD PTR [rsp]
    0x214a264: mov    rdi,QWORD PTR [rbx+0x98]
    0x214a26b: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x214a270: mov    esi,DWORD PTR [rbp+0x0]
    0x214a273: mov    rdi,rax
    0x214a276: call   1f83f80 <GameCore::Player::Influence::GetLevyMilitaryCost(GameCore::PlayerTypes) const@plt>
    0x214a27b: lea    r14,[rsp+0x38]
    0x214a280: mov    rdi,r14
    0x214a283: mov    esi,eax
    0x214a285: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x214a28a: mov    rcx,QWORD PTR [rbx+0x98]
    0x214a291: mov    edx,0x2
    0x214a296: lea    r15,[rsp+0x40]
    0x214a29b: mov    rdi,r15
    0x214a29e: mov    rsi,r14
    0x214a2a1: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x214a2a6: mov    rdi,QWORD PTR [rsp+0x20]
    0x214a2ab: call   1f5a200 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x214a2b0: movsxd rsi,DWORD PTR [rbp+0x0]
    0x214a2b4: mov    rdi,rax
    0x214a2b7: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x214a2bc: mov    rdi,rax
    0x214a2bf: mov    rsi,r15
    0x214a2c2: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x214a2c7: mov    r14,QWORD PTR [rbx+0x98]
    0x214a2ce: mov    ebx,r13d
    0x214a2d1: mov    r13d,DWORD PTR [rbp+0x0]
    0x214a2d5: lea    r12,[rsp+0x30]
    0x214a2da: mov    rdi,r12
    0x214a2dd: lea    rsi,[rsp+0x8]
    0x214a2e2: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x214a2e7: xor    r8d,r8d
    0x214a2ea: mov    rdi,r15
    0x214a2ed: mov    rsi,r14
    0x214a2f0: mov    edx,r13d
    0x214a2f3: mov    r13d,ebx
    0x214a2f6: mov    rcx,r12
    0x214a2f9: mov    r9d,r13d
    0x214a2fc: call   1ef7780 <GameCore::AI::ValueManager::LevyValue(GameCore::Player::Instance const&, GameCore::PlayerTypes, FixedPointT<8u>, int, int)@plt>
    0x214a301: mov    rdi,QWORD PTR [rsp+0x28]
    0x214a306: call   1f5a200 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x214a30b: movsxd rsi,DWORD PTR [rbp+0x0]
    0x214a30f: mov    rdi,rax
    0x214a312: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x214a317: mov    rdi,rax
    0x214a31a: mov    rsi,r15
    0x214a31d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x214a322: mov    rax,QWORD PTR [rsp+0x18]
    0x214a327: add    rbp,0x4
    0x214a32b: cmp    rax,rbp
    0x214a32e: jne    214a260
    0x214a334: mov    rax,QWORD PTR [rsp]
    0x214a338: mov    BYTE PTR [rax+0x128],0x1
    0x214a33f: mov    rdi,QWORD PTR [rsp+0x10]
    0x214a344: call   1ec3120 <std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>::operator()() const@plt>
    0x214a349: mov    ebp,eax
    0x214a34b: mov    eax,ebp
    0x214a34d: add    rsp,0x48
    0x214a351: pop    rbx
    0x214a352: pop    r12
    0x214a354: pop    r13
    0x214a356: pop    r14
    0x214a358: pop    r15
    0x214a35a: pop    rbp
    0x214a35b: ret
    */
    throw "TODO: reconstruct 0x214a100";
}
// XP2 pending 0x214a360
void GameCore::AI::Military::AnalyzeForces() {
    /* XP2 assembly
    0x214a360: push   rbp
    0x214a361: push   r15
    0x214a363: push   r14
    0x214a365: push   r13
    0x214a367: push   r12
    0x214a369: push   rbx
    0x214a36a: sub    rsp,0x128
    0x214a371: mov    r15,rdi
    0x214a374: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x214a379: mov    r14,rax
    0x214a37c: lea    rax,[r15+0x98]
    0x214a383: mov    QWORD PTR [rsp+0x38],rax
    0x214a388: mov    rdi,QWORD PTR [r15+0x98]
    0x214a38f: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x214a394: mov    rdi,rax
    0x214a397: call   1f80380 <GameCore::AI::GrandStrategic::GetPrimaryRegions() const@plt>
    0x214a39c: mov    QWORD PTR [rsp+0x80],rax
    0x214a3a4: mov    rdi,QWORD PTR [r15+0x98]
    0x214a3ab: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x214a3b0: mov    r13,rax
    0x214a3b3: mov    rdi,QWORD PTR [r15+0x98]
    0x214a3ba: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x214a3bf: test   al,al
    0x214a3c1: mov    QWORD PTR [rsp+0x18],r15
    0x214a3c6: mov    QWORD PTR [rsp+0x10],r14
    0x214a3cb: je     214a89e
    0x214a3d1: lea    rdi,[r15+0x468]
    0x214a3d8: mov    rax,QWORD PTR [rip+0x19bdc11]        # 3b07ff0 <GameCore::AI::DEFAULT_LAND_SCOUTS-0xf8894>
    0x214a3df: mov    esi,DWORD PTR [rax]
    0x214a3e1: mov    QWORD PTR [rsp+0x20],rdi
    0x214a3e6: call   1e85120 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void>::operator[](int) const@plt>
    0x214a3eb: mov    rdi,rax
    0x214a3ee: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x214a3f3: mov    DWORD PTR [rsp+0x58],eax
    0x214a3f7: lea    rdi,[r15+0x4a0]
    0x214a3fe: lea    rsi,[rsp+0x58]
    0x214a403: mov    QWORD PTR [rsp+0x30],rdi
    0x214a408: call   1f1e840 <FAutoVariable<int, GameCore::AI::Military>::operator=(int&&)@plt>
    0x214a40d: mov    rbx,QWORD PTR [rsp+0x80]
    0x214a415: mov    rdi,rbx
    0x214a418: call   1e683b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x214a41d: mov    rbp,rax
    0x214a420: mov    rdi,rbx
    0x214a423: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x214a428: mov    r12,rax
    0x214a42b: cmp    rbp,r12
    0x214a42e: je     214a4f2
    0x214a434: xor    ebx,ebx
    0x214a436: xor    r15d,r15d
    0x214a439: mov    QWORD PTR [rsp+0x50],r12
    0x214a43e: xchg   ax,ax
    0x214a440: mov    esi,DWORD PTR [rbp+0x0]
    0x214a443: mov    rdi,r13
    0x214a446: call   1f67df0 <GameCore::AI::Targets::GetRegionPercentRevealed(unsigned int) const@plt>
    0x214a44b: xor    r14d,r14d
    0x214a44e: movss  xmm1,DWORD PTR [rip+0xcb1efe]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x214a456: ucomiss xmm1,xmm0
    0x214a459: setae  r14b
    0x214a45d: test   r15b,0x1
    0x214a461: jne    214a4e0
    0x214a463: mov    r12,r13
    0x214a466: mov    r13d,r15d
    0x214a469: mov    r15,QWORD PTR [rsp+0x10]
    0x214a46e: mov    rax,QWORD PTR [r15]
    0x214a471: mov    rdi,r15
    0x214a474: call   QWORD PTR [rax+0x110]
    0x214a47a: mov    esi,DWORD PTR [rbp+0x0]
    0x214a47d: mov    rdi,rax
    0x214a480: call   1f8a410 <GameCore::Map::Region::Container::Get(int) const@plt>
    0x214a485: test   rax,rax
    0x214a488: je     214a4d0
    0x214a48a: mov    rax,QWORD PTR [r15]
    0x214a48d: mov    rdi,r15
    0x214a490: call   QWORD PTR [rax+0x110]
    0x214a496: mov    esi,DWORD PTR [rbp+0x0]
    0x214a499: mov    rdi,rax
    0x214a49c: call   1f8a410 <GameCore::Map::Region::Container::Get(int) const@plt>
    0x214a4a1: mov    rdi,rax
    0x214a4a4: call   1ea7e10 <GameCore::Map::Region::Instance::GetArea() const@plt>
    0x214a4a9: mov    rdi,r12
    0x214a4ac: mov    esi,eax
    0x214a4ae: call   1eb54f0 <GameCore::AI::Targets::GetAreaPercentRevealed(unsigned int) const@plt>
    0x214a4b3: movss  xmm1,DWORD PTR [rip+0xcb07a9]        # 2dfac64 <_fini+0xc90>
    0x214a4bb: ucomiss xmm1,xmm0
    0x214a4be: mov    r15d,r13d
    0x214a4c1: mov    r13,r12
    0x214a4c4: mov    r12,QWORD PTR [rsp+0x50]
    0x214a4c9: jb     214a4e0
    0x214a4cb: mov    r15b,0x1
    0x214a4ce: jmp    214a4e0
    0x214a4d0: mov    r15d,r13d
    0x214a4d3: mov    r13,r12
    0x214a4d6: mov    r12,QWORD PTR [rsp+0x50]
    0x214a4db: nop    DWORD PTR [rax+rax*1+0x0]
    0x214a4e0: add    ebx,r14d
    0x214a4e3: add    rbp,0x4
    0x214a4e7: cmp    r12,rbp
    0x214a4ea: jne    214a440
    0x214a4f0: jmp    214a4f7
    0x214a4f2: xor    r15d,r15d
    0x214a4f5: xor    ebx,ebx
    0x214a4f7: mov    rax,QWORD PTR [rip+0x19ce29a]        # 3b18798 <GameCore::AI::LAND_SCOUTS_PER_PRIMARY_REGION-0xe80f4>
    0x214a4fe: mov    esi,DWORD PTR [rax]
    0x214a500: mov    rdi,QWORD PTR [rsp+0x20]
    0x214a505: call   1e85120 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void>::operator[](int) const@plt>
    0x214a50a: mov    rbp,rax
    0x214a50d: lea    r14,[rsp+0x8]
    0x214a512: mov    rdi,r14
    0x214a515: mov    esi,ebx
    0x214a517: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x214a51c: lea    rbx,[rsp+0x90]
    0x214a524: mov    rdi,rbx
    0x214a527: mov    rsi,rbp
    0x214a52a: mov    rdx,r14
    0x214a52d: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x214a532: mov    rdi,rbx
    0x214a535: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x214a53a: mov    rbx,QWORD PTR [rsp+0x18]
    0x214a53f: lea    r12,[rbx+0x4b0]
    0x214a546: add    eax,DWORD PTR [rbx+0x4b0]
    0x214a54c: mov    DWORD PTR [rsp+0x58],eax
    0x214a550: lea    rsi,[rsp+0x58]
    0x214a555: mov    rdi,QWORD PTR [rsp+0x30]
    0x214a55a: call   1f1e840 <FAutoVariable<int, GameCore::AI::Military>::operator=(int&&)@plt>
    0x214a55f: test   r15b,0x1
    0x214a563: je     214a591
    0x214a565: mov    rdi,QWORD PTR [rbx+0x4a8]
    0x214a56c: test   rdi,rdi
    0x214a56f: je     214a58c
    0x214a571: mov    rax,QWORD PTR [rsp+0x30]
    0x214a576: mov    QWORD PTR [rsp+0x58],rax
    0x214a57b: add    rdi,0x38
    0x214a57f: lea    rsi,[rsp+0x58]
    0x214a584: mov    rdx,rsi
    0x214a587: call   1eb3dc0 <std::__1::pair<std::__1::__tree_iterator<FAutoVariableBase*, std::__1::__tree_node<FAutoVariableBase*, void*>*, long>, bool> std::__1::__tree<FAutoVariableBase*, std::__1::less<FAutoVariableBase*>, std::__1::allocator<FAutoVariableBase*> >::__emplace_unique_key_args<FAutoVariableBase*, FAutoVariableBase*>(FAutoVariableBase* const&, FAutoVariableBase*&&)@plt>
    0x214a58c: add    DWORD PTR [r12],0x1
    0x214a591: mov    rax,QWORD PTR [rsp+0x38]
    0x214a596: mov    rdi,QWORD PTR [rax]
    0x214a599: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x214a59e: mov    rdi,rax
    0x214a5a1: call   1eb5b70 <GameCore::AI::GrandStrategic::GetSecondaryRegions() const@plt>
    0x214a5a6: mov    rbx,rax
    0x214a5a9: mov    rdi,rbx
    0x214a5ac: call   1e683b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x214a5b1: mov    rbp,rax
    0x214a5b4: mov    rdi,rbx
    0x214a5b7: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x214a5bc: mov    r14,rax
    0x214a5bf: xor    ebx,ebx
    0x214a5c1: cmp    rbp,r14
    0x214a5c4: je     214a5f6
    0x214a5c6: cs nop WORD PTR [rax+rax*1+0x0]
    0x214a5d0: mov    esi,DWORD PTR [rbp+0x0]
    0x214a5d3: mov    rdi,r13
    0x214a5d6: call   1f67df0 <GameCore::AI::Targets::GetRegionPercentRevealed(unsigned int) const@plt>
    0x214a5db: xor    eax,eax
    0x214a5dd: movss  xmm1,DWORD PTR [rip+0xcb1d6f]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x214a5e5: ucomiss xmm1,xmm0
    0x214a5e8: setae  al
    0x214a5eb: add    ebx,eax
    0x214a5ed: add    rbp,0x4
    0x214a5f1: cmp    r14,rbp
    0x214a5f4: jne    214a5d0
    0x214a5f6: mov    rax,QWORD PTR [rip+0x19c434b]        # 3b0e948 <GameCore::AI::LAND_SCOUTS_PER_SECONDARY_REGION-0xf1f48>
    0x214a5fd: mov    esi,DWORD PTR [rax]
    0x214a5ff: mov    r15,QWORD PTR [rsp+0x20]
    0x214a604: mov    rdi,r15
    0x214a607: call   1e85120 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void>::operator[](int) const@plt>
    0x214a60c: mov    rbp,rax
    0x214a60f: lea    r14,[rsp+0x8]
    0x214a614: mov    rdi,r14
    0x214a617: mov    esi,ebx
    0x214a619: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x214a61e: lea    rbx,[rsp+0x90]
    0x214a626: mov    rdi,rbx
    0x214a629: mov    rsi,rbp
    0x214a62c: mov    rdx,r14
    0x214a62f: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x214a634: mov    rdi,rbx
    0x214a637: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x214a63c: mov    rbp,QWORD PTR [rsp+0x18]
    0x214a641: add    eax,DWORD PTR [rbp+0x4b0]
    0x214a647: mov    DWORD PTR [rsp+0x58],eax
    0x214a64b: lea    rsi,[rsp+0x58]
    0x214a650: mov    r13,QWORD PTR [rsp+0x30]
    0x214a655: mov    rdi,r13
    0x214a658: call   1f1e840 <FAutoVariable<int, GameCore::AI::Military>::operator=(int&&)@plt>
    0x214a65d: mov    rax,QWORD PTR [rip+0x19d2ecc]        # 3b1d530 <GameCore::AI::DEFAULT_NAVAL_SCOUTS-0xe3358>
    0x214a664: mov    esi,DWORD PTR [rax]
    0x214a666: mov    rdi,r15
    0x214a669: call   1e85120 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void>::operator[](int) const@plt>
    0x214a66e: mov    rdi,rax
    0x214a671: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x214a676: mov    DWORD PTR [rsp+0x58],eax
    0x214a67a: lea    r14,[rbp+0x4b8]
    0x214a681: lea    rsi,[rsp+0x58]
    0x214a686: mov    rdi,r14
    0x214a689: call   1f1e840 <FAutoVariable<int, GameCore::AI::Military>::operator=(int&&)@plt>
    0x214a68e: mov    rdi,QWORD PTR [rbp+0x98]
    0x214a695: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x214a69a: mov    rdi,rax
    0x214a69d: call   1f14b80 <GameCore::Player::Cities::GetCapitalCity() const@plt>
    0x214a6a2: test   rax,rax
    0x214a6a5: mov    r15,QWORD PTR [rsp+0x38]
    0x214a6aa: je     214a728
    0x214a6ac: mov    rdi,QWORD PTR [r15]
    0x214a6af: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x214a6b4: mov    rdi,rax
    0x214a6b7: call   1f14b80 <GameCore::Player::Cities::GetCapitalCity() const@plt>
    0x214a6bc: mov    rdi,rax
    0x214a6bf: call   1f8bf40 <GameCore::City::IInstance::GetPlot() const@plt>
    0x214a6c4: mov    rdi,rax
    0x214a6c7: call   1f3a0b0 <GameCore::Map::Plot::Instance::GetArea() const@plt>
    0x214a6cc: mov    rdi,rax
    0x214a6cf: call   1f7c790 <GameCore::Map::Area::Instance::GetID() const@plt>
    0x214a6d4: mov    ebx,eax
    0x214a6d6: cmp    ebx,0xffffffff
    0x214a6d9: je     214a728
    0x214a6db: mov    rdi,QWORD PTR [r15]
    0x214a6de: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x214a6e3: mov    rdi,rax
    0x214a6e6: mov    esi,ebx
    0x214a6e8: call   1eb54f0 <GameCore::AI::Targets::GetAreaPercentRevealed(unsigned int) const@plt>
    0x214a6ed: ucomiss xmm0,DWORD PTR [rip+0xcb1c60]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x214a6f4: jbe    214a728
    0x214a6f6: mov    rax,QWORD PTR [rip+0x19d2fd3]        # 3b1d6d0 <GameCore::AI::NAVAL_SCOUTS_FOR_WORLD_EXPLORATION-0xe31c4>
    0x214a6fd: mov    esi,DWORD PTR [rax]
    0x214a6ff: mov    rdi,QWORD PTR [rsp+0x20]
    0x214a704: call   1e85120 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void>::operator[](int) const@plt>
    0x214a709: mov    rdi,rax
    0x214a70c: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x214a711: add    eax,DWORD PTR [rbp+0x4c8]
    0x214a717: mov    DWORD PTR [rsp+0x58],eax
    0x214a71b: lea    rsi,[rsp+0x58]
    0x214a720: mov    rdi,r14
    0x214a723: call   1f1e840 <FAutoVariable<int, GameCore::AI::Military>::operator=(int&&)@plt>
    0x214a728: call   1f652f0 <GameCore::Game::Eras::Get()@plt>
    0x214a72d: mov    rbx,rax
    0x214a730: mov    rdi,QWORD PTR [rbp+0x98]
    0x214a737: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x214a73c: mov    rdi,rbx
    0x214a73f: mov    esi,eax
    0x214a741: call   1f42ba0 <GameCore::Game::Eras::GetPlayerEraScorePerContinentDiscovered(GameCore::PlayerTypes) const@plt>
    0x214a746: mov    ebp,eax
    0x214a748: mov    rax,QWORD PTR [rsp+0x18]
    0x214a74d: mov    rdi,QWORD PTR [rax+0x98]
    0x214a754: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x214a759: mov    rdi,rbx
    0x214a75c: mov    esi,eax
    0x214a75e: call   1fb0880 <GameCore::Game::Eras::GetPlayerEraScorePerNaturalWonderDiscovered(GameCore::PlayerTypes) const@plt>
    0x214a763: add    eax,ebp
    0x214a765: mov    rcx,QWORD PTR [rsp+0x18]
    0x214a76a: add    eax,DWORD PTR [rcx+0x4b0]
    0x214a770: mov    DWORD PTR [rsp+0x58],eax
    0x214a774: lea    rsi,[rsp+0x58]
    0x214a779: mov    rdi,r13
    0x214a77c: call   1f1e840 <FAutoVariable<int, GameCore::AI::Military>::operator=(int&&)@plt>
    0x214a781: mov    rax,QWORD PTR [rsp+0x18]
    0x214a786: mov    rdi,QWORD PTR [rax+0x98]
    0x214a78d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x214a792: mov    rdi,rbx
    0x214a795: mov    esi,eax
    0x214a797: call   1f42ba0 <GameCore::Game::Eras::GetPlayerEraScorePerContinentDiscovered(GameCore::PlayerTypes) const@plt>
    0x214a79c: mov    ebp,eax
    0x214a79e: mov    rax,QWORD PTR [rsp+0x18]
    0x214a7a3: mov    rdi,QWORD PTR [rax+0x98]
    0x214a7aa: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x214a7af: mov    rdi,rbx
    0x214a7b2: mov    esi,eax
    0x214a7b4: call   1fb0880 <GameCore::Game::Eras::GetPlayerEraScorePerNaturalWonderDiscovered(GameCore::PlayerTypes) const@plt>
    0x214a7b9: add    eax,ebp
    0x214a7bb: mov    r15,QWORD PTR [rsp+0x18]
    0x214a7c0: sar    eax,1
    0x214a7c2: lea    rbx,[r15+0x4c8]
    0x214a7c9: add    eax,DWORD PTR [r15+0x4c8]
    0x214a7d0: mov    DWORD PTR [rsp+0x58],eax
    0x214a7d4: lea    rsi,[rsp+0x58]
    0x214a7d9: mov    rdi,r14
    0x214a7dc: call   1f1e840 <FAutoVariable<int, GameCore::AI::Military>::operator=(int&&)@plt>
    0x214a7e1: mov    rdi,r15
    0x214a7e4: call   1effd90 <GameCore::AI::Military::AnalyzeExplorers()@plt>
    0x214a7e9: mov    rdi,QWORD PTR [r15+0x98]
    0x214a7f0: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x214a7f5: mov    rdi,rax
    0x214a7f8: call   1f135f0 <GameCore::Player::Units::GetCount() const@plt>
    0x214a7fd: add    eax,0x1
    0x214a800: sub    eax,DWORD PTR [r15+0x4e0]
    0x214a807: cmp    eax,0x4
    0x214a80a: mov    ecx,0x3
    0x214a80f: cmovl  ecx,eax
    0x214a812: mov    DWORD PTR [rsp+0x90],ecx
    0x214a819: mov    rdi,QWORD PTR [r15+0x98]
    0x214a820: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x214a825: mov    rdi,rax
    0x214a828: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x214a82d: mov    rdi,rax
    0x214a830: call   1f7e3f0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::Size() const@plt>
    0x214a835: test   eax,eax
    0x214a837: jne    214a85c
    0x214a839: mov    eax,DWORD PTR [r12]
    0x214a83d: add    eax,0x2
    0x214a840: mov    DWORD PTR [rsp+0x58],eax
    0x214a844: lea    rsi,[rsp+0x58]
    0x214a849: mov    rdi,r13
    0x214a84c: call   1f1e840 <FAutoVariable<int, GameCore::AI::Military>::operator=(int&&)@plt>
    0x214a851: mov    eax,DWORD PTR [r12]
    0x214a855: mov    DWORD PTR [rsp+0x90],eax
    0x214a85c: mov    eax,DWORD PTR [rsp+0x90]
    0x214a863: cmp    eax,DWORD PTR [r12]
    0x214a867: lea    rax,[rsp+0x90]
    0x214a86f: mov    rbp,rax
    0x214a872: cmovl  r12,rbp
    0x214a876: mov    rdi,r13
    0x214a879: mov    rsi,r12
    0x214a87c: call   1e519b0 <void CopyAssignment<int, FAutoVariable<int, GameCore::AI::Military> >(FAutoVariable<int, GameCore::AI::Military>&, int const&)@plt>
    0x214a881: mov    eax,DWORD PTR [rsp+0x90]
    0x214a888: cmp    eax,DWORD PTR [rbx]
    0x214a88a: cmovl  rbx,rbp
    0x214a88e: mov    rdi,r14
    0x214a891: mov    rsi,rbx
    0x214a894: call   1e519b0 <void CopyAssignment<int, FAutoVariable<int, GameCore::AI::Military> >(FAutoVariable<int, GameCore::AI::Military>&, int const&)@plt>
    0x214a899: mov    r14,QWORD PTR [rsp+0x10]
    0x214a89e: mov    ebx,DWORD PTR [r15+0x4b0]
    0x214a8a5: add    ebx,0xffffffff
    0x214a8a8: sub    ebx,DWORD PTR [r15+0x4e0]
    0x214a8af: lea    rbp,[r15+0x430]
    0x214a8b6: mov    rdi,rbp
    0x214a8b9: call   1f5a200 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x214a8be: mov    rcx,QWORD PTR [rip+0x19c788b]        # 3b12150 <GameCore::PSEUDOYIELD_UNIT_EXPLORER-0xee5cc>
    0x214a8c5: movsxd rsi,DWORD PTR [rcx]
    0x214a8c8: mov    rdi,rax
    0x214a8cb: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x214a8d0: mov    rdi,rax
    0x214a8d3: mov    esi,ebx
    0x214a8d5: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x214a8da: mov    ebx,DWORD PTR [r15+0x4c8]
    0x214a8e1: add    ebx,0xffffffff
    0x214a8e4: sub    ebx,DWORD PTR [r15+0x4f8]
    0x214a8eb: mov    QWORD PTR [rsp+0x20],rbp
    0x214a8f0: mov    rdi,rbp
    0x214a8f3: call   1f5a200 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x214a8f8: mov    rcx,QWORD PTR [rip+0x19d5961]        # 3b20260 <GameCore::PSEUDOYIELD_UNIT_NAVAL_COMBAT-0xe04b4>
    0x214a8ff: movsxd rsi,DWORD PTR [rcx]
    0x214a902: mov    rdi,rax
    0x214a905: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x214a90a: mov    rdi,rax
    0x214a90d: mov    esi,ebx
    0x214a90f: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x214a914: mov    rdi,QWORD PTR [r15+0x98]
    0x214a91b: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x214a920: mov    rdi,rax
    0x214a923: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x214a928: mov    QWORD PTR [rsp+0x120],rax
    0x214a930: lea    rdi,[rsp+0x58]
    0x214a935: call   1effc20 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x214a93a: mov    DWORD PTR [rsp+0x90],0x0
    0x214a945: lea    rdi,[r15+0x250]
    0x214a94c: lea    rsi,[rsp+0x90]
    0x214a954: mov    QWORD PTR [rsp+0x100],rdi
    0x214a95c: call   1f1e840 <FAutoVariable<int, GameCore::AI::Military>::operator=(int&&)@plt>
    0x214a961: lea    rdi,[r15+0x220]
    0x214a968: add    rax,0x10
    0x214a96c: mov    QWORD PTR [rsp+0xd0],rdi
    0x214a974: mov    rsi,rax
    0x214a977: call   1e519b0 <void CopyAssignment<int, FAutoVariable<int, GameCore::AI::Military> >(FAutoVariable<int, GameCore::AI::Military>&, int const&)@plt>
    0x214a97c: lea    rdi,[r15+0x238]
    0x214a983: lea    rsi,[r15+0x230]
    0x214a98a: mov    QWORD PTR [rsp+0x118],rdi
    0x214a992: mov    QWORD PTR [rsp+0xd8],rsi
    0x214a99a: call   1e519b0 <void CopyAssignment<int, FAutoVariable<int, GameCore::AI::Military> >(FAutoVariable<int, GameCore::AI::Military>&, int const&)@plt>
    0x214a99f: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x214a9a4: mov    r13,QWORD PTR [rsp+0x38]
    0x214a9a9: mov    rdi,rax
    0x214a9ac: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x214a9b1: mov    DWORD PTR [rsp+0xc4],eax
    0x214a9b8: lea    rdi,[rsp+0x90]
    0x214a9c0: call   1e9e2d0 <Types::Vector<float, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x214a9c5: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x214a9cd: lea    rdi,[r15+0x670]
    0x214a9d4: lea    rsi,[rsp+0x8]
    0x214a9d9: mov    QWORD PTR [rsp+0xa8],rdi
    0x214a9e1: call   1e64590 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Military>::operator=(GameCore::TechTypes&&)@plt>
    0x214a9e6: lea    rdi,[rsp+0xb8]
    0x214a9ee: xor    esi,esi
    0x214a9f0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x214a9f5: mov    rdi,QWORD PTR [r13+0x0]
    0x214a9f9: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x214a9fe: mov    rdi,rax
    0x214aa01: call   1ee9f70 <GameCore::AI::GrandStrategic::GetUnitProduction()@plt>
    0x214aa06: mov    QWORD PTR [rsp+0x110],rax
    0x214aa0e: mov    rdi,QWORD PTR [r13+0x0]
    0x214aa12: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x214aa17: mov    rdi,rax
    0x214aa1a: call   1e57970 <GameCore::Player::Stats::GetMaxMeleeStrengthTrained() const@plt>
    0x214aa1f: mov    ebx,eax
    0x214aa21: mov    rdi,QWORD PTR [r13+0x0]
    0x214aa25: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x214aa2a: mov    rdi,rax
    0x214aa2d: call   1e61550 <GameCore::Player::Stats::GetMaxRangedStrengthTrained() const@plt>
    0x214aa32: cmp    ebx,eax
    0x214aa34: cmovl  ebx,eax
    0x214aa37: test   ebx,ebx
    0x214aa39: mov    ebp,0x1
    0x214aa3e: cmovg  ebp,ebx
    0x214aa41: mov    rdi,QWORD PTR [r13+0x0]
    0x214aa45: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x214aa4a: mov    rdi,rax
    0x214aa4d: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x214aa52: mov    ebx,eax
    0x214aa54: lea    rdi,[rsp+0x48]
    0x214aa59: movss  xmm0,DWORD PTR [rip+0xcb8e7b]        # 2e038dc <typeinfo name for GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_5+0x4c>
    0x214aa61: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x214aa66: mov    DWORD PTR [rsp+0xc0],ebx
    0x214aa6d: mov    DWORD PTR [rsp+0x50],ebp
    0x214aa71: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x214aa76: mov    rdi,rax
    0x214aa79: call   1f51520 <GameCore::Player::Manager::GetAlive() const@plt>
    0x214aa7e: mov    rbx,rax
    0x214aa81: mov    rdi,rbx
    0x214aa84: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x214aa89: mov    r12,rax
    0x214aa8c: mov    rdi,rbx
    0x214aa8f: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x214aa94: mov    rbp,rax
    0x214aa97: cmp    r12,rbp
    0x214aa9a: je     214afdd
    0x214aaa0: lea    rax,[r15+0x2a8]
    0x214aaa7: mov    QWORD PTR [rsp+0x88],rax
    0x214aaaf: lea    rax,[r15+0x608]
    0x214aab6: mov    QWORD PTR [rsp+0xf0],rax
    0x214aabe: lea    rax,[r15+0x248]
    0x214aac5: mov    QWORD PTR [rsp+0xf8],rax
    0x214aacd: lea    rax,[r15+0x2b8]
    0x214aad4: mov    QWORD PTR [rsp+0x78],rax
    0x214aad9: lea    rax,[r15+0x590]
    0x214aae0: mov    QWORD PTR [rsp+0xe8],rax
    0x214aae8: lea    rax,[r15+0x260]
    0x214aaef: mov    QWORD PTR [rsp+0xe0],rax
    0x214aaf7: lea    r15,[rsp+0x58]
    0x214aafc: mov    QWORD PTR [rsp+0xc8],rbp
    0x214ab04: jmp    214ad40
    0x214ab09: mov    rdi,QWORD PTR [r13+0x0]
    0x214ab0d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x214ab12: cmp    eax,DWORD PTR [rsp+0x30]
    0x214ab16: jne    214aca9
    0x214ab1c: mov    rdi,QWORD PTR [rsp+0x78]
    0x214ab21: mov    rsi,rbx
    0x214ab24: call   1f65a60 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >::operator[](unsigned long) const@plt>
    0x214ab29: mov    rdi,QWORD PTR [rsp+0xd0]
    0x214ab31: mov    rsi,rax
    0x214ab34: call   1e519b0 <void CopyAssignment<int, FAutoVariable<int, GameCore::AI::Military> >(FAutoVariable<int, GameCore::AI::Military>&, int const&)@plt>
    0x214ab39: mov    rdi,QWORD PTR [r13+0x0]
    0x214ab3d: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x214ab42: mov    rdi,rax
    0x214ab45: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x214ab4a: mov    rbx,rax
    0x214ab4d: mov    rdi,rbx
    0x214ab50: call   1f56590 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::begin() const@plt>
    0x214ab55: mov    QWORD PTR [rsp+0x8],rax
    0x214ab5a: mov    rdi,rbx
    0x214ab5d: call   1f3a150 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::end() const@plt>
    0x214ab62: mov    QWORD PTR [rsp+0x28],rax
    0x214ab67: lea    rbx,[rsp+0x8]
    0x214ab6c: jmp    214ab7b
    0x214ab6e: lea    rbx,[rsp+0x8]
    0x214ab73: mov    rdi,rbx
    0x214ab76: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x214ab7b: mov    rdi,rbx
    0x214ab7e: lea    rsi,[rsp+0x28]
    0x214ab83: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x214ab88: test   al,al
    0x214ab8a: je     214ad31
    0x214ab90: mov    rdi,rbx
    0x214ab93: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x214ab98: mov    rdi,rax
    0x214ab9b: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x214aba0: mov    rdi,rax
    0x214aba3: call   1e12bc0 <GameCore::City::BuildQueue::GetCurrentProductionUnit() const@plt>
    0x214aba8: mov    ebp,eax
    0x214abaa: cmp    ebp,0xffffffff
    0x214abad: je     214ab6e
    0x214abaf: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x214abb4: mov    rdi,rax
    0x214abb7: mov    esi,ebp
    0x214abb9: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x214abbe: mov    rdi,rax
    0x214abc1: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x214abc6: mov    ebx,eax
    0x214abc8: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x214abcd: mov    rdi,rax
    0x214abd0: mov    esi,ebp
    0x214abd2: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x214abd7: mov    rdi,rax
    0x214abda: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x214abdf: cmp    ebx,eax
    0x214abe1: jle    214abfc
    0x214abe3: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x214abe8: mov    rdi,rax
    0x214abeb: mov    esi,ebp
    0x214abed: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x214abf2: mov    rdi,rax
    0x214abf5: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x214abfa: jmp    214ac13
    0x214abfc: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x214ac01: mov    rdi,rax
    0x214ac04: mov    esi,ebp
    0x214ac06: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x214ac0b: mov    rdi,rax
    0x214ac0e: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x214ac13: add    eax,0x14
    0x214ac16: cmp    eax,DWORD PTR [rsp+0x50]
    0x214ac1a: jle    214ab6e
    0x214ac20: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x214ac25: mov    rdi,rax
    0x214ac28: mov    esi,ebp
    0x214ac2a: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x214ac2f: mov    rdi,rax
    0x214ac32: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x214ac37: mov    ebx,eax
    0x214ac39: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x214ac3e: mov    rdi,rax
    0x214ac41: mov    esi,ebp
    0x214ac43: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x214ac48: mov    rdi,rax
    0x214ac4b: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x214ac50: cmp    ebx,eax
    0x214ac52: jle    214ac6d
    0x214ac54: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x214ac59: mov    rdi,rax
    0x214ac5c: mov    esi,ebp
    0x214ac5e: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x214ac63: mov    rdi,rax
    0x214ac66: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x214ac6b: jmp    214ac84
    0x214ac6d: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x214ac72: mov    rdi,rax
    0x214ac75: mov    esi,ebp
    0x214ac77: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x214ac7c: mov    rdi,rax
    0x214ac7f: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x214ac84: mov    rcx,QWORD PTR [rsp+0xd8]
    0x214ac8c: add    eax,DWORD PTR [rcx]
    0x214ac8e: mov    DWORD PTR [rsp+0x40],eax
    0x214ac92: mov    rdi,QWORD PTR [rsp+0xd0]
    0x214ac9a: lea    rsi,[rsp+0x40]
    0x214ac9f: call   1f1e840 <FAutoVariable<int, GameCore::AI::Military>::operator=(int&&)@plt>
    0x214aca4: jmp    214ab6e
    0x214aca9: mov    rdi,QWORD PTR [rsp+0xe8]
    0x214acb1: mov    rsi,rbx
    0x214acb4: call   1fb1c30 <Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 1u, 0u> >::operator[](unsigned long) const@plt>
    0x214acb9: cmp    BYTE PTR [rax],0x0
    0x214acbc: je     214ace0
    0x214acbe: lea    rbx,[rsp+0x8]
    0x214acc3: mov    rdi,rbx
    0x214acc6: movss  xmm0,DWORD PTR [rip+0xcaff96]        # 2dfac64 <_fini+0xc90>
    0x214acce: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x214acd3: lea    rdi,[rsp+0x48]
    0x214acd8: mov    rsi,rbx
    0x214acdb: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x214ace0: mov    rbx,QWORD PTR [rsp+0xe0]
    0x214ace8: mov    r15d,DWORD PTR [rbx]
    0x214aceb: mov    rdi,QWORD PTR [rsp+0x78]
    0x214acf0: mov    r14,QWORD PTR [rsp+0x70]
    0x214acf5: mov    rsi,r14
    0x214acf8: call   1f65a60 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >::operator[](unsigned long) const@plt>
    0x214acfd: mov    rsi,rbx
    0x214ad00: cmp    r15d,DWORD PTR [rax]
    0x214ad03: jg     214ad15
    0x214ad05: mov    rdi,QWORD PTR [rsp+0x78]
    0x214ad0a: mov    rsi,r14
    0x214ad0d: call   1f65a60 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >::operator[](unsigned long) const@plt>
    0x214ad12: mov    rsi,rax
    0x214ad15: mov    rdi,QWORD PTR [rsp+0x100]
    0x214ad1d: call   1e519b0 <void CopyAssignment<int, FAutoVariable<int, GameCore::AI::Military> >(FAutoVariable<int, GameCore::AI::Military>&, int const&)@plt>
    0x214ad22: lea    r15,[rsp+0x58]
    0x214ad27: mov    r14,QWORD PTR [rsp+0x10]
    0x214ad2c: jmp    214afd0
    0x214ad31: mov    rbp,QWORD PTR [rsp+0xc8]
    0x214ad39: jmp    214afd0
    0x214ad3e: xchg   ax,ax
    0x214ad40: mov    rdi,QWORD PTR [r12]
    0x214ad44: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x214ad49: test   al,al
    0x214ad4b: je     214afd0
    0x214ad51: mov    rdi,QWORD PTR [r12]
    0x214ad55: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x214ad5a: mov    DWORD PTR [rsp+0x30],eax
    0x214ad5e: mov    rdi,r15
    0x214ad61: call   1fa4120 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x214ad66: lea    rbx,[rsp+0x90]
    0x214ad6e: mov    rdi,rbx
    0x214ad71: call   1f955a0 <Types::Vector<float, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x214ad76: mov    DWORD PTR [rsp+0x8],0x0
    0x214ad7e: mov    rdi,rbx
    0x214ad81: mov    esi,DWORD PTR [rsp+0xc4]
    0x214ad88: lea    rdx,[rsp+0x8]
    0x214ad8d: call   1e35830 <Types::Vector<float, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, float const&)@plt>
    0x214ad92: mov    rdi,QWORD PTR [rsp+0x88]
    0x214ad9a: call   1e78750 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x214ad9f: movsxd rsi,DWORD PTR [rsp+0x30]
    0x214ada4: mov    rdi,rax
    0x214ada7: mov    QWORD PTR [rsp+0x70],rsi
    0x214adac: call   1f6a050 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x214adb1: mov    DWORD PTR [rax],0x0
    0x214adb7: mov    rbx,QWORD PTR [rsp+0x80]
    0x214adbf: mov    rdi,rbx
    0x214adc2: call   1e683b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x214adc7: mov    rbp,rax
    0x214adca: mov    rdi,rbx
    0x214adcd: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x214add2: mov    QWORD PTR [rsp+0x108],rax
    0x214adda: cmp    rbp,rax
    0x214addd: je     214af11
    0x214ade3: mov    ebx,DWORD PTR [rbp+0x0]
    0x214ade6: mov    rax,QWORD PTR [r14]
    0x214ade9: mov    rdi,r14
    0x214adec: call   QWORD PTR [rax+0x110]
    0x214adf2: mov    rdi,rax
    0x214adf5: mov    esi,ebx
    0x214adf7: call   1f8a410 <GameCore::Map::Region::Container::Get(int) const@plt>
    0x214adfc: xor    edx,edx
    0x214adfe: mov    r9d,0x2
    0x214ae04: mov    rdi,QWORD PTR [rsp+0x120]
    0x214ae0c: mov    esi,DWORD PTR [rsp+0x30]
    0x214ae10: mov    rcx,rax
    0x214ae13: mov    r8,r15
    0x214ae16: call   1eb0e30 <GameCore::AI::CivKnowledge::GetFullArmyIn(GameCore::PlayerTypes, GameCore::Map::Area::Instance const*, GameCore::Map::Region::Instance const*, Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >&, unsigned int) const@plt>
    0x214ae1b: mov    rdi,r15
    0x214ae1e: call   1ef0d10 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x214ae23: mov    r14,rax
    0x214ae26: mov    rdi,r15
    0x214ae29: call   1f8c230 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x214ae2e: mov    r13,rax
    0x214ae31: cmp    r14,r13
    0x214ae34: je     214aef0
    0x214ae3a: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x214ae3f: mov    esi,DWORD PTR [r14]
    0x214ae42: mov    rdi,rax
    0x214ae45: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x214ae4a: mov    rdi,rax
    0x214ae4d: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x214ae52: mov    ebx,eax
    0x214ae54: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x214ae59: mov    esi,DWORD PTR [r14]
    0x214ae5c: mov    rdi,rax
    0x214ae5f: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x214ae64: mov    rdi,rax
    0x214ae67: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x214ae6c: cmp    ebx,eax
    0x214ae6e: jle    214ae90
    0x214ae70: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x214ae75: mov    esi,DWORD PTR [r14]
    0x214ae78: mov    rdi,rax
    0x214ae7b: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x214ae80: mov    rdi,rax
    0x214ae83: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x214ae88: jmp    214aea8
    0x214ae8a: nop    WORD PTR [rax+rax*1+0x0]
    0x214ae90: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x214ae95: mov    esi,DWORD PTR [r14]
    0x214ae98: mov    rdi,rax
    0x214ae9b: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x214aea0: mov    rdi,rax
    0x214aea3: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x214aea8: mov    ebx,eax
    0x214aeaa: lea    eax,[rbx+0x14]
    0x214aead: cmp    eax,DWORD PTR [rsp+0x50]
    0x214aeb1: jle    214aed8
    0x214aeb3: mov    r15d,DWORD PTR [r14+0x4]
    0x214aeb7: mov    rdi,QWORD PTR [rsp+0x88]
    0x214aebf: call   1e78750 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x214aec4: imul   r15d,ebx
    0x214aec8: mov    rdi,rax
    0x214aecb: mov    rsi,QWORD PTR [rsp+0x70]
    0x214aed0: call   1f6a050 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >::operator[](unsigned long)@plt>
    0x214aed5: add    DWORD PTR [rax],r15d
    0x214aed8: add    r14,0x10
    0x214aedc: cmp    r13,r14
    0x214aedf: jne    214ae3a
    0x214aee5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x214aef0: add    rbp,0x4
    0x214aef4: cmp    rbp,QWORD PTR [rsp+0x108]
    0x214aefc: mov    r13,QWORD PTR [rsp+0x38]
    0x214af01: mov    r14,QWORD PTR [rsp+0x10]
    0x214af06: lea    r15,[rsp+0x58]
    0x214af0b: jne    214ade3
    0x214af11: mov    rdi,QWORD PTR [r13+0x0]
    0x214af15: mov    esi,DWORD PTR [rsp+0x30]
    0x214af19: call   1f09ab0 <GameCore::Player::Instance::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x214af1e: mov    rbp,QWORD PTR [rsp+0xc8]
    0x214af26: mov    rbx,QWORD PTR [rsp+0x70]
    0x214af2b: test   al,al
    0x214af2d: jne    214af48
    0x214af2f: mov    rdi,QWORD PTR [rsp+0xf0]
    0x214af37: mov    rsi,rbx
    0x214af3a: call   1e54f50 <Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 1u, 0u> >::at(unsigned long) const@plt>
    0x214af3f: cmp    BYTE PTR [rax],0x0
    0x214af42: je     214ab09
    0x214af48: mov    rdi,QWORD PTR [r12]
    0x214af4c: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x214af51: test   al,al
    0x214af53: jne    214af77
    0x214af55: lea    rbx,[rsp+0x8]
    0x214af5a: mov    rdi,rbx
    0x214af5d: movss  xmm0,DWORD PTR [rip+0xcb13ef]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x214af65: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x214af6a: lea    rdi,[rsp+0x48]
    0x214af6f: mov    rsi,rbx
    0x214af72: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x214af77: mov    rbx,QWORD PTR [rsp+0xf8]
    0x214af7f: mov    r15d,DWORD PTR [rbx]
    0x214af82: mov    rdi,QWORD PTR [rsp+0x78]
    0x214af87: mov    r14,QWORD PTR [rsp+0x70]
    0x214af8c: mov    rsi,r14
    0x214af8f: call   1f65a60 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >::operator[](unsigned long) const@plt>
    0x214af94: mov    rsi,rbx
    0x214af97: cmp    r15d,DWORD PTR [rax]
    0x214af9a: jg     214afac
    0x214af9c: mov    rdi,QWORD PTR [rsp+0x78]
    0x214afa1: mov    rsi,r14
    0x214afa4: call   1f65a60 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >::operator[](unsigned long) const@plt>
    0x214afa9: mov    rsi,rax
    0x214afac: mov    rdi,QWORD PTR [rsp+0x118]
    0x214afb4: call   1e519b0 <void CopyAssignment<int, FAutoVariable<int, GameCore::AI::Military> >(FAutoVariable<int, GameCore::AI::Military>&, int const&)@plt>
    0x214afb9: lea    r15,[rsp+0x58]
    0x214afbe: mov    r14,QWORD PTR [rsp+0x10]
    0x214afc3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x214afd0: add    r12,0x8
    0x214afd4: cmp    r12,rbp
    0x214afd7: jne    214ad40
    0x214afdd: mov    rdi,QWORD PTR [r13+0x0]
    0x214afe1: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x214afe6: mov    rbx,rax
    0x214afe9: mov    rdi,rbx
    0x214afec: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x214aff1: mov    QWORD PTR [rsp+0x8],rax
    0x214aff6: mov    rdi,rbx
    0x214aff9: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x214affe: mov    QWORD PTR [rsp+0x28],rax
    0x214b003: lea    rdi,[rsp+0x8]
    0x214b008: lea    rsi,[rsp+0x28]
    0x214b00d: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x214b012: xor    r13d,r13d
    0x214b015: test   al,al
    0x214b017: je     214b062
    0x214b019: lea    rbx,[rsp+0x8]
    0x214b01e: lea    rbp,[rsp+0x28]
    0x214b023: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x214b030: mov    rdi,rbx
    0x214b033: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x214b038: mov    rdi,rax
    0x214b03b: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x214b040: mov    rdi,rax
    0x214b043: call   1e066f0 <GameCore::AI::CityBuild::IsUnderThreat() const@plt>
    0x214b048: or     r13b,al
    0x214b04b: mov    rdi,rbx
    0x214b04e: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x214b053: mov    rdi,rbx
    0x214b056: mov    rsi,rbp
    0x214b059: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x214b05e: test   al,al
    0x214b060: jne    214b030
    0x214b062: mov    BYTE PTR [rsp+0x8],0x0
    0x214b067: mov    rbx,QWORD PTR [rsp+0x18]
    0x214b06c: lea    rdi,[rbx+0x268]
    0x214b073: lea    rsi,[rsp+0x8]
    0x214b078: mov    QWORD PTR [rsp+0x30],rdi
    0x214b07d: call   1e48c50 <FAutoVariable<bool, GameCore::AI::Military>::operator=(bool&&)@plt>
    0x214b082: lea    r12,[rbx+0x290]
    0x214b089: mov    rdi,r12
    0x214b08c: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x214b091: test   eax,eax
    0x214b093: je     214b20f
    0x214b099: mov    rax,QWORD PTR [rsp+0x38]
    0x214b09e: mov    rdi,QWORD PTR [rax]
    0x214b0a1: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x214b0a6: test   al,al
    0x214b0a8: je     214b20f
    0x214b0ae: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x214b0b3: mov    rdi,rax
    0x214b0b6: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x214b0bb: mov    DWORD PTR [rsp+0x10],eax
    0x214b0bf: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x214b0c4: mov    esi,0xf
    0x214b0c9: mov    rdi,rax
    0x214b0cc: call   1dff6e0 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(int)@plt>
    0x214b0d1: mov    r15d,eax
    0x214b0d4: mov    rdi,r12
    0x214b0d7: call   1f69b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x214b0dc: mov    rbp,rax
    0x214b0df: mov    rdi,r12
    0x214b0e2: call   1e8cec0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x214b0e7: xor    r14d,r14d
    0x214b0ea: cmp    rbp,rax
    0x214b0ed: je     214b12d
    0x214b0ef: mov    ebx,r15d
    0x214b0f2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x214b100: mov    ecx,DWORD PTR [rbp-0x4]
    0x214b103: add    ecx,ebx
    0x214b105: add    rbp,0xfffffffffffffffc
    0x214b109: xor    eax,eax
    0x214b10b: cmp    ecx,DWORD PTR [rsp+0x10]
    0x214b10f: setg   cl
    0x214b112: mov    edx,r15d
    0x214b115: jg     214b119
    0x214b117: xor    edx,edx
    0x214b119: add    ebx,edx
    0x214b11b: mov    al,cl
    0x214b11d: add    r14d,eax
    0x214b120: mov    rdi,r12
    0x214b123: call   1e8cec0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x214b128: cmp    rbp,rax
    0x214b12b: jne    214b100
    0x214b12d: mov    rbx,QWORD PTR [rsp+0x38]
    0x214b132: mov    rdi,QWORD PTR [rbx]
    0x214b135: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x214b13a: mov    r15,rax
    0x214b13d: mov    rdi,QWORD PTR [rbx]
    0x214b140: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x214b145: mov    rdi,rax
    0x214b148: call   1e57970 <GameCore::Player::Stats::GetMaxMeleeStrengthTrained() const@plt>
    0x214b14d: mov    r12d,eax
    0x214b150: test   r14d,r14d
    0x214b153: je     214b20f
    0x214b159: mov    rax,QWORD PTR [rsp+0xd8]
    0x214b161: mov    eax,DWORD PTR [rax]
    0x214b163: mov    DWORD PTR [rsp+0x10],eax
    0x214b167: mov    rdi,r15
    0x214b16a: call   1e4d620 <GameCore::Player::Diplomacy::NumMajorCivWars() const@plt>
    0x214b16f: test   eax,eax
    0x214b171: jle    214b20f
    0x214b177: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x214b17c: mov    rdi,rax
    0x214b17f: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x214b184: mov    rbp,rax
    0x214b187: mov    rdi,rbp
    0x214b18a: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x214b18f: mov    rbx,rax
    0x214b192: mov    rdi,rbp
    0x214b195: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x214b19a: mov    rbp,rax
    0x214b19d: cmp    rbx,rbp
    0x214b1a0: je     214b20f
    0x214b1a2: imul   r14d,r14d
    0x214b1a6: add    r14d,0x1
    0x214b1aa: imul   r12d,r14d
    0x214b1ae: sub    DWORD PTR [rsp+0x10],r12d
    0x214b1b3: mov    rax,QWORD PTR [rsp+0x18]
    0x214b1b8: lea    r12,[rax+0x2b8]
    0x214b1bf: mov    rdi,QWORD PTR [rbx]
    0x214b1c2: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x214b1c7: mov    rdi,r15
    0x214b1ca: mov    esi,eax
    0x214b1cc: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x214b1d1: test   al,al
    0x214b1d3: je     214b1f0
    0x214b1d5: mov    rdi,QWORD PTR [rbx]
    0x214b1d8: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x214b1dd: movsxd rsi,eax
    0x214b1e0: mov    rdi,r12
    0x214b1e3: call   1f65a60 <Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >::operator[](unsigned long) const@plt>
    0x214b1e8: mov    ecx,DWORD PTR [rsp+0x10]
    0x214b1ec: cmp    DWORD PTR [rax],ecx
    0x214b1ee: jge    214b1fb
    0x214b1f0: add    rbx,0x8
    0x214b1f4: cmp    rbp,rbx
    0x214b1f7: jne    214b1bf
    0x214b1f9: jmp    214b20f
    0x214b1fb: mov    BYTE PTR [rsp+0x8],0x1
    0x214b200: lea    rsi,[rsp+0x8]
    0x214b205: mov    rdi,QWORD PTR [rsp+0x30]
    0x214b20a: call   1e48c50 <FAutoVariable<bool, GameCore::AI::Military>::operator=(bool&&)@plt>
    0x214b20f: lea    rdi,[rsp+0x8]
    0x214b214: xor    esi,esi
    0x214b216: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x214b21b: mov    rax,QWORD PTR [rsp+0x18]
    0x214b220: lea    rdi,[rax+0x488]
    0x214b227: lea    rsi,[rsp+0x8]
    0x214b22c: call   1eed9e0 <FAutoVariable<FixedPointT<8u>, GameCore::AI::Military>::operator=(FixedPointT<8u>&&)@plt>
    0x214b231: mov    rdi,QWORD PTR [rsp+0x20]
    0x214b236: call   1f5a200 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x214b23b: mov    r12,QWORD PTR [rip+0x19bd886]        # 3b08ac8 <GameCore::PSEUDOYIELD_UNIT_COMBAT-0xf7c48>
    0x214b242: movsxd rsi,DWORD PTR [r12]
    0x214b246: mov    rdi,rax
    0x214b249: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x214b24e: xor    esi,esi
    0x214b250: mov    rdi,rax
    0x214b253: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x214b258: mov    rax,QWORD PTR [rsp+0x18]
    0x214b25d: mov    ebx,DWORD PTR [rax+0x230]
    0x214b263: mov    r15d,DWORD PTR [rax+0x248]
    0x214b26a: mov    ebp,r15d
    0x214b26d: sub    ebp,ebx
    0x214b26f: jle    214b2ac
    0x214b271: mov    rdi,QWORD PTR [rsp+0x20]
    0x214b276: call   1f5a200 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x214b27b: cvtsi2ss xmm0,ebp
    0x214b27f: mulss  xmm0,DWORD PTR [rip+0xcb8641]        # 2e038c8 <typeinfo name for GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_5+0x38>
    0x214b287: movss  DWORD PTR [rsp+0x10],xmm0
    0x214b28d: movsxd rsi,DWORD PTR [r12]
    0x214b291: mov    rdi,rax
    0x214b294: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x214b299: mov    rdi,rax
    0x214b29c: movss  xmm0,DWORD PTR [rsp+0x10]
    0x214b2a2: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x214b2a7: jmp    214b3ac
    0x214b2ac: mov    ecx,DWORD PTR [rsp+0x50]
    0x214b2b0: mov    eax,DWORD PTR [rsp+0xc0]
    0x214b2b7: imul   eax,ecx
    0x214b2ba: sub    eax,ebx
    0x214b2bc: jle    214b2f5
    0x214b2be: cdq
    0x214b2bf: idiv   ecx
    0x214b2c1: lea    rdi,[rsp+0x8]
    0x214b2c6: mov    esi,eax
    0x214b2c8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x214b2cd: mov    rdi,QWORD PTR [rsp+0x20]
    0x214b2d2: call   1f5a200 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x214b2d7: movsxd rsi,DWORD PTR [r12]
    0x214b2db: mov    rdi,rax
    0x214b2de: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x214b2e3: lea    rsi,[rsp+0x8]
    0x214b2e8: mov    rdi,rax
    0x214b2eb: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x214b2f0: jmp    214b3ac
    0x214b2f5: lea    eax,[rbx-0x14]
    0x214b2f8: cmp    eax,r15d
    0x214b2fb: jle    214b3ac
    0x214b301: lea    eax,[rbx+0x3c]
    0x214b304: mov    rcx,QWORD PTR [rsp+0x18]
    0x214b309: mov    r14d,DWORD PTR [rcx+0x260]
    0x214b310: cmp    eax,r14d
    0x214b313: jge    214b35f
    0x214b315: mov    rdi,QWORD PTR [rsp+0x20]
    0x214b31a: call   1f5a200 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x214b31f: mov    ecx,0xffffffc4
    0x214b324: sub    ecx,ebx
    0x214b326: add    ecx,r14d
    0x214b329: cvtsi2ss xmm0,ecx
    0x214b32d: mulss  xmm0,DWORD PTR [rip+0xcdfedb]        # 2e2b210 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x50>
    0x214b335: minss  xmm0,DWORD PTR [rip+0xcdfedb]        # 2e2b218 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x58>
    0x214b33d: movss  DWORD PTR [rsp+0x10],xmm0
    0x214b343: movsxd rsi,DWORD PTR [r12]
    0x214b347: mov    rdi,rax
    0x214b34a: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x214b34f: mov    rdi,rax
    0x214b352: movss  xmm0,DWORD PTR [rsp+0x10]
    0x214b358: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x214b35d: jmp    214b3ac
    0x214b35f: add    r14d,0xffffffc4
    0x214b363: cmp    ebx,r14d
    0x214b366: cmovge r14d,ebx
    0x214b36a: mov    rdi,QWORD PTR [rsp+0x20]
    0x214b36f: call   1f5a200 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x214b374: sub    r15d,r14d
    0x214b377: cvtsi2ss xmm0,r15d
    0x214b37c: mulss  xmm0,DWORD PTR [rip+0xcdfe8c]        # 2e2b210 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x50>
    0x214b384: minss  xmm0,DWORD PTR [rip+0xcdfe88]        # 2e2b214 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x54>
    0x214b38c: movss  DWORD PTR [rsp+0x10],xmm0
    0x214b392: movsxd rsi,DWORD PTR [r12]
    0x214b396: mov    rdi,rax
    0x214b399: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x214b39e: mov    rdi,rax
    0x214b3a1: movss  xmm0,DWORD PTR [rsp+0x10]
    0x214b3a7: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x214b3ac: mov    rax,QWORD PTR [rsp+0x18]
    0x214b3b1: lea    r14,[rax+0x440]
    0x214b3b8: movsxd rsi,DWORD PTR [r12]
    0x214b3bc: mov    rdi,r14
    0x214b3bf: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x214b3c4: mov    rbx,rax
    0x214b3c7: lea    rdi,[rsp+0x8]
    0x214b3cc: lea    rsi,[rsp+0x48]
    0x214b3d1: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x214b3d6: lea    rsi,[rsp+0x8]
    0x214b3db: mov    rdi,rbx
    0x214b3de: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x214b3e3: test   al,al
    0x214b3e5: je     214b409
    0x214b3e7: mov    rdi,QWORD PTR [rsp+0x20]
    0x214b3ec: call   1f5a200 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x214b3f1: movsxd rsi,DWORD PTR [r12]
    0x214b3f5: mov    rdi,rax
    0x214b3f8: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x214b3fd: xor    esi,esi
    0x214b3ff: mov    rdi,rax
    0x214b402: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x214b407: jmp    214b453
    0x214b409: movsxd rsi,DWORD PTR [r12]
    0x214b40d: mov    rdi,r14
    0x214b410: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x214b415: mov    rbx,rax
    0x214b418: lea    rbp,[rsp+0x48]
    0x214b41d: mov    rdi,rbx
    0x214b420: mov    rsi,rbp
    0x214b423: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x214b428: mov    r15d,eax
    0x214b42b: mov    rdi,QWORD PTR [rsp+0x20]
    0x214b430: call   1f5a200 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x214b435: test   r15b,r15b
    0x214b438: cmovne rbx,rbp
    0x214b43c: movsxd rsi,DWORD PTR [r12]
    0x214b440: mov    rdi,rax
    0x214b443: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x214b448: mov    rdi,rax
    0x214b44b: mov    rsi,rbx
    0x214b44e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x214b453: test   r13b,r13b
    0x214b456: mov    rax,QWORD PTR [rsp+0x38]
    0x214b45b: mov    rcx,QWORD PTR [rsp+0x18]
    0x214b460: jne    214b4c9
    0x214b462: cmp    BYTE PTR [rcx+0x278],0x0
    0x214b469: jne    214b4c9
    0x214b46b: movsxd rsi,DWORD PTR [r12]
    0x214b46f: mov    rdi,r14
    0x214b472: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x214b477: mov    rbx,rax
    0x214b47a: lea    rdi,[rsp+0x8]
    0x214b47f: mov    esi,0x2
    0x214b484: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x214b489: lea    rbp,[rsp+0x8]
    0x214b48e: mov    rdi,rbp
    0x214b491: mov    rsi,rbx
    0x214b494: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x214b499: mov    r15d,eax
    0x214b49c: mov    rdi,QWORD PTR [rsp+0x20]
    0x214b4a1: call   1f5a200 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x214b4a6: test   r15b,r15b
    0x214b4a9: cmovne rbx,rbp
    0x214b4ad: movsxd rsi,DWORD PTR [r12]
    0x214b4b1: mov    rdi,rax
    0x214b4b4: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x214b4b9: mov    rdi,rax
    0x214b4bc: mov    rsi,rbx
    0x214b4bf: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x214b4c4: mov    rax,QWORD PTR [rsp+0x38]
    0x214b4c9: mov    rdi,QWORD PTR [rax]
    0x214b4cc: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x214b4d1: mov    rbx,rax
    0x214b4d4: mov    rdi,rbx
    0x214b4d7: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x214b4dc: mov    QWORD PTR [rsp+0x8],rax
    0x214b4e1: mov    rdi,rbx
    0x214b4e4: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x214b4e9: mov    QWORD PTR [rsp+0x28],rax
    0x214b4ee: lea    rdi,[rsp+0x8]
    0x214b4f3: lea    rsi,[rsp+0x28]
    0x214b4f8: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x214b4fd: xor    ebx,ebx
    0x214b4ff: test   al,al
    0x214b501: je     214b541
    0x214b503: xor    ebx,ebx
    0x214b505: lea    rbp,[rsp+0x8]
    0x214b50a: lea    r15,[rsp+0x28]
    0x214b50f: nop
    0x214b510: mov    rdi,rbp
    0x214b513: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x214b518: mov    rdi,rax
    0x214b51b: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x214b520: mov    rdi,rax
    0x214b523: call   1eb1950 <GameCore::AI::CityBuild::DefendersNeeded() const@plt>
    0x214b528: add    ebx,eax
    0x214b52a: mov    rdi,rbp
    0x214b52d: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x214b532: mov    rdi,rbp
    0x214b535: mov    rsi,r15
    0x214b538: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x214b53d: test   al,al
    0x214b53f: jne    214b510
    0x214b541: lea    rdi,[rsp+0xb0]
    0x214b549: mov    esi,0x1
    0x214b54e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x214b553: mov    rbp,QWORD PTR [rsp+0x38]
    0x214b558: mov    rax,QWORD PTR [rip+0x19c6f51]        # 3b124b0 <GameCore::PSEUDOYIELD_STANDING_ARMY_VALUE-0xee2c0>
    0x214b55f: mov    edx,DWORD PTR [rax]
    0x214b561: mov    rcx,QWORD PTR [rbp+0x0]
    0x214b565: lea    rdi,[rsp+0x8]
    0x214b56a: lea    rsi,[rsp+0xb0]
    0x214b572: mov    r8d,0xffffffff
    0x214b578: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x214b57d: lea    rdi,[rsp+0x40]
    0x214b582: mov    esi,ebx
    0x214b584: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x214b589: lea    rdi,[rsp+0x28]
    0x214b58e: lea    rsi,[rsp+0x8]
    0x214b593: lea    rdx,[rsp+0x40]
    0x214b598: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x214b59d: mov    rdi,QWORD PTR [rsp+0x20]
    0x214b5a2: call   1f5a200 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x214b5a7: movsxd rsi,DWORD PTR [r12]
    0x214b5ab: mov    rdi,rax
    0x214b5ae: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x214b5b3: lea    rsi,[rsp+0x28]
    0x214b5b8: mov    rdi,rax
    0x214b5bb: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x214b5c0: mov    rdi,QWORD PTR [rbp+0x0]
    0x214b5c4: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x214b5c9: mov    rdi,rax
    0x214b5cc: call   1e4d620 <GameCore::Player::Diplomacy::NumMajorCivWars() const@plt>
    0x214b5d1: mov    ebx,eax
    0x214b5d3: mov    rdi,QWORD PTR [rsp+0x20]
    0x214b5d8: call   1f5a200 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x214b5dd: cvtsi2ss xmm0,ebx
    0x214b5e1: mulss  xmm0,DWORD PTR [rip+0xcb0d6b]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x214b5e9: movss  DWORD PTR [rsp+0x10],xmm0
    0x214b5ef: mov    rcx,QWORD PTR [rip+0x19ca95a]        # 3b15f50 <GameCore::PSEUDOYIELD_NUCLEAR_WEAPON-0xea80c>
    0x214b5f6: movsxd rsi,DWORD PTR [rcx]
    0x214b5f9: mov    rdi,rax
    0x214b5fc: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x214b601: mov    rdi,rax
    0x214b604: movss  xmm0,DWORD PTR [rsp+0x10]
    0x214b60a: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x214b60f: mov    DWORD PTR [rsp+0x28],0xffffffff
    0x214b617: lea    rsi,[rsp+0x28]
    0x214b61c: mov    rdi,QWORD PTR [rsp+0xa8]
    0x214b624: call   1e64590 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Military>::operator=(GameCore::TechTypes&&)@plt>
    0x214b629: mov    rbx,QWORD PTR [rsp+0x110]
    0x214b631: mov    rdi,rbx
    0x214b634: call   1f779d0 <GameCore::AI::UnitProduction::begin() const@plt>
    0x214b639: mov    rbp,rax
    0x214b63c: mov    rdi,rbx
    0x214b63f: call   1e6bf40 <GameCore::AI::UnitProduction::end() const@plt>
    0x214b644: mov    rbx,rax
    0x214b647: cmp    rbp,rbx
    0x214b64a: je     214b740
    0x214b650: sub    rbx,rbp
    0x214b653: add    rbp,0x2c
    0x214b657: lea    r15,[rsp+0x28]
    0x214b65c: lea    r12,[rsp+0xb8]
    0x214b664: jmp    214b700
    0x214b669: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x214b66e: mov    esi,DWORD PTR [rbp-0x2c]
    0x214b671: mov    rdi,rax
    0x214b674: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x214b679: mov    rdi,rax
    0x214b67c: call   1eef460 <GameCore::Definition::Unit::GetPrereqTechReference() const@plt>
    0x214b681: mov    r13,rax
    0x214b684: test   r13,r13
    0x214b687: je     214b730
    0x214b68d: mov    rax,QWORD PTR [rsp+0x38]
    0x214b692: mov    rdi,QWORD PTR [rax]
    0x214b695: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x214b69a: mov    QWORD PTR [rsp+0x10],rax
    0x214b69f: mov    rdi,r13
    0x214b6a2: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x214b6a7: mov    rdi,QWORD PTR [rsp+0x10]
    0x214b6ac: mov    esi,eax
    0x214b6ae: call   1fb8ef0 <GameCore::Player::Techs::CanResearch(GameCore::TechTypes) const@plt>
    0x214b6b3: test   al,al
    0x214b6b5: je     214b730
    0x214b6b7: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x214b6bc: mov    esi,DWORD PTR [rbp-0x2c]
    0x214b6bf: mov    rdi,rax
    0x214b6c2: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x214b6c7: mov    rdi,rax
    0x214b6ca: call   1eef460 <GameCore::Definition::Unit::GetPrereqTechReference() const@plt>
    0x214b6cf: mov    rdi,rax
    0x214b6d2: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x214b6d7: mov    DWORD PTR [rsp+0x40],eax
    0x214b6db: mov    rdi,QWORD PTR [rsp+0xa8]
    0x214b6e3: lea    rsi,[rsp+0x40]
    0x214b6e8: call   1e64590 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Military>::operator=(GameCore::TechTypes&&)@plt>
    0x214b6ed: mov    rdi,r12
    0x214b6f0: mov    rsi,r15
    0x214b6f3: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x214b6f8: jmp    214b730
    0x214b6fa: nop    WORD PTR [rax+rax*1+0x0]
    0x214b700: cmp    BYTE PTR [rbp-0x1e],0x0
    0x214b704: jne    214b730
    0x214b706: mov    rdi,r15
    0x214b709: mov    rsi,rbp
    0x214b70c: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x214b711: mov    rdi,r15
    0x214b714: mov    rsi,r12
    0x214b717: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x214b71c: test   al,al
    0x214b71e: je     214b730
    0x214b720: cmp    BYTE PTR [rbp-0x22],0x0
    0x214b724: je     214b669
    0x214b72a: nop    WORD PTR [rax+rax*1+0x0]
    0x214b730: add    rbp,0x168
    0x214b737: add    rbx,0xfffffffffffffe98
    0x214b73e: jne    214b700
    0x214b740: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x214b745: mov    rcx,QWORD PTR [rax]
    0x214b748: mov    esi,0xad8594cc
    0x214b74d: mov    rdi,rax
    0x214b750: call   QWORD PTR [rcx+0x48]
    0x214b753: mov    rbp,rax
    0x214b756: test   rbp,rbp
    0x214b759: je     214b8da
    0x214b75f: mov    rax,QWORD PTR [rbp+0x0]
    0x214b763: mov    rdi,rbp
    0x214b766: call   QWORD PTR [rax+0x38]
    0x214b769: test   al,al
    0x214b76b: je     214b8da
    0x214b771: mov    rax,QWORD PTR [rbp+0x0]
    0x214b775: mov    r15,QWORD PTR [rax+0x10]
    0x214b779: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x214b77e: mov    rdi,rax
    0x214b781: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x214b786: mov    r13d,eax
    0x214b789: mov    rax,QWORD PTR [rsp+0x38]
    0x214b78e: mov    rdi,QWORD PTR [rax]
    0x214b791: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x214b796: mov    DWORD PTR [rsp+0x10],eax
    0x214b79a: mov    QWORD PTR [rsp+0x50],r15
    0x214b79f: mov    rax,QWORD PTR [rsp+0x18]
    0x214b7a4: mov    ecx,DWORD PTR [rax+0x230]
    0x214b7aa: mov    DWORD PTR [rsp+0x70],ecx
    0x214b7ae: mov    ebx,DWORD PTR [rax+0x248]
    0x214b7b4: mov    ecx,DWORD PTR [rax+0x260]
    0x214b7ba: mov    QWORD PTR [rsp+0x30],rcx
    0x214b7bf: mov    ecx,DWORD PTR [rax+0x4e0]
    0x214b7c5: mov    QWORD PTR [rsp+0x20],rcx
    0x214b7ca: mov    ecx,DWORD PTR [rax+0x4f8]
    0x214b7d0: mov    QWORD PTR [rsp+0x88],rcx
    0x214b7d8: mov    ecx,DWORD PTR [rax+0x4b0]
    0x214b7de: mov    QWORD PTR [rsp+0x80],rcx
    0x214b7e6: mov    r12d,DWORD PTR [rax+0x4c8]
    0x214b7ed: mov    DWORD PTR [rsp+0x28],0xffffffff
    0x214b7f5: lea    rsi,[rsp+0x28]
    0x214b7fa: mov    rdi,QWORD PTR [rsp+0xa8]
    0x214b802: call   1ef2170 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Military>::operator!=(GameCore::TechTypes const&) const@plt>
    0x214b807: test   al,al
    0x214b809: je     214b830
    0x214b80b: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x214b810: mov    rcx,QWORD PTR [rsp+0x18]
    0x214b815: mov    esi,DWORD PTR [rcx+0x680]
    0x214b81b: mov    rdi,rax
    0x214b81e: call   1f14090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::At(unsigned int) const@plt>
    0x214b823: mov    rdi,rax
    0x214b826: call   1fb7a60 <GameCore::Definition::Technology::GetTechnologyType() const@plt>
    0x214b82b: mov    r15,rax
    0x214b82e: jmp    214b837
    0x214b830: lea    r15,[rip+0xcdfd87]        # 2e2b5be <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x3fe>
    0x214b837: mov    rax,QWORD PTR [rip+0x19bd28a]        # 3b08ac8 <GameCore::PSEUDOYIELD_UNIT_COMBAT-0xf7c48>
    0x214b83e: movsxd rsi,DWORD PTR [rax]
    0x214b841: mov    rdi,r14
    0x214b844: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x214b849: mov    rdi,rax
    0x214b84c: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x214b851: cvtss2sd xmm0,xmm0
    0x214b855: lea    rsi,[rip+0xcdfd36]        # 2e2b592 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x3d2>
    0x214b85c: mov    al,0x1
    0x214b85e: mov    rdi,rbp
    0x214b861: mov    edx,r13d
    0x214b864: mov    ecx,DWORD PTR [rsp+0x10]
    0x214b868: mov    r8d,DWORD PTR [rsp+0x70]
    0x214b86d: mov    r9d,ebx
    0x214b870: push   r15
    0x214b872: push   r12
    0x214b874: push   QWORD PTR [rsp+0x90]
    0x214b87b: push   QWORD PTR [rsp+0xa0]
    0x214b882: push   QWORD PTR [rsp+0x40]
    0x214b886: push   QWORD PTR [rsp+0x58]
    0x214b88a: call   QWORD PTR [rsp+0x80]
    0x214b891: add    rsp,0x30
    0x214b895: mov    rax,QWORD PTR [rsp+0x18]
    0x214b89a: cmp    BYTE PTR [rax+0x278],0x0
    0x214b8a1: je     214b8da
    0x214b8a3: mov    rax,QWORD PTR [rbp+0x0]
    0x214b8a7: mov    r14,QWORD PTR [rax+0x10]
    0x214b8ab: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x214b8b0: mov    rdi,rax
    0x214b8b3: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x214b8b8: mov    ebx,eax
    0x214b8ba: mov    rax,QWORD PTR [rsp+0x38]
    0x214b8bf: mov    rdi,QWORD PTR [rax]
    0x214b8c2: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x214b8c7: mov    ecx,eax
    0x214b8c9: lea    rsi,[rip+0xcdfcf6]        # 2e2b5c6 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x406>
    0x214b8d0: xor    eax,eax
    0x214b8d2: mov    rdi,rbp
    0x214b8d5: mov    edx,ebx
    0x214b8d7: call   r14
    0x214b8da: lea    rdi,[rsp+0x90]
    0x214b8e2: call   1e8b8d0 <Types::Vector<float, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x214b8e7: lea    rdi,[rsp+0x58]
    0x214b8ec: call   1e45000 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x214b8f1: add    rsp,0x128
    0x214b8f8: pop    rbx
    0x214b8f9: pop    r12
    0x214b8fb: pop    r13
    0x214b8fd: pop    r14
    0x214b8ff: pop    r15
    0x214b901: pop    rbp
    0x214b902: ret
    0x214b903: jmp    214b974
    0x214b905: jmp    214b974
    0x214b907: jmp    214b974
    0x214b909: jmp    214b974
    0x214b90b: jmp    214b974
    0x214b90d: jmp    214b974
    0x214b90f: jmp    214b974
    0x214b911: jmp    214b974
    0x214b913: jmp    214b974
    0x214b915: jmp    214b974
    0x214b917: jmp    214b974
    0x214b919: jmp    214b974
    0x214b91b: jmp    214b974
    0x214b91d: jmp    214b974
    0x214b91f: jmp    214b974
    0x214b921: jmp    214b974
    0x214b923: jmp    214b974
    0x214b925: jmp    214b974
    0x214b927: jmp    214b974
    0x214b929: jmp    214b974
    0x214b92b: jmp    214b974
    0x214b92d: jmp    214b974
    0x214b92f: jmp    214b974
    0x214b931: jmp    214b974
    0x214b933: jmp    214b974
    0x214b935: jmp    214b974
    0x214b937: jmp    214b974
    0x214b939: jmp    214b974
    0x214b93b: jmp    214b974
    0x214b93d: jmp    214b974
    0x214b93f: mov    rbx,rax
    0x214b942: jmp    214b984
    0x214b944: jmp    214b974
    0x214b946: jmp    214b974
    0x214b948: mov    rbx,rax
    0x214b94b: jmp    214b984
    0x214b94d: mov    rbx,rax
    0x214b950: jmp    214b984
    0x214b952: jmp    214b974
    0x214b954: jmp    214b974
    0x214b956: jmp    214b974
    0x214b958: jmp    214b974
    0x214b95a: jmp    214b974
    0x214b95c: jmp    214b974
    0x214b95e: jmp    214b974
    0x214b960: jmp    214b974
    0x214b962: jmp    214b974
    0x214b964: jmp    214b974
    0x214b966: jmp    214b974
    0x214b968: jmp    214b974
    0x214b96a: jmp    214b974
    0x214b96c: jmp    214b974
    0x214b96e: jmp    214b974
    0x214b970: jmp    214b974
    0x214b972: jmp    214b974
    0x214b974: mov    rbx,rax
    0x214b977: lea    rdi,[rsp+0x90]
    0x214b97f: call   1e8b8d0 <Types::Vector<float, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x214b984: lea    rdi,[rsp+0x58]
    0x214b989: call   1e45000 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x214b98e: mov    rdi,rbx
    0x214b991: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x214a360";
}
// XP2 pending 0x214bcd0
void GameCore::AI::Military::AnalyzeExplorers() {
    /* XP2 assembly
    0x214bcd0: push   rbp
    0x214bcd1: push   r15
    0x214bcd3: push   r14
    0x214bcd5: push   r13
    0x214bcd7: push   r12
    0x214bcd9: push   rbx
    0x214bcda: sub    rsp,0x28
    0x214bcde: mov    r15,rdi
    0x214bce1: call   1ebab60 <GameCore::Definitions::GetUnitAiTypeDefinitions()@plt>
    0x214bce6: mov    rbp,rax
    0x214bce9: lea    rdi,[rip+0xcdf8ea]        # 2e2b5da <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x41a>
    0x214bcf0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x214bcf5: mov    DWORD PTR [rsp+0x24],eax
    0x214bcf9: mov    rdi,rbp
    0x214bcfc: call   1f5ad50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::begin() const@plt>
    0x214bd01: mov    rbx,rax
    0x214bd04: mov    rdi,rbp
    0x214bd07: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x214bd0c: mov    rbp,rax
    0x214bd0f: lea    rax,[rsp+0x24]
    0x214bd14: mov    QWORD PTR [rsp],rax
    0x214bd18: cmp    rbx,rbp
    0x214bd1b: je     214bd50
    0x214bd1d: mov    r14,rsp
    0x214bd20: lea    r12,[rsp+0x8]
    0x214bd25: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x214bd30: mov    rax,QWORD PTR [rbx]
    0x214bd33: mov    QWORD PTR [rsp+0x8],rax
    0x214bd38: mov    rdi,r14
    0x214bd3b: mov    rsi,r12
    0x214bd3e: call   214d410 <GameCore::AI::Military::AnalyzeExplorers()::$_0::operator()(GameCore::Definition::UnitAiType const* const&) const>
    0x214bd43: test   al,al
    0x214bd45: jne    214bd50
    0x214bd47: add    rbx,0x8
    0x214bd4b: cmp    rbp,rbx
    0x214bd4e: jne    214bd30
    0x214bd50: mov    rdi,QWORD PTR [rbx]
    0x214bd53: call   1e85010 <GameCore::Definition::UnitAiType::GetCollectionIndex() const@plt>
    0x214bd58: mov    r12d,eax
    0x214bd5b: mov    DWORD PTR [rsp],0x0
    0x214bd62: lea    rdi,[r15+0x4d0]
    0x214bd69: mov    rsi,rsp
    0x214bd6c: mov    QWORD PTR [rsp+0x10],rdi
    0x214bd71: call   1f1e840 <FAutoVariable<int, GameCore::AI::Military>::operator=(int&&)@plt>
    0x214bd76: mov    DWORD PTR [rsp],0x0
    0x214bd7d: lea    rdi,[r15+0x4e8]
    0x214bd84: mov    rsi,rsp
    0x214bd87: mov    QWORD PTR [rsp+0x18],rdi
    0x214bd8c: call   1f1e840 <FAutoVariable<int, GameCore::AI::Military>::operator=(int&&)@plt>
    0x214bd91: mov    rdi,QWORD PTR [r15+0x98]
    0x214bd98: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x214bd9d: mov    rdi,rax
    0x214bda0: call   1e0ea10 <GameCore::Player::Units::Begin() const@plt>
    0x214bda5: mov    QWORD PTR [rsp+0x8],rax
    0x214bdaa: mov    rdi,QWORD PTR [r15+0x98]
    0x214bdb1: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x214bdb6: mov    rdi,rax
    0x214bdb9: call   1f92020 <GameCore::Player::Units::End() const@plt>
    0x214bdbe: mov    QWORD PTR [rsp],rax
    0x214bdc2: lea    rdi,[rsp+0x8]
    0x214bdc7: mov    rsi,rsp
    0x214bdca: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x214bdcf: test   al,al
    0x214bdd1: je     214beb0
    0x214bdd7: lea    r14,[r15+0x4f8]
    0x214bdde: lea    r13,[r15+0x4e0]
    0x214bde5: lea    rbx,[rsp+0x8]
    0x214bdea: mov    rbp,rsp
    0x214bded: nop    DWORD PTR [rax]
    0x214bdf0: mov    rdi,rbx
    0x214bdf3: call   1fa62c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x214bdf8: mov    rdi,rax
    0x214bdfb: call   1f73000 <GameCore::Unit::IInstance::GetAIType() const@plt>
    0x214be00: cmp    eax,0x2
    0x214be03: jne    214be7d
    0x214be05: mov    rdi,rbx
    0x214be08: call   1fa62c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x214be0d: mov    rdi,rax
    0x214be10: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x214be15: mov    edi,eax
    0x214be17: mov    esi,r12d
    0x214be1a: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x214be1f: test   al,al
    0x214be21: je     214be50
    0x214be23: mov    rdi,QWORD PTR [r15+0x4f0]
    0x214be2a: mov    rax,r14
    0x214be2d: test   rdi,rdi
    0x214be30: je     214be7a
    0x214be32: mov    rax,QWORD PTR [rsp+0x18]
    0x214be37: mov    QWORD PTR [rsp],rax
    0x214be3b: add    rdi,0x38
    0x214be3f: mov    rsi,rbp
    0x214be42: mov    rdx,rbp
    0x214be45: call   1eb3dc0 <std::__1::pair<std::__1::__tree_iterator<FAutoVariableBase*, std::__1::__tree_node<FAutoVariableBase*, void*>*, long>, bool> std::__1::__tree<FAutoVariableBase*, std::__1::less<FAutoVariableBase*>, std::__1::allocator<FAutoVariableBase*> >::__emplace_unique_key_args<FAutoVariableBase*, FAutoVariableBase*>(FAutoVariableBase* const&, FAutoVariableBase*&&)@plt>
    0x214be4a: mov    rax,r14
    0x214be4d: jmp    214be7a
    0x214be4f: nop
    0x214be50: mov    rdi,QWORD PTR [r15+0x4d8]
    0x214be57: mov    rax,r13
    0x214be5a: test   rdi,rdi
    0x214be5d: je     214be7a
    0x214be5f: mov    rax,QWORD PTR [rsp+0x10]
    0x214be64: mov    QWORD PTR [rsp],rax
    0x214be68: add    rdi,0x38
    0x214be6c: mov    rsi,rbp
    0x214be6f: mov    rdx,rbp
    0x214be72: call   1eb3dc0 <std::__1::pair<std::__1::__tree_iterator<FAutoVariableBase*, std::__1::__tree_node<FAutoVariableBase*, void*>*, long>, bool> std::__1::__tree<FAutoVariableBase*, std::__1::less<FAutoVariableBase*>, std::__1::allocator<FAutoVariableBase*> >::__emplace_unique_key_args<FAutoVariableBase*, FAutoVariableBase*>(FAutoVariableBase* const&, FAutoVariableBase*&&)@plt>
    0x214be77: mov    rax,r13
    0x214be7a: add    DWORD PTR [rax],0x1
    0x214be7d: mov    rdi,rbx
    0x214be80: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x214be85: mov    rdi,QWORD PTR [r15+0x98]
    0x214be8c: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x214be91: mov    rdi,rax
    0x214be94: call   1f92020 <GameCore::Player::Units::End() const@plt>
    0x214be99: mov    QWORD PTR [rsp],rax
    0x214be9d: mov    rdi,rbx
    0x214bea0: mov    rsi,rbp
    0x214bea3: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x214bea8: test   al,al
    0x214beaa: jne    214bdf0
    0x214beb0: mov    rdi,QWORD PTR [r15+0x98]
    0x214beb7: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x214bebc: mov    rdi,rax
    0x214bebf: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x214bec4: mov    QWORD PTR [rsp+0x8],rax
    0x214bec9: mov    rdi,QWORD PTR [r15+0x98]
    0x214bed0: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x214bed5: mov    rdi,rax
    0x214bed8: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x214bedd: mov    QWORD PTR [rsp],rax
    0x214bee1: lea    rdi,[rsp+0x8]
    0x214bee6: mov    rsi,rsp
    0x214bee9: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x214beee: test   al,al
    0x214bef0: je     214bff3
    0x214bef6: lea    rbp,[rsp+0x8]
    0x214befb: mov    r14,rsp
    0x214befe: xchg   ax,ax
    0x214bf00: mov    rdi,rbp
    0x214bf03: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x214bf08: mov    rdi,rax
    0x214bf0b: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x214bf10: mov    rbx,rax
    0x214bf13: mov    rdi,rbx
    0x214bf16: call   1f1d650 <GameCore::City::BuildQueue::Front() const@plt>
    0x214bf1b: test   rax,rax
    0x214bf1e: je     214bfc0
    0x214bf24: mov    rdi,rbx
    0x214bf27: call   1f1d650 <GameCore::City::BuildQueue::Front() const@plt>
    0x214bf2c: cmp    DWORD PTR [rax+0x2c],0x0
    0x214bf30: jne    214bfc0
    0x214bf36: mov    rdi,rbx
    0x214bf39: call   1f1d650 <GameCore::City::BuildQueue::Front() const@plt>
    0x214bf3e: mov    rdi,rax
    0x214bf41: call   1eaca10 <GameCore::City::Operations::Build::ClassParameters::GetUnitType() const@plt>
    0x214bf46: mov    ebx,eax
    0x214bf48: mov    esi,0x2
    0x214bf4d: mov    edi,ebx
    0x214bf4f: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x214bf54: test   al,al
    0x214bf56: je     214bfc0
    0x214bf58: mov    edi,ebx
    0x214bf5a: mov    esi,r12d
    0x214bf5d: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x214bf62: test   al,al
    0x214bf64: je     214bf94
    0x214bf66: mov    rdi,QWORD PTR [r15+0x4f0]
    0x214bf6d: test   rdi,rdi
    0x214bf70: je     214bf8a
    0x214bf72: mov    rax,QWORD PTR [rsp+0x18]
    0x214bf77: mov    QWORD PTR [rsp],rax
    0x214bf7b: add    rdi,0x38
    0x214bf7f: mov    rsi,r14
    0x214bf82: mov    rdx,r14
    0x214bf85: call   1eb3dc0 <std::__1::pair<std::__1::__tree_iterator<FAutoVariableBase*, std::__1::__tree_node<FAutoVariableBase*, void*>*, long>, bool> std::__1::__tree<FAutoVariableBase*, std::__1::less<FAutoVariableBase*>, std::__1::allocator<FAutoVariableBase*> >::__emplace_unique_key_args<FAutoVariableBase*, FAutoVariableBase*>(FAutoVariableBase* const&, FAutoVariableBase*&&)@plt>
    0x214bf8a: add    DWORD PTR [r15+0x4f8],0x1
    0x214bf92: jmp    214bfc0
    0x214bf94: mov    rdi,QWORD PTR [r15+0x4d8]
    0x214bf9b: test   rdi,rdi
    0x214bf9e: je     214bfb8
    0x214bfa0: mov    rax,QWORD PTR [rsp+0x10]
    0x214bfa5: mov    QWORD PTR [rsp],rax
    0x214bfa9: add    rdi,0x38
    0x214bfad: mov    rsi,r14
    0x214bfb0: mov    rdx,r14
    0x214bfb3: call   1eb3dc0 <std::__1::pair<std::__1::__tree_iterator<FAutoVariableBase*, std::__1::__tree_node<FAutoVariableBase*, void*>*, long>, bool> std::__1::__tree<FAutoVariableBase*, std::__1::less<FAutoVariableBase*>, std::__1::allocator<FAutoVariableBase*> >::__emplace_unique_key_args<FAutoVariableBase*, FAutoVariableBase*>(FAutoVariableBase* const&, FAutoVariableBase*&&)@plt>
    0x214bfb8: add    DWORD PTR [r15+0x4e0],0x1
    0x214bfc0: mov    rdi,rbp
    0x214bfc3: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x214bfc8: mov    rdi,QWORD PTR [r15+0x98]
    0x214bfcf: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x214bfd4: mov    rdi,rax
    0x214bfd7: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x214bfdc: mov    QWORD PTR [rsp],rax
    0x214bfe0: mov    rdi,rbp
    0x214bfe3: mov    rsi,r14
    0x214bfe6: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x214bfeb: test   al,al
    0x214bfed: jne    214bf00
    0x214bff3: mov    rdi,QWORD PTR [r15+0x98]
    0x214bffa: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x214bfff: mov    r13,rax
    0x214c002: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x214c007: mov    eax,DWORD PTR [r15+0x4b0]
    0x214c00e: cmp    DWORD PTR [r15+0x4e0],eax
    0x214c015: jge    214c2ac
    0x214c01b: mov    rdi,r13
    0x214c01e: call   1f84760 <GameCore::Player::Units::Begin()@plt>
    0x214c023: mov    QWORD PTR [rsp+0x8],rax
    0x214c028: mov    rdi,r13
    0x214c02b: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x214c030: mov    QWORD PTR [rsp],rax
    0x214c034: lea    rdi,[rsp+0x8]
    0x214c039: mov    rsi,rsp
    0x214c03c: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x214c041: test   al,al
    0x214c043: je     214c167
    0x214c049: lea    rbp,[rsp+0x8]
    0x214c04e: mov    r14,rsp
    0x214c051: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x214c060: mov    rdi,rbp
    0x214c063: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c068: mov    rdi,rax
    0x214c06b: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x214c070: cmp    eax,0xffffffff
    0x214c073: jne    214c140
    0x214c079: mov    rdi,rbp
    0x214c07c: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c081: mov    rdi,rax
    0x214c084: call   1f73000 <GameCore::Unit::IInstance::GetAIType() const@plt>
    0x214c089: cmp    eax,0x2
    0x214c08c: je     214c140
    0x214c092: mov    rdi,rbp
    0x214c095: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c09a: mov    rdi,rax
    0x214c09d: call   1f73000 <GameCore::Unit::IInstance::GetAIType() const@plt>
    0x214c0a2: cmp    eax,0x4
    0x214c0a5: je     214c140
    0x214c0ab: mov    rdi,QWORD PTR [r15+0x98]
    0x214c0b2: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x214c0b7: mov    rdi,rax
    0x214c0ba: call   1ee9f70 <GameCore::AI::GrandStrategic::GetUnitProduction()@plt>
    0x214c0bf: mov    rdi,rbp
    0x214c0c2: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c0c7: mov    rdi,rax
    0x214c0ca: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x214c0cf: mov    esi,0x2
    0x214c0d4: mov    edi,eax
    0x214c0d6: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x214c0db: test   al,al
    0x214c0dd: je     214c140
    0x214c0df: mov    rdi,rbp
    0x214c0e2: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c0e7: mov    esi,0x2
    0x214c0ec: mov    rdi,rax
    0x214c0ef: call   1e5f180 <GameCore::Unit::Instance::SetAIType(GameCore::UnitAITypes)@plt>
    0x214c0f4: mov    rdi,QWORD PTR [r15+0x4d8]
    0x214c0fb: test   rdi,rdi
    0x214c0fe: je     214c118
    0x214c100: mov    rax,QWORD PTR [rsp+0x10]
    0x214c105: mov    QWORD PTR [rsp],rax
    0x214c109: add    rdi,0x38
    0x214c10d: mov    rsi,r14
    0x214c110: mov    rdx,r14
    0x214c113: call   1eb3dc0 <std::__1::pair<std::__1::__tree_iterator<FAutoVariableBase*, std::__1::__tree_node<FAutoVariableBase*, void*>*, long>, bool> std::__1::__tree<FAutoVariableBase*, std::__1::less<FAutoVariableBase*>, std::__1::allocator<FAutoVariableBase*> >::__emplace_unique_key_args<FAutoVariableBase*, FAutoVariableBase*>(FAutoVariableBase* const&, FAutoVariableBase*&&)@plt>
    0x214c118: mov    eax,DWORD PTR [r15+0x4e0]
    0x214c11f: add    eax,0x1
    0x214c122: mov    DWORD PTR [r15+0x4e0],eax
    0x214c129: cmp    eax,DWORD PTR [r15+0x4b0]
    0x214c130: jge    214c167
    0x214c132: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x214c140: mov    rdi,rbp
    0x214c143: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x214c148: mov    rdi,r13
    0x214c14b: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x214c150: mov    QWORD PTR [rsp],rax
    0x214c154: mov    rdi,rbp
    0x214c157: mov    rsi,r14
    0x214c15a: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x214c15f: test   al,al
    0x214c161: jne    214c060
    0x214c167: mov    eax,DWORD PTR [r15+0x4e0]
    0x214c16e: cmp    eax,DWORD PTR [r15+0x4b0]
    0x214c175: jge    214c3c7
    0x214c17b: mov    rdi,r13
    0x214c17e: call   1f84760 <GameCore::Player::Units::Begin()@plt>
    0x214c183: mov    QWORD PTR [rsp+0x8],rax
    0x214c188: mov    rdi,r13
    0x214c18b: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x214c190: mov    QWORD PTR [rsp],rax
    0x214c194: lea    rdi,[rsp+0x8]
    0x214c199: mov    rsi,rsp
    0x214c19c: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x214c1a1: test   al,al
    0x214c1a3: je     214c3c7
    0x214c1a9: lea    rbx,[rsp+0x8]
    0x214c1ae: mov    rbp,rsp
    0x214c1b1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x214c1c0: mov    rdi,rbx
    0x214c1c3: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c1c8: mov    rdi,rax
    0x214c1cb: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x214c1d0: cmp    eax,0xffffffff
    0x214c1d3: jne    214c280
    0x214c1d9: mov    rdi,rbx
    0x214c1dc: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c1e1: mov    rdi,rax
    0x214c1e4: call   1f73000 <GameCore::Unit::IInstance::GetAIType() const@plt>
    0x214c1e9: cmp    eax,0x2
    0x214c1ec: je     214c280
    0x214c1f2: mov    rdi,QWORD PTR [r15+0x98]
    0x214c1f9: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x214c1fe: mov    rdi,rax
    0x214c201: call   1ee9f70 <GameCore::AI::GrandStrategic::GetUnitProduction()@plt>
    0x214c206: mov    rdi,rbx
    0x214c209: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c20e: mov    rdi,rax
    0x214c211: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x214c216: mov    esi,0x3
    0x214c21b: mov    edi,eax
    0x214c21d: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x214c222: test   al,al
    0x214c224: je     214c280
    0x214c226: mov    rdi,rbx
    0x214c229: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c22e: mov    esi,0x2
    0x214c233: mov    rdi,rax
    0x214c236: call   1e5f180 <GameCore::Unit::Instance::SetAIType(GameCore::UnitAITypes)@plt>
    0x214c23b: mov    rdi,QWORD PTR [r15+0x4d8]
    0x214c242: test   rdi,rdi
    0x214c245: je     214c25f
    0x214c247: mov    rax,QWORD PTR [rsp+0x10]
    0x214c24c: mov    QWORD PTR [rsp],rax
    0x214c250: add    rdi,0x38
    0x214c254: mov    rsi,rbp
    0x214c257: mov    rdx,rbp
    0x214c25a: call   1eb3dc0 <std::__1::pair<std::__1::__tree_iterator<FAutoVariableBase*, std::__1::__tree_node<FAutoVariableBase*, void*>*, long>, bool> std::__1::__tree<FAutoVariableBase*, std::__1::less<FAutoVariableBase*>, std::__1::allocator<FAutoVariableBase*> >::__emplace_unique_key_args<FAutoVariableBase*, FAutoVariableBase*>(FAutoVariableBase* const&, FAutoVariableBase*&&)@plt>
    0x214c25f: mov    eax,DWORD PTR [r15+0x4e0]
    0x214c266: add    eax,0x1
    0x214c269: mov    DWORD PTR [r15+0x4e0],eax
    0x214c270: cmp    eax,DWORD PTR [r15+0x4b0]
    0x214c277: jge    214c3c7
    0x214c27d: nop    DWORD PTR [rax]
    0x214c280: mov    rdi,rbx
    0x214c283: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x214c288: mov    rdi,r13
    0x214c28b: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x214c290: mov    QWORD PTR [rsp],rax
    0x214c294: mov    rdi,rbx
    0x214c297: mov    rsi,rbp
    0x214c29a: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x214c29f: test   al,al
    0x214c2a1: jne    214c1c0
    0x214c2a7: jmp    214c3c7
    0x214c2ac: jle    214c3c7
    0x214c2b2: mov    rdi,r13
    0x214c2b5: call   1f84760 <GameCore::Player::Units::Begin()@plt>
    0x214c2ba: mov    QWORD PTR [rsp+0x8],rax
    0x214c2bf: mov    rdi,r13
    0x214c2c2: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x214c2c7: mov    QWORD PTR [rsp],rax
    0x214c2cb: lea    rdi,[rsp+0x8]
    0x214c2d0: mov    rsi,rsp
    0x214c2d3: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x214c2d8: test   al,al
    0x214c2da: je     214c3c7
    0x214c2e0: lea    rbx,[rsp+0x8]
    0x214c2e5: mov    rbp,rsp
    0x214c2e8: nop    DWORD PTR [rax+rax*1+0x0]
    0x214c2f0: mov    rdi,rbx
    0x214c2f3: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c2f8: mov    rdi,rax
    0x214c2fb: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x214c300: cmp    eax,0xffffffff
    0x214c303: jne    214c3a0
    0x214c309: mov    rdi,rbx
    0x214c30c: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c311: mov    rdi,rax
    0x214c314: call   1f73000 <GameCore::Unit::IInstance::GetAIType() const@plt>
    0x214c319: cmp    eax,0x2
    0x214c31c: jne    214c3a0
    0x214c322: mov    rdi,rbx
    0x214c325: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c32a: mov    rdi,rax
    0x214c32d: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x214c332: mov    esi,0x3
    0x214c337: mov    edi,eax
    0x214c339: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x214c33e: test   al,al
    0x214c340: je     214c3a0
    0x214c342: mov    rdi,rbx
    0x214c345: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c34a: mov    esi,0x3
    0x214c34f: mov    rdi,rax
    0x214c352: call   1e5f180 <GameCore::Unit::Instance::SetAIType(GameCore::UnitAITypes)@plt>
    0x214c357: mov    rdi,QWORD PTR [r15+0x4d8]
    0x214c35e: test   rdi,rdi
    0x214c361: je     214c37b
    0x214c363: mov    rax,QWORD PTR [rsp+0x10]
    0x214c368: mov    QWORD PTR [rsp],rax
    0x214c36c: add    rdi,0x38
    0x214c370: mov    rsi,rbp
    0x214c373: mov    rdx,rbp
    0x214c376: call   1eb3dc0 <std::__1::pair<std::__1::__tree_iterator<FAutoVariableBase*, std::__1::__tree_node<FAutoVariableBase*, void*>*, long>, bool> std::__1::__tree<FAutoVariableBase*, std::__1::less<FAutoVariableBase*>, std::__1::allocator<FAutoVariableBase*> >::__emplace_unique_key_args<FAutoVariableBase*, FAutoVariableBase*>(FAutoVariableBase* const&, FAutoVariableBase*&&)@plt>
    0x214c37b: mov    eax,DWORD PTR [r15+0x4e0]
    0x214c382: add    eax,0xffffffff
    0x214c385: mov    DWORD PTR [r15+0x4e0],eax
    0x214c38c: cmp    eax,DWORD PTR [r15+0x4b0]
    0x214c393: jle    214c3c7
    0x214c395: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x214c3a0: mov    rdi,rbx
    0x214c3a3: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x214c3a8: mov    rdi,r13
    0x214c3ab: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x214c3b0: mov    QWORD PTR [rsp],rax
    0x214c3b4: mov    rdi,rbx
    0x214c3b7: mov    rsi,rbp
    0x214c3ba: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x214c3bf: test   al,al
    0x214c3c1: jne    214c2f0
    0x214c3c7: mov    eax,DWORD PTR [r15+0x4c8]
    0x214c3ce: cmp    DWORD PTR [r15+0x4f8],eax
    0x214c3d5: jge    214c51c
    0x214c3db: mov    rdi,r13
    0x214c3de: call   1f84760 <GameCore::Player::Units::Begin()@plt>
    0x214c3e3: mov    QWORD PTR [rsp+0x8],rax
    0x214c3e8: mov    rdi,r13
    0x214c3eb: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x214c3f0: mov    QWORD PTR [rsp],rax
    0x214c3f4: lea    rdi,[rsp+0x8]
    0x214c3f9: mov    rsi,rsp
    0x214c3fc: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x214c401: test   al,al
    0x214c403: je     214c657
    0x214c409: lea    rbx,[rsp+0x8]
    0x214c40e: mov    rbp,rsp
    0x214c411: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x214c420: mov    rdi,rbx
    0x214c423: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c428: mov    rdi,rax
    0x214c42b: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x214c430: cmp    eax,0xffffffff
    0x214c433: jne    214c4f0
    0x214c439: mov    rdi,rbx
    0x214c43c: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c441: mov    rdi,rax
    0x214c444: call   1f73000 <GameCore::Unit::IInstance::GetAIType() const@plt>
    0x214c449: cmp    eax,0x2
    0x214c44c: je     214c4f0
    0x214c452: mov    rdi,rbx
    0x214c455: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c45a: mov    rdi,rax
    0x214c45d: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x214c462: mov    esi,0x2
    0x214c467: mov    edi,eax
    0x214c469: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x214c46e: test   al,al
    0x214c470: je     214c4f0
    0x214c472: mov    rdi,rbx
    0x214c475: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c47a: mov    rdi,rax
    0x214c47d: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x214c482: mov    edi,eax
    0x214c484: mov    esi,r12d
    0x214c487: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x214c48c: test   al,al
    0x214c48e: je     214c4f0
    0x214c490: mov    rdi,rbx
    0x214c493: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c498: mov    esi,0x2
    0x214c49d: mov    rdi,rax
    0x214c4a0: call   1e5f180 <GameCore::Unit::Instance::SetAIType(GameCore::UnitAITypes)@plt>
    0x214c4a5: mov    rdi,QWORD PTR [r15+0x4f0]
    0x214c4ac: test   rdi,rdi
    0x214c4af: je     214c4c9
    0x214c4b1: mov    rax,QWORD PTR [rsp+0x18]
    0x214c4b6: mov    QWORD PTR [rsp],rax
    0x214c4ba: add    rdi,0x38
    0x214c4be: mov    rsi,rbp
    0x214c4c1: mov    rdx,rbp
    0x214c4c4: call   1eb3dc0 <std::__1::pair<std::__1::__tree_iterator<FAutoVariableBase*, std::__1::__tree_node<FAutoVariableBase*, void*>*, long>, bool> std::__1::__tree<FAutoVariableBase*, std::__1::less<FAutoVariableBase*>, std::__1::allocator<FAutoVariableBase*> >::__emplace_unique_key_args<FAutoVariableBase*, FAutoVariableBase*>(FAutoVariableBase* const&, FAutoVariableBase*&&)@plt>
    0x214c4c9: mov    eax,DWORD PTR [r15+0x4f8]
    0x214c4d0: add    eax,0x1
    0x214c4d3: mov    DWORD PTR [r15+0x4f8],eax
    0x214c4da: cmp    eax,DWORD PTR [r15+0x4c8]
    0x214c4e1: jge    214c657
    0x214c4e7: nop    WORD PTR [rax+rax*1+0x0]
    0x214c4f0: mov    rdi,rbx
    0x214c4f3: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x214c4f8: mov    rdi,r13
    0x214c4fb: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x214c500: mov    QWORD PTR [rsp],rax
    0x214c504: mov    rdi,rbx
    0x214c507: mov    rsi,rbp
    0x214c50a: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x214c50f: test   al,al
    0x214c511: jne    214c420
    0x214c517: jmp    214c657
    0x214c51c: jle    214c657
    0x214c522: mov    rdi,r13
    0x214c525: call   1f84760 <GameCore::Player::Units::Begin()@plt>
    0x214c52a: mov    QWORD PTR [rsp+0x8],rax
    0x214c52f: mov    rdi,r13
    0x214c532: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x214c537: mov    QWORD PTR [rsp],rax
    0x214c53b: lea    rdi,[rsp+0x8]
    0x214c540: mov    rsi,rsp
    0x214c543: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x214c548: test   al,al
    0x214c54a: je     214c657
    0x214c550: lea    rbx,[rsp+0x8]
    0x214c555: mov    rbp,rsp
    0x214c558: nop    DWORD PTR [rax+rax*1+0x0]
    0x214c560: mov    rdi,rbx
    0x214c563: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c568: mov    rdi,rax
    0x214c56b: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x214c570: cmp    eax,0xffffffff
    0x214c573: jne    214c630
    0x214c579: mov    rdi,rbx
    0x214c57c: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c581: mov    rdi,rax
    0x214c584: call   1f73000 <GameCore::Unit::IInstance::GetAIType() const@plt>
    0x214c589: cmp    eax,0x2
    0x214c58c: jne    214c630
    0x214c592: mov    rdi,rbx
    0x214c595: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c59a: mov    rdi,rax
    0x214c59d: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x214c5a2: mov    esi,0x3
    0x214c5a7: mov    edi,eax
    0x214c5a9: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x214c5ae: test   al,al
    0x214c5b0: je     214c630
    0x214c5b2: mov    rdi,rbx
    0x214c5b5: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c5ba: mov    rdi,rax
    0x214c5bd: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x214c5c2: mov    edi,eax
    0x214c5c4: mov    esi,r12d
    0x214c5c7: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x214c5cc: test   al,al
    0x214c5ce: je     214c630
    0x214c5d0: mov    rdi,rbx
    0x214c5d3: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x214c5d8: mov    esi,0x3
    0x214c5dd: mov    rdi,rax
    0x214c5e0: call   1e5f180 <GameCore::Unit::Instance::SetAIType(GameCore::UnitAITypes)@plt>
    0x214c5e5: mov    rdi,QWORD PTR [r15+0x4f0]
    0x214c5ec: test   rdi,rdi
    0x214c5ef: je     214c609
    0x214c5f1: mov    rax,QWORD PTR [rsp+0x18]
    0x214c5f6: mov    QWORD PTR [rsp],rax
    0x214c5fa: add    rdi,0x38
    0x214c5fe: mov    rsi,rbp
    0x214c601: mov    rdx,rbp
    0x214c604: call   1eb3dc0 <std::__1::pair<std::__1::__tree_iterator<FAutoVariableBase*, std::__1::__tree_node<FAutoVariableBase*, void*>*, long>, bool> std::__1::__tree<FAutoVariableBase*, std::__1::less<FAutoVariableBase*>, std::__1::allocator<FAutoVariableBase*> >::__emplace_unique_key_args<FAutoVariableBase*, FAutoVariableBase*>(FAutoVariableBase* const&, FAutoVariableBase*&&)@plt>
    0x214c609: mov    eax,DWORD PTR [r15+0x4f8]
    0x214c610: add    eax,0xffffffff
    0x214c613: mov    DWORD PTR [r15+0x4f8],eax
    0x214c61a: cmp    eax,DWORD PTR [r15+0x4c8]
    0x214c621: jle    214c657
    0x214c623: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x214c630: mov    rdi,rbx
    0x214c633: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x214c638: mov    rdi,r13
    0x214c63b: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x214c640: mov    QWORD PTR [rsp],rax
    0x214c644: mov    rdi,rbx
    0x214c647: mov    rsi,rbp
    0x214c64a: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x214c64f: test   al,al
    0x214c651: jne    214c560
    0x214c657: add    rsp,0x28
    0x214c65b: pop    rbx
    0x214c65c: pop    r12
    0x214c65e: pop    r13
    0x214c660: pop    r14
    0x214c662: pop    r15
    0x214c664: pop    rbp
    0x214c665: ret
    */
    throw "TODO: reconstruct 0x214bcd0";
}
// XP2 pending 0x214b9a0
void GameCore::AI::Military::AnalyzeDefenses() {
    /* XP2 assembly
    0x214b9a0: push   rbp
    0x214b9a1: push   r15
    0x214b9a3: push   r14
    0x214b9a5: push   r13
    0x214b9a7: push   r12
    0x214b9a9: push   rbx
    0x214b9aa: sub    rsp,0x48
    0x214b9ae: mov    rbx,rdi
    0x214b9b1: mov    rdi,QWORD PTR [rbx+0x98]
    0x214b9b8: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x214b9bd: mov    rdi,rax
    0x214b9c0: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x214b9c5: mov    QWORD PTR [rsp+0x18],rax
    0x214b9ca: mov    QWORD PTR [rsp+0x8],rbx
    0x214b9cf: mov    rdi,QWORD PTR [rbx+0x98]
    0x214b9d6: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x214b9db: mov    rdi,rax
    0x214b9de: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x214b9e3: mov    QWORD PTR [rsp+0x10],rax
    0x214b9e8: lea    rdi,[rsp+0x18]
    0x214b9ed: lea    rsi,[rsp+0x10]
    0x214b9f2: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x214b9f7: test   al,al
    0x214b9f9: je     214bb4c
    0x214b9ff: mov    rax,QWORD PTR [rsp+0x8]
    0x214ba04: lea    rbp,[rax+0x550]
    0x214ba0b: lea    r14,[rsp+0x18]
    0x214ba10: lea    r15,[rsp+0x10]
    0x214ba15: mov    QWORD PTR [rsp+0x20],rbp
    0x214ba1a: nop    WORD PTR [rax+rax*1+0x0]
    0x214ba20: mov    rdi,r14
    0x214ba23: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x214ba28: mov    rdi,rax
    0x214ba2b: call   1ef4ec0 <GameCore::City::Instance::IsCapital() const@plt>
    0x214ba30: mov    cl,0x1
    0x214ba32: test   al,al
    0x214ba34: je     214ba4c
    0x214ba36: mov    rdi,r14
    0x214ba39: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x214ba3e: mov    rdi,rax
    0x214ba41: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x214ba46: cmp    eax,0x4
    0x214ba49: setg   cl
    0x214ba4c: movzx  ebx,cl
    0x214ba4f: mov    rdi,r14
    0x214ba52: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x214ba57: mov    rdi,rax
    0x214ba5a: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x214ba5f: xor    esi,esi
    0x214ba61: xor    edx,edx
    0x214ba63: xor    ecx,ecx
    0x214ba65: xor    r8d,r8d
    0x214ba68: xor    r9d,r9d
    0x214ba6b: mov    rdi,rax
    0x214ba6e: call   1fb89f0 <GameCore::City::Districts::GetNumDistricts(bool, bool, bool, bool, bool) const@plt>
    0x214ba73: lea    r13d,[rbx+0x1]
    0x214ba77: cmp    eax,0x3
    0x214ba7a: cmovle r13d,ebx
    0x214ba7e: test   r13d,r13d
    0x214ba81: je     214bb13
    0x214ba87: mov    r12,r14
    0x214ba8a: mov    rdi,r14
    0x214ba8d: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x214ba92: mov    rdi,rax
    0x214ba95: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x214ba9a: mov    r14d,eax
    0x214ba9d: mov    rdi,rbp
    0x214baa0: call   1f0bf30 <Types::Vector<GameCore::AI::MilitaryDefense, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x214baa5: mov    rbx,rax
    0x214baa8: mov    rdi,rbp
    0x214baab: call   1e0f060 <Types::Vector<GameCore::AI::MilitaryDefense, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x214bab0: mov    rbp,rax
    0x214bab3: mov    DWORD PTR [rsp+0x10],r14d
    0x214bab8: mov    r14,r12
    0x214babb: cmp    rbx,rbp
    0x214babe: je     214bad8
    0x214bac0: mov    rdi,r15
    0x214bac3: mov    rsi,rbx
    0x214bac6: call   214d430 <GameCore::AI::Military::AnalyzeDefenses()::$_1::operator()(GameCore::AI::MilitaryDefense const&) const>
    0x214bacb: test   al,al
    0x214bacd: jne    214bad8
    0x214bacf: add    rbx,0x58
    0x214bad3: cmp    rbp,rbx
    0x214bad6: jne    214bac0
    0x214bad8: mov    rbp,QWORD PTR [rsp+0x20]
    0x214badd: mov    rdi,rbp
    0x214bae0: call   1e0f060 <Types::Vector<GameCore::AI::MilitaryDefense, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x214bae5: cmp    rbx,rax
    0x214bae8: jne    214bb08
    0x214baea: mov    rdi,rbp
    0x214baed: call   1fb3aa0 <Types::Vector<GameCore::AI::MilitaryDefense, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x214baf2: mov    rbx,rax
    0x214baf5: mov    rdi,r14
    0x214baf8: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x214bafd: mov    rdi,rbx
    0x214bb00: mov    rsi,rax
    0x214bb03: call   1e81490 <GameCore::AI::MilitaryDefense::Initialize(GameCore::City::Instance const*)@plt>
    0x214bb08: mov    rdi,rbx
    0x214bb0b: mov    esi,r13d
    0x214bb0e: call   1ea7400 <GameCore::AI::MilitaryDefense::SetNeededDefenders(int)@plt>
    0x214bb13: mov    rdi,r14
    0x214bb16: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x214bb1b: mov    rax,QWORD PTR [rsp+0x8]
    0x214bb20: mov    rdi,QWORD PTR [rax+0x98]
    0x214bb27: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x214bb2c: mov    rdi,rax
    0x214bb2f: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x214bb34: mov    QWORD PTR [rsp+0x10],rax
    0x214bb39: mov    rdi,r14
    0x214bb3c: mov    rsi,r15
    0x214bb3f: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x214bb44: test   al,al
    0x214bb46: jne    214ba20
    0x214bb4c: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x214bb51: mov    rcx,QWORD PTR [rax]
    0x214bb54: mov    rdi,rax
    0x214bb57: call   QWORD PTR [rcx+0x110]
    0x214bb5d: mov    QWORD PTR [rsp+0x38],rax
    0x214bb62: mov    rax,QWORD PTR [rsp+0x8]
    0x214bb67: mov    rdi,QWORD PTR [rax+0x98]
    0x214bb6e: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x214bb73: mov    rdi,rax
    0x214bb76: call   1f80380 <GameCore::AI::GrandStrategic::GetPrimaryRegions() const@plt>
    0x214bb7b: mov    rbp,rax
    0x214bb7e: mov    rdi,rbp
    0x214bb81: call   1e683b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x214bb86: mov    rbx,rax
    0x214bb89: mov    rdi,rbp
    0x214bb8c: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x214bb91: mov    QWORD PTR [rsp+0x30],rax
    0x214bb96: cmp    rbx,rax
    0x214bb99: je     214bcb9
    0x214bb9f: mov    rax,QWORD PTR [rsp+0x8]
    0x214bba4: lea    rax,[rax+0x550]
    0x214bbab: mov    QWORD PTR [rsp+0x28],rax
    0x214bbb0: lea    rbp,[rsp+0x18]
    0x214bbb5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x214bbc0: mov    QWORD PTR [rsp+0x40],rbx
    0x214bbc5: mov    esi,DWORD PTR [rbx]
    0x214bbc7: mov    rdi,QWORD PTR [rsp+0x38]
    0x214bbcc: call   1f8a410 <GameCore::Map::Region::Container::Get(int) const@plt>
    0x214bbd1: mov    r15,rax
    0x214bbd4: test   r15,r15
    0x214bbd7: mov    rbx,QWORD PTR [rsp+0x28]
    0x214bbdc: je     214bca5
    0x214bbe2: mov    rdi,r15
    0x214bbe5: call   1f67030 <GameCore::Map::Region::Instance::begin() const@plt>
    0x214bbea: mov    r14,rax
    0x214bbed: mov    rdi,r15
    0x214bbf0: call   1fa2af0 <GameCore::Map::Region::Instance::end() const@plt>
    0x214bbf5: mov    QWORD PTR [rsp+0x20],rax
    0x214bbfa: cmp    r14,rax
    0x214bbfd: je     214bca5
    0x214bc03: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x214bc10: mov    r12d,DWORD PTR [r14]
    0x214bc13: mov    rdi,rbx
    0x214bc16: call   1f0bf30 <Types::Vector<GameCore::AI::MilitaryDefense, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x214bc1b: mov    r13,rax
    0x214bc1e: mov    rdi,rbx
    0x214bc21: call   1e0f060 <Types::Vector<GameCore::AI::MilitaryDefense, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x214bc26: mov    r15,rax
    0x214bc29: mov    DWORD PTR [rsp+0x18],r12d
    0x214bc2e: cmp    r13,r15
    0x214bc31: je     214bc58
    0x214bc33: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x214bc40: mov    rdi,rbp
    0x214bc43: mov    rsi,r13
    0x214bc46: call   214d470 <GameCore::AI::Military::AnalyzeDefenses()::$_2::operator()(GameCore::AI::MilitaryDefense const&) const>
    0x214bc4b: test   al,al
    0x214bc4d: jne    214bc58
    0x214bc4f: add    r13,0x58
    0x214bc53: cmp    r15,r13
    0x214bc56: jne    214bc40
    0x214bc58: mov    rdi,rbx
    0x214bc5b: call   1e0f060 <Types::Vector<GameCore::AI::MilitaryDefense, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x214bc60: cmp    r13,rax
    0x214bc63: jne    214bc96
    0x214bc65: mov    rdi,rbx
    0x214bc68: call   1fb3aa0 <Types::Vector<GameCore::AI::MilitaryDefense, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x214bc6d: mov    rbx,rax
    0x214bc70: mov    rax,QWORD PTR [rsp+0x8]
    0x214bc75: mov    rsi,QWORD PTR [rax+0x98]
    0x214bc7c: mov    rdi,rbx
    0x214bc7f: mov    edx,r12d
    0x214bc82: call   1e060f0 <GameCore::AI::MilitaryDefense::Initialize(GameCore::Player::Instance const*, unsigned int)@plt>
    0x214bc87: xor    esi,esi
    0x214bc89: mov    rdi,rbx
    0x214bc8c: mov    rbx,QWORD PTR [rsp+0x28]
    0x214bc91: call   1ea7400 <GameCore::AI::MilitaryDefense::SetNeededDefenders(int)@plt>
    0x214bc96: add    r14,0x4
    0x214bc9a: cmp    r14,QWORD PTR [rsp+0x20]
    0x214bc9f: jne    214bc10
    0x214bca5: mov    rbx,QWORD PTR [rsp+0x40]
    0x214bcaa: add    rbx,0x4
    0x214bcae: cmp    rbx,QWORD PTR [rsp+0x30]
    0x214bcb3: jne    214bbc0
    0x214bcb9: add    rsp,0x48
    0x214bcbd: pop    rbx
    0x214bcbe: pop    r12
    0x214bcc0: pop    r13
    0x214bcc2: pop    r14
    0x214bcc4: pop    r15
    0x214bcc6: pop    rbp
    0x214bcc7: ret
    */
    throw "TODO: reconstruct 0x214b9a0";
}
// XP2 pending 0x21489c0
void GameCore::AI::Military::EvaluateNewOps() {
    /* XP2 assembly
    0x21489c0: push   rbp
    0x21489c1: push   r15
    0x21489c3: push   r14
    0x21489c5: push   r13
    0x21489c7: push   r12
    0x21489c9: push   rbx
    0x21489ca: sub    rsp,0xa8
    0x21489d1: mov    r15,rdi
    0x21489d4: lea    rdi,[r15+0x208]
    0x21489db: mov    QWORD PTR [rsp],rdi
    0x21489df: call   1e75c40 <Types::Vector<GameCore::AI::Operation::OperationEvaluator, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x21489e4: lea    rdi,[r15+0x1a8]
    0x21489eb: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21489f0: test   eax,eax
    0x21489f2: jne    2148a29
    0x21489f4: lea    rbx,[r15+0x198]
    0x21489fb: call   1ed3bd0 <GameCore::Definitions::GetAiOperationTypeDefinitions()@plt>
    0x2148a00: mov    rdi,rax
    0x2148a03: call   1f5a900 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::GetCount() const@plt>
    0x2148a08: mov    ebp,eax
    0x2148a0a: mov    rdi,rbx
    0x2148a0d: call   1e58f20 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x2148a12: mov    DWORD PTR [rsp+0x38],0x0
    0x2148a1a: lea    rdx,[rsp+0x38]
    0x2148a1f: mov    rdi,rax
    0x2148a22: mov    esi,ebp
    0x2148a24: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x2148a29: lea    rbx,[r15+0x1c0]
    0x2148a30: mov    rdi,rbx
    0x2148a33: call   1f5ce80 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::begin()@plt>
    0x2148a38: mov    QWORD PTR [rsp+0x10],rax
    0x2148a3d: mov    rdi,rbx
    0x2148a40: call   1e40930 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::end()@plt>
    0x2148a45: mov    QWORD PTR [rsp+0x18],rax
    0x2148a4a: lea    rdi,[rsp+0x10]
    0x2148a4f: lea    rsi,[rsp+0x18]
    0x2148a54: call   1f19710 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator const&)@plt>
    0x2148a59: test   al,al
    0x2148a5b: mov    QWORD PTR [rsp+0x8],r15
    0x2148a60: je     2148b43
    0x2148a66: lea    rbx,[rsp+0x10]
    0x2148a6b: lea    r14,[rsp+0x38]
    0x2148a70: lea    r13,[rsp+0x18]
    0x2148a75: mov    r12,QWORD PTR [rsp]
    0x2148a79: nop    DWORD PTR [rax+0x0]
    0x2148a80: mov    rdi,rbx
    0x2148a83: call   1f9c010 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator*()@plt>
    0x2148a88: mov    rbp,rax
    0x2148a8b: mov    rdi,rbp
    0x2148a8e: call   1f45910 <GameCore::AI::Operation::Operation::IsActive() const@plt>
    0x2148a93: test   al,al
    0x2148a95: je     2148b28
    0x2148a9b: mov    rdi,rbp
    0x2148a9e: call   1e837c0 <GameCore::AI::Operation::Operation::ClearBackupTarget()@plt>
    0x2148aa3: mov    rsi,QWORD PTR [r15+0x98]
    0x2148aaa: mov    rdi,r14
    0x2148aad: call   1fa0a00 <GameCore::AI::Operation::OperationEvaluator::OperationEvaluator(GameCore::Player::Instance const*)@plt>
    0x2148ab2: mov    rdi,r12
    0x2148ab5: mov    rsi,r14
    0x2148ab8: call   1e257d0 <Types::Vector<GameCore::AI::Operation::OperationEvaluator, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::Operation::OperationEvaluator&&)@plt>
    0x2148abd: mov    rdi,r14
    0x2148ac0: call   1eb8a90 <GameCore::AI::Operation::OperationEvaluator::~OperationEvaluator()@plt>
    0x2148ac5: mov    rdi,r12
    0x2148ac8: call   1f94790 <Types::Vector<GameCore::AI::Operation::OperationEvaluator, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2148acd: mov    r15,rax
    0x2148ad0: mov    rdi,rbp
    0x2148ad3: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x2148ad8: mov    rbx,rax
    0x2148adb: mov    rdi,rbp
    0x2148ade: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x2148ae3: mov    rdi,r15
    0x2148ae6: mov    rsi,rbx
    0x2148ae9: mov    edx,eax
    0x2148aeb: call   1f9ed00 <GameCore::AI::Operation::OperationEvaluator::Initialize(GameCore::AI::Operation::OperationDef const&, GameCore::PlayerTypes)@plt>
    0x2148af0: mov    rdi,r12
    0x2148af3: call   1f94790 <Types::Vector<GameCore::AI::Operation::OperationEvaluator, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2148af8: mov    r15,rax
    0x2148afb: mov    rdi,rbp
    0x2148afe: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x2148b03: mov    rbx,rax
    0x2148b06: mov    rdi,rbp
    0x2148b09: call   1e04980 <GameCore::AI::Operation::Operation::GetCombatStrength() const@plt>
    0x2148b0e: mov    rdi,r15
    0x2148b11: mov    r15,QWORD PTR [rsp+0x8]
    0x2148b16: mov    rsi,rbx
    0x2148b19: lea    rbx,[rsp+0x10]
    0x2148b1e: mov    edx,eax
    0x2148b20: mov    rcx,rbp
    0x2148b23: call   1f25ec0 <GameCore::AI::Operation::OperationEvaluator::SetBackupTargetSearch(GameCore::PlotCoord const&, int, GameCore::AI::Operation::Operation*)@plt>
    0x2148b28: mov    rdi,rbx
    0x2148b2b: call   1e7bbd0 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator++()@plt>
    0x2148b30: mov    rdi,rbx
    0x2148b33: mov    rsi,r13
    0x2148b36: call   1f19710 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator const&)@plt>
    0x2148b3b: test   al,al
    0x2148b3d: jne    2148a80
    0x2148b43: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2148b48: mov    rdi,rax
    0x2148b4b: call   1e9b910 <GameCore::Player::Manager::GetAliveIDs() const@plt>
    0x2148b50: mov    rbx,rax
    0x2148b53: mov    rdi,rbx
    0x2148b56: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2148b5b: mov    r13,rax
    0x2148b5e: mov    rdi,rbx
    0x2148b61: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2148b66: mov    QWORD PTR [rsp+0x30],rax
    0x2148b6b: cmp    r13,rax
    0x2148b6e: je     2148dcf
    0x2148b74: lea    rbx,[r15+0x130]
    0x2148b7b: lea    rax,[r15+0x590]
    0x2148b82: mov    QWORD PTR [rsp+0x28],rax
    0x2148b87: lea    rax,[r15+0x608]
    0x2148b8e: mov    QWORD PTR [rsp+0x20],rax
    0x2148b93: jmp    2148ca0
    0x2148b98: mov    rdi,QWORD PTR [r15+0x98]
    0x2148b9f: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2148ba4: mov    rdi,rax
    0x2148ba7: mov    esi,r12d
    0x2148baa: call   1fb9230 <GameCore::Player::Diplomacy::HasAllied(GameCore::PlayerTypes) const@plt>
    0x2148baf: test   al,al
    0x2148bb1: jne    2148bd7
    0x2148bb3: mov    rax,QWORD PTR [rsp+0x8]
    0x2148bb8: mov    rdi,QWORD PTR [rax+0x98]
    0x2148bbf: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2148bc4: mov    rdi,rax
    0x2148bc7: mov    esi,r12d
    0x2148bca: call   1f5daf0 <GameCore::Player::Diplomacy::IsFightingAnyJointWarWith(GameCore::PlayerTypes) const@plt>
    0x2148bcf: test   al,al
    0x2148bd1: je     2148dbb
    0x2148bd7: mov    rbp,QWORD PTR [rsp]
    0x2148bdb: mov    rdi,rbp
    0x2148bde: call   1e68610 <Types::Vector<GameCore::AI::Operation::OperationEvaluator, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2148be3: mov    r14d,eax
    0x2148be6: mov    rax,QWORD PTR [rsp+0x8]
    0x2148beb: mov    rsi,QWORD PTR [rax+0x98]
    0x2148bf2: lea    r15,[rsp+0x38]
    0x2148bf7: mov    rdi,r15
    0x2148bfa: call   1fa0a00 <GameCore::AI::Operation::OperationEvaluator::OperationEvaluator(GameCore::Player::Instance const*)@plt>
    0x2148bff: mov    rdi,rbx
    0x2148c02: call   1f8ead0 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2148c07: mov    rdi,rbp
    0x2148c0a: mov    rsi,r15
    0x2148c0d: mov    edx,eax
    0x2148c0f: call   1ec5580 <Types::Vector<GameCore::AI::Operation::OperationEvaluator, Types::LinearAlloc::Default<1u, 0u> >::push_back_copy(GameCore::AI::Operation::OperationEvaluator const&, unsigned int)@plt>
    0x2148c14: mov    rdi,r15
    0x2148c17: call   1eb8a90 <GameCore::AI::Operation::OperationEvaluator::~OperationEvaluator()@plt>
    0x2148c1c: mov    rdi,rbx
    0x2148c1f: call   1f8ead0 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2148c24: test   eax,eax
    0x2148c26: je     2148dbb
    0x2148c2c: mov    r15d,r14d
    0x2148c2f: xor    ebp,ebp
    0x2148c31: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2148c40: mov    rdi,rbx
    0x2148c43: mov    rsi,rbp
    0x2148c46: call   1ec6970 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2148c4b: lea    rdi,[rax+0x8]
    0x2148c4f: lea    rsi,[rip+0xe11b8b]        # 2f5a7e1 <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0xd51>
    0x2148c56: call   1f10b20 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator==(char const*) const@plt>
    0x2148c5b: test   al,al
    0x2148c5d: je     2148c88
    0x2148c5f: lea    esi,[r15+rbp*1]
    0x2148c63: mov    rdi,QWORD PTR [rsp]
    0x2148c67: call   1f20c60 <Types::Vector<GameCore::AI::Operation::OperationEvaluator, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2148c6c: mov    r14,rax
    0x2148c6f: mov    rdi,rbx
    0x2148c72: mov    rsi,rbp
    0x2148c75: call   1ec6970 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2148c7a: mov    rdi,r14
    0x2148c7d: mov    rsi,rax
    0x2148c80: mov    edx,r12d
    0x2148c83: call   1f9ed00 <GameCore::AI::Operation::OperationEvaluator::Initialize(GameCore::AI::Operation::OperationDef const&, GameCore::PlayerTypes)@plt>
    0x2148c88: add    rbp,0x1
    0x2148c8c: mov    rdi,rbx
    0x2148c8f: call   1f8ead0 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2148c94: mov    eax,eax
    0x2148c96: cmp    rbp,rax
    0x2148c99: jb     2148c40
    0x2148c9b: jmp    2148dbb
    0x2148ca0: movsxd r12,DWORD PTR [r13+0x0]
    0x2148ca4: mov    rdi,QWORD PTR [r15+0x98]
    0x2148cab: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2148cb0: cmp    eax,r12d
    0x2148cb3: je     2148dbb
    0x2148cb9: mov    r15,QWORD PTR [rsp+0x8]
    0x2148cbe: mov    rdi,QWORD PTR [r15+0x98]
    0x2148cc5: mov    esi,r12d
    0x2148cc8: call   1f09ab0 <GameCore::Player::Instance::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2148ccd: test   al,al
    0x2148ccf: jne    2148d00
    0x2148cd1: mov    rdi,QWORD PTR [rsp+0x28]
    0x2148cd6: mov    rsi,r12
    0x2148cd9: call   1fb1c30 <Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 1u, 0u> >::operator[](unsigned long) const@plt>
    0x2148cde: cmp    BYTE PTR [rax],0x0
    0x2148ce1: jne    2148d00
    0x2148ce3: mov    rdi,QWORD PTR [rsp+0x20]
    0x2148ce8: mov    rsi,r12
    0x2148ceb: call   1fb1c30 <Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 1u, 0u> >::operator[](unsigned long) const@plt>
    0x2148cf0: cmp    BYTE PTR [rax],0x0
    0x2148cf3: je     2148b98
    0x2148cf9: nop    DWORD PTR [rax+0x0]
    0x2148d00: mov    rbp,QWORD PTR [rsp]
    0x2148d04: mov    rdi,rbp
    0x2148d07: call   1e68610 <Types::Vector<GameCore::AI::Operation::OperationEvaluator, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2148d0c: mov    r14d,eax
    0x2148d0f: mov    rsi,QWORD PTR [r15+0x98]
    0x2148d16: lea    r15,[rsp+0x38]
    0x2148d1b: mov    rdi,r15
    0x2148d1e: call   1fa0a00 <GameCore::AI::Operation::OperationEvaluator::OperationEvaluator(GameCore::Player::Instance const*)@plt>
    0x2148d23: mov    rdi,rbx
    0x2148d26: call   1f8ead0 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2148d2b: mov    rdi,rbp
    0x2148d2e: mov    rsi,r15
    0x2148d31: mov    edx,eax
    0x2148d33: call   1ec5580 <Types::Vector<GameCore::AI::Operation::OperationEvaluator, Types::LinearAlloc::Default<1u, 0u> >::push_back_copy(GameCore::AI::Operation::OperationEvaluator const&, unsigned int)@plt>
    0x2148d38: mov    rdi,r15
    0x2148d3b: call   1eb8a90 <GameCore::AI::Operation::OperationEvaluator::~OperationEvaluator()@plt>
    0x2148d40: mov    rdi,rbx
    0x2148d43: call   1f8ead0 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2148d48: test   eax,eax
    0x2148d4a: je     2148dbb
    0x2148d4c: mov    r15d,r14d
    0x2148d4f: xor    r14d,r14d
    0x2148d52: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2148d60: mov    rdi,rbx
    0x2148d63: mov    rsi,r14
    0x2148d66: call   1ec6970 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2148d6b: lea    rdi,[rax+0x8]
    0x2148d6f: lea    rsi,[rip+0xe3340b]        # 2f7c181 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x911>
    0x2148d76: call   1f10b20 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator==(char const*) const@plt>
    0x2148d7b: test   al,al
    0x2148d7d: je     2148da8
    0x2148d7f: lea    esi,[r15+r14*1]
    0x2148d83: mov    rdi,QWORD PTR [rsp]
    0x2148d87: call   1f20c60 <Types::Vector<GameCore::AI::Operation::OperationEvaluator, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2148d8c: mov    rbp,rax
    0x2148d8f: mov    rdi,rbx
    0x2148d92: mov    rsi,r14
    0x2148d95: call   1ec6970 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2148d9a: mov    rdi,rbp
    0x2148d9d: mov    rsi,rax
    0x2148da0: mov    edx,r12d
    0x2148da3: call   1f9ed00 <GameCore::AI::Operation::OperationEvaluator::Initialize(GameCore::AI::Operation::OperationDef const&, GameCore::PlayerTypes)@plt>
    0x2148da8: add    r14,0x1
    0x2148dac: mov    rdi,rbx
    0x2148daf: call   1f8ead0 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2148db4: mov    eax,eax
    0x2148db6: cmp    r14,rax
    0x2148db9: jb     2148d60
    0x2148dbb: add    r13,0x4
    0x2148dbf: cmp    r13,QWORD PTR [rsp+0x30]
    0x2148dc4: mov    r15,QWORD PTR [rsp+0x8]
    0x2148dc9: jne    2148ca0
    0x2148dcf: mov    rbx,QWORD PTR [rsp]
    0x2148dd3: mov    rdi,rbx
    0x2148dd6: call   1e68610 <Types::Vector<GameCore::AI::Operation::OperationEvaluator, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2148ddb: mov    r14d,eax
    0x2148dde: mov    rsi,QWORD PTR [r15+0x98]
    0x2148de5: lea    rbp,[rsp+0x38]
    0x2148dea: mov    rdi,rbp
    0x2148ded: call   1fa0a00 <GameCore::AI::Operation::OperationEvaluator::OperationEvaluator(GameCore::Player::Instance const*)@plt>
    0x2148df2: lea    r15,[r15+0x130]
    0x2148df9: mov    rdi,r15
    0x2148dfc: call   1f8ead0 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2148e01: mov    rdi,rbx
    0x2148e04: mov    rsi,rbp
    0x2148e07: mov    edx,eax
    0x2148e09: call   1ec5580 <Types::Vector<GameCore::AI::Operation::OperationEvaluator, Types::LinearAlloc::Default<1u, 0u> >::push_back_copy(GameCore::AI::Operation::OperationEvaluator const&, unsigned int)@plt>
    0x2148e0e: lea    rdi,[rsp+0x38]
    0x2148e13: call   1eb8a90 <GameCore::AI::Operation::OperationEvaluator::~OperationEvaluator()@plt>
    0x2148e18: mov    rdi,r15
    0x2148e1b: call   1f8ead0 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2148e20: test   eax,eax
    0x2148e22: je     2148f41
    0x2148e28: mov    r12d,r14d
    0x2148e2b: xor    ebp,ebp
    0x2148e2d: lea    r13,[rsp+0x38]
    0x2148e32: jmp    2148e70
    0x2148e34: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2148e40: mov    rdi,r15
    0x2148e43: mov    rsi,rbp
    0x2148e46: call   1ec6970 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2148e4b: lea    rdi,[rax+0x8]
    0x2148e4f: lea    rsi,[rip+0xd56e6c]        # 2e9fcc2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa592>
    0x2148e56: call   1f10b20 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator==(char const*) const@plt>
    0x2148e5b: test   al,al
    0x2148e5d: jne    2148eff
    0x2148e63: jmp    2148f2a
    0x2148e68: nop    DWORD PTR [rax+rax*1+0x0]
    0x2148e70: mov    rdi,r15
    0x2148e73: mov    rsi,rbp
    0x2148e76: call   1ec6970 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2148e7b: lea    rdi,[rax+0x18]
    0x2148e7f: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x2148e84: test   rax,rax
    0x2148e87: je     2148e40
    0x2148e89: call   1f1b9a0 <GameCore::Definitions::GetEmergencyAllianceDefinitions()@plt>
    0x2148e8e: mov    rbx,rax
    0x2148e91: mov    rdi,r15
    0x2148e94: mov    rsi,rbp
    0x2148e97: call   1ec6970 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2148e9c: lea    rdi,[rax+0x18]
    0x2148ea0: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2148ea5: mov    rdi,rbx
    0x2148ea8: mov    rsi,rax
    0x2148eab: call   1f552b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::Find(char const*) const@plt>
    0x2148eb0: test   rax,rax
    0x2148eb3: je     2148f2a
    0x2148eb5: mov    rdi,rax
    0x2148eb8: call   1e90320 <GameCore::Definition::EmergencyAlliance::GetCollectionIndex() const@plt>
    0x2148ebd: mov    r14d,eax
    0x2148ec0: call   1e202e0 <GameCore::Emergency::Manager::Get()@plt>
    0x2148ec5: mov    rbx,rax
    0x2148ec8: mov    rax,QWORD PTR [rsp+0x8]
    0x2148ecd: mov    rdi,QWORD PTR [rax+0x98]
    0x2148ed4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2148ed9: mov    rdi,r13
    0x2148edc: mov    rsi,rbx
    0x2148edf: mov    edx,eax
    0x2148ee1: mov    ecx,r14d
    0x2148ee4: call   1e73490 <GameCore::Emergency::Manager::GetPlayersEmergencies(GameCore::PlayerTypes, GameCore::EmergencyTypes) const@plt>
    0x2148ee9: mov    rdi,r13
    0x2148eec: call   1eb84a0 <Types::Vector<GameCore::Emergency::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2148ef1: mov    ebx,eax
    0x2148ef3: mov    rdi,r13
    0x2148ef6: call   1fac630 <Types::Vector<GameCore::Emergency::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2148efb: test   ebx,ebx
    0x2148efd: je     2148f2a
    0x2148eff: lea    esi,[r12+rbp*1]
    0x2148f03: mov    rdi,QWORD PTR [rsp]
    0x2148f07: call   1f20c60 <Types::Vector<GameCore::AI::Operation::OperationEvaluator, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2148f0c: mov    rbx,rax
    0x2148f0f: mov    rdi,r15
    0x2148f12: mov    rsi,rbp
    0x2148f15: call   1ec6970 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2148f1a: mov    edx,0xffffffff
    0x2148f1f: mov    rdi,rbx
    0x2148f22: mov    rsi,rax
    0x2148f25: call   1f9ed00 <GameCore::AI::Operation::OperationEvaluator::Initialize(GameCore::AI::Operation::OperationDef const&, GameCore::PlayerTypes)@plt>
    0x2148f2a: add    rbp,0x1
    0x2148f2e: mov    rdi,r15
    0x2148f31: call   1f8ead0 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2148f36: mov    eax,eax
    0x2148f38: cmp    rbp,rax
    0x2148f3b: jb     2148e70
    0x2148f41: mov    r12,QWORD PTR [rsp]
    0x2148f45: mov    rdi,r12
    0x2148f48: call   1e68610 <Types::Vector<GameCore::AI::Operation::OperationEvaluator, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2148f4d: mov    ebx,eax
    0x2148f4f: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2148f54: mov    rdi,rax
    0x2148f57: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2148f5c: mov    rbp,rax
    0x2148f5f: test   ebx,ebx
    0x2148f61: je     2148fad
    0x2148f63: xor    ebx,ebx
    0x2148f65: lea    r14,[rip+0xce257c]        # 2e2b4e8 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x328>
    0x2148f6c: nop    DWORD PTR [rax+0x0]
    0x2148f70: mov    rdi,r12
    0x2148f73: mov    rsi,rbx
    0x2148f76: call   1f20c60 <Types::Vector<GameCore::AI::Operation::OperationEvaluator, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2148f7b: mov    rdi,rbp
    0x2148f7e: mov    rsi,rax
    0x2148f81: mov    rdx,r14
    0x2148f84: call   1f5f3f0 <GameCore::AI::GlobalAi::SubmitJob(Platform::Job&, char const*)@plt>
    0x2148f89: add    rbx,0x1
    0x2148f8d: mov    rdi,r12
    0x2148f90: call   1e68610 <Types::Vector<GameCore::AI::Operation::OperationEvaluator, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2148f95: mov    r15d,eax
    0x2148f98: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2148f9d: mov    rdi,rax
    0x2148fa0: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2148fa5: mov    rbp,rax
    0x2148fa8: cmp    rbx,r15
    0x2148fab: jb     2148f70
    0x2148fad: mov    rdi,rbp
    0x2148fb0: call   1f564d0 <GameCore::AI::GlobalAi::RunJobs()@plt>
    0x2148fb5: add    rsp,0xa8
    0x2148fbc: pop    rbx
    0x2148fbd: pop    r12
    0x2148fbf: pop    r13
    0x2148fc1: pop    r14
    0x2148fc3: pop    r15
    0x2148fc5: pop    rbp
    0x2148fc6: ret
    0x2148fc7: jmp    2148fcd
    0x2148fc9: jmp    2148fcd
    0x2148fcb: jmp    2148fcd
    0x2148fcd: mov    rbx,rax
    0x2148fd0: lea    rdi,[rsp+0x38]
    0x2148fd5: call   1eb8a90 <GameCore::AI::Operation::OperationEvaluator::~OperationEvaluator()@plt>
    0x2148fda: mov    rdi,rbx
    0x2148fdd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21489c0";
}
// XP2 pending 0x2148ff0
void GameCore::AI::Military::OnPlayerConnectionChanged(GameCore::PlayerTypes player) {
    /* XP2 assembly
    0x2148ff0: push   r15
    0x2148ff2: push   r14
    0x2148ff4: push   rbx
    0x2148ff5: sub    rsp,0x10
    0x2148ff9: mov    ebx,esi
    0x2148ffb: mov    r14,rdi
    0x2148ffe: mov    rdi,QWORD PTR [r14+0x98]
    0x2149005: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x214900a: cmp    eax,ebx
    0x214900c: jne    214908f
    0x2149012: mov    rdi,QWORD PTR [r14+0x98]
    0x2149019: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x214901e: test   al,al
    0x2149020: je     214908f
    0x2149022: add    r14,0x1c0
    0x2149029: mov    rdi,r14
    0x214902c: call   1f5ce80 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::begin()@plt>
    0x2149031: mov    QWORD PTR [rsp+0x8],rax
    0x2149036: mov    rdi,r14
    0x2149039: call   1e40930 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::end()@plt>
    0x214903e: mov    QWORD PTR [rsp],rax
    0x2149042: lea    rdi,[rsp+0x8]
    0x2149047: mov    rsi,rsp
    0x214904a: call   1f19710 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator const&)@plt>
    0x214904f: test   al,al
    0x2149051: je     2149087
    0x2149053: lea    rbx,[rsp+0x8]
    0x2149058: mov    r15,rsp
    0x214905b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2149060: mov    rdi,rbx
    0x2149063: call   1f9c010 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator*()@plt>
    0x2149068: mov    rdi,rax
    0x214906b: call   1e22b60 <GameCore::AI::Operation::Operation::Uninitialize()@plt>
    0x2149070: mov    rdi,rbx
    0x2149073: call   1e7bbd0 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator++()@plt>
    0x2149078: mov    rdi,rbx
    0x214907b: mov    rsi,r15
    0x214907e: call   1f19710 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator const&)@plt>
    0x2149083: test   al,al
    0x2149085: jne    2149060
    0x2149087: mov    rdi,r14
    0x214908a: call   1ec5130 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::Clear()@plt>
    0x214908f: add    rsp,0x10
    0x2149093: pop    rbx
    0x2149094: pop    r14
    0x2149096: pop    r15
    0x2149098: ret
    */
    throw "TODO: reconstruct 0x2148ff0";
}
// XP2 pending 0x21490a0
void GameCore::AI::Military::OnCityConquered(GameCore::PlayerTypes previousOwner, const GameCore::City::Instance * city) {
    /* XP2 assembly
    0x21490a0: push   rbp
    0x21490a1: push   rbx
    0x21490a2: push   rax
    0x21490a3: mov    ebp,esi
    0x21490a5: mov    rbx,rdi
    0x21490a8: mov    rdi,QWORD PTR [rbx+0x98]
    0x21490af: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21490b4: cmp    eax,ebp
    0x21490b6: jne    21490e8
    0x21490b8: add    rbx,0x280
    0x21490bf: mov    rdi,rbx
    0x21490c2: call   1e58f20 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x21490c7: mov    rbx,rax
    0x21490ca: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21490cf: mov    rdi,rax
    0x21490d2: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x21490d7: mov    DWORD PTR [rsp+0x4],eax
    0x21490db: lea    rsi,[rsp+0x4]
    0x21490e0: mov    rdi,rbx
    0x21490e3: call   1e4e1f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::push_back(int&&)@plt>
    0x21490e8: add    rsp,0x8
    0x21490ec: pop    rbx
    0x21490ed: pop    rbp
    0x21490ee: ret
    */
    throw "TODO: reconstruct 0x21490a0";
}
// XP2 pending 0x2149190
void GameCore::AI::Military::UpdateOps() {
    /* XP2 assembly
    0x2149190: push   rbp
    0x2149191: push   r15
    0x2149193: push   r14
    0x2149195: push   r13
    0x2149197: push   r12
    0x2149199: push   rbx
    0x214919a: sub    rsp,0x168
    0x21491a1: mov    rbp,rdi
    0x21491a4: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21491a9: mov    rcx,QWORD PTR [rax]
    0x21491ac: mov    esi,0x52137a3f
    0x21491b1: mov    rdi,rax
    0x21491b4: call   QWORD PTR [rcx+0x48]
    0x21491b7: mov    QWORD PTR [rsp+0x58],rax
    0x21491bc: mov    rdi,QWORD PTR [rbp+0x98]
    0x21491c3: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21491c8: mov    rdi,rax
    0x21491cb: call   1e4d620 <GameCore::Player::Diplomacy::NumMajorCivWars() const@plt>
    0x21491d0: mov    DWORD PTR [rsp+0x38],eax
    0x21491d4: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21491d9: mov    rcx,QWORD PTR [rax]
    0x21491dc: mov    esi,0x54e4b54b
    0x21491e1: mov    rdi,rax
    0x21491e4: call   QWORD PTR [rcx+0x48]
    0x21491e7: mov    r12,rax
    0x21491ea: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21491ef: mov    rdi,rax
    0x21491f2: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x21491f7: mov    DWORD PTR [rsp+0x34],eax
    0x21491fb: mov    rdi,QWORD PTR [rbp+0x98]
    0x2149202: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2149207: mov    DWORD PTR [rsp+0x48],eax
    0x214920b: lea    rbx,[rbp+0x208]
    0x2149212: mov    rdi,rbx
    0x2149215: call   1ef2a10 <Types::Vector<GameCore::AI::Operation::OperationEvaluator, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x214921a: mov    r14,rax
    0x214921d: mov    rdi,rbx
    0x2149220: call   1e50380 <Types::Vector<GameCore::AI::Operation::OperationEvaluator, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2149225: mov    r13,rax
    0x2149228: cmp    r14,r13
    0x214922b: mov    QWORD PTR [rsp+0x18],rbp
    0x2149230: je     21494cf
    0x2149236: lea    rax,[rbp+0x1c0]
    0x214923d: mov    QWORD PTR [rsp+0x28],rax
    0x2149242: lea    rax,[rbp+0x1a8]
    0x2149249: mov    QWORD PTR [rsp+0x78],rax
    0x214924e: lea    rax,[rbp+0x158]
    0x2149255: mov    QWORD PTR [rsp+0x70],rax
    0x214925a: lea    rax,[rbp+0x180]
    0x2149261: mov    QWORD PTR [rsp+0x68],rax
    0x2149266: lea    rax,[rbp+0x608]
    0x214926d: mov    QWORD PTR [rsp+0x60],rax
    0x2149272: xor    ebx,ebx
    0x2149274: mov    QWORD PTR [rsp+0x40],r13
    0x2149279: jmp    21493e0
    0x214927e: mov    rdi,r14
    0x2149281: call   1e4a560 <GameCore::AI::Operation::OperationEvaluator::GetOp() const@plt>
    0x2149286: cmp    BYTE PTR [rax+0x78],0x0
    0x214928a: je     2149424
    0x2149290: test   rbx,rbx
    0x2149293: mov    rbp,rbx
    0x2149296: je     21492f1
    0x2149298: mov    rdi,r14
    0x214929b: call   1e4a560 <GameCore::AI::Operation::OperationEvaluator::GetOp() const@plt>
    0x21492a0: mov    ebx,DWORD PTR [rax+0x40]
    0x21492a3: mov    rdi,rbp
    0x21492a6: call   1e4a560 <GameCore::AI::Operation::OperationEvaluator::GetOp() const@plt>
    0x21492ab: cmp    ebx,DWORD PTR [rax+0x40]
    0x21492ae: jg     21492f1
    0x21492b0: mov    rdi,r14
    0x21492b3: call   1e4a560 <GameCore::AI::Operation::OperationEvaluator::GetOp() const@plt>
    0x21492b8: mov    ebx,DWORD PTR [rax+0x40]
    0x21492bb: mov    rdi,rbp
    0x21492be: call   1e4a560 <GameCore::AI::Operation::OperationEvaluator::GetOp() const@plt>
    0x21492c3: cmp    ebx,DWORD PTR [rax+0x40]
    0x21492c6: jne    2149373
    0x21492cc: mov    rdi,r14
    0x21492cf: call   1ed4f40 <GameCore::AI::Operation::OperationEvaluator::GetOdds() const@plt>
    0x21492d4: movss  DWORD PTR [rsp+0x20],xmm0
    0x21492da: mov    rdi,rbp
    0x21492dd: call   1ed4f40 <GameCore::AI::Operation::OperationEvaluator::GetOdds() const@plt>
    0x21492e2: movss  xmm1,DWORD PTR [rsp+0x20]
    0x21492e8: ucomiss xmm1,xmm0
    0x21492eb: jbe    2149373
    0x21492f1: cmp    DWORD PTR [rsp+0x38],0x0
    0x21492f6: je     2149384
    0x21492fc: mov    rdi,r14
    0x21492ff: call   1ec3850 <GameCore::AI::Operation::OperationEvaluator::GetEnemy() const@plt>
    0x2149304: cmp    eax,0xffffffff
    0x2149307: je     2149384
    0x2149309: mov    rax,QWORD PTR [rsp+0x18]
    0x214930e: mov    rdi,QWORD PTR [rax+0x98]
    0x2149315: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x214931a: mov    rbx,rax
    0x214931d: mov    rdi,r14
    0x2149320: call   1ec3850 <GameCore::AI::Operation::OperationEvaluator::GetEnemy() const@plt>
    0x2149325: mov    rdi,rbx
    0x2149328: mov    esi,eax
    0x214932a: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x214932f: test   al,al
    0x2149331: jne    2149384
    0x2149333: mov    rdi,r14
    0x2149336: call   1ec3850 <GameCore::AI::Operation::OperationEvaluator::GetEnemy() const@plt>
    0x214933b: movsxd rsi,eax
    0x214933e: mov    rdi,QWORD PTR [rsp+0x60]
    0x2149343: call   1fb1c30 <Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 1u, 0u> >::operator[](unsigned long) const@plt>
    0x2149348: cmp    BYTE PTR [rax],0x0
    0x214934b: jne    2149384
    0x214934d: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2149352: mov    rbx,rax
    0x2149355: mov    rdi,r14
    0x2149358: call   1ec3850 <GameCore::AI::Operation::OperationEvaluator::GetEnemy() const@plt>
    0x214935d: mov    rdi,rbx
    0x2149360: mov    esi,eax
    0x2149362: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2149367: mov    rdi,rax
    0x214936a: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x214936f: test   al,al
    0x2149371: je     2149384
    0x2149373: mov    rbx,rbp
    0x2149376: test   r12,r12
    0x2149379: jne    214942d
    0x214937f: jmp    21494c0
    0x2149384: test   r15d,r15d
    0x2149387: js     21493cb
    0x2149389: mov    rdi,QWORD PTR [rsp+0x78]
    0x214938e: mov    rsi,r15
    0x2149391: call   1f83530 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x2149396: mov    r13d,DWORD PTR [rax]
    0x2149399: mov    rdi,QWORD PTR [rsp+0x70]
    0x214939e: mov    rsi,r15
    0x21493a1: call   1f83530 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x21493a6: mov    ebx,DWORD PTR [rax]
    0x21493a8: mov    rdi,QWORD PTR [rsp+0x68]
    0x21493ad: mov    rsi,r15
    0x21493b0: call   1f83530 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x21493b5: mov    eax,DWORD PTR [rax]
    0x21493b7: imul   eax,DWORD PTR [rsp+0x38]
    0x21493bc: add    eax,ebx
    0x21493be: mov    rbx,rbp
    0x21493c1: cmp    r13d,eax
    0x21493c4: mov    r13,QWORD PTR [rsp+0x40]
    0x21493c9: jge    2149424
    0x21493cb: mov    rbx,r14
    0x21493ce: test   r12,r12
    0x21493d1: jne    214942d
    0x21493d3: jmp    21494c0
    0x21493d8: nop    DWORD PTR [rax+rax*1+0x0]
    0x21493e0: mov    rdi,r14
    0x21493e3: call   1ec0c90 <GameCore::AI::Operation::OperationEvaluator::IsValid() const@plt>
    0x21493e8: test   al,al
    0x21493ea: je     21494c0
    0x21493f0: mov    rdi,r14
    0x21493f3: call   1e4a560 <GameCore::AI::Operation::OperationEvaluator::GetOp() const@plt>
    0x21493f8: movsxd r15,DWORD PTR [rax+0x24]
    0x21493fc: mov    rdi,r14
    0x21493ff: call   1e31fa0 <GameCore::AI::Operation::OperationEvaluator::GetRunningOperation() const@plt>
    0x2149404: mov    rdi,QWORD PTR [rsp+0x28]
    0x2149409: mov    esi,eax
    0x214940b: call   1ed03b0 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::Find(unsigned int) const@plt>
    0x2149410: test   rax,rax
    0x2149413: je     214927e
    0x2149419: mov    rdi,rax
    0x214941c: mov    rsi,r14
    0x214941f: call   1ec9fa0 <GameCore::AI::Operation::Operation::SetBackupTarget(GameCore::AI::Operation::OperationEvaluator const&)@plt>
    0x2149424: test   r12,r12
    0x2149427: je     21494c0
    0x214942d: mov    rax,QWORD PTR [r12]
    0x2149431: mov    rdi,r12
    0x2149434: call   QWORD PTR [rax+0x38]
    0x2149437: test   al,al
    0x2149439: je     21494c0
    0x214943f: mov    rax,QWORD PTR [r12]
    0x2149443: mov    rax,QWORD PTR [rax+0x10]
    0x2149447: mov    QWORD PTR [rsp+0x20],rax
    0x214944c: mov    rdi,r14
    0x214944f: call   1ec3850 <GameCore::AI::Operation::OperationEvaluator::GetEnemy() const@plt>
    0x2149454: mov    r13,rbx
    0x2149457: mov    ebx,eax
    0x2149459: mov    rdi,r14
    0x214945c: call   1e4a560 <GameCore::AI::Operation::OperationEvaluator::GetOp() const@plt>
    0x2149461: mov    rdi,rax
    0x2149464: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2149469: mov    rbp,rax
    0x214946c: mov    r15,r12
    0x214946f: lea    r12,[rsp+0x88]
    0x2149477: mov    rdi,r12
    0x214947a: mov    rsi,r14
    0x214947d: call   1f64c30 <GameCore::AI::Operation::OperationEvaluator::Value() const@plt>
    0x2149482: mov    rdi,r12
    0x2149485: mov    r12,r15
    0x2149488: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x214948d: cvtss2sd xmm0,xmm0
    0x2149491: mov    al,0x1
    0x2149493: mov    rdi,r12
    0x2149496: lea    rsi,[rip+0xce2059]        # 2e2b4f6 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x336>
    0x214949d: mov    edx,DWORD PTR [rsp+0x34]
    0x21494a1: mov    r8d,ebx
    0x21494a4: mov    rbx,r13
    0x21494a7: mov    r13,QWORD PTR [rsp+0x40]
    0x21494ac: mov    ecx,DWORD PTR [rsp+0x48]
    0x21494b0: mov    r9,rbp
    0x21494b3: call   QWORD PTR [rsp+0x20]
    0x21494b7: nop    WORD PTR [rax+rax*1+0x0]
    0x21494c0: add    r14,0x70
    0x21494c4: cmp    r13,r14
    0x21494c7: jne    21493e0
    0x21494cd: jmp    21494d1
    0x21494cf: xor    ebx,ebx
    0x21494d1: mov    QWORD PTR [rsp+0x38],rbx
    0x21494d6: test   r12,r12
    0x21494d9: je     214973e
    0x21494df: mov    rax,QWORD PTR [r12]
    0x21494e3: mov    rdi,r12
    0x21494e6: call   QWORD PTR [rax+0x38]
    0x21494e9: test   al,al
    0x21494eb: je     214973e
    0x21494f1: mov    rbp,QWORD PTR [rsp+0x18]
    0x21494f6: mov    rdi,QWORD PTR [rbp+0x98]
    0x21494fd: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2149502: mov    rdi,rax
    0x2149505: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x214950a: mov    rdi,rax
    0x214950d: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x2149512: mov    rbx,rax
    0x2149515: mov    rdi,QWORD PTR [rbp+0x98]
    0x214951c: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x2149521: lea    rdi,[rsp+0x50]
    0x2149526: mov    rsi,rax
    0x2149529: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x214952e: mov    rdi,rbx
    0x2149531: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2149536: mov    rbp,rax
    0x2149539: mov    rdi,rbx
    0x214953c: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2149541: mov    rbx,rax
    0x2149544: cmp    rbp,rbx
    0x2149547: je     2149642
    0x214954d: mov    QWORD PTR [rsp+0x40],rbx
    0x2149552: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2149560: mov    rdi,rbp
    0x2149563: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x2149568: cmp    eax,DWORD PTR [rsp+0x48]
    0x214956c: je     2149632
    0x2149572: lea    r14,[rsp+0x88]
    0x214957a: mov    rdi,r14
    0x214957d: mov    rsi,rbp
    0x2149580: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x2149585: mov    rdi,r14
    0x2149588: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x214958d: mov    rbx,rax
    0x2149590: mov    rax,QWORD PTR [r12]
    0x2149594: mov    rax,QWORD PTR [rax+0x10]
    0x2149598: mov    QWORD PTR [rsp+0x28],rax
    0x214959d: mov    rdi,r14
    0x21495a0: mov    rsi,rbp
    0x21495a3: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x21495a8: lea    r15,[rsp+0x80]
    0x21495b0: mov    rdi,r15
    0x21495b3: lea    rsi,[rsp+0x50]
    0x21495b8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21495bd: mov    rax,QWORD PTR [rsp+0x18]
    0x21495c2: mov    rcx,QWORD PTR [rax+0x98]
    0x21495c9: xor    r8d,r8d
    0x21495cc: mov    r9d,0x1
    0x21495d2: lea    r13,[rsp+0x10]
    0x21495d7: mov    rdi,r13
    0x21495da: mov    rsi,r14
    0x21495dd: mov    rdx,r15
    0x21495e0: call   1ed7950 <GameCore::AI::ValueManager::CityCaptureValue(GameCore::Player::CityID const&, FixedPointT<8u>, GameCore::Player::Instance const&, bool, bool)@plt>
    0x21495e5: mov    rdi,r13
    0x21495e8: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x21495ed: cvtss2sd xmm0,xmm0
    0x21495f1: lea    r8,[rip+0xce1f37]        # 2e2b52f <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x36f>
    0x21495f8: test   rbx,rbx
    0x21495fb: je     2149615
    0x21495fd: mov    rax,QWORD PTR [rbx]
    0x2149600: mov    rdi,rbx
    0x2149603: movsd  QWORD PTR [rsp+0x20],xmm0
    0x2149609: call   QWORD PTR [rax+0x30]
    0x214960c: movsd  xmm0,QWORD PTR [rsp+0x20]
    0x2149612: mov    r8,rax
    0x2149615: mov    al,0x1
    0x2149617: mov    rdi,r12
    0x214961a: lea    rsi,[rip+0xce1eeb]        # 2e2b50c <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x34c>
    0x2149621: mov    edx,DWORD PTR [rsp+0x34]
    0x2149625: mov    ecx,DWORD PTR [rsp+0x48]
    0x2149629: call   QWORD PTR [rsp+0x28]
    0x214962d: mov    rbx,QWORD PTR [rsp+0x40]
    0x2149632: add    rbp,0xe0
    0x2149639: cmp    rbx,rbp
    0x214963c: jne    2149560
    0x2149642: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2149647: mov    rdi,rax
    0x214964a: call   1ed2ea0 <GameCore::Player::Manager::GetAliveMinorIDs() const@plt>
    0x214964f: mov    rbx,rax
    0x2149652: mov    rdi,rbx
    0x2149655: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x214965a: mov    rbp,rax
    0x214965d: mov    rdi,rbx
    0x2149660: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2149665: mov    QWORD PTR [rsp+0x28],rax
    0x214966a: cmp    rbp,rax
    0x214966d: je     214973e
    0x2149673: mov    rax,QWORD PTR [rsp+0x18]
    0x2149678: lea    r13,[rax+0x538]
    0x214967f: lea    rax,[rax+0x510]
    0x2149686: mov    QWORD PTR [rsp+0x40],rax
    0x214968b: lea    r14,[rsp+0x88]
    0x2149693: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21496a0: movsxd rsi,DWORD PTR [rbp+0x0]
    0x21496a4: mov    rdi,r13
    0x21496a7: call   1f8eb80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x21496ac: mov    rbx,rax
    0x21496af: xor    esi,esi
    0x21496b1: mov    rdi,r14
    0x21496b4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21496b9: mov    rdi,rbx
    0x21496bc: mov    rsi,r14
    0x21496bf: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21496c4: test   al,al
    0x21496c6: je     214972f
    0x21496c8: mov    rax,QWORD PTR [r12]
    0x21496cc: mov    rbx,QWORD PTR [rax+0x10]
    0x21496d0: mov    eax,DWORD PTR [rbp+0x0]
    0x21496d3: movsxd r15,eax
    0x21496d6: mov    rdi,QWORD PTR [rsp+0x40]
    0x21496db: mov    rsi,r15
    0x21496de: call   1f8eb80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x21496e3: mov    rdi,rax
    0x21496e6: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x21496eb: cvtss2sd xmm0,xmm0
    0x21496ef: movsd  QWORD PTR [rsp+0x20],xmm0
    0x21496f5: movsxd rsi,DWORD PTR [rbp+0x0]
    0x21496f9: mov    rdi,r13
    0x21496fc: call   1f8eb80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x2149701: mov    rdi,rax
    0x2149704: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2149709: xorps  xmm1,xmm1
    0x214970c: cvtss2sd xmm1,xmm0
    0x2149710: mov    al,0x2
    0x2149712: mov    rdi,r12
    0x2149715: lea    rsi,[rip+0xce1e20]        # 2e2b53c <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x37c>
    0x214971c: mov    edx,DWORD PTR [rsp+0x34]
    0x2149720: mov    r8d,r15d
    0x2149723: mov    ecx,DWORD PTR [rsp+0x48]
    0x2149727: movsd  xmm0,QWORD PTR [rsp+0x20]
    0x214972d: call   rbx
    0x214972f: add    rbp,0x4
    0x2149733: cmp    QWORD PTR [rsp+0x28],rbp
    0x2149738: jne    21496a0
    0x214973e: mov    r14,QWORD PTR [rsp+0x18]
    0x2149743: lea    rbp,[r14+0x198]
    0x214974a: mov    rdi,rbp
    0x214974d: call   1e58f20 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x2149752: mov    rdi,rax
    0x2149755: call   1ee5b30 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x214975a: mov    rbx,rax
    0x214975d: mov    QWORD PTR [rsp+0x28],rbp
    0x2149762: mov    rdi,rbp
    0x2149765: call   1e58f20 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x214976a: mov    rdi,rax
    0x214976d: call   1f0e410 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2149772: sub    rax,rbx
    0x2149775: test   rax,rax
    0x2149778: jle    2149787
    0x214977a: xor    esi,esi
    0x214977c: mov    rdi,rbx
    0x214977f: mov    rdx,rax
    0x2149782: call   1f59c70 <memset@plt>
    0x2149787: lea    r12,[r14+0x1c0]
    0x214978e: mov    rdi,r12
    0x2149791: call   1f5ce80 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::begin()@plt>
    0x2149796: mov    QWORD PTR [rsp+0x50],rax
    0x214979b: mov    rdi,r12
    0x214979e: call   1e40930 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::end()@plt>
    0x21497a3: mov    QWORD PTR [rsp+0x88],rax
    0x21497ab: lea    rdi,[rsp+0x50]
    0x21497b0: lea    rsi,[rsp+0x88]
    0x21497b8: call   1f19710 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator const&)@plt>
    0x21497bd: test   al,al
    0x21497bf: je     2149830
    0x21497c1: lea    rbp,[rsp+0x50]
    0x21497c6: lea    r15,[rsp+0x88]
    0x21497ce: xchg   ax,ax
    0x21497d0: mov    rdi,rbp
    0x21497d3: call   1efb110 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator->()@plt>
    0x21497d8: mov    rdi,rax
    0x21497db: call   1f45910 <GameCore::AI::Operation::Operation::IsActive() const@plt>
    0x21497e0: mov    rdi,rbp
    0x21497e3: test   al,al
    0x21497e5: je     21497f0
    0x21497e7: call   1e7bbd0 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator++()@plt>
    0x21497ec: jmp    2149811
    0x21497ee: xchg   ax,ax
    0x21497f0: call   1efb110 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator->()@plt>
    0x21497f5: mov    rdi,rax
    0x21497f8: call   1e0b8c0 <GameCore::AI::Operation::Operation::GetControlId() const@plt>
    0x21497fd: mov    ebx,eax
    0x21497ff: mov    rdi,rbp
    0x2149802: call   1e7bbd0 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator++()@plt>
    0x2149807: mov    rdi,r12
    0x214980a: mov    esi,ebx
    0x214980c: call   1e05320 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::Remove(unsigned int)@plt>
    0x2149811: mov    rdi,r12
    0x2149814: call   1e40930 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::end()@plt>
    0x2149819: mov    QWORD PTR [rsp+0x88],rax
    0x2149821: mov    rdi,rbp
    0x2149824: mov    rsi,r15
    0x2149827: call   1f19710 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator const&)@plt>
    0x214982c: test   al,al
    0x214982e: jne    21497d0
    0x2149830: mov    rdi,r12
    0x2149833: call   1f5ce80 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::begin()@plt>
    0x2149838: mov    QWORD PTR [rsp+0x88],rax
    0x2149840: mov    rdi,r12
    0x2149843: call   1e40930 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::end()@plt>
    0x2149848: mov    QWORD PTR [rsp+0x10],rax
    0x214984d: lea    rdi,[rsp+0x88]
    0x2149855: lea    rsi,[rsp+0x10]
    0x214985a: call   1f19710 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator const&)@plt>
    0x214985f: test   al,al
    0x2149861: mov    r15,QWORD PTR [rsp+0x58]
    0x2149866: je     2149972
    0x214986c: lea    r12,[rsp+0x88]
    0x2149874: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2149880: mov    rdi,r12
    0x2149883: call   1f9c010 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator*()@plt>
    0x2149888: mov    rbx,rax
    0x214988b: test   r15,r15
    0x214988e: je     214990d
    0x2149890: mov    rax,QWORD PTR [r15]
    0x2149893: mov    rax,QWORD PTR [rax+0x10]
    0x2149897: mov    QWORD PTR [rsp+0x48],rax
    0x214989c: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21498a1: mov    rdi,rax
    0x21498a4: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x21498a9: mov    ebp,eax
    0x21498ab: mov    rdi,QWORD PTR [r14+0x98]
    0x21498b2: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21498b7: mov    r15d,eax
    0x21498ba: mov    rdi,rbx
    0x21498bd: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x21498c2: mov    rdi,rax
    0x21498c5: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21498ca: mov    r14,rax
    0x21498cd: mov    rdi,rbx
    0x21498d0: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x21498d5: mov    r13d,DWORD PTR [rax]
    0x21498d8: mov    rdi,rbx
    0x21498db: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x21498e0: mov    eax,DWORD PTR [rax+0x4]
    0x21498e3: mov    DWORD PTR [rsp],eax
    0x21498e6: xor    eax,eax
    0x21498e8: mov    rdi,QWORD PTR [rsp+0x58]
    0x21498ed: mov    r8,r14
    0x21498f0: mov    r14,QWORD PTR [rsp+0x18]
    0x21498f5: lea    rsi,[rip+0xce1c69]        # 2e2b565 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x3a5>
    0x21498fc: mov    edx,ebp
    0x21498fe: mov    ecx,r15d
    0x2149901: mov    r9d,r13d
    0x2149904: call   QWORD PTR [rsp+0x48]
    0x2149908: mov    r15,QWORD PTR [rsp+0x58]
    0x214990d: mov    rdi,rbx
    0x2149910: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x2149915: movsxd rbp,DWORD PTR [rax+0x24]
    0x2149919: test   rbp,rbp
    0x214991c: js     2149936
    0x214991e: mov    rdi,QWORD PTR [rsp+0x28]
    0x2149923: call   1e58f20 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Military>::edit()@plt>
    0x2149928: mov    rdi,rax
    0x214992b: mov    rsi,rbp
    0x214992e: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2149933: add    DWORD PTR [rax],0x1
    0x2149936: mov    rdi,rbx
    0x2149939: call   1e30340 <GameCore::AI::Operation::Operation::UpdateEnemyInfo()@plt>
    0x214993e: xor    esi,esi
    0x2149940: mov    edx,0x1
    0x2149945: mov    rdi,rbx
    0x2149948: call   1ed2380 <GameCore::AI::Operation::Operation::UpdateUnits(bool, bool)@plt>
    0x214994d: mov    rdi,rbx
    0x2149950: call   1f136e0 <GameCore::AI::Operation::Operation::LogStatus() const@plt>
    0x2149955: mov    rdi,r12
    0x2149958: call   1e7bbd0 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator++()@plt>
    0x214995d: mov    rdi,r12
    0x2149960: lea    rsi,[rsp+0x10]
    0x2149965: call   1f19710 <RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::AI::Operation::Operation, 8u, 16u>::iterator const&)@plt>
    0x214996a: test   al,al
    0x214996c: jne    2149880
    0x2149972: cmp    QWORD PTR [rsp+0x38],0x0
    0x2149978: je     2149a82
    0x214997e: mov    rdi,QWORD PTR [r14+0x98]
    0x2149985: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x214998a: test   al,al
    0x214998c: jne    2149a82
    0x2149992: mov    rbp,QWORD PTR [rsp+0x38]
    0x2149997: mov    rdi,rbp
    0x214999a: call   1e4a560 <GameCore::AI::Operation::OperationEvaluator::GetOp() const@plt>
    0x214999f: mov    r14,rax
    0x21499a2: mov    rdi,rbp
    0x21499a5: call   1ec3850 <GameCore::AI::Operation::OperationEvaluator::GetEnemy() const@plt>
    0x21499aa: mov    r15d,eax
    0x21499ad: mov    rdi,rbp
    0x21499b0: call   1f61340 <GameCore::AI::Operation::OperationEvaluator::GetTarget() const@plt>
    0x21499b5: mov    rbx,rax
    0x21499b8: mov    rdi,rbp
    0x21499bb: call   1e770a0 <GameCore::AI::Operation::OperationEvaluator::GetRally() const@plt>
    0x21499c0: mov    rdi,QWORD PTR [rsp+0x18]
    0x21499c5: mov    rsi,r14
    0x21499c8: mov    r14,QWORD PTR [rsp+0x18]
    0x21499cd: mov    edx,r15d
    0x21499d0: mov    rcx,rbx
    0x21499d3: mov    r8,rax
    0x21499d6: call   1eb4060 <GameCore::AI::Military::StartMilitaryOperation(GameCore::AI::Operation::OperationDef const&, GameCore::PlayerTypes, GameCore::PlotCoord const&, GameCore::PlotCoord const&)@plt>
    0x21499db: mov    rbx,rax
    0x21499de: test   rbx,rbx
    0x21499e1: je     2149a82
    0x21499e7: mov    rdi,QWORD PTR [r14+0x98]
    0x21499ee: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x21499f3: mov    rbp,rax
    0x21499f6: mov    rdi,rbx
    0x21499f9: call   1e654a0 <GameCore::AI::Operation::Operation::GetTreeManagerId() const@plt>
    0x21499fe: mov    rdi,rbp
    0x2149a01: mov    esi,eax
    0x2149a03: call   1e00090 <GameCore::AI::BehaviorTree::Manager::FindById(unsigned int)@plt>
    0x2149a08: mov    rbx,rax
    0x2149a0b: test   rbx,rbx
    0x2149a0e: je     2149a82
    0x2149a10: lea    rdi,[rsp+0x88]
    0x2149a18: call   1eb9b30 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis()@plt>
    0x2149a1d: lea    rdi,[rsp+0x10]
    0x2149a22: mov    rsi,QWORD PTR [rsp+0x38]
    0x2149a27: call   1f64c30 <GameCore::AI::Operation::OperationEvaluator::Value() const@plt>
    0x2149a2c: lea    rdi,[rsp+0x10]
    0x2149a31: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2149a36: mov    DWORD PTR [rsp+0x90],eax
    0x2149a3d: lea    rsi,[rsp+0x88]
    0x2149a45: mov    rdi,rbx
    0x2149a48: call   1e487e0 <GameCore::AI::BehaviorTree::BehaviorTree::AssignTrigger(GameCore::AI::GameModifierAnalysis const&)@plt>
    0x2149a4d: lea    rsi,[rip+0xce1b32]        # 2e2b586 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x3c6>
    0x2149a54: lea    rdi,[rsp+0x10]
    0x2149a59: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2149a5e: lea    rsi,[rsp+0x10]
    0x2149a63: mov    rdi,rbx
    0x2149a66: call   1eb44c0 <GameCore::AI::BehaviorTree::BehaviorTree::ChangeOwnerName(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2149a6b: lea    rdi,[rsp+0x10]
    0x2149a70: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2149a75: lea    rdi,[rsp+0x88]
    0x2149a7d: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x2149a82: add    rsp,0x168
    0x2149a89: pop    rbx
    0x2149a8a: pop    r12
    0x2149a8c: pop    r13
    0x2149a8e: pop    r14
    0x2149a90: pop    r15
    0x2149a92: pop    rbp
    0x2149a93: ret
    0x2149a94: mov    rbx,rax
    0x2149a97: lea    rdi,[rsp+0x10]
    0x2149a9c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2149aa1: jmp    2149aaa
    0x2149aa3: jmp    2149aa7
    0x2149aa5: jmp    2149aa7
    0x2149aa7: mov    rbx,rax
    0x2149aaa: lea    rdi,[rsp+0x88]
    0x2149ab2: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x2149ab7: mov    rdi,rbx
    0x2149aba: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2149190";
}
// XP2 pending 0x2149ac0
void GameCore::AI::Military::UpgradeUnits() {
    /* XP2 assembly
    0x2149ac0: push   rbp
    0x2149ac1: push   r15
    0x2149ac3: push   r14
    0x2149ac5: push   r13
    0x2149ac7: push   r12
    0x2149ac9: push   rbx
    0x2149aca: sub    rsp,0x68
    0x2149ace: mov    r15,rdi
    0x2149ad1: lea    rdi,[rsp+0x8]
    0x2149ad6: xor    esi,esi
    0x2149ad8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2149add: mov    rdi,QWORD PTR [r15+0x98]
    0x2149ae4: call   1f3b350 <GameCore::Player::Instance::GetEconomicAI()@plt>
    0x2149ae9: mov    r14,rax
    0x2149aec: mov    rdi,QWORD PTR [r15+0x98]
    0x2149af3: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x2149af8: mov    rdi,rax
    0x2149afb: call   1ee9f70 <GameCore::AI::GrandStrategic::GetUnitProduction()@plt>
    0x2149b00: mov    r13,rax
    0x2149b03: mov    rdi,QWORD PTR [r15+0x98]
    0x2149b0a: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x2149b0f: mov    rbx,rax
    0x2149b12: mov    rdi,rbx
    0x2149b15: call   1f21ba0 <GameCore::Player::Units::begin()@plt>
    0x2149b1a: mov    QWORD PTR [rsp+0x30],rax
    0x2149b1f: mov    rdi,rbx
    0x2149b22: call   1fb4c90 <GameCore::Player::Units::end()@plt>
    0x2149b27: mov    QWORD PTR [rsp+0x28],rax
    0x2149b2c: lea    rdi,[rsp+0x30]
    0x2149b31: lea    rsi,[rsp+0x28]
    0x2149b36: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x2149b3b: test   al,al
    0x2149b3d: je     2149cf1
    0x2149b43: mov    QWORD PTR [rsp+0x38],r15
    0x2149b48: mov    QWORD PTR [rsp+0x40],r14
    0x2149b4d: xor    eax,eax
    0x2149b4f: mov    QWORD PTR [rsp+0x20],rax
    0x2149b54: lea    rbx,[rsp+0x30]
    0x2149b59: lea    rbp,[rsp+0x28]
    0x2149b5e: mov    QWORD PTR [rsp+0x10],r13
    0x2149b63: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2149b70: mov    rdi,rbx
    0x2149b73: call   1e522b0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x2149b78: mov    r12,rax
    0x2149b7b: mov    rdi,r12
    0x2149b7e: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2149b83: test   al,al
    0x2149b85: jne    2149ca0
    0x2149b8b: mov    rdi,r12
    0x2149b8e: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2149b93: mov    rdi,rax
    0x2149b96: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2149b9b: test   al,al
    0x2149b9d: je     2149ca0
    0x2149ba3: call   1fb2320 <GameCore::Unit::Upgrade::Manager::Get()@plt>
    0x2149ba8: mov    rdi,rax
    0x2149bab: mov    rsi,r12
    0x2149bae: call   1f80ba0 <GameCore::Unit::Upgrade::Manager::GetUpgradeUnitType(GameCore::Unit::Instance const*) const@plt>
    0x2149bb3: cmp    eax,0xffffffff
    0x2149bb6: je     2149ca0
    0x2149bbc: lea    r14,[rsp+0x60]
    0x2149bc1: mov    rdi,r14
    0x2149bc4: mov    rsi,r13
    0x2149bc7: mov    edx,eax
    0x2149bc9: call   1e20290 <GameCore::AI::UnitProduction::GetUnitEfficiency(GameCore::UnitTypes) const@plt>
    0x2149bce: mov    rdi,r12
    0x2149bd1: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2149bd6: lea    r15,[rsp+0x58]
    0x2149bdb: mov    rdi,r15
    0x2149bde: mov    rsi,r13
    0x2149be1: mov    edx,eax
    0x2149be3: call   1e20290 <GameCore::AI::UnitProduction::GetUnitEfficiency(GameCore::UnitTypes) const@plt>
    0x2149be8: lea    r13,[rsp+0x18]
    0x2149bed: mov    rdi,r13
    0x2149bf0: mov    rsi,r14
    0x2149bf3: mov    rdx,r15
    0x2149bf6: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x2149bfb: mov    rdi,r13
    0x2149bfe: lea    rsi,[rsp+0x8]
    0x2149c03: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2149c08: test   al,al
    0x2149c0a: je     2149c90
    0x2149c10: call   1fb2320 <GameCore::Unit::Upgrade::Manager::Get()@plt>
    0x2149c15: xor    edx,edx
    0x2149c17: xor    ecx,ecx
    0x2149c19: mov    rdi,rax
    0x2149c1c: mov    rsi,r12
    0x2149c1f: call   1f716d0 <GameCore::Unit::Upgrade::Manager::CanUpgrade(GameCore::Unit::Instance const*, bool, Data::TypedVariantMap*) const@plt>
    0x2149c24: test   al,al
    0x2149c26: je     2149c90
    0x2149c28: call   1fb2320 <GameCore::Unit::Upgrade::Manager::Get()@plt>
    0x2149c2d: mov    rdi,rax
    0x2149c30: mov    rsi,r12
    0x2149c33: call   1ea9580 <GameCore::Unit::Upgrade::Manager::GetUpgradeCost(GameCore::Unit::Instance const*) const@plt>
    0x2149c38: lea    r14,[rsp+0x50]
    0x2149c3d: mov    rdi,r14
    0x2149c40: mov    esi,eax
    0x2149c42: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2149c47: lea    r15,[rsp+0x48]
    0x2149c4c: mov    rdi,r15
    0x2149c4f: movss  xmm0,DWORD PTR [rip+0xcb26fd]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x2149c57: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2149c5c: mov    edx,0x1
    0x2149c61: mov    rdi,QWORD PTR [rsp+0x40]
    0x2149c66: mov    rsi,r14
    0x2149c69: mov    rcx,r15
    0x2149c6c: call   1fa7f40 <GameCore::AI::Economic::CanAfford(FixedPointT<8u>, GameCore::AI::Economic::SAVINGS_TYPE, FixedPointT<8u>) const@plt>
    0x2149c71: test   al,al
    0x2149c73: mov    r13,QWORD PTR [rsp+0x10]
    0x2149c78: je     2149ca0
    0x2149c7a: lea    rdi,[rsp+0x8]
    0x2149c7f: lea    rsi,[rsp+0x18]
    0x2149c84: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2149c89: mov    QWORD PTR [rsp+0x20],r12
    0x2149c8e: jmp    2149ca0
    0x2149c90: mov    r13,QWORD PTR [rsp+0x10]
    0x2149c95: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2149ca0: mov    rdi,rbx
    0x2149ca3: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x2149ca8: mov    rdi,rbx
    0x2149cab: mov    rsi,rbp
    0x2149cae: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x2149cb3: test   al,al
    0x2149cb5: jne    2149b70
    0x2149cbb: mov    rbx,QWORD PTR [rsp+0x20]
    0x2149cc0: test   rbx,rbx
    0x2149cc3: mov    rbp,QWORD PTR [rsp+0x38]
    0x2149cc8: je     2149cf1
    0x2149cca: mov    rdi,QWORD PTR [rbp+0x98]
    0x2149cd1: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2149cd6: test   al,al
    0x2149cd8: jne    2149cf1
    0x2149cda: mov    rdi,QWORD PTR [rbp+0x98]
    0x2149ce1: call   1f3b350 <GameCore::Player::Instance::GetEconomicAI()@plt>
    0x2149ce6: mov    rdi,rax
    0x2149ce9: mov    rsi,rbx
    0x2149cec: call   1e2d8d0 <GameCore::AI::Economic::TryUpgradeUnit(GameCore::Unit::Instance*)@plt>
    0x2149cf1: add    rsp,0x68
    0x2149cf5: pop    rbx
    0x2149cf6: pop    r12
    0x2149cf8: pop    r13
    0x2149cfa: pop    r14
    0x2149cfc: pop    r15
    0x2149cfe: pop    rbp
    0x2149cff: ret
    */
    throw "TODO: reconstruct 0x2149ac0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::MilitaryDefense
// XP2 pending 0x2146480
GameCore::AI::MilitaryDefense::MilitaryDefense() {
    /* XP2 assembly
    0x2146480: push   r14
    0x2146482: push   rbx
    0x2146483: push   rax
    0x2146484: mov    rbx,rdi
    0x2146487: call   1f4b010 <Platform::Job::Job()@plt>
    0x214648c: mov    rax,QWORD PTR [rip+0x19d64b5]        # 3b1c948 <vtable for GameCore::AI::MilitaryDefense+0xfee68>
    0x2146493: add    rax,0x10
    0x2146497: mov    QWORD PTR [rbx],rax
    0x214649a: mov    QWORD PTR [rbx+0x28],0x0
    0x21464a2: movaps xmm0,XMMWORD PTR [rip+0xce4d57]        # 2e2b200 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x40>
    0x21464a9: movups XMMWORD PTR [rbx+0x30],xmm0
    0x21464ad: lea    rdi,[rbx+0x40]
    0x21464b1: call   1e96e60 <Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21464b6: add    rsp,0x8
    0x21464ba: pop    rbx
    0x21464bb: pop    r14
    0x21464bd: ret
    0x21464be: mov    r14,rax
    0x21464c1: mov    rdi,rbx
    0x21464c4: call   1e147b0 <Platform::Job::~Job()@plt>
    0x21464c9: mov    rdi,r14
    0x21464cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2146480";
}
// XP2 pending 0x21464e0
GameCore::AI::MilitaryDefense::MilitaryDefense(GameCore::AI::MilitaryDefense && other) {
    /* XP2 assembly
    0x21464e0: push   r15
    0x21464e2: push   r14
    0x21464e4: push   rbx
    0x21464e5: mov    r14,rsi
    0x21464e8: mov    rbx,rdi
    0x21464eb: call   1f4b010 <Platform::Job::Job()@plt>
    0x21464f0: mov    rax,QWORD PTR [rip+0x19d6451]        # 3b1c948 <vtable for GameCore::AI::MilitaryDefense+0xfee68>
    0x21464f7: add    rax,0x10
    0x21464fb: mov    QWORD PTR [rbx],rax
    0x21464fe: mov    QWORD PTR [rbx+0x28],0x0
    0x2146506: movabs rax,0xffffffff00000000
    0x2146510: mov    QWORD PTR [rbx+0x30],rax
    0x2146514: mov    DWORD PTR [rbx+0x38],0x0
    0x214651b: lea    r15,[rbx+0x40]
    0x214651f: mov    rdi,r15
    0x2146522: call   1e96e60 <Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2146527: mov    rdi,rbx
    0x214652a: mov    rsi,r14
    0x214652d: call   1e4ceb0 <GameCore::AI::MilitaryDefense::operator=(GameCore::AI::MilitaryDefense&&)@plt>
    0x2146532: pop    rbx
    0x2146533: pop    r14
    0x2146535: pop    r15
    0x2146537: ret
    0x2146538: mov    r14,rax
    0x214653b: mov    rdi,r15
    0x214653e: call   1f35940 <Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2146543: jmp    2146548
    0x2146545: mov    r14,rax
    0x2146548: mov    rdi,rbx
    0x214654b: call   1e147b0 <Platform::Job::~Job()@plt>
    0x2146550: mov    rdi,r14
    0x2146553: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21464e0";
}
// XP2 pending 0x2146560
GameCore::AI::MilitaryDefense & GameCore::AI::MilitaryDefense::operator=(GameCore::AI::MilitaryDefense && other) {
    /* XP2 assembly
    0x2146560: push   r15
    0x2146562: push   r14
    0x2146564: push   rbx
    0x2146565: sub    rsp,0x20
    0x2146569: mov    rbx,rsi
    0x214656c: mov    r14,rdi
    0x214656f: mov    rax,QWORD PTR [r14+0x28]
    0x2146573: mov    rcx,QWORD PTR [rbx+0x28]
    0x2146577: mov    QWORD PTR [r14+0x28],rcx
    0x214657b: mov    QWORD PTR [rbx+0x28],rax
    0x214657f: mov    eax,DWORD PTR [r14+0x30]
    0x2146583: mov    ecx,DWORD PTR [rbx+0x30]
    0x2146586: mov    DWORD PTR [r14+0x30],ecx
    0x214658a: mov    DWORD PTR [rbx+0x30],eax
    0x214658d: mov    eax,DWORD PTR [r14+0x34]
    0x2146591: mov    ecx,DWORD PTR [rbx+0x34]
    0x2146594: mov    DWORD PTR [r14+0x34],ecx
    0x2146598: mov    DWORD PTR [rbx+0x34],eax
    0x214659b: mov    eax,DWORD PTR [r14+0x38]
    0x214659f: mov    ecx,DWORD PTR [rbx+0x38]
    0x21465a2: mov    DWORD PTR [r14+0x38],ecx
    0x21465a6: mov    DWORD PTR [rbx+0x38],eax
    0x21465a9: mov    eax,DWORD PTR [r14+0x3c]
    0x21465ad: mov    ecx,DWORD PTR [rbx+0x3c]
    0x21465b0: mov    DWORD PTR [r14+0x3c],ecx
    0x21465b4: mov    DWORD PTR [rbx+0x3c],eax
    0x21465b7: lea    r15,[r14+0x40]
    0x21465bb: add    rbx,0x40
    0x21465bf: lea    rdi,[rsp+0x8]
    0x21465c4: mov    rsi,r15
    0x21465c7: call   1f07d20 <Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x21465cc: mov    rdi,r15
    0x21465cf: mov    rsi,rbx
    0x21465d2: call   1f58070 <Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x21465d7: lea    rsi,[rsp+0x8]
    0x21465dc: mov    rdi,rbx
    0x21465df: call   1f58070 <Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x21465e4: lea    rdi,[rsp+0x8]
    0x21465e9: call   1f35940 <Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21465ee: mov    rax,r14
    0x21465f1: add    rsp,0x20
    0x21465f5: pop    rbx
    0x21465f6: pop    r14
    0x21465f8: pop    r15
    0x21465fa: ret
    0x21465fb: mov    rbx,rax
    0x21465fe: lea    rdi,[rsp+0x8]
    0x2146603: call   1f35940 <Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2146608: mov    rdi,rbx
    0x214660b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2146560";
}
// XP2 pending 0x2146610
GameCore::AI::MilitaryDefense::~MilitaryDefense() {
    /* XP2 assembly
    0x2146610: push   rbx
    0x2146611: mov    rbx,rdi
    0x2146614: mov    rax,QWORD PTR [rip+0x19d632d]        # 3b1c948 <vtable for GameCore::AI::MilitaryDefense+0xfee68>
    0x214661b: add    rax,0x10
    0x214661f: mov    QWORD PTR [rbx],rax
    0x2146622: lea    rdi,[rbx+0x40]
    0x2146626: call   1f35940 <Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x214662b: mov    rdi,rbx
    0x214662e: pop    rbx
    0x214662f: jmp    1e147b0 <Platform::Job::~Job()@plt>
    */
    throw "TODO: reconstruct 0x2146610";
}
// XP2 pending 0x2146640
GameCore::AI::MilitaryDefense::~MilitaryDefense() {
    /* XP2 assembly
    0x2146640: push   rbx
    0x2146641: mov    rbx,rdi
    0x2146644: call   1fb2490 <GameCore::AI::MilitaryDefense::~MilitaryDefense()@plt>
    0x2146649: mov    rdi,rbx
    0x214664c: pop    rbx
    0x214664d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2146640";
}
// XP2 pending 0x2146660
void GameCore::AI::MilitaryDefense::Initialize(const GameCore::City::Instance * city) {
    /* XP2 assembly
    0x2146660: push   r14
    0x2146662: push   rbx
    0x2146663: push   rax
    0x2146664: mov    r14,rsi
    0x2146667: mov    rbx,rdi
    0x214666a: mov    rdi,r14
    0x214666d: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2146672: mov    edi,eax
    0x2146674: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2146679: mov    QWORD PTR [rbx+0x28],rax
    0x214667d: mov    rdi,r14
    0x2146680: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x2146685: mov    DWORD PTR [rbx+0x34],eax
    0x2146688: mov    DWORD PTR [rbx+0x30],0x1
    0x214668f: mov    DWORD PTR [rbx+0x38],0x1
    0x2146696: add    rsp,0x8
    0x214669a: pop    rbx
    0x214669b: pop    r14
    0x214669d: ret
    */
    throw "TODO: reconstruct 0x2146660";
}
// XP2 pending 0x21466a0
void GameCore::AI::MilitaryDefense::Initialize(const GameCore::Player::Instance * player, GameCore::IDType chokepointRegion) {
    /* XP2 assembly
    0x21466a0: mov    QWORD PTR [rdi+0x28],rsi
    0x21466a4: mov    DWORD PTR [rdi+0x34],edx
    0x21466a7: mov    DWORD PTR [rdi+0x30],0x2
    0x21466ae: mov    DWORD PTR [rdi+0x38],0x1
    0x21466b5: ret
    */
    throw "TODO: reconstruct 0x21466a0";
}
// XP2 pending 0x214f290
void GameCore::AI::MilitaryDefense::SetNeededDefenders(int num) {
    /* XP2 assembly
    0x214f290: mov    DWORD PTR [rdi+0x38],esi
    0x214f293: ret
    */
    throw "TODO: reconstruct 0x214f290";
}
// XP2 pending 0x2159a50
bool GameCore::AI::MilitaryDefense::IsType(GameCore::AI::MilitaryDefense::DefenseType defType) const {
    /* XP2 assembly
    0x2159a50: cmp    DWORD PTR [rdi+0x30],esi
    0x2159a53: sete   al
    0x2159a56: ret
    */
    throw "TODO: reconstruct 0x2159a50";
}
// XP2 pending 0x2159a60
GameCore::IDType GameCore::AI::MilitaryDefense::GetId() const {
    /* XP2 assembly
    0x2159a60: mov    eax,DWORD PTR [rdi+0x34]
    0x2159a63: ret
    */
    throw "TODO: reconstruct 0x2159a60";
}
// XP2 pending 0x21466c0
void GameCore::AI::MilitaryDefense::Execute(const uint threadId) {
    /* XP2 assembly
    0x21466c0: push   rbp
    0x21466c1: push   r15
    0x21466c3: push   r14
    0x21466c5: push   r13
    0x21466c7: push   r12
    0x21466c9: push   rbx
    0x21466ca: push   rax
    0x21466cb: mov    r15,rdi
    0x21466ce: mov    DWORD PTR [r15+0x3c],0x0
    0x21466d6: mov    eax,DWORD PTR [r15+0x30]
    0x21466da: cmp    eax,0x2
    0x21466dd: je     21467e0
    0x21466e3: cmp    eax,0x1
    0x21466e6: jne    21468eb
    0x21466ec: mov    rdi,QWORD PTR [r15+0x28]
    0x21466f0: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21466f5: mov    esi,DWORD PTR [r15+0x34]
    0x21466f9: mov    rdi,rax
    0x21466fc: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x2146701: mov    r14,rax
    0x2146704: test   r14,r14
    0x2146707: je     21468eb
    0x214670d: lea    rbp,[r15+0x40]
    0x2146711: mov    rdi,rbp
    0x2146714: call   1e7e5a0 <Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2146719: movsxd rsi,DWORD PTR [r15+0x38]
    0x214671d: cmp    eax,esi
    0x214671f: je     2146729
    0x2146721: mov    rdi,rbp
    0x2146724: call   1ee7fe0 <Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2146729: mov    rdi,rbp
    0x214672c: call   1e9b510 <Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2146731: mov    rbx,rax
    0x2146734: mov    rdi,rbp
    0x2146737: call   1f83900 <Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x214673c: mov    r12,rax
    0x214673f: cmp    rbx,r12
    0x2146742: je     21468eb
    0x2146748: nop    DWORD PTR [rax+rax*1+0x0]
    0x2146750: mov    rdi,rbx
    0x2146753: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2146758: test   al,al
    0x214675a: jne    214676a
    0x214675c: mov    rdi,r14
    0x214675f: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2146764: mov    rax,QWORD PTR [rax]
    0x2146767: mov    QWORD PTR [rbx],rax
    0x214676a: cmp    DWORD PTR [rbx+0x8],0xffffffff
    0x214676e: je     21467ce
    0x2146770: mov    rdi,QWORD PTR [r15+0x28]
    0x2146774: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2146779: mov    esi,DWORD PTR [rbx+0x8]
    0x214677c: mov    rdi,rax
    0x214677f: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2146784: mov    rbp,rax
    0x2146787: test   rbp,rbp
    0x214678a: je     21467c0
    0x214678c: add    DWORD PTR [r15+0x3c],0x1
    0x2146791: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2146796: mov    r13,rax
    0x2146799: mov    rdi,rbp
    0x214679c: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x21467a1: mov    rbp,rax
    0x21467a4: mov    rdi,r14
    0x21467a7: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x21467ac: mov    rdi,r13
    0x21467af: mov    rsi,rbp
    0x21467b2: mov    rdx,rax
    0x21467b5: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x21467ba: jmp    21467ce
    0x21467bc: nop    DWORD PTR [rax+0x0]
    0x21467c0: mov    rdi,r14
    0x21467c3: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x21467c8: mov    rax,QWORD PTR [rax]
    0x21467cb: mov    QWORD PTR [rbx],rax
    0x21467ce: add    rbx,0xc
    0x21467d2: cmp    r12,rbx
    0x21467d5: jne    2146750
    0x21467db: jmp    21468eb
    0x21467e0: lea    r14,[r15+0x40]
    0x21467e4: mov    rdi,r14
    0x21467e7: call   1e9b510 <Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21467ec: mov    rbx,rax
    0x21467ef: mov    rdi,r14
    0x21467f2: call   1f83900 <Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21467f7: mov    rbp,rax
    0x21467fa: cmp    rbx,rbp
    0x21467fd: je     2146841
    0x21467ff: nop
    0x2146800: mov    rdi,QWORD PTR [r15+0x28]
    0x2146804: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2146809: mov    esi,DWORD PTR [rbx+0x8]
    0x214680c: mov    rdi,rax
    0x214680f: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2146814: test   rax,rax
    0x2146817: je     21468eb
    0x214681d: mov    rdi,rax
    0x2146820: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2146825: mov    rdi,rax
    0x2146828: mov    rsi,rbx
    0x214682b: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x2146830: test   al,al
    0x2146832: jne    21468c1
    0x2146838: add    rbx,0xc
    0x214683c: cmp    rbp,rbx
    0x214683f: jne    2146800
    0x2146841: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2146846: mov    r13,rax
    0x2146849: mov    rdi,QWORD PTR [r15+0x28]
    0x214684d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2146852: mov    edi,eax
    0x2146854: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x2146859: mov    r12,rax
    0x214685c: mov    rdi,r13
    0x214685f: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2146864: test   eax,eax
    0x2146866: jle    21468eb
    0x214686c: xor    ebp,ebp
    0x214686e: xchg   ax,ax
    0x2146870: mov    rax,QWORD PTR [r13+0x0]
    0x2146874: mov    rdi,r13
    0x2146877: mov    esi,ebp
    0x2146879: call   QWORD PTR [rax+0x58]
    0x214687c: mov    rbx,rax
    0x214687f: mov    rdi,rbx
    0x2146882: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x2146887: test   rax,rax
    0x214688a: je     21468b0
    0x214688c: mov    rdi,rbx
    0x214688f: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x2146894: mov    rdi,rax
    0x2146897: call   1f82030 <GameCore::Map::Region::Instance::GetID() const@plt>
    0x214689c: cmp    eax,DWORD PTR [r15+0x34]
    0x21468a0: jne    21468b0
    0x21468a2: mov    rdi,r12
    0x21468a5: mov    esi,ebp
    0x21468a7: call   1e6db60 <GameCore::Map::Player::Visibility::Instance::IsVisible(unsigned int) const@plt>
    0x21468ac: test   al,al
    0x21468ae: je     21468c8
    0x21468b0: add    ebp,0x1
    0x21468b3: mov    rdi,r13
    0x21468b6: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x21468bb: cmp    ebp,eax
    0x21468bd: jl     2146870
    0x21468bf: jmp    21468eb
    0x21468c1: add    DWORD PTR [r15+0x3c],0x1
    0x21468c6: jmp    21468eb
    0x21468c8: add    DWORD PTR [r15+0x38],0x1
    0x21468cd: mov    rdi,r14
    0x21468d0: call   1e87fe0 <Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x21468d5: mov    rbp,rax
    0x21468d8: mov    rdi,rsp
    0x21468db: mov    rsi,rbx
    0x21468de: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x21468e3: mov    rax,QWORD PTR [rsp]
    0x21468e7: mov    QWORD PTR [rbp+0x0],rax
    0x21468eb: add    rsp,0x8
    0x21468ef: pop    rbx
    0x21468f0: pop    r12
    0x21468f2: pop    r13
    0x21468f4: pop    r14
    0x21468f6: pop    r15
    0x21468f8: pop    rbp
    0x21468f9: ret
    */
    throw "TODO: reconstruct 0x21466c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::MilitaryDefense::Assignment
// XP2 pending 0x214fd80
GameCore::AI::MilitaryDefense::Assignment::Assignment(GameCore::AI::MilitaryDefense::Assignment &&) {
    /* XP2 assembly
    0x214fd80: push   r14
    0x214fd82: push   rbx
    0x214fd83: push   rax
    0x214fd84: mov    rbx,rsi
    0x214fd87: mov    r14,rdi
    0x214fd8a: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x214fd8f: mov    eax,DWORD PTR [rbx+0x8]
    0x214fd92: mov    DWORD PTR [r14+0x8],eax
    0x214fd96: add    rsp,0x8
    0x214fd9a: pop    rbx
    0x214fd9b: pop    r14
    0x214fd9d: ret
    */
    throw "TODO: reconstruct 0x214fd80";
}
// XP2 pending 0x214fe20
GameCore::AI::MilitaryDefense::Assignment::Assignment() {
    /* XP2 assembly
    0x214fe20: push   rbx
    0x214fe21: mov    rbx,rdi
    0x214fe24: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x214fe29: mov    DWORD PTR [rbx+0x8],0xffffffff
    0x214fe30: pop    rbx
    0x214fe31: ret
    */
    throw "TODO: reconstruct 0x214fe20";
}
#endif // XP2 scaffold
