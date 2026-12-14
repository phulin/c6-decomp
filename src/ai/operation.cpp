
#if 0 // XP2 scaffold
// GameCore::AI::Operation::Operation
// XP2 pending 0x21618e0
GameCore::AI::Operation::Operation::Operation() {
    /* XP2 assembly
    0x21618e0: push   rbp
    0x21618e1: push   r15
    0x21618e3: push   r14
    0x21618e5: push   r13
    0x21618e7: push   r12
    0x21618e9: push   rbx
    0x21618ea: sub    rsp,0xb8
    0x21618f1: mov    rbx,rdi
    0x21618f4: lea    rsi,[rip+0xccaf16]        # 2e2c811 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x3b1>
    0x21618fb: lea    rdi,[rsp+0x8]
    0x2161900: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2161905: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x216190a: lea    rdx,[rsp+0x8]
    0x216190f: mov    rdi,rbx
    0x2161912: mov    rsi,rbx
    0x2161915: mov    rcx,rax
    0x2161918: call   1e6dd00 <FAutoArchiveClassContainer<GameCore::AI::Operation::Operation>::FAutoArchiveClassContainer(GameCore::AI::Operation::Operation&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x216191d: lea    rdi,[rsp+0x8]
    0x2161922: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161927: mov    QWORD PTR [rbx+0x98],0x0
    0x2161932: lea    rsi,[rip+0xccaee6]        # 2e2c81f <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x3bf>
    0x2161939: lea    rdi,[rsp+0x8]
    0x216193e: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2161943: lea    r14,[rbx+0xa0]
    0x216194a: lea    rsi,[rsp+0x8]
    0x216194f: mov    rdi,r14
    0x2161952: mov    rdx,rbx
    0x2161955: call   1f98dc0 <FAutoVariable<GameCore::AI::Operation::OperationDef, GameCore::AI::Operation::Operation>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x216195a: lea    rdi,[rsp+0x8]
    0x216195f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161964: lea    rsi,[rip+0xcc8942]        # 2e2a2ad <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x8d>
    0x216196b: lea    rdi,[rsp+0x8]
    0x2161970: mov    QWORD PTR [rsp+0x98],r14
    0x2161978: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x216197d: lea    r12,[rbx+0x130]
    0x2161984: lea    rcx,[rip+0xcca925]        # 2e2c2b0 <GameCore::INVALID_ID>
    0x216198b: lea    rsi,[rsp+0x8]
    0x2161990: xor    r8d,r8d
    0x2161993: mov    rdi,r12
    0x2161996: mov    rdx,rbx
    0x2161999: call   1eabe20 <FAutoVariable<unsigned int, GameCore::AI::Operation::Operation>::FAutoVariable(AutoVariableString const&, FAutoArchive&, unsigned int const&, bool)@plt>
    0x216199e: lea    rdi,[rsp+0x8]
    0x21619a3: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21619a8: lea    rsi,[rip+0xccae7f]        # 2e2c82e <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x3ce>
    0x21619af: lea    rdi,[rsp+0x8]
    0x21619b4: mov    QWORD PTR [rsp+0x90],r12
    0x21619bc: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x21619c1: lea    rdi,[rbx+0x148]
    0x21619c8: lea    rsi,[rsp+0x8]
    0x21619cd: mov    QWORD PTR [rsp+0x28],rdi
    0x21619d2: mov    rdx,rbx
    0x21619d5: call   1e0f0a0 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x21619da: lea    rdi,[rsp+0x8]
    0x21619df: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21619e4: lea    rsi,[rip+0xccae4b]        # 2e2c836 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x3d6>
    0x21619eb: lea    rdi,[rsp+0x8]
    0x21619f0: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x21619f5: lea    r15,[rbx+0x170]
    0x21619fc: lea    rsi,[rsp+0x8]
    0x2161a01: mov    rdi,r15
    0x2161a04: mov    rdx,rbx
    0x2161a07: call   1f2b660 <FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2161a0c: lea    rdi,[rsp+0x8]
    0x2161a11: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161a16: lea    rsi,[rip+0xccae22]        # 2e2c83f <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x3df>
    0x2161a1d: lea    rdi,[rsp+0x8]
    0x2161a22: mov    QWORD PTR [rsp+0x88],r15
    0x2161a2a: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2161a2f: lea    rbp,[rbx+0x1a0]
    0x2161a36: lea    rsi,[rsp+0x8]
    0x2161a3b: mov    rdi,rbp
    0x2161a3e: mov    rdx,rbx
    0x2161a41: call   1f3c8e0 <FAutoVariable<GameCore::PlotCoord, GameCore::AI::Operation::Operation>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2161a46: lea    rdi,[rsp+0x8]
    0x2161a4b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161a50: lea    rsi,[rip+0xccadf5]        # 2e2c84c <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x3ec>
    0x2161a57: lea    rdi,[rsp+0x8]
    0x2161a5c: mov    QWORD PTR [rsp+0x80],rbp
    0x2161a64: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2161a69: lea    r13,[rbx+0x1b8]
    0x2161a70: mov    DWORD PTR [rsp+0x4],0x0
    0x2161a78: lea    rsi,[rsp+0x8]
    0x2161a7d: lea    rcx,[rsp+0x4]
    0x2161a82: xor    r8d,r8d
    0x2161a85: mov    rdi,r13
    0x2161a88: mov    rdx,rbx
    0x2161a8b: call   1e897a0 <FAutoVariable<int, GameCore::AI::Operation::Operation>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2161a90: lea    rdi,[rsp+0x8]
    0x2161a95: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161a9a: lea    rsi,[rip+0xccadba]        # 2e2c85b <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x3fb>
    0x2161aa1: lea    rdi,[rsp+0x8]
    0x2161aa6: mov    QWORD PTR [rsp+0x78],r13
    0x2161aab: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2161ab0: lea    rdi,[rbx+0x1d0]
    0x2161ab7: lea    rsi,[rsp+0x8]
    0x2161abc: mov    QWORD PTR [rsp+0x70],rdi
    0x2161ac1: mov    rdx,rbx
    0x2161ac4: call   1f2b660 <FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2161ac9: lea    rdi,[rsp+0x8]
    0x2161ace: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161ad3: lea    rsi,[rip+0xccad90]        # 2e2c86a <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x40a>
    0x2161ada: lea    rdi,[rsp+0x8]
    0x2161adf: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2161ae4: lea    rdi,[rbx+0x200]
    0x2161aeb: mov    BYTE PTR [rsp+0x4],0x0
    0x2161af0: lea    rsi,[rsp+0x8]
    0x2161af5: lea    rcx,[rsp+0x4]
    0x2161afa: xor    r8d,r8d
    0x2161afd: mov    QWORD PTR [rsp+0x68],rdi
    0x2161b02: mov    rdx,rbx
    0x2161b05: call   1f4c830 <FAutoVariable<bool, GameCore::AI::Operation::Operation>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x2161b0a: lea    rdi,[rsp+0x8]
    0x2161b0f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161b14: lea    rsi,[rip+0xccad63]        # 2e2c87e <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x41e>
    0x2161b1b: lea    rdi,[rsp+0x8]
    0x2161b20: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2161b25: lea    rdi,[rbx+0x218]
    0x2161b2c: mov    DWORD PTR [rsp+0x4],0x0
    0x2161b34: lea    rsi,[rsp+0x8]
    0x2161b39: lea    rcx,[rsp+0x4]
    0x2161b3e: xor    r8d,r8d
    0x2161b41: mov    QWORD PTR [rsp+0x60],rdi
    0x2161b46: mov    rdx,rbx
    0x2161b49: call   1e897a0 <FAutoVariable<int, GameCore::AI::Operation::Operation>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2161b4e: lea    rdi,[rsp+0x8]
    0x2161b53: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161b58: lea    rsi,[rip+0xccad2c]        # 2e2c88b <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x42b>
    0x2161b5f: lea    rdi,[rsp+0x8]
    0x2161b64: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2161b69: lea    rdi,[rbx+0x230]
    0x2161b70: mov    DWORD PTR [rsp+0x4],0x0
    0x2161b78: lea    rsi,[rsp+0x8]
    0x2161b7d: lea    rcx,[rsp+0x4]
    0x2161b82: xor    r8d,r8d
    0x2161b85: mov    QWORD PTR [rsp+0x58],rdi
    0x2161b8a: mov    rdx,rbx
    0x2161b8d: call   1e897a0 <FAutoVariable<int, GameCore::AI::Operation::Operation>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2161b92: lea    rdi,[rsp+0x8]
    0x2161b97: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161b9c: lea    rsi,[rip+0xccacf9]        # 2e2c89c <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x43c>
    0x2161ba3: lea    rdi,[rsp+0x8]
    0x2161ba8: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2161bad: lea    rdi,[rbx+0x248]
    0x2161bb4: mov    DWORD PTR [rsp+0x4],0x0
    0x2161bbc: lea    rsi,[rsp+0x8]
    0x2161bc1: lea    rcx,[rsp+0x4]
    0x2161bc6: xor    r8d,r8d
    0x2161bc9: mov    QWORD PTR [rsp+0x50],rdi
    0x2161bce: mov    rdx,rbx
    0x2161bd1: call   1e897a0 <FAutoVariable<int, GameCore::AI::Operation::Operation>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2161bd6: lea    rdi,[rsp+0x8]
    0x2161bdb: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161be0: lea    rsi,[rip+0xccaccd]        # 2e2c8b4 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x454>
    0x2161be7: lea    rdi,[rsp+0x8]
    0x2161bec: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2161bf1: lea    rdi,[rbx+0x260]
    0x2161bf8: mov    BYTE PTR [rsp+0x4],0x0
    0x2161bfd: lea    rsi,[rsp+0x8]
    0x2161c02: lea    rcx,[rsp+0x4]
    0x2161c07: xor    r8d,r8d
    0x2161c0a: mov    QWORD PTR [rsp+0x48],rdi
    0x2161c0f: mov    rdx,rbx
    0x2161c12: call   1f4c830 <FAutoVariable<bool, GameCore::AI::Operation::Operation>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x2161c17: lea    rdi,[rsp+0x8]
    0x2161c1c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161c21: lea    rsi,[rip+0xccac99]        # 2e2c8c1 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x461>
    0x2161c28: lea    rdi,[rsp+0x8]
    0x2161c2d: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2161c32: lea    rdi,[rbx+0x278]
    0x2161c39: mov    BYTE PTR [rsp+0x4],0x0
    0x2161c3e: lea    rsi,[rsp+0x8]
    0x2161c43: lea    rcx,[rsp+0x4]
    0x2161c48: xor    r8d,r8d
    0x2161c4b: mov    QWORD PTR [rsp+0x40],rdi
    0x2161c50: mov    rdx,rbx
    0x2161c53: call   1f4c830 <FAutoVariable<bool, GameCore::AI::Operation::Operation>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x2161c58: lea    rdi,[rsp+0x8]
    0x2161c5d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161c62: lea    rsi,[rip+0xccac63]        # 2e2c8cc <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x46c>
    0x2161c69: lea    rdi,[rsp+0x8]
    0x2161c6e: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2161c73: lea    rdi,[rbx+0x290]
    0x2161c7a: mov    BYTE PTR [rsp+0x4],0x0
    0x2161c7f: lea    rsi,[rsp+0x8]
    0x2161c84: lea    rcx,[rsp+0x4]
    0x2161c89: xor    r8d,r8d
    0x2161c8c: mov    QWORD PTR [rsp+0x38],rdi
    0x2161c91: mov    rdx,rbx
    0x2161c94: call   1f4c830 <FAutoVariable<bool, GameCore::AI::Operation::Operation>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x2161c99: lea    rdi,[rsp+0x8]
    0x2161c9e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161ca3: lea    rbp,[rbx+0x2a8]
    0x2161caa: mov    rdi,rbp
    0x2161cad: call   1effc20 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2161cb2: lea    r15,[rbx+0x2c0]
    0x2161cb9: mov    rdi,r15
    0x2161cbc: mov    QWORD PTR [rsp+0x30],rbp
    0x2161cc1: call   1f58310 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2161cc6: lea    rsi,[rip+0xccac0d]        # 2e2c8da <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x47a>
    0x2161ccd: lea    rdi,[rsp+0x8]
    0x2161cd2: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2161cd7: lea    r13,[rbx+0x2d8]
    0x2161cde: lea    rcx,[rip+0xcca5cb]        # 2e2c2b0 <GameCore::INVALID_ID>
    0x2161ce5: lea    rsi,[rsp+0x8]
    0x2161cea: xor    r8d,r8d
    0x2161ced: mov    rdi,r13
    0x2161cf0: mov    rdx,rbx
    0x2161cf3: call   1eabe20 <FAutoVariable<unsigned int, GameCore::AI::Operation::Operation>::FAutoVariable(AutoVariableString const&, FAutoArchive&, unsigned int const&, bool)@plt>
    0x2161cf8: lea    rdi,[rsp+0x8]
    0x2161cfd: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161d02: lea    rsi,[rip+0xccabe1]        # 2e2c8ea <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x48a>
    0x2161d09: lea    rdi,[rsp+0x8]
    0x2161d0e: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2161d13: lea    r12,[rbx+0x2f0]
    0x2161d1a: lea    rcx,[rip+0xcca58f]        # 2e2c2b0 <GameCore::INVALID_ID>
    0x2161d21: lea    rsi,[rsp+0x8]
    0x2161d26: xor    r8d,r8d
    0x2161d29: mov    rdi,r12
    0x2161d2c: mov    rdx,rbx
    0x2161d2f: call   1eabe20 <FAutoVariable<unsigned int, GameCore::AI::Operation::Operation>::FAutoVariable(AutoVariableString const&, FAutoArchive&, unsigned int const&, bool)@plt>
    0x2161d34: lea    rdi,[rsp+0x8]
    0x2161d39: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161d3e: mov    rsi,QWORD PTR [rip+0x19b642b]        # 3b18170 <GameCore::AI::Operation::Operation::SyncTeamDefs(FAutoVariableBase*)+0x19ba310>
    0x2161d45: lea    rdi,[rsp+0xa0]
    0x2161d4d: call   1e43a30 <fastdelegate::FastDelegate1<FAutoVariableBase*, void>::FastDelegate1(void (*)(FAutoVariableBase*))@plt>
    0x2161d52: lea    rsi,[rsp+0xa0]
    0x2161d5a: mov    rdi,QWORD PTR [rsp+0x28]
    0x2161d5f: call   1f79cc0 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::SetDeltaDesyncCallback(fastdelegate::FastDelegate1<FAutoVariableBase*, void>)@plt>
    0x2161d64: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2161d69: mov    rbp,QWORD PTR [rax]
    0x2161d6c: lea    rdx,[rip+0xccaff5]        # 2e2cd68 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x908>
    0x2161d73: lea    r8,[rip+0xccab80]        # 2e2c8fa <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x49a>
    0x2161d7a: mov    esi,0x52137a3f
    0x2161d7f: xor    ecx,ecx
    0x2161d81: mov    rdi,rax
    0x2161d84: call   QWORD PTR [rbp+0x40]
    0x2161d87: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2161d8c: mov    rbp,rax
    0x2161d8f: mov    rax,QWORD PTR [rbp+0x0]
    0x2161d93: mov    r14,QWORD PTR [rax+0x28]
    0x2161d97: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2161d9c: mov    rcx,QWORD PTR [rax]
    0x2161d9f: mov    esi,0x10b39140
    0x2161da4: mov    rdi,rax
    0x2161da7: call   QWORD PTR [rcx+0x20]
    0x2161daa: movzx  edx,al
    0x2161dad: mov    esi,0x52137a3f
    0x2161db2: mov    rdi,rbp
    0x2161db5: call   r14
    0x2161db8: add    rsp,0xb8
    0x2161dbf: pop    rbx
    0x2161dc0: pop    r12
    0x2161dc2: pop    r13
    0x2161dc4: pop    r14
    0x2161dc6: pop    r15
    0x2161dc8: pop    rbp
    0x2161dc9: ret
    0x2161dca: mov    rbp,rax
    0x2161dcd: lea    rdi,[rsp+0x8]
    0x2161dd2: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161dd7: jmp    2161f9a
    0x2161ddc: mov    rbp,rax
    0x2161ddf: jmp    2161f9a
    0x2161de4: mov    rbp,rax
    0x2161de7: lea    rdi,[rsp+0x8]
    0x2161dec: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161df1: jmp    2161fa2
    0x2161df6: mov    rbp,rax
    0x2161df9: jmp    2161fa2
    0x2161dfe: mov    rbp,rax
    0x2161e01: jmp    2161faa
    0x2161e06: mov    rbp,rax
    0x2161e09: jmp    2161fb4
    0x2161e0e: mov    rbp,rax
    0x2161e11: lea    rdi,[rsp+0x8]
    0x2161e16: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161e1b: jmp    2161fbe
    0x2161e20: mov    rbp,rax
    0x2161e23: jmp    2161fbe
    0x2161e28: mov    rbp,rax
    0x2161e2b: lea    rdi,[rsp+0x8]
    0x2161e30: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161e35: jmp    2161fc8
    0x2161e3a: mov    rbp,rax
    0x2161e3d: jmp    2161fc8
    0x2161e42: mov    rbp,rax
    0x2161e45: lea    rdi,[rsp+0x8]
    0x2161e4a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161e4f: jmp    2161fd2
    0x2161e54: mov    rbp,rax
    0x2161e57: jmp    2161fd2
    0x2161e5c: mov    rbp,rax
    0x2161e5f: lea    rdi,[rsp+0x8]
    0x2161e64: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161e69: jmp    2161fdc
    0x2161e6e: mov    rbp,rax
    0x2161e71: jmp    2161fdc
    0x2161e76: mov    rbp,rax
    0x2161e79: lea    rdi,[rsp+0x8]
    0x2161e7e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161e83: jmp    2161fe6
    0x2161e88: mov    rbp,rax
    0x2161e8b: jmp    2161fe6
    0x2161e90: mov    rbp,rax
    0x2161e93: lea    rdi,[rsp+0x8]
    0x2161e98: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161e9d: jmp    2161ff0
    0x2161ea2: mov    rbp,rax
    0x2161ea5: jmp    2161ff0
    0x2161eaa: mov    rbp,rax
    0x2161ead: lea    rdi,[rsp+0x8]
    0x2161eb2: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161eb7: jmp    2161ffa
    0x2161ebc: mov    rbp,rax
    0x2161ebf: jmp    2161ffa
    0x2161ec4: mov    rbp,rax
    0x2161ec7: lea    rdi,[rsp+0x8]
    0x2161ecc: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161ed1: jmp    2162004
    0x2161ed6: mov    rbp,rax
    0x2161ed9: jmp    2162004
    0x2161ede: mov    rbp,rax
    0x2161ee1: lea    rdi,[rsp+0x8]
    0x2161ee6: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161eeb: jmp    216200e
    0x2161ef0: mov    rbp,rax
    0x2161ef3: jmp    216200e
    0x2161ef8: mov    rbp,rax
    0x2161efb: lea    rdi,[rsp+0x8]
    0x2161f00: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161f05: jmp    216201b
    0x2161f0a: mov    rbp,rax
    0x2161f0d: jmp    216201b
    0x2161f12: mov    rbp,rax
    0x2161f15: lea    rdi,[rsp+0x8]
    0x2161f1a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161f1f: jmp    2162028
    0x2161f24: mov    rbp,rax
    0x2161f27: jmp    2162028
    0x2161f2c: mov    rbp,rax
    0x2161f2f: lea    rdi,[rsp+0x8]
    0x2161f34: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161f39: jmp    2162032
    0x2161f3e: mov    rbp,rax
    0x2161f41: jmp    2162032
    0x2161f46: mov    rbp,rax
    0x2161f49: lea    rdi,[rsp+0x8]
    0x2161f4e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161f53: jmp    216203f
    0x2161f58: mov    rbp,rax
    0x2161f5b: jmp    216203f
    0x2161f60: mov    rbp,rax
    0x2161f63: lea    rdi,[rsp+0x8]
    0x2161f68: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161f6d: jmp    216204c
    0x2161f72: mov    rbp,rax
    0x2161f75: jmp    216204c
    0x2161f7a: mov    rbp,rax
    0x2161f7d: lea    rdi,[rsp+0x8]
    0x2161f82: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2161f87: mov    rdi,rbp
    0x2161f8a: call   1f76d40 <_Unwind_Resume@plt>
    0x2161f8f: mov    rbp,rax
    0x2161f92: mov    rdi,r12
    0x2161f95: call   1e3a280 <FAutoVariable<unsigned int, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x2161f9a: mov    rdi,r13
    0x2161f9d: call   1e3a280 <FAutoVariable<unsigned int, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x2161fa2: mov    rdi,r15
    0x2161fa5: call   1e9e480 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2161faa: mov    rdi,QWORD PTR [rsp+0x30]
    0x2161faf: call   1e45000 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2161fb4: mov    rdi,QWORD PTR [rsp+0x38]
    0x2161fb9: call   1e200a0 <FAutoVariable<bool, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x2161fbe: mov    rdi,QWORD PTR [rsp+0x40]
    0x2161fc3: call   1e200a0 <FAutoVariable<bool, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x2161fc8: mov    rdi,QWORD PTR [rsp+0x48]
    0x2161fcd: call   1e200a0 <FAutoVariable<bool, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x2161fd2: mov    rdi,QWORD PTR [rsp+0x50]
    0x2161fd7: call   1e0e0c0 <FAutoVariable<int, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x2161fdc: mov    rdi,QWORD PTR [rsp+0x58]
    0x2161fe1: call   1e0e0c0 <FAutoVariable<int, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x2161fe6: mov    rdi,QWORD PTR [rsp+0x60]
    0x2161feb: call   1e0e0c0 <FAutoVariable<int, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x2161ff0: mov    rdi,QWORD PTR [rsp+0x68]
    0x2161ff5: call   1e200a0 <FAutoVariable<bool, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x2161ffa: mov    rdi,QWORD PTR [rsp+0x70]
    0x2161fff: call   1eb2ee0 <FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x2162004: mov    rdi,QWORD PTR [rsp+0x78]
    0x2162009: call   1e0e0c0 <FAutoVariable<int, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x216200e: mov    rdi,QWORD PTR [rsp+0x80]
    0x2162016: call   1e85050 <FAutoVariable<GameCore::PlotCoord, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x216201b: mov    rdi,QWORD PTR [rsp+0x88]
    0x2162023: call   1eb2ee0 <FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x2162028: mov    rdi,QWORD PTR [rsp+0x28]
    0x216202d: call   1ec6d40 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x2162032: mov    rdi,QWORD PTR [rsp+0x90]
    0x216203a: call   1e3a280 <FAutoVariable<unsigned int, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x216203f: mov    rdi,QWORD PTR [rsp+0x98]
    0x2162047: call   1f7d400 <FAutoVariable<GameCore::AI::Operation::OperationDef, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x216204c: mov    rdi,rbx
    0x216204f: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2162054: mov    rdi,rbp
    0x2162057: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21618e0";
}
// XP2 pending 0x2162060
GameCore::AI::Operation::Operation::~Operation() {
    /* XP2 assembly
    0x2162060: push   r14
    0x2162062: push   rbx
    0x2162063: push   rax
    0x2162064: mov    rbx,rdi
    0x2162067: call   1e22b60 <GameCore::AI::Operation::Operation::Uninitialize()@plt>
    0x216206c: lea    rdi,[rbx+0x2f0]
    0x2162073: call   1e3a280 <FAutoVariable<unsigned int, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x2162078: lea    rdi,[rbx+0x2d8]
    0x216207f: call   1e3a280 <FAutoVariable<unsigned int, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x2162084: lea    rdi,[rbx+0x2c0]
    0x216208b: call   1e9e480 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2162090: lea    rdi,[rbx+0x2a8]
    0x2162097: call   1e45000 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x216209c: lea    rdi,[rbx+0x290]
    0x21620a3: call   1e200a0 <FAutoVariable<bool, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x21620a8: lea    rdi,[rbx+0x278]
    0x21620af: call   1e200a0 <FAutoVariable<bool, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x21620b4: lea    rdi,[rbx+0x260]
    0x21620bb: call   1e200a0 <FAutoVariable<bool, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x21620c0: lea    rdi,[rbx+0x248]
    0x21620c7: call   1e0e0c0 <FAutoVariable<int, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x21620cc: lea    rdi,[rbx+0x230]
    0x21620d3: call   1e0e0c0 <FAutoVariable<int, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x21620d8: lea    rdi,[rbx+0x218]
    0x21620df: call   1e0e0c0 <FAutoVariable<int, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x21620e4: lea    rdi,[rbx+0x200]
    0x21620eb: call   1e200a0 <FAutoVariable<bool, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x21620f0: lea    rdi,[rbx+0x1d0]
    0x21620f7: call   1eb2ee0 <FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x21620fc: lea    rdi,[rbx+0x1b8]
    0x2162103: call   1e0e0c0 <FAutoVariable<int, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x2162108: lea    rdi,[rbx+0x1a0]
    0x216210f: call   1e85050 <FAutoVariable<GameCore::PlotCoord, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x2162114: lea    rdi,[rbx+0x170]
    0x216211b: call   1eb2ee0 <FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x2162120: lea    rdi,[rbx+0x148]
    0x2162127: call   1ec6d40 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x216212c: lea    rdi,[rbx+0x130]
    0x2162133: call   1e3a280 <FAutoVariable<unsigned int, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x2162138: lea    rdi,[rbx+0xa0]
    0x216213f: call   1f7d400 <FAutoVariable<GameCore::AI::Operation::OperationDef, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x2162144: mov    rdi,rbx
    0x2162147: add    rsp,0x8
    0x216214b: pop    rbx
    0x216214c: pop    r14
    0x216214e: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2162153: mov    r14,rax
    0x2162156: lea    rdi,[rbx+0x2f0]
    0x216215d: call   1e3a280 <FAutoVariable<unsigned int, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x2162162: lea    rdi,[rbx+0x2d8]
    0x2162169: call   1e3a280 <FAutoVariable<unsigned int, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x216216e: lea    rdi,[rbx+0x2c0]
    0x2162175: call   1e9e480 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x216217a: lea    rdi,[rbx+0x2a8]
    0x2162181: call   1e45000 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2162186: lea    rdi,[rbx+0x290]
    0x216218d: call   1e200a0 <FAutoVariable<bool, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x2162192: lea    rdi,[rbx+0x278]
    0x2162199: call   1e200a0 <FAutoVariable<bool, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x216219e: lea    rdi,[rbx+0x260]
    0x21621a5: call   1e200a0 <FAutoVariable<bool, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x21621aa: lea    rdi,[rbx+0x248]
    0x21621b1: call   1e0e0c0 <FAutoVariable<int, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x21621b6: lea    rdi,[rbx+0x230]
    0x21621bd: call   1e0e0c0 <FAutoVariable<int, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x21621c2: lea    rdi,[rbx+0x218]
    0x21621c9: call   1e0e0c0 <FAutoVariable<int, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x21621ce: lea    rdi,[rbx+0x200]
    0x21621d5: call   1e200a0 <FAutoVariable<bool, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x21621da: lea    rdi,[rbx+0x1d0]
    0x21621e1: call   1eb2ee0 <FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x21621e6: lea    rdi,[rbx+0x1b8]
    0x21621ed: call   1e0e0c0 <FAutoVariable<int, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x21621f2: lea    rdi,[rbx+0x1a0]
    0x21621f9: call   1e85050 <FAutoVariable<GameCore::PlotCoord, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x21621fe: lea    rdi,[rbx+0x170]
    0x2162205: call   1eb2ee0 <FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x216220a: lea    rdi,[rbx+0x148]
    0x2162211: call   1ec6d40 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x2162216: lea    rdi,[rbx+0x130]
    0x216221d: call   1e3a280 <FAutoVariable<unsigned int, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x2162222: lea    rdi,[rbx+0xa0]
    0x2162229: call   1f7d400 <FAutoVariable<GameCore::AI::Operation::OperationDef, GameCore::AI::Operation::Operation>::~FAutoVariable()@plt>
    0x216222e: mov    rdi,rbx
    0x2162231: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2162236: mov    rdi,r14
    0x2162239: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2162060";
}
// XP2 pending 0x2167480
void GameCore::AI::Operation::Operation::SetControlId(GameCore::IDType id) {
    /* XP2 assembly
    0x2167480: push   rbx
    0x2167481: sub    rsp,0x10
    0x2167485: mov    rbx,rdi
    0x2167488: mov    DWORD PTR [rsp+0xc],esi
    0x216748c: lea    rdi,[rbx+0x130]
    0x2167493: lea    rsi,[rsp+0xc]
    0x2167498: call   1ef5ad0 <void CopyAssignment<unsigned int, FAutoVariable<unsigned int, GameCore::AI::Operation::Operation> >(FAutoVariable<unsigned int, GameCore::AI::Operation::Operation>&, unsigned int const&)@plt>
    0x216749d: mov    rdi,rbx
    0x21674a0: call   1e326a0 <GameCore::AI::Operation::Operation::InitArchive()@plt>
    0x21674a5: add    rsp,0x10
    0x21674a9: pop    rbx
    0x21674aa: ret
    */
    throw "TODO: reconstruct 0x2167480";
}
// XP2 pending 0x214eef0
GameCore::IDType GameCore::AI::Operation::Operation::GetControlId() const {
    /* XP2 assembly
    0x214eef0: mov    eax,DWORD PTR [rdi+0x140]
    0x214eef6: ret
    */
    throw "TODO: reconstruct 0x214eef0";
}
// XP2 pending 0x2162370
bool GameCore::AI::Operation::Operation::Initialize(GameCore::Player::Instance * player, GameCore::IDType id, const GameCore::AI::Operation::OperationDef & def, GameCore::PlayerTypes enemy, const GameCore::PlotCoord & target, const GameCore::PlotCoord & rally) {
    /* XP2 assembly
    0x2162370: push   rbp
    0x2162371: push   r15
    0x2162373: push   r14
    0x2162375: push   r13
    0x2162377: push   r12
    0x2162379: push   rbx
    0x216237a: sub    rsp,0x18
    0x216237e: mov    r12,r9
    0x2162381: mov    r15d,r8d
    0x2162384: mov    r14,rcx
    0x2162387: mov    ebp,edx
    0x2162389: mov    rbx,rsi
    0x216238c: mov    r13,rdi
    0x216238f: mov    rdi,rbx
    0x2162392: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2162397: test   al,al
    0x2162399: je     21623a2
    0x216239b: xor    ebp,ebp
    0x216239d: jmp    21625e2
    0x21623a2: mov    QWORD PTR [r13+0x98],rbx
    0x21623a9: mov    DWORD PTR [rsp],0x0
    0x21623b0: lea    rdi,[r13+0x1b8]
    0x21623b7: mov    rsi,rsp
    0x21623ba: call   1ebb910 <FAutoVariable<int, GameCore::AI::Operation::Operation>::operator=(int&&)@plt>
    0x21623bf: mov    rdi,r13
    0x21623c2: mov    esi,ebp
    0x21623c4: call   1e6be40 <GameCore::AI::Operation::Operation::SetControlId(unsigned int)@plt>
    0x21623c9: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21623ce: mov    QWORD PTR [rsp+0x8],rax
    0x21623d3: lea    rdi,[r13+0x148]
    0x21623da: call   1e647f0 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::edit()@plt>
    0x21623df: mov    rdi,rax
    0x21623e2: call   1e6bb00 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x21623e7: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21623ec: mov    rcx,QWORD PTR [rax]
    0x21623ef: mov    esi,0x52137a3f
    0x21623f4: mov    rdi,rax
    0x21623f7: call   QWORD PTR [rcx+0x48]
    0x21623fa: mov    QWORD PTR [rsp+0x10],rax
    0x21623ff: lea    rdi,[r13+0xa0]
    0x2162406: mov    rsi,r14
    0x2162409: call   1f56ed0 <void CopyAssignment<GameCore::AI::Operation::OperationDef, FAutoVariable<GameCore::AI::Operation::OperationDef, GameCore::AI::Operation::Operation> >(FAutoVariable<GameCore::AI::Operation::OperationDef, GameCore::AI::Operation::Operation>&, GameCore::AI::Operation::OperationDef const&)@plt>
    0x216240e: lea    rbp,[r13+0x170]
    0x2162415: mov    rdi,rbp
    0x2162418: call   1f5fcb0 <FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::edit()@plt>
    0x216241d: mov    DWORD PTR [rax],r15d
    0x2162420: mov    ebx,DWORD PTR [r14+0x28]
    0x2162424: mov    rdi,rbp
    0x2162427: call   1f5fcb0 <FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::edit()@plt>
    0x216242c: mov    DWORD PTR [rax+0x4],ebx
    0x216242f: mov    rdi,r12
    0x2162432: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2162437: test   al,al
    0x2162439: je     2162491
    0x216243b: mov    eax,DWORD PTR [r13+0x184]
    0x2162442: mov    rcx,QWORD PTR [rip+0x19b1ccf]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x2162449: cmp    eax,DWORD PTR [rcx]
    0x216244b: je     2162458
    0x216244d: mov    rcx,QWORD PTR [rip+0x19a8914]        # 3b0ad68 <GameCore::AI::TARGET_ENEMY_PASSIVE_DISTRICT-0xf5b38>
    0x2162454: cmp    eax,DWORD PTR [rcx]
    0x2162456: jne    2162491
    0x2162458: mov    rdi,QWORD PTR [rsp+0x8]
    0x216245d: mov    rax,QWORD PTR [rdi]
    0x2162460: mov    rsi,r12
    0x2162463: call   QWORD PTR [rax+0x78]
    0x2162466: mov    rcx,QWORD PTR [rax]
    0x2162469: mov    rdi,rax
    0x216246c: call   QWORD PTR [rcx+0x38]
    0x216246f: mov    rbx,rsp
    0x2162472: mov    rdi,rbx
    0x2162475: mov    rsi,rax
    0x2162478: call   1e09c10 <GameCore::Map::Plot::CityAttributes::GetDistrict() const@plt>
    0x216247d: mov    rdi,rbp
    0x2162480: call   1f5fcb0 <FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::edit()@plt>
    0x2162485: lea    rdi,[rax+0x18]
    0x2162489: mov    rsi,rbx
    0x216248c: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x2162491: mov    rdi,rbp
    0x2162494: call   1f5fcb0 <FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::edit()@plt>
    0x2162499: mov    rcx,QWORD PTR [r12]
    0x216249d: mov    QWORD PTR [rax+0x8],rcx
    0x21624a1: mov    rdi,r13
    0x21624a4: call   1f4ca70 <GameCore::AI::Operation::Operation::InitializeTeamDefs()@plt>
    0x21624a9: mov    rdi,r13
    0x21624ac: mov    rsi,r12
    0x21624af: mov    rdx,QWORD PTR [rsp+0x50]
    0x21624b4: call   1efebb0 <GameCore::AI::Operation::Operation::SetTargetAndRallyPoints(GameCore::PlotCoord const&, GameCore::PlotCoord const&)@plt>
    0x21624b9: lea    rbp,[r14+0x38]
    0x21624bd: mov    rdi,rbp
    0x21624c0: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x21624c5: test   rax,rax
    0x21624c8: je     216255f
    0x21624ce: mov    rdi,QWORD PTR [r13+0x98]
    0x21624d5: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x21624da: mov    rbx,rax
    0x21624dd: lea    rsi,[rip+0xe34196]        # 2f9667a <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::MakeTradeRoute::ClassParameters>+0xda>
    0x21624e4: mov    r15,rsp
    0x21624e7: mov    rdi,r15
    0x21624ea: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21624ef: mov    rdi,rbx
    0x21624f2: mov    rsi,rbp
    0x21624f5: mov    rdx,r15
    0x21624f8: call   1e0c530 <GameCore::AI::BehaviorTree::Manager::CreateOneUseBehaviorTree(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21624fd: mov    rbp,rax
    0x2162500: mov    rdi,rsp
    0x2162503: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2162508: test   rbp,rbp
    0x216250b: je     216255f
    0x216250d: mov    rsi,QWORD PTR [r13+0x98]
    0x2162514: mov    edx,DWORD PTR [r14+0x40]
    0x2162518: mov    rdi,rbp
    0x216251b: call   1ecda90 <GameCore::AI::BehaviorTree::BehaviorTree::AddToAiControl(GameCore::Player::Instance&, GameCore::AI::Control::ControlPriority)@plt>
    0x2162520: mov    rdi,rbp
    0x2162523: mov    rsi,r13
    0x2162526: call   1f84dd0 <GameCore::AI::BehaviorTree::BehaviorTree::AssignOperation(GameCore::AI::Operation::Operation*)@plt>
    0x216252b: mov    rdi,rbp
    0x216252e: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x2162533: mov    DWORD PTR [rsp],eax
    0x2162536: lea    rdi,[r13+0x2d8]
    0x216253d: mov    rsi,rsp
    0x2162540: call   1e82b70 <FAutoVariable<unsigned int, GameCore::AI::Operation::Operation>::operator=(unsigned int&&)@plt>
    0x2162545: mov    rdi,rbp
    0x2162548: call   1e6dd90 <GameCore::AI::BehaviorTree::BehaviorTree::GetTreeId() const@plt>
    0x216254d: mov    DWORD PTR [rsp],eax
    0x2162550: lea    rdi,[r13+0x2f0]
    0x2162557: mov    rsi,rsp
    0x216255a: call   1e82b70 <FAutoVariable<unsigned int, GameCore::AI::Operation::Operation>::operator=(unsigned int&&)@plt>
    0x216255f: mov    rdi,r13
    0x2162562: call   1e30340 <GameCore::AI::Operation::Operation::UpdateEnemyInfo()@plt>
    0x2162567: mov    esi,0x1
    0x216256c: mov    edx,0x1
    0x2162571: mov    rdi,r13
    0x2162574: call   1ed2380 <GameCore::AI::Operation::Operation::UpdateUnits(bool, bool)@plt>
    0x2162579: mov    bpl,0x1
    0x216257c: mov    rax,QWORD PTR [rsp+0x10]
    0x2162581: test   rax,rax
    0x2162584: je     21625e2
    0x2162586: mov    rbx,r14
    0x2162589: mov    r14,rax
    0x216258c: mov    rax,QWORD PTR [r14]
    0x216258f: mov    rax,QWORD PTR [rax+0x10]
    0x2162593: mov    QWORD PTR [rsp+0x8],rax
    0x2162598: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x216259d: mov    rdi,rax
    0x21625a0: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x21625a5: mov    r15d,eax
    0x21625a8: mov    rdi,QWORD PTR [r13+0x98]
    0x21625af: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21625b4: mov    r12d,eax
    0x21625b7: mov    rdi,rbx
    0x21625ba: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21625bf: mov    rbx,rax
    0x21625c2: lea    rsi,[rip+0xcca37e]        # 2e2c947 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x4e7>
    0x21625c9: lea    r9,[rip+0xe0da83]        # 2f70053 <typeinfo name for GameCore::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)::$_6+0x2a3>
    0x21625d0: xor    eax,eax
    0x21625d2: mov    rdi,r14
    0x21625d5: mov    edx,r15d
    0x21625d8: mov    ecx,r12d
    0x21625db: mov    r8,rbx
    0x21625de: call   QWORD PTR [rsp+0x8]
    0x21625e2: mov    eax,ebp
    0x21625e4: add    rsp,0x18
    0x21625e8: pop    rbx
    0x21625e9: pop    r12
    0x21625eb: pop    r13
    0x21625ed: pop    r14
    0x21625ef: pop    r15
    0x21625f1: pop    rbp
    0x21625f2: ret
    0x21625f3: mov    rbx,rax
    0x21625f6: mov    rdi,rsp
    0x21625f9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21625fe: mov    rdi,rbx
    0x2162601: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2162370";
}
// XP2 pending 0x2162610
void GameCore::AI::Operation::Operation::SetTargetAndRallyPoints(const GameCore::PlotCoord & target, const GameCore::PlotCoord & rally) {
    /* XP2 assembly
    0x2162610: push   r15
    0x2162612: push   r14
    0x2162614: push   r12
    0x2162616: push   rbx
    0x2162617: push   rax
    0x2162618: mov    r15,rdx
    0x216261b: mov    rbx,rsi
    0x216261e: mov    r14,rdi
    0x2162621: lea    rdi,[r14+0x170]
    0x2162628: call   1f5fcb0 <FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::edit()@plt>
    0x216262d: mov    rcx,QWORD PTR [rbx]
    0x2162630: mov    QWORD PTR [rax+0x8],rcx
    0x2162634: lea    rdi,[r14+0x1a0]
    0x216263b: mov    rsi,r15
    0x216263e: call   1ebaac0 <void CopyAssignment<GameCore::PlotCoord, FAutoVariable<GameCore::PlotCoord, GameCore::AI::Operation::Operation> >(FAutoVariable<GameCore::PlotCoord, GameCore::AI::Operation::Operation>&, GameCore::PlotCoord const&)@plt>
    0x2162643: lea    rdi,[r14+0x148]
    0x216264a: call   1e647f0 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::edit()@plt>
    0x216264f: mov    r15,rax
    0x2162652: mov    rdi,r15
    0x2162655: call   1e49480 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x216265a: mov    rbx,rax
    0x216265d: mov    rdi,r15
    0x2162660: call   1e952e0 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2162665: mov    r15,rax
    0x2162668: cmp    rbx,r15
    0x216266b: je     21626a2
    0x216266d: lea    r12,[r14+0x1b0]
    0x2162674: add    r14,0x188
    0x216267b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2162680: mov    rdi,rbx
    0x2162683: mov    rsi,r12
    0x2162686: call   1f3dfa0 <GameCore::AI::Operation::OperationTeam::SetRallyPoint(GameCore::PlotCoord const&)@plt>
    0x216268b: mov    rdi,rbx
    0x216268e: mov    rsi,r14
    0x2162691: call   1ef6290 <GameCore::AI::Operation::OperationTeam::SetTargetPoint(GameCore::PlotCoord const&)@plt>
    0x2162696: add    rbx,0x118
    0x216269d: cmp    r15,rbx
    0x21626a0: jne    2162680
    0x21626a2: add    rsp,0x8
    0x21626a6: pop    rbx
    0x21626a7: pop    r12
    0x21626a9: pop    r14
    0x21626ab: pop    r15
    0x21626ad: ret
    */
    throw "TODO: reconstruct 0x2162610";
}
// XP2 pending 0x214f3a0
void GameCore::AI::Operation::Operation::SetEnemyPlayer(GameCore::PlayerTypes player) {
    /* XP2 assembly
    0x214f3a0: push   rbx
    0x214f3a1: mov    ebx,esi
    0x214f3a3: add    rdi,0x170
    0x214f3aa: call   1f5fcb0 <FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::edit()@plt>
    0x214f3af: mov    DWORD PTR [rax],ebx
    0x214f3b1: pop    rbx
    0x214f3b2: ret
    */
    throw "TODO: reconstruct 0x214f3a0";
}
// XP2 pending 0x2162240
void GameCore::AI::Operation::Operation::Uninitialize() {
    /* XP2 assembly
    0x2162240: push   rbp
    0x2162241: push   r15
    0x2162243: push   r14
    0x2162245: push   r12
    0x2162247: push   rbx
    0x2162248: mov    rbx,rdi
    0x216224b: lea    rdi,[rbx+0x148]
    0x2162252: call   1e647f0 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::edit()@plt>
    0x2162257: mov    rdi,rax
    0x216225a: call   1e6bb00 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x216225f: lea    rdi,[rbx+0x2a8]
    0x2162266: call   1fa4120 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x216226b: lea    rdi,[rbx+0x2c0]
    0x2162272: call   1e4ad90 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2162277: lea    r14,[rbx+0x2f0]
    0x216227e: lea    rsi,[rip+0xcca02b]        # 2e2c2b0 <GameCore::INVALID_ID>
    0x2162285: mov    rdi,r14
    0x2162288: call   1f5e4e0 <FAutoVariable<unsigned int, GameCore::AI::Operation::Operation>::operator!=(unsigned int const&) const@plt>
    0x216228d: test   al,al
    0x216228f: je     21622f8
    0x2162291: mov    rdi,QWORD PTR [rbx+0x98]
    0x2162298: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x216229d: mov    esi,DWORD PTR [rbx+0x300]
    0x21622a3: mov    rdi,rax
    0x21622a6: call   1faf0f0 <GameCore::AI::BehaviorTree::Manager::RemoveTree(unsigned int)@plt>
    0x21622ab: lea    r15,[rip+0xcc9ffe]        # 2e2c2b0 <GameCore::INVALID_ID>
    0x21622b2: mov    rdi,r14
    0x21622b5: mov    rsi,r15
    0x21622b8: call   1ef5ad0 <void CopyAssignment<unsigned int, FAutoVariable<unsigned int, GameCore::AI::Operation::Operation> >(FAutoVariable<unsigned int, GameCore::AI::Operation::Operation>&, unsigned int const&)@plt>
    0x21622bd: lea    rdi,[rbx+0x2d8]
    0x21622c4: mov    rsi,r15
    0x21622c7: call   1ef5ad0 <void CopyAssignment<unsigned int, FAutoVariable<unsigned int, GameCore::AI::Operation::Operation> >(FAutoVariable<unsigned int, GameCore::AI::Operation::Operation>&, unsigned int const&)@plt>
    0x21622cc: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21622d1: mov    rcx,QWORD PTR [rax]
    0x21622d4: mov    esi,0x52137a3f
    0x21622d9: mov    rdi,rax
    0x21622dc: call   QWORD PTR [rcx+0x48]
    0x21622df: mov    r14,rax
    0x21622e2: test   r14,r14
    0x21622e5: je     21622f8
    0x21622e7: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21622ec: mov    rdi,rax
    0x21622ef: call   1f4ba10 <GameCore::Game::Instance::IsUninitializing() const@plt>
    0x21622f4: test   al,al
    0x21622f6: je     2162301
    0x21622f8: pop    rbx
    0x21622f9: pop    r12
    0x21622fb: pop    r14
    0x21622fd: pop    r15
    0x21622ff: pop    rbp
    0x2162300: ret
    0x2162301: mov    rax,QWORD PTR [r14]
    0x2162304: mov    r12,QWORD PTR [rax+0x10]
    0x2162308: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x216230d: mov    rdi,rax
    0x2162310: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2162315: mov    r15d,eax
    0x2162318: mov    rdi,QWORD PTR [rbx+0x98]
    0x216231f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2162324: mov    ebp,eax
    0x2162326: add    rbx,0xb0
    0x216232d: mov    rdi,rbx
    0x2162330: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2162335: mov    rbx,rax
    0x2162338: lea    rsi,[rip+0xcca608]        # 2e2c947 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x4e7>
    0x216233f: lea    r9,[rip+0xcca610]        # 2e2c956 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x4f6>
    0x2162346: xor    eax,eax
    0x2162348: mov    rdi,r14
    0x216234b: mov    edx,r15d
    0x216234e: mov    ecx,ebp
    0x2162350: mov    r8,rbx
    0x2162353: mov    r11,r12
    0x2162356: pop    rbx
    0x2162357: pop    r12
    0x2162359: pop    r14
    0x216235b: pop    r15
    0x216235d: pop    rbp
    0x216235e: jmp    r11
    */
    throw "TODO: reconstruct 0x2162240";
}
// XP2 pending 0x2162f10
bool GameCore::AI::Operation::Operation::IsActive() const {
    /* XP2 assembly
    0x2162f10: push   rbx
    0x2162f11: mov    rbx,rdi
    0x2162f14: lea    rdi,[rbx+0x2d8]
    0x2162f1b: lea    rsi,[rip+0xcc938e]        # 2e2c2b0 <GameCore::INVALID_ID>
    0x2162f22: call   1f5e4e0 <FAutoVariable<unsigned int, GameCore::AI::Operation::Operation>::operator!=(unsigned int const&) const@plt>
    0x2162f27: test   al,al
    0x2162f29: je     2162f4d
    0x2162f2b: mov    rdi,QWORD PTR [rbx+0x98]
    0x2162f32: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x2162f37: mov    esi,DWORD PTR [rbx+0x2e8]
    0x2162f3d: mov    rdi,rax
    0x2162f40: call   1e870d0 <GameCore::AI::Control::Manager::Find(unsigned int)@plt>
    0x2162f45: test   rax,rax
    0x2162f48: setne  al
    0x2162f4b: jmp    2162f4f
    0x2162f4d: xor    eax,eax
    0x2162f4f: pop    rbx
    0x2162f50: ret
    */
    throw "TODO: reconstruct 0x2162f10";
}
// XP2 pending 0x2162f60
bool GameCore::AI::Operation::Operation::MeetsMinimumRequirements() const {
    /* XP2 assembly
    0x2162f60: push   rbp
    0x2162f61: push   r14
    0x2162f63: push   rbx
    0x2162f64: mov    rbp,rdi
    0x2162f67: add    rbp,0x158
    0x2162f6e: mov    rdi,rbp
    0x2162f71: call   1f74ed0 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2162f76: mov    rbx,rax
    0x2162f79: mov    rdi,rbp
    0x2162f7c: call   1f78920 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2162f81: mov    r14,rax
    0x2162f84: mov    bpl,0x1
    0x2162f87: cmp    rbx,r14
    0x2162f8a: je     2162fa7
    0x2162f8c: nop    DWORD PTR [rax+0x0]
    0x2162f90: mov    rdi,rbx
    0x2162f93: call   1f8c3f0 <GameCore::AI::Operation::OperationTeam::MeetsMinimumRequirements() const@plt>
    0x2162f98: and    bpl,al
    0x2162f9b: add    rbx,0x118
    0x2162fa2: cmp    r14,rbx
    0x2162fa5: jne    2162f90
    0x2162fa7: mov    eax,ebp
    0x2162fa9: pop    rbx
    0x2162faa: pop    r14
    0x2162fac: pop    rbp
    0x2162fad: ret
    */
    throw "TODO: reconstruct 0x2162f60";
}
// XP2 pending 0x214f3c0
void GameCore::AI::Operation::Operation::ForceReadiness() {
    /* XP2 assembly
    0x214f3c0: push   rax
    0x214f3c1: mov    BYTE PTR [rsp+0x7],0x1
    0x214f3c6: add    rdi,0x260
    0x214f3cd: lea    rsi,[rsp+0x7]
    0x214f3d2: call   1f1ff10 <FAutoVariable<bool, GameCore::AI::Operation::Operation>::operator=(bool&&)@plt>
    0x214f3d7: pop    rax
    0x214f3d8: ret
    */
    throw "TODO: reconstruct 0x214f3c0";
}
// XP2 pending 0x2162fb0
bool GameCore::AI::Operation::Operation::IsReady() const {
    /* XP2 assembly
    0x2162fb0: push   rbp
    0x2162fb1: push   r15
    0x2162fb3: push   r14
    0x2162fb5: push   rbx
    0x2162fb6: push   rax
    0x2162fb7: mov    r14,rdi
    0x2162fba: mov    rdi,QWORD PTR [r14+0x98]
    0x2162fc1: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x2162fc6: mov    esi,DWORD PTR [r14+0x300]
    0x2162fcd: mov    rdi,rax
    0x2162fd0: call   1e00090 <GameCore::AI::BehaviorTree::Manager::FindById(unsigned int)@plt>
    0x2162fd5: mov    bpl,0x1
    0x2162fd8: cmp    BYTE PTR [r14+0x270],0x0
    0x2162fe0: je     2162fef
    0x2162fe2: mov    eax,ebp
    0x2162fe4: add    rsp,0x8
    0x2162fe8: pop    rbx
    0x2162fe9: pop    r14
    0x2162feb: pop    r15
    0x2162fed: pop    rbp
    0x2162fee: ret
    0x2162fef: test   rax,rax
    0x2162ff2: je     2163000
    0x2162ff4: mov    rdi,rax
    0x2162ff7: call   1f90280 <GameCore::AI::BehaviorTree::BehaviorTree::CanRecruit() const@plt>
    0x2162ffc: test   al,al
    0x2162ffe: je     2162fe2
    0x2163000: lea    r15,[r14+0x158]
    0x2163007: mov    rdi,r15
    0x216300a: call   1f74ed0 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x216300f: mov    rbx,rax
    0x2163012: mov    rdi,r15
    0x2163015: call   1f78920 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x216301a: mov    r15,rax
    0x216301d: cmp    rbx,r15
    0x2163020: je     2162fe2
    0x2163022: mov    bpl,0x1
    0x2163025: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2163030: mov    rsi,QWORD PTR [r14+0x98]
    0x2163037: movzx  edx,BYTE PTR [r14+0x2a0]
    0x216303f: mov    rdi,rbx
    0x2163042: call   1f3fb00 <GameCore::AI::Operation::OperationTeam::IsReady(GameCore::Player::Instance const*, bool) const@plt>
    0x2163047: and    bpl,al
    0x216304a: add    rbx,0x118
    0x2163051: cmp    r15,rbx
    0x2163054: jne    2163030
    0x2163056: jmp    2162fe2
    */
    throw "TODO: reconstruct 0x2162fb0";
}
// XP2 pending 0x2163060
bool GameCore::AI::Operation::Operation::IsFullStrength() const {
    /* XP2 assembly
    0x2163060: push   rbp
    0x2163061: push   r14
    0x2163063: push   rbx
    0x2163064: mov    r14,rdi
    0x2163067: mov    rdi,QWORD PTR [r14+0x98]
    0x216306e: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x2163073: mov    esi,DWORD PTR [r14+0x300]
    0x216307a: mov    rdi,rax
    0x216307d: call   1e00090 <GameCore::AI::BehaviorTree::Manager::FindById(unsigned int)@plt>
    0x2163082: mov    bpl,0x1
    0x2163085: cmp    BYTE PTR [r14+0x270],0x0
    0x216308d: je     2163096
    0x216308f: mov    eax,ebp
    0x2163091: pop    rbx
    0x2163092: pop    r14
    0x2163094: pop    rbp
    0x2163095: ret
    0x2163096: test   rax,rax
    0x2163099: je     21630a7
    0x216309b: mov    rdi,rax
    0x216309e: call   1f90280 <GameCore::AI::BehaviorTree::BehaviorTree::CanRecruit() const@plt>
    0x21630a3: test   al,al
    0x21630a5: je     216308f
    0x21630a7: add    r14,0x158
    0x21630ae: mov    rdi,r14
    0x21630b1: call   1f74ed0 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21630b6: mov    rbx,rax
    0x21630b9: mov    rdi,r14
    0x21630bc: call   1f78920 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21630c1: mov    r14,rax
    0x21630c4: cmp    rbx,r14
    0x21630c7: je     216308f
    0x21630c9: mov    bpl,0x1
    0x21630cc: nop    DWORD PTR [rax+0x0]
    0x21630d0: xor    edx,edx
    0x21630d2: mov    rdi,rbx
    0x21630d5: call   1f28dd0 <GameCore::AI::Operation::OperationTeam::IsFullStrengfth(GameCore::Player::Instance const*, bool) const@plt>
    0x21630da: and    bpl,al
    0x21630dd: add    rbx,0x118
    0x21630e4: cmp    r14,rbx
    0x21630e7: jne    21630d0
    0x21630e9: jmp    216308f
    */
    throw "TODO: reconstruct 0x2163060";
}
// XP2 pending 0x21630f0
bool GameCore::AI::Operation::Operation::IsFinished() const {
    /* XP2 assembly
    0x21630f0: push   rbp
    0x21630f1: push   r15
    0x21630f3: push   r14
    0x21630f5: push   r12
    0x21630f7: push   rbx
    0x21630f8: mov    r12,rdi
    0x21630fb: mov    rdi,QWORD PTR [r12+0x98]
    0x2163103: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2163108: mov    rdi,rax
    0x216310b: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x2163110: mov    ecx,DWORD PTR [r12+0x184]
    0x2163118: mov    rdx,QWORD PTR [rip+0x19a6f19]        # 3b0a038 <GameCore::AI::TARGET_BARBARIAN_CAMP-0xf6870>
    0x216311f: cmp    ecx,DWORD PTR [rdx]
    0x2163121: jne    2163189
    0x2163123: mov    rdi,rax
    0x2163126: call   1f0de70 <GameCore::AI::CivKnowledge::GetKnownBarbCamps() const@plt>
    0x216312b: mov    rbx,rax
    0x216312e: mov    rdi,rbx
    0x2163131: call   1f9bba0 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2163136: mov    rbp,rax
    0x2163139: mov    rdi,rbx
    0x216313c: call   1f75e40 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2163141: mov    rbx,rax
    0x2163144: mov    r14b,0x1
    0x2163147: cmp    rbp,rbx
    0x216314a: je     2163218
    0x2163150: add    r12,0x188
    0x2163157: nop    WORD PTR [rax+rax*1+0x0]
    0x2163160: mov    rdi,rbp
    0x2163163: call   1fb33f0 <GameCore::AI::BarbarianKnowledge::GetLocation() const@plt>
    0x2163168: mov    rdi,rax
    0x216316b: mov    rsi,r12
    0x216316e: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x2163173: test   al,al
    0x2163175: jne    2163215
    0x216317b: add    rbp,0x10
    0x216317f: cmp    rbx,rbp
    0x2163182: jne    2163160
    0x2163184: jmp    2163218
    0x2163189: mov    rdx,QWORD PTR [rip+0x19b0f88]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x2163190: cmp    ecx,DWORD PTR [rdx]
    0x2163192: je     21631b8
    0x2163194: mov    rdx,QWORD PTR [rip+0x19a7bcd]        # 3b0ad68 <GameCore::AI::TARGET_ENEMY_PASSIVE_DISTRICT-0xf5b38>
    0x216319b: cmp    ecx,DWORD PTR [rdx]
    0x216319d: je     21631b8
    0x216319f: mov    rax,QWORD PTR [rip+0x19a96e2]        # 3b0c888 <GameCore::AI::TARGET_MY_CITY-0xf4010>
    0x21631a6: cmp    ecx,DWORD PTR [rax]
    0x21631a8: je     2163215
    0x21631aa: mov    rax,QWORD PTR [rip+0x19b9e07]        # 3b1cfb8 <GameCore::AI::TARGET_SETTLE_LOCATION-0xe3914>
    0x21631b1: cmp    ecx,DWORD PTR [rax]
    0x21631b3: setne  al
    0x21631b6: jmp    216321b
    0x21631b8: mov    rdi,rax
    0x21631bb: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x21631c0: mov    rbx,rax
    0x21631c3: mov    rdi,rbx
    0x21631c6: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21631cb: mov    rbp,rax
    0x21631ce: mov    rdi,rbx
    0x21631d1: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21631d6: mov    r15,rax
    0x21631d9: mov    r14b,0x1
    0x21631dc: cmp    rbp,r15
    0x21631df: je     2163218
    0x21631e1: add    r12,0x188
    0x21631e8: nop    DWORD PTR [rax+rax*1+0x0]
    0x21631f0: mov    rdi,rbp
    0x21631f3: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x21631f8: mov    rdi,rax
    0x21631fb: mov    rsi,r12
    0x21631fe: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x2163203: test   al,al
    0x2163205: jne    2163215
    0x2163207: add    rbp,0xe0
    0x216320e: cmp    r15,rbp
    0x2163211: jne    21631f0
    0x2163213: jmp    2163218
    0x2163215: xor    r14d,r14d
    0x2163218: mov    eax,r14d
    0x216321b: pop    rbx
    0x216321c: pop    r12
    0x216321e: pop    r14
    0x2163220: pop    r15
    0x2163222: pop    rbp
    0x2163223: ret
    */
    throw "TODO: reconstruct 0x21630f0";
}
// XP2 pending 0x2702eb0
void GameCore::AI::Operation::Operation::SetWarReady(bool ready) {
    /* XP2 assembly
    0x2702eb0: push   rax
    0x2702eb1: mov    BYTE PTR [rsp+0x7],sil
    0x2702eb6: add    rdi,0x278
    0x2702ebd: lea    rsi,[rsp+0x7]
    0x2702ec2: call   1f29360 <void CopyAssignment<bool, FAutoVariable<bool, GameCore::AI::Operation::Operation> >(FAutoVariable<bool, GameCore::AI::Operation::Operation>&, bool const&)@plt>
    0x2702ec7: pop    rax
    0x2702ec8: ret
    */
    throw "TODO: reconstruct 0x2702eb0";
}
// XP2 pending 0x214f330
bool GameCore::AI::Operation::Operation::IsWarReady() const {
    /* XP2 assembly
    0x214f330: mov    al,BYTE PTR [rdi+0x288]
    0x214f336: ret
    */
    throw "TODO: reconstruct 0x214f330";
}
// XP2 pending 0x214ee60
void GameCore::AI::Operation::Operation::SetIsEmergency(bool emergency) {
    /* XP2 assembly
    0x214ee60: push   rax
    0x214ee61: mov    BYTE PTR [rsp+0x7],sil
    0x214ee66: add    rdi,0x290
    0x214ee6d: lea    rsi,[rsp+0x7]
    0x214ee72: call   1f29360 <void CopyAssignment<bool, FAutoVariable<bool, GameCore::AI::Operation::Operation> >(FAutoVariable<bool, GameCore::AI::Operation::Operation>&, bool const&)@plt>
    0x214ee77: pop    rax
    0x214ee78: ret
    */
    throw "TODO: reconstruct 0x214ee60";
}
// XP2 pending 0x2702c30
bool GameCore::AI::Operation::Operation::IsEmergencyOperation() const {
    /* XP2 assembly
    0x2702c30: mov    al,BYTE PTR [rdi+0x2a0]
    0x2702c36: ret
    */
    throw "TODO: reconstruct 0x2702c30";
}
// XP2 pending 0x2162b20
void GameCore::AI::Operation::Operation::UpdateUnits(bool lockTeamUnits, bool clearNewUnits) {
    /* XP2 assembly
    0x2162b20: push   rbp
    0x2162b21: push   r15
    0x2162b23: push   r14
    0x2162b25: push   r13
    0x2162b27: push   r12
    0x2162b29: push   rbx
    0x2162b2a: sub    rsp,0x68
    0x2162b2e: mov    DWORD PTR [rsp+0x2c],edx
    0x2162b32: mov    r12d,esi
    0x2162b35: mov    r13,rdi
    0x2162b38: mov    DWORD PTR [rsp+0x48],0x0
    0x2162b40: lea    rdi,[r13+0x218]
    0x2162b47: lea    rsi,[rsp+0x48]
    0x2162b4c: mov    QWORD PTR [rsp+0x40],rdi
    0x2162b51: call   1ebb910 <FAutoVariable<int, GameCore::AI::Operation::Operation>::operator=(int&&)@plt>
    0x2162b56: mov    rdi,r13
    0x2162b59: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x2162b5e: mov    eax,DWORD PTR [rax+0x28]
    0x2162b61: mov    rcx,QWORD PTR [rip+0x19b3a00]        # 3b16568 <GameCore::AI::TARGET_NAVAL_SUPERIORITY-0xea374>
    0x2162b68: cmp    eax,DWORD PTR [rcx]
    0x2162b6a: jne    2162bd4
    0x2162b6c: mov    rdi,QWORD PTR [r13+0x98]
    0x2162b73: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x2162b78: mov    esi,DWORD PTR [r13+0x300]
    0x2162b7f: mov    rdi,rax
    0x2162b82: call   1e00090 <GameCore::AI::BehaviorTree::Manager::FindById(unsigned int)@plt>
    0x2162b87: mov    rbx,rax
    0x2162b8a: test   rbx,rbx
    0x2162b8d: je     2162bd4
    0x2162b8f: mov    rdi,QWORD PTR [r13+0x98]
    0x2162b96: call   1e09b80 <GameCore::Player::Instance::GetEra() const@plt>
    0x2162b9b: mov    ebp,eax
    0x2162b9d: cmp    ebp,0xffffffff
    0x2162ba0: je     2162bd4
    0x2162ba2: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x2162ba7: mov    rdi,rax
    0x2162baa: mov    esi,ebp
    0x2162bac: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x2162bb1: mov    rdi,rax
    0x2162bb4: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x2162bb9: imul   esi,eax,0x64
    0x2162bbc: lea    rbp,[rsp+0x60]
    0x2162bc1: mov    rdi,rbp
    0x2162bc4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2162bc9: mov    rdi,rbx
    0x2162bcc: mov    rsi,rbp
    0x2162bcf: call   1e4bf90 <GameCore::AI::BehaviorTree::BehaviorTree::SetPresentValue(FixedPointT<8u>)@plt>
    0x2162bd4: lea    rbx,[rsp+0x48]
    0x2162bd9: mov    rdi,rbx
    0x2162bdc: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2162be1: mov    rdi,QWORD PTR [r13+0x98]
    0x2162be8: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x2162bed: mov    esi,DWORD PTR [r13+0x2e8]
    0x2162bf4: mov    rdi,rax
    0x2162bf7: mov    rdx,rbx
    0x2162bfa: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2162bff: lea    rbx,[rsp+0x48]
    0x2162c04: mov    rdi,rbx
    0x2162c07: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2162c0c: mov    r14,rax
    0x2162c0f: mov    rdi,rbx
    0x2162c12: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2162c17: lea    r15,[r13+0x148]
    0x2162c1e: mov    QWORD PTR [rsp+0x18],rax
    0x2162c23: cmp    r14,rax
    0x2162c26: mov    QWORD PTR [rsp+0x38],r15
    0x2162c2b: je     2162d41
    0x2162c31: lea    rbp,[r13+0x158]
    0x2162c38: xor    eax,eax
    0x2162c3a: mov    QWORD PTR [rsp+0x10],rax
    0x2162c3f: mov    DWORD PTR [rsp+0x28],r12d
    0x2162c44: mov    QWORD PTR [rsp+0x30],rbp
    0x2162c49: mov    rdi,rbp
    0x2162c4c: call   1f74ed0 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2162c51: mov    rbx,rax
    0x2162c54: mov    rdi,rbp
    0x2162c57: call   1f78920 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2162c5c: mov    rbp,rax
    0x2162c5f: cmp    rbx,rbp
    0x2162c62: je     2162cd0
    0x2162c64: xor    r12d,r12d
    0x2162c67: nop    WORD PTR [rax+rax*1+0x0]
    0x2162c70: mov    rdi,rbx
    0x2162c73: call   1e68370 <GameCore::AI::Operation::OperationTeam::begin() const@plt>
    0x2162c78: mov    r15,rax
    0x2162c7b: mov    rdi,rbx
    0x2162c7e: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x2162c83: cmp    r15,rax
    0x2162c86: je     2162c9e
    0x2162c88: mov    ecx,DWORD PTR [r14]
    0x2162c8b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2162c90: cmp    DWORD PTR [r15],ecx
    0x2162c93: je     2162c9e
    0x2162c95: add    r15,0x4
    0x2162c99: cmp    rax,r15
    0x2162c9c: jne    2162c90
    0x2162c9e: mov    rdi,rbx
    0x2162ca1: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x2162ca6: cmp    r15,rax
    0x2162ca9: je     2162cae
    0x2162cab: mov    r12b,0x1
    0x2162cae: add    rbx,0x118
    0x2162cb5: cmp    rbx,rbp
    0x2162cb8: jne    2162c70
    0x2162cba: test   r12b,0x1
    0x2162cbe: mov    r12d,DWORD PTR [rsp+0x28]
    0x2162cc3: mov    r15,QWORD PTR [rsp+0x38]
    0x2162cc8: jne    2162d26
    0x2162cca: nop    WORD PTR [rax+rax*1+0x0]
    0x2162cd0: mov    rdi,QWORD PTR [r13+0x98]
    0x2162cd7: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2162cdc: mov    esi,DWORD PTR [r14]
    0x2162cdf: mov    rdi,rax
    0x2162ce2: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2162ce7: mov    rbx,rax
    0x2162cea: mov    rbp,QWORD PTR [rsp+0x30]
    0x2162cef: test   rbx,rbx
    0x2162cf2: je     2162d30
    0x2162cf4: mov    rdi,rbx
    0x2162cf7: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2162cfc: test   al,al
    0x2162cfe: jne    2162d30
    0x2162d00: mov    rdi,r15
    0x2162d03: call   1e647f0 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::edit()@plt>
    0x2162d08: xor    esi,esi
    0x2162d0a: mov    rdi,rax
    0x2162d0d: call   1e2de00 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2162d12: mov    cl,0x1
    0x2162d14: mov    QWORD PTR [rsp+0x10],rcx
    0x2162d19: mov    rdi,rax
    0x2162d1c: mov    rsi,rbx
    0x2162d1f: call   1f65f40 <GameCore::AI::Operation::OperationTeam::AssignToTeam(GameCore::Unit::Instance*)@plt>
    0x2162d24: jmp    2162d30
    0x2162d26: mov    rbp,QWORD PTR [rsp+0x30]
    0x2162d2b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2162d30: add    r14,0x4
    0x2162d34: cmp    r14,QWORD PTR [rsp+0x18]
    0x2162d39: jne    2162c49
    0x2162d3f: jmp    2162d48
    0x2162d41: xor    eax,eax
    0x2162d43: mov    QWORD PTR [rsp+0x10],rax
    0x2162d48: mov    rdi,r15
    0x2162d4b: call   1e647f0 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::edit()@plt>
    0x2162d50: mov    rbx,rax
    0x2162d53: mov    rdi,rbx
    0x2162d56: call   1e49480 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2162d5b: mov    rbp,rax
    0x2162d5e: mov    rdi,rbx
    0x2162d61: call   1e952e0 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2162d66: mov    r15,rax
    0x2162d69: cmp    rbp,r15
    0x2162d6c: je     2162e31
    0x2162d72: test   BYTE PTR [rsp+0x10],0x1
    0x2162d77: sete   al
    0x2162d7a: and    al,BYTE PTR [rsp+0x2c]
    0x2162d7e: movzx  ecx,r12b
    0x2162d82: mov    DWORD PTR [rsp+0x18],ecx
    0x2162d86: movzx  r14d,al
    0x2162d8a: nop    WORD PTR [rax+rax*1+0x0]
    0x2162d90: cmp    DWORD PTR [r13+0x180],0xffffffff
    0x2162d98: je     2162dc0
    0x2162d9a: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2162d9f: mov    esi,DWORD PTR [r13+0x180]
    0x2162da6: mov    rdi,rax
    0x2162da9: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2162dae: mov    r12,rax
    0x2162db1: jmp    2162dc3
    0x2162db3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2162dc0: xor    r12d,r12d
    0x2162dc3: mov    esi,DWORD PTR [r13+0x240]
    0x2162dca: mov    ebx,DWORD PTR [r13+0x2e8]
    0x2162dd1: lea    rdi,[rsp+0x20]
    0x2162dd6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2162ddb: mov    rdi,rbp
    0x2162dde: mov    esi,ebx
    0x2162de0: lea    rdx,[rsp+0x20]
    0x2162de5: mov    rcx,r12
    0x2162de8: mov    r8d,DWORD PTR [rsp+0x18]
    0x2162ded: mov    r9d,r14d
    0x2162df0: call   1f765b0 <GameCore::AI::Operation::OperationTeam::UpdateUnits(unsigned int, FixedPointT<8u>, GameCore::Player::Instance const*, bool, bool)@plt>
    0x2162df5: add    eax,DWORD PTR [r13+0x228]
    0x2162dfc: mov    DWORD PTR [rsp+0xc],eax
    0x2162e00: mov    rdi,QWORD PTR [rsp+0x40]
    0x2162e05: lea    rsi,[rsp+0xc]
    0x2162e0a: call   1ebb910 <FAutoVariable<int, GameCore::AI::Operation::Operation>::operator=(int&&)@plt>
    0x2162e0f: cmp    BYTE PTR [r13+0xe0],0x0
    0x2162e17: je     2162e21
    0x2162e19: mov    rdi,rbp
    0x2162e1c: call   1e88980 <GameCore::AI::Operation::OperationTeam::UpdateMovePoints()@plt>
    0x2162e21: add    rbp,0x118
    0x2162e28: cmp    r15,rbp
    0x2162e2b: jne    2162d90
    0x2162e31: mov    DWORD PTR [rsp+0xc],0x0
    0x2162e39: lea    r14,[r13+0x248]
    0x2162e40: lea    rsi,[rsp+0xc]
    0x2162e45: mov    rdi,r14
    0x2162e48: call   1ebb910 <FAutoVariable<int, GameCore::AI::Operation::Operation>::operator=(int&&)@plt>
    0x2162e4d: mov    rdi,QWORD PTR [rsp+0x38]
    0x2162e52: call   1e647f0 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::edit()@plt>
    0x2162e57: mov    rbp,rax
    0x2162e5a: mov    rdi,rbp
    0x2162e5d: call   1e49480 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2162e62: mov    rbx,rax
    0x2162e65: mov    rdi,rbp
    0x2162e68: call   1e952e0 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2162e6d: mov    rbp,rax
    0x2162e70: cmp    rbx,rbp
    0x2162e73: je     2162ec1
    0x2162e75: lea    r15,[r13+0xb0]
    0x2162e7c: nop    DWORD PTR [rax+0x0]
    0x2162e80: mov    r12d,DWORD PTR [r13+0x180]
    0x2162e87: mov    rdi,r15
    0x2162e8a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2162e8f: mov    rdi,rbx
    0x2162e92: mov    esi,r12d
    0x2162e95: mov    rdx,rax
    0x2162e98: call   1f344c0 <GameCore::AI::Operation::OperationTeam::FindBattleLinesAgainst(GameCore::PlayerTypes, char const*)@plt>
    0x2162e9d: add    eax,DWORD PTR [r13+0x258]
    0x2162ea4: mov    DWORD PTR [rsp+0xc],eax
    0x2162ea8: mov    rdi,r14
    0x2162eab: lea    rsi,[rsp+0xc]
    0x2162eb0: call   1ebb910 <FAutoVariable<int, GameCore::AI::Operation::Operation>::operator=(int&&)@plt>
    0x2162eb5: add    rbx,0x118
    0x2162ebc: cmp    rbp,rbx
    0x2162ebf: jne    2162e80
    0x2162ec1: lea    rdi,[rsp+0x48]
    0x2162ec6: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2162ecb: add    rsp,0x68
    0x2162ecf: pop    rbx
    0x2162ed0: pop    r12
    0x2162ed2: pop    r13
    0x2162ed4: pop    r14
    0x2162ed6: pop    r15
    0x2162ed8: pop    rbp
    0x2162ed9: ret
    0x2162eda: jmp    2162eee
    0x2162edc: jmp    2162eee
    0x2162ede: jmp    2162eee
    0x2162ee0: jmp    2162eee
    0x2162ee2: jmp    2162eee
    0x2162ee4: jmp    2162eee
    0x2162ee6: jmp    2162eee
    0x2162ee8: jmp    2162eee
    0x2162eea: jmp    2162eee
    0x2162eec: jmp    2162eee
    0x2162eee: mov    rbx,rax
    0x2162ef1: lea    rdi,[rsp+0x48]
    0x2162ef6: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2162efb: mov    rdi,rbx
    0x2162efe: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2162b20";
}
// XP2 pending 0x21626b0
void GameCore::AI::Operation::Operation::UpdateEnemyInfo() {
    /* XP2 assembly
    0x21626b0: push   rbp
    0x21626b1: push   r15
    0x21626b3: push   r14
    0x21626b5: push   r13
    0x21626b7: push   r12
    0x21626b9: push   rbx
    0x21626ba: sub    rsp,0x68
    0x21626be: mov    r12,rdi
    0x21626c1: cmp    BYTE PTR [r12+0x210],0x0
    0x21626ca: je     21626ff
    0x21626cc: lea    rdi,[r12+0x1e8]
    0x21626d4: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x21626d9: test   al,al
    0x21626db: je     21626ff
    0x21626dd: lea    rbx,[r12+0x200]
    0x21626e5: mov    rdi,r12
    0x21626e8: call   1f11b50 <GameCore::AI::Operation::Operation::SwitchToBackupTarget()@plt>
    0x21626ed: mov    BYTE PTR [rsp+0x30],0x0
    0x21626f2: lea    rsi,[rsp+0x30]
    0x21626f7: mov    rdi,rbx
    0x21626fa: call   1f1ff10 <FAutoVariable<bool, GameCore::AI::Operation::Operation>::operator=(bool&&)@plt>
    0x21626ff: mov    rdi,QWORD PTR [r12+0x98]
    0x2162707: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x216270c: mov    rdi,rax
    0x216270f: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x2162714: mov    rbp,rax
    0x2162717: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x216271c: mov    QWORD PTR [rsp+0x60],rax
    0x2162721: lea    rdi,[r12+0x2c0]
    0x2162729: mov    QWORD PTR [rsp+0x58],rdi
    0x216272e: call   1e4ad90 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2162733: mov    DWORD PTR [rsp+0x30],0x0
    0x216273b: lea    rdi,[r12+0x230]
    0x2162743: lea    rsi,[rsp+0x30]
    0x2162748: mov    QWORD PTR [rsp+0x10],rdi
    0x216274d: call   1ebb910 <FAutoVariable<int, GameCore::AI::Operation::Operation>::operator=(int&&)@plt>
    0x2162752: lea    r15,[r12+0x2a8]
    0x216275a: mov    rdi,r15
    0x216275d: call   1fa4120 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2162762: lea    rdi,[rsp+0x30]
    0x2162767: call   1effc20 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x216276c: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2162771: mov    rdi,rax
    0x2162774: call   1e9b910 <GameCore::Player::Manager::GetAliveIDs() const@plt>
    0x2162779: mov    rbx,rax
    0x216277c: mov    rdi,rbx
    0x216277f: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2162784: mov    r14,rax
    0x2162787: mov    rdi,rbx
    0x216278a: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x216278f: mov    rbx,rax
    0x2162792: cmp    r14,rbx
    0x2162795: je     216299f
    0x216279b: lea    rax,[r12+0x188]
    0x21627a3: mov    QWORD PTR [rsp+0x20],rax
    0x21627a8: mov    DWORD PTR [rsp+0xc],0x0
    0x21627b0: lea    r13,[rsp+0x30]
    0x21627b5: mov    QWORD PTR [rsp+0x50],rbx
    0x21627ba: mov    esi,DWORD PTR [r14]
    0x21627bd: mov    eax,DWORD PTR [r12+0x180]
    0x21627c5: cmp    esi,eax
    0x21627c7: jne    2162820
    0x21627c9: mov    esi,DWORD PTR [r14]
    0x21627cc: cmp    esi,DWORD PTR [r12+0x180]
    0x21627d4: jne    2162840
    0x21627d6: mov    ecx,0x3
    0x21627db: mov    r9d,0x0
    0x21627e1: mov    rdi,rbp
    0x21627e4: mov    rdx,QWORD PTR [rsp+0x20]
    0x21627e9: mov    r8,r13
    0x21627ec: push   0x0
    0x21627ee: push   0x2
    0x21627f0: call   1e7c6f0 <GameCore::AI::CivKnowledge::GetArmyAt(GameCore::PlayerTypes, GameCore::PlotCoord const&, unsigned int, Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >&, int, unsigned int, bool) const@plt>
    0x21627f5: add    rsp,0x10
    0x21627f9: mov    DWORD PTR [rsp+0xc],eax
    0x21627fd: mov    eax,DWORD PTR [r12+0x240]
    0x2162805: add    eax,DWORD PTR [rsp+0xc]
    0x2162809: mov    DWORD PTR [rsp+0x18],eax
    0x216280d: mov    rdi,QWORD PTR [rsp+0x10]
    0x2162812: lea    rsi,[rsp+0x18]
    0x2162817: call   1ebb910 <FAutoVariable<int, GameCore::AI::Operation::Operation>::operator=(int&&)@plt>
    0x216281c: jmp    216287e
    0x216281e: xchg   ax,ax
    0x2162820: cmp    eax,0xffffffff
    0x2162823: jne    2162990
    0x2162829: mov    rdi,QWORD PTR [r12+0x98]
    0x2162831: call   1f09ab0 <GameCore::Player::Instance::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2162836: test   al,al
    0x2162838: jne    21627c9
    0x216283a: jmp    2162990
    0x216283f: nop
    0x2162840: mov    ecx,0x3
    0x2162845: mov    r9d,0x0
    0x216284b: mov    rdi,rbp
    0x216284e: mov    rdx,QWORD PTR [rsp+0x20]
    0x2162853: mov    r8,r13
    0x2162856: push   0x0
    0x2162858: push   0x2
    0x216285a: call   1e7c6f0 <GameCore::AI::CivKnowledge::GetArmyAt(GameCore::PlayerTypes, GameCore::PlotCoord const&, unsigned int, Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >&, int, unsigned int, bool) const@plt>
    0x216285f: add    rsp,0x10
    0x2162863: add    eax,DWORD PTR [r12+0x240]
    0x216286b: mov    DWORD PTR [rsp+0x18],eax
    0x216286f: mov    rdi,QWORD PTR [rsp+0x10]
    0x2162874: lea    rsi,[rsp+0x18]
    0x2162879: call   1ebb910 <FAutoVariable<int, GameCore::AI::Operation::Operation>::operator=(int&&)@plt>
    0x216287e: xor    r13d,r13d
    0x2162881: jmp    2162894
    0x2162883: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2162890: add    r13d,0x1
    0x2162894: mov    rdi,rbp
    0x2162897: call   1f6f210 <GameCore::AI::CivKnowledge::NumKnownCities() const@plt>
    0x216289c: cmp    r13d,eax
    0x216289f: jae    21628ec
    0x21628a1: mov    rdi,rbp
    0x21628a4: mov    esi,r13d
    0x21628a7: call   1ebcab0 <GameCore::AI::CivKnowledge::GetKnownCity(unsigned int) const@plt>
    0x21628ac: mov    rbx,rax
    0x21628af: mov    esi,DWORD PTR [r14]
    0x21628b2: mov    rdi,rbx
    0x21628b5: call   1f6eb40 <GameCore::AI::CityKnowledge::OwnedBy(GameCore::PlayerTypes) const@plt>
    0x21628ba: test   al,al
    0x21628bc: je     2162890
    0x21628be: mov    rdi,rbx
    0x21628c1: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x21628c6: mov    rdi,QWORD PTR [rsp+0x60]
    0x21628cb: mov    rsi,rax
    0x21628ce: mov    rdx,QWORD PTR [rsp+0x20]
    0x21628d3: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x21628d8: cmp    eax,0x3
    0x21628db: jg     2162890
    0x21628dd: mov    rdi,QWORD PTR [rsp+0x58]
    0x21628e2: mov    rsi,rbx
    0x21628e5: call   1f9da40 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::CityKnowledge const&)@plt>
    0x21628ea: jmp    2162890
    0x21628ec: mov    QWORD PTR [rsp+0x48],r12
    0x21628f1: lea    r12,[rsp+0x30]
    0x21628f6: mov    rdi,r12
    0x21628f9: call   1ef0d10 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21628fe: mov    rbx,rax
    0x2162901: mov    rdi,r12
    0x2162904: call   1f8c230 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2162909: mov    r13,rax
    0x216290c: cmp    rbx,r13
    0x216290f: jne    2162929
    0x2162911: jmp    2162981
    0x2162913: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2162920: add    rbx,0x10
    0x2162924: cmp    rbx,r13
    0x2162927: je     2162981
    0x2162929: mov    rdi,r15
    0x216292c: call   1ef0d10 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2162931: mov    r12,rax
    0x2162934: mov    rdi,r15
    0x2162937: call   1f8c230 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x216293c: cmp    r12,rax
    0x216293f: je     216295f
    0x2162941: mov    ecx,DWORD PTR [rbx]
    0x2162943: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2162950: cmp    DWORD PTR [r12],ecx
    0x2162954: je     2162970
    0x2162956: add    r12,0x10
    0x216295a: cmp    rax,r12
    0x216295d: jne    2162950
    0x216295f: mov    rdi,r15
    0x2162962: mov    rsi,rbx
    0x2162965: call   1ebb000 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::CivKnowledge::ArmyUnitInfo const&)@plt>
    0x216296a: jmp    2162920
    0x216296c: nop    DWORD PTR [rax+0x0]
    0x2162970: mov    eax,DWORD PTR [rbx+0x4]
    0x2162973: add    DWORD PTR [r12+0x4],eax
    0x2162978: add    rbx,0x10
    0x216297c: cmp    rbx,r13
    0x216297f: jne    2162929
    0x2162981: mov    r12,QWORD PTR [rsp+0x48]
    0x2162986: mov    rbx,QWORD PTR [rsp+0x50]
    0x216298b: lea    r13,[rsp+0x30]
    0x2162990: add    r14,0x4
    0x2162994: cmp    r14,rbx
    0x2162997: jne    21627ba
    0x216299d: jmp    21629a7
    0x216299f: mov    DWORD PTR [rsp+0xc],0x0
    0x21629a7: cmp    DWORD PTR [r12+0x180],0xffffffff
    0x21629b0: je     21629d0
    0x21629b2: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21629b7: mov    esi,DWORD PTR [r12+0x180]
    0x21629bf: mov    rdi,rax
    0x21629c2: call   1f01190 <GameCore::Player::Manager::IsMajor(GameCore::PlayerTypes) const@plt>
    0x21629c7: mov    r13d,eax
    0x21629ca: xor    r13b,0x1
    0x21629ce: jmp    21629d3
    0x21629d0: xor    r13d,r13d
    0x21629d3: mov    rbx,QWORD PTR [rsp+0x58]
    0x21629d8: mov    rdi,rbx
    0x21629db: call   1e11a10 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21629e0: mov    rbp,rax
    0x21629e3: mov    rdi,rbx
    0x21629e6: call   1f06ef0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21629eb: mov    r14,rax
    0x21629ee: cmp    rbp,r14
    0x21629f1: je     2162ad2
    0x21629f7: lea    r15,[rsp+0x18]
    0x21629fc: xor    esi,esi
    0x21629fe: mov    rdi,rbp
    0x2162a01: call   1ebd8b0 <GameCore::AI::CityKnowledge::GetDefense(bool) const@plt>
    0x2162a06: mov    ebx,eax
    0x2162a08: mov    rdi,QWORD PTR [rsp+0x10]
    0x2162a0d: call   1e5b8a0 <FAutoVariable<int, GameCore::AI::Operation::Operation>::edit()@plt>
    0x2162a12: add    DWORD PTR [rax],ebx
    0x2162a14: xor    esi,esi
    0x2162a16: mov    rdi,rbp
    0x2162a19: call   1ebd8b0 <GameCore::AI::CityKnowledge::GetDefense(bool) const@plt>
    0x2162a1e: test   r13b,0x1
    0x2162a22: jne    2162ac2
    0x2162a28: test   eax,eax
    0x2162a2a: jle    2162ac2
    0x2162a30: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2162a35: mov    rbx,rax
    0x2162a38: mov    rdi,r15
    0x2162a3b: mov    rsi,rbp
    0x2162a3e: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x2162a43: mov    rdi,r15
    0x2162a46: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2162a4b: mov    rdi,rbx
    0x2162a4e: mov    esi,eax
    0x2162a50: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2162a55: mov    rdi,rax
    0x2162a58: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2162a5d: mov    rdi,rax
    0x2162a60: call   1e57970 <GameCore::Player::Stats::GetMaxMeleeStrengthTrained() const@plt>
    0x2162a65: mov    r13b,0x1
    0x2162a68: cmp    DWORD PTR [rsp+0xc],eax
    0x2162a6c: jge    2162ac2
    0x2162a6e: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2162a73: mov    rbx,rax
    0x2162a76: mov    rdi,r15
    0x2162a79: mov    rsi,rbp
    0x2162a7c: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x2162a81: mov    rdi,r15
    0x2162a84: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2162a89: mov    rdi,rbx
    0x2162a8c: mov    esi,eax
    0x2162a8e: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2162a93: mov    rdi,rax
    0x2162a96: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2162a9b: mov    rdi,rax
    0x2162a9e: call   1e57970 <GameCore::Player::Stats::GetMaxMeleeStrengthTrained() const@plt>
    0x2162aa3: sub    eax,DWORD PTR [rsp+0xc]
    0x2162aa7: add    eax,DWORD PTR [r12+0x240]
    0x2162aaf: mov    DWORD PTR [rsp+0x2c],eax
    0x2162ab3: mov    rdi,QWORD PTR [rsp+0x10]
    0x2162ab8: lea    rsi,[rsp+0x2c]
    0x2162abd: call   1ebb910 <FAutoVariable<int, GameCore::AI::Operation::Operation>::operator=(int&&)@plt>
    0x2162ac2: add    rbp,0xe0
    0x2162ac9: cmp    r14,rbp
    0x2162acc: jne    21629fc
    0x2162ad2: lea    rdi,[rsp+0x30]
    0x2162ad7: call   1e45000 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2162adc: add    rsp,0x68
    0x2162ae0: pop    rbx
    0x2162ae1: pop    r12
    0x2162ae3: pop    r13
    0x2162ae5: pop    r14
    0x2162ae7: pop    r15
    0x2162ae9: pop    rbp
    0x2162aea: ret
    0x2162aeb: jmp    2162aff
    0x2162aed: jmp    2162aff
    0x2162aef: jmp    2162aff
    0x2162af1: jmp    2162aff
    0x2162af3: jmp    2162aff
    0x2162af5: jmp    2162aff
    0x2162af7: jmp    2162aff
    0x2162af9: jmp    2162aff
    0x2162afb: jmp    2162aff
    0x2162afd: jmp    2162aff
    0x2162aff: mov    rbx,rax
    0x2162b02: lea    rdi,[rsp+0x30]
    0x2162b07: call   1e45000 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2162b0c: mov    rdi,rbx
    0x2162b0f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21626b0";
}
// XP2 pending 0x2163380
void GameCore::AI::Operation::Operation::SetBackupTarget(const GameCore::AI::Operation::OperationEvaluator & eval) {
    /* XP2 assembly
    0x2163380: push   rbp
    0x2163381: push   r15
    0x2163383: push   r14
    0x2163385: push   rbx
    0x2163386: sub    rsp,0x18
    0x216338a: mov    rbx,rsi
    0x216338d: mov    r14,rdi
    0x2163390: mov    rdi,rbx
    0x2163393: call   1ec0c90 <GameCore::AI::Operation::OperationEvaluator::IsValid() const@plt>
    0x2163398: test   al,al
    0x216339a: je     2163403
    0x216339c: mov    rdi,rbx
    0x216339f: call   1ec3850 <GameCore::AI::Operation::OperationEvaluator::GetEnemy() const@plt>
    0x21633a4: mov    ebp,eax
    0x21633a6: lea    r15,[r14+0x1d0]
    0x21633ad: mov    rdi,r15
    0x21633b0: call   1f5fcb0 <FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::edit()@plt>
    0x21633b5: mov    DWORD PTR [rax],ebp
    0x21633b7: mov    rdi,rbx
    0x21633ba: call   1f61340 <GameCore::AI::Operation::OperationEvaluator::GetTarget() const@plt>
    0x21633bf: mov    rbp,rax
    0x21633c2: mov    rdi,r15
    0x21633c5: call   1f5fcb0 <FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::edit()@plt>
    0x21633ca: mov    rcx,QWORD PTR [rbp+0x0]
    0x21633ce: mov    QWORD PTR [rax+0x8],rcx
    0x21633d2: mov    rdi,rbx
    0x21633d5: call   1e770a0 <GameCore::AI::Operation::OperationEvaluator::GetRally() const@plt>
    0x21633da: mov    rbp,rax
    0x21633dd: mov    rdi,r15
    0x21633e0: call   1f5fcb0 <FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::edit()@plt>
    0x21633e5: mov    rcx,QWORD PTR [rbp+0x0]
    0x21633e9: mov    QWORD PTR [rax+0x10],rcx
    0x21633ed: mov    rdi,rbx
    0x21633f0: call   1e4a560 <GameCore::AI::Operation::OperationEvaluator::GetOp() const@plt>
    0x21633f5: mov    ebx,DWORD PTR [rax+0x28]
    0x21633f8: mov    rdi,r15
    0x21633fb: call   1f5fcb0 <FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::edit()@plt>
    0x2163400: mov    DWORD PTR [rax+0x4],ebx
    0x2163403: mov    esi,0x1
    0x2163408: mov    rdi,r14
    0x216340b: call   1effe90 <GameCore::AI::Operation::Operation::IsTargetValid(bool) const@plt>
    0x2163410: test   al,al
    0x2163412: je     2163432
    0x2163414: mov    DWORD PTR [rsp+0xc],0x0
    0x216341c: add    r14,0x1b8
    0x2163423: lea    rsi,[rsp+0xc]
    0x2163428: mov    rdi,r14
    0x216342b: call   1ebb910 <FAutoVariable<int, GameCore::AI::Operation::Operation>::operator=(int&&)@plt>
    0x2163430: jmp    2163463
    0x2163432: mov    rdi,QWORD PTR [r14+0x1c0]
    0x2163439: test   rdi,rdi
    0x216343c: je     216345b
    0x216343e: lea    rax,[r14+0x1b8]
    0x2163445: mov    QWORD PTR [rsp+0x10],rax
    0x216344a: add    rdi,0x38
    0x216344e: lea    rsi,[rsp+0x10]
    0x2163453: mov    rdx,rsi
    0x2163456: call   1eb3dc0 <std::__1::pair<std::__1::__tree_iterator<FAutoVariableBase*, std::__1::__tree_node<FAutoVariableBase*, void*>*, long>, bool> std::__1::__tree<FAutoVariableBase*, std::__1::less<FAutoVariableBase*>, std::__1::allocator<FAutoVariableBase*> >::__emplace_unique_key_args<FAutoVariableBase*, FAutoVariableBase*>(FAutoVariableBase* const&, FAutoVariableBase*&&)@plt>
    0x216345b: add    DWORD PTR [r14+0x1c8],0x1
    0x2163463: add    rsp,0x18
    0x2163467: pop    rbx
    0x2163468: pop    r14
    0x216346a: pop    r15
    0x216346c: pop    rbp
    0x216346d: ret
    */
    throw "TODO: reconstruct 0x2163380";
}
// XP2 pending 0x2163c80
void GameCore::AI::Operation::Operation::ClearBackupTarget() {
    /* XP2 assembly
    0x2163c80: push   rbx
    0x2163c81: sub    rsp,0x10
    0x2163c85: mov    rbx,rdi
    0x2163c88: add    rbx,0x1d0
    0x2163c8f: mov    rdi,rbx
    0x2163c92: call   1f5fcb0 <FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::edit()@plt>
    0x2163c97: mov    DWORD PTR [rax],0xffffffff
    0x2163c9d: lea    rdi,[rsp+0x8]
    0x2163ca2: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2163ca7: mov    rdi,rbx
    0x2163caa: call   1f5fcb0 <FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::edit()@plt>
    0x2163caf: mov    rcx,QWORD PTR [rsp+0x8]
    0x2163cb4: mov    QWORD PTR [rax+0x8],rcx
    0x2163cb8: lea    rdi,[rsp+0x8]
    0x2163cbd: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2163cc2: mov    rdi,rbx
    0x2163cc5: call   1f5fcb0 <FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::edit()@plt>
    0x2163cca: mov    rcx,QWORD PTR [rsp+0x8]
    0x2163ccf: mov    QWORD PTR [rax+0x10],rcx
    0x2163cd3: mov    rdi,rbx
    0x2163cd6: call   1f5fcb0 <FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::edit()@plt>
    0x2163cdb: mov    DWORD PTR [rax+0x4],0xffffffff
    0x2163ce2: add    rsp,0x10
    0x2163ce6: pop    rbx
    0x2163ce7: ret
    */
    throw "TODO: reconstruct 0x2163c80";
}
// XP2 pending 0x2163cf0
void GameCore::AI::Operation::Operation::LogStatus() const {
    /* XP2 assembly
    0x2163cf0: push   rbp
    0x2163cf1: push   r15
    0x2163cf3: push   r14
    0x2163cf5: push   r13
    0x2163cf7: push   r12
    0x2163cf9: push   rbx
    0x2163cfa: push   rax
    0x2163cfb: mov    r12,rdi
    0x2163cfe: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2163d03: mov    rdi,rax
    0x2163d06: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2163d0b: mov    r14d,eax
    0x2163d0e: mov    rdi,QWORD PTR [r12+0x98]
    0x2163d16: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2163d1b: mov    r15d,eax
    0x2163d1e: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2163d23: mov    rcx,QWORD PTR [rax]
    0x2163d26: mov    esi,0x52137a3f
    0x2163d2b: mov    rdi,rax
    0x2163d2e: call   QWORD PTR [rcx+0x48]
    0x2163d31: test   rax,rax
    0x2163d34: je     2163d9d
    0x2163d36: mov    rcx,QWORD PTR [rax]
    0x2163d39: mov    rdi,rax
    0x2163d3c: call   QWORD PTR [rcx+0x38]
    0x2163d3f: test   al,al
    0x2163d41: je     2163d9d
    0x2163d43: lea    r13,[r12+0x158]
    0x2163d4b: mov    rdi,r13
    0x2163d4e: call   1e78070 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2163d53: test   eax,eax
    0x2163d55: je     2163d9d
    0x2163d57: add    r12,0xb0
    0x2163d5e: xor    ebx,ebx
    0x2163d60: mov    rdi,r13
    0x2163d63: mov    rsi,rbx
    0x2163d66: call   1f2ed20 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2163d6b: mov    rbp,rax
    0x2163d6e: mov    rdi,r12
    0x2163d71: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2163d76: mov    rdi,rbp
    0x2163d79: mov    esi,r14d
    0x2163d7c: mov    edx,r15d
    0x2163d7f: mov    rcx,rax
    0x2163d82: mov    r8d,ebx
    0x2163d85: call   1f78600 <GameCore::AI::Operation::OperationTeam::LogStatus(int, GameCore::PlayerTypes, char const*, unsigned int) const@plt>
    0x2163d8a: add    rbx,0x1
    0x2163d8e: mov    rdi,r13
    0x2163d91: call   1e78070 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2163d96: mov    eax,eax
    0x2163d98: cmp    rbx,rax
    0x2163d9b: jb     2163d60
    0x2163d9d: add    rsp,0x8
    0x2163da1: pop    rbx
    0x2163da2: pop    r12
    0x2163da4: pop    r13
    0x2163da6: pop    r14
    0x2163da8: pop    r15
    0x2163daa: pop    rbp
    0x2163dab: ret
    */
    throw "TODO: reconstruct 0x2163cf0";
}
// XP2 pending 0x2163db0
bool GameCore::AI::Operation::Operation::ChooseForRecruiting(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & possibleUnits, bool ongoingRecruitment, int range) {
    /* XP2 assembly
    0x2163db0: push   rbp
    0x2163db1: push   r15
    0x2163db3: push   r14
    0x2163db5: push   r13
    0x2163db7: push   r12
    0x2163db9: push   rbx
    0x2163dba: sub    rsp,0x78
    0x2163dbe: mov    r12d,ecx
    0x2163dc1: mov    r13d,edx
    0x2163dc4: mov    rbp,rsi
    0x2163dc7: mov    r14,rdi
    0x2163dca: cmp    DWORD PTR [r14+0x180],0xffffffff
    0x2163dd2: je     2163dea
    0x2163dd4: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2163dd9: mov    esi,DWORD PTR [r14+0x180]
    0x2163de0: mov    rdi,rax
    0x2163de3: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2163de8: jmp    2163dec
    0x2163dea: xor    eax,eax
    0x2163dec: mov    QWORD PTR [rsp+0x20],rax
    0x2163df1: lea    rdi,[rsp+0x60]
    0x2163df6: mov    rsi,rbp
    0x2163df9: call   1f14910 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2163dfe: lea    rdi,[rsp+0x48]
    0x2163e03: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2163e08: mov    rdi,rbp
    0x2163e0b: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2163e10: mov    esi,eax
    0x2163e12: lea    rdi,[rsp+0x48]
    0x2163e17: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2163e1c: mov    rdi,rbp
    0x2163e1f: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2163e24: mov    rbx,rax
    0x2163e27: mov    rdi,rbp
    0x2163e2a: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2163e2f: mov    rdi,rbx
    0x2163e32: mov    rsi,rax
    0x2163e35: call   2164040 <void ASL::StdLib::Sort::sort<GameCore::Unit::Instance**, GameCore::AI::Operation::Operation::ChooseForRecruiting(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, bool, int)::$_15>(GameCore::Unit::Instance**, GameCore::Unit::Instance**, GameCore::AI::Operation::Operation::ChooseForRecruiting(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, bool, int)::$_15)>
    0x2163e3a: lea    rdi,[r14+0x148]
    0x2163e41: call   1e647f0 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::edit()@plt>
    0x2163e46: mov    rbx,rax
    0x2163e49: mov    QWORD PTR [rsp+0x10],rbp
    0x2163e4e: mov    rdi,rbx
    0x2163e51: call   1e49480 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2163e56: mov    r15,rax
    0x2163e59: mov    rdi,rbx
    0x2163e5c: call   1e952e0 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2163e61: mov    QWORD PTR [rsp+0x38],rax
    0x2163e66: cmp    r15,rax
    0x2163e69: je     2163fc5
    0x2163e6f: lea    rax,[r14+0xb0]
    0x2163e76: mov    QWORD PTR [rsp+0x40],rax
    0x2163e7b: lea    rax,[rsp+0x8]
    0x2163e80: movzx  ecx,r13b
    0x2163e84: mov    DWORD PTR [rsp+0x1c],ecx
    0x2163e88: lea    rbp,[rsp+0x60]
    0x2163e8d: mov    DWORD PTR [rsp+0x18],r12d
    0x2163e92: mov    QWORD PTR [rsp+0x28],r14
    0x2163e97: mov    esi,DWORD PTR [r14+0x240]
    0x2163e9e: mov    rdi,rax
    0x2163ea1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2163ea6: mov    rax,QWORD PTR [rsp+0x40]
    0x2163eab: mov    QWORD PTR [rsp],rax
    0x2163eaf: mov    rdi,r15
    0x2163eb2: mov    rsi,rbp
    0x2163eb5: lea    rdx,[rsp+0x8]
    0x2163eba: mov    rcx,QWORD PTR [rsp+0x20]
    0x2163ebf: mov    r8d,DWORD PTR [rsp+0x1c]
    0x2163ec4: mov    r9d,r12d
    0x2163ec7: call   1e40760 <GameCore::AI::Operation::OperationTeam::ChooseForRecruiting(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, GameCore::Player::Instance const*, bool, int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2163ecc: mov    rdi,rbp
    0x2163ecf: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2163ed4: mov    rbx,rax
    0x2163ed7: mov    rdi,rbp
    0x2163eda: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2163edf: mov    rdi,rbx
    0x2163ee2: mov    rsi,rax
    0x2163ee5: call   2164050 <void ASL::StdLib::Sort::sort<GameCore::Unit::Instance**, GameCore::AI::Operation::Operation::ChooseForRecruiting(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, bool, int)::$_16>(GameCore::Unit::Instance**, GameCore::Unit::Instance**, GameCore::AI::Operation::Operation::ChooseForRecruiting(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, bool, int)::$_16)>
    0x2163eea: mov    rdi,rbp
    0x2163eed: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2163ef2: mov    r13,rax
    0x2163ef5: mov    rdi,rbp
    0x2163ef8: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2163efd: mov    r12,rax
    0x2163f00: cmp    r13,r12
    0x2163f03: lea    rbx,[rsp+0x48]
    0x2163f08: je     2163f24
    0x2163f0a: nop    WORD PTR [rax+rax*1+0x0]
    0x2163f10: mov    rdi,rbx
    0x2163f13: mov    rsi,r13
    0x2163f16: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x2163f1b: add    r13,0x8
    0x2163f1f: cmp    r12,r13
    0x2163f22: jne    2163f10
    0x2163f24: mov    r13,rbp
    0x2163f27: mov    r14,QWORD PTR [rsp+0x10]
    0x2163f2c: mov    rdi,r14
    0x2163f2f: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2163f34: mov    QWORD PTR [rsp+0x30],rax
    0x2163f39: mov    rdi,r14
    0x2163f3c: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2163f41: mov    rbp,rax
    0x2163f44: mov    rdi,r13
    0x2163f47: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2163f4c: mov    rbx,rax
    0x2163f4f: mov    rdi,r13
    0x2163f52: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2163f57: mov    r12,rax
    0x2163f5a: mov    rdi,r14
    0x2163f5d: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2163f62: mov    rdi,QWORD PTR [rsp+0x30]
    0x2163f67: mov    rsi,rbp
    0x2163f6a: mov    rdx,rbx
    0x2163f6d: mov    rcx,r12
    0x2163f70: mov    r8,rax
    0x2163f73: call   2165720 <GameCore::Unit::Instance** std::__1::__set_difference<GameCore::AI::Operation::Operation::ChooseForRecruiting(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, bool, int)::$_17&, GameCore::Unit::Instance**, GameCore::Unit::Instance**, GameCore::Unit::Instance**>(GameCore::Unit::Instance**, GameCore::Unit::Instance**, GameCore::Unit::Instance**, GameCore::Unit::Instance**, GameCore::Unit::Instance**, GameCore::AI::Operation::Operation::ChooseForRecruiting(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, bool, int)::$_17&)>
    0x2163f78: mov    rbx,rax
    0x2163f7b: mov    r12d,DWORD PTR [rsp+0x18]
    0x2163f80: mov    r14,QWORD PTR [rsp+0x28]
    0x2163f85: mov    rbp,QWORD PTR [rsp+0x10]
    0x2163f8a: mov    rdi,rbp
    0x2163f8d: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2163f92: mov    rdi,rbp
    0x2163f95: mov    rsi,rbx
    0x2163f98: mov    rdx,rax
    0x2163f9b: call   1ed1ff0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::Unit::Instance**, GameCore::Unit::Instance**)@plt>
    0x2163fa0: mov    rdi,r13
    0x2163fa3: mov    rsi,rbp
    0x2163fa6: mov    rbp,r13
    0x2163fa9: call   1fb5450 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2163fae: add    r15,0x118
    0x2163fb5: cmp    r15,QWORD PTR [rsp+0x38]
    0x2163fba: lea    rax,[rsp+0x8]
    0x2163fbf: jne    2163e97
    0x2163fc5: lea    rsi,[rsp+0x48]
    0x2163fca: mov    rbx,QWORD PTR [rsp+0x10]
    0x2163fcf: mov    rdi,rbx
    0x2163fd2: call   1fb5450 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2163fd7: mov    rdi,rbx
    0x2163fda: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2163fdf: test   eax,eax
    0x2163fe1: setne  bl
    0x2163fe4: lea    rdi,[rsp+0x48]
    0x2163fe9: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2163fee: lea    rdi,[rsp+0x60]
    0x2163ff3: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2163ff8: mov    eax,ebx
    0x2163ffa: add    rsp,0x78
    0x2163ffe: pop    rbx
    0x2163fff: pop    r12
    0x2164001: pop    r13
    0x2164003: pop    r14
    0x2164005: pop    r15
    0x2164007: pop    rbp
    0x2164008: ret
    0x2164009: jmp    2164016
    0x216400b: jmp    2164016
    0x216400d: mov    rbx,rax
    0x2164010: jmp    2164023
    0x2164012: jmp    2164016
    0x2164014: jmp    2164016
    0x2164016: mov    rbx,rax
    0x2164019: lea    rdi,[rsp+0x48]
    0x216401e: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2164023: lea    rdi,[rsp+0x60]
    0x2164028: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x216402d: mov    rdi,rbx
    0x2164030: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2163db0";
}
// XP2 pending 0x2164060
bool GameCore::AI::Operation::Operation::AssignToTeam(GameCore::Unit::Instance * unit, uint teamNumber) {
    /* XP2 assembly
    0x2164060: push   rbp
    0x2164061: push   r15
    0x2164063: push   r14
    0x2164065: push   r13
    0x2164067: push   r12
    0x2164069: push   rbx
    0x216406a: push   rax
    0x216406b: mov    r14d,edx
    0x216406e: mov    r15,rsi
    0x2164071: mov    r12,rdi
    0x2164074: lea    rdi,[r12+0x2d8]
    0x216407c: lea    rsi,[rip+0xcc822d]        # 2e2c2b0 <GameCore::INVALID_ID>
    0x2164083: call   1f5e4e0 <FAutoVariable<unsigned int, GameCore::AI::Operation::Operation>::operator!=(unsigned int const&) const@plt>
    0x2164088: test   al,al
    0x216408a: je     21640df
    0x216408c: lea    rbp,[r12+0x158]
    0x2164094: mov    rdi,rbp
    0x2164097: call   1e78070 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x216409c: cmp    eax,r14d
    0x216409f: jbe    21640df
    0x21640a1: test   r14d,r14d
    0x21640a4: je     21640f0
    0x21640a6: mov    esi,DWORD PTR [r12+0x2e8]
    0x21640ae: add    r12,0x148
    0x21640b5: mov    rdi,r15
    0x21640b8: call   1e67db0 <GameCore::Unit::Instance::SetAiController(unsigned int)@plt>
    0x21640bd: mov    rdi,r12
    0x21640c0: call   1e647f0 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::edit()@plt>
    0x21640c5: mov    esi,r14d
    0x21640c8: mov    rdi,rax
    0x21640cb: call   1e2de00 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21640d0: mov    rdi,rax
    0x21640d3: mov    rsi,r15
    0x21640d6: call   1f65f40 <GameCore::AI::Operation::OperationTeam::AssignToTeam(GameCore::Unit::Instance*)@plt>
    0x21640db: mov    al,0x1
    0x21640dd: jmp    21640e1
    0x21640df: xor    eax,eax
    0x21640e1: add    rsp,0x8
    0x21640e5: pop    rbx
    0x21640e6: pop    r12
    0x21640e8: pop    r13
    0x21640ea: pop    r14
    0x21640ec: pop    r15
    0x21640ee: pop    rbp
    0x21640ef: ret
    0x21640f0: mov    rdi,rbp
    0x21640f3: call   1f74ed0 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21640f8: mov    rbx,rax
    0x21640fb: mov    rdi,rbp
    0x21640fe: call   1f78920 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2164103: mov    r13,rax
    0x2164106: cmp    rbx,r13
    0x2164109: je     21640a6
    0x216410b: add    r13,0xfffffffffffffee8
    0x2164112: xor    ebp,ebp
    0x2164114: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2164120: mov    rdi,rbx
    0x2164123: mov    rsi,r15
    0x2164126: call   1e9b3b0 <GameCore::AI::Operation::OperationTeam::HasUnit(GameCore::Unit::Instance const*) const@plt>
    0x216412b: lea    rdx,[rbx+0x118]
    0x2164132: mov    cl,0x1
    0x2164134: test   al,al
    0x2164136: jne    216413a
    0x2164138: mov    ecx,ebp
    0x216413a: jne    2164146
    0x216413c: mov    ebp,ecx
    0x216413e: cmp    r13,rbx
    0x2164141: mov    rbx,rdx
    0x2164144: jne    2164120
    0x2164146: mov    al,0x1
    0x2164148: test   cl,0x1
    0x216414b: je     21640a6
    0x2164151: jmp    21640e1
    */
    throw "TODO: reconstruct 0x2164060";
}
// XP2 pending 0x2164160
void GameCore::AI::Operation::Operation::RemoveUnit(GameCore::Unit::Instance * unit) {
    /* XP2 assembly
    0x2164160: push   r15
    0x2164162: push   r14
    0x2164164: push   r12
    0x2164166: push   rbx
    0x2164167: sub    rsp,0x118
    0x216416e: mov    r14,rsi
    0x2164171: mov    rbx,rdi
    0x2164174: mov    esi,0xffffffff
    0x2164179: mov    rdi,r14
    0x216417c: call   1e67db0 <GameCore::Unit::Instance::SetAiController(unsigned int)@plt>
    0x2164181: add    rbx,0x148
    0x2164188: mov    rdi,rbx
    0x216418b: call   1e647f0 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::edit()@plt>
    0x2164190: mov    r15,rax
    0x2164193: mov    rdi,r15
    0x2164196: call   1e49480 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x216419b: mov    rbx,rax
    0x216419e: mov    rdi,r15
    0x21641a1: call   1e952e0 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21641a6: mov    r15,rax
    0x21641a9: cmp    rbx,r15
    0x21641ac: je     21641f1
    0x21641ae: mov    r12,rsp
    0x21641b1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21641c0: mov    rdi,r12
    0x21641c3: mov    rsi,rbx
    0x21641c6: call   1e90b10 <GameCore::AI::Operation::OperationTeam::OperationTeam(GameCore::AI::Operation::OperationTeam const&)@plt>
    0x21641cb: mov    rdi,r14
    0x21641ce: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x21641d3: mov    rdi,r12
    0x21641d6: mov    esi,eax
    0x21641d8: call   1fa21f0 <GameCore::AI::Operation::OperationTeam::RemoveUnit(unsigned int)@plt>
    0x21641dd: mov    rdi,r12
    0x21641e0: call   1fb1d40 <GameCore::AI::Operation::OperationTeam::~OperationTeam()@plt>
    0x21641e5: add    rbx,0x118
    0x21641ec: cmp    r15,rbx
    0x21641ef: jne    21641c0
    0x21641f1: add    rsp,0x118
    0x21641f8: pop    rbx
    0x21641f9: pop    r12
    0x21641fb: pop    r14
    0x21641fd: pop    r15
    0x21641ff: ret
    0x2164200: mov    rbx,rax
    0x2164203: mov    rdi,rsp
    0x2164206: call   1fb1d40 <GameCore::AI::Operation::OperationTeam::~OperationTeam()@plt>
    0x216420b: mov    rdi,rbx
    0x216420e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2164160";
}
// XP2 pending 0x1fccea0
GameCore::IDType GameCore::AI::Operation::Operation::GetTreeControlId() const {
    /* XP2 assembly
    0x1fccea0: mov    eax,DWORD PTR [rdi+0x2e8]
    0x1fccea6: ret
    */
    throw "TODO: reconstruct 0x1fccea0";
}
// XP2 pending 0x1fcceb0
GameCore::IDType GameCore::AI::Operation::Operation::GetTreeManagerId() const {
    /* XP2 assembly
    0x1fcceb0: mov    eax,DWORD PTR [rdi+0x300]
    0x1fcceb6: ret
    */
    throw "TODO: reconstruct 0x1fcceb0";
}
// XP2 pending 0x214ef60
const GameCore::AI::Operation::OperationDef & GameCore::AI::Operation::Operation::GetOpDef() const {
    /* XP2 assembly
    0x214ef60: lea    rax,[rdi+0xb0]
    0x214ef67: ret
    */
    throw "TODO: reconstruct 0x214ef60";
}
// XP2 pending 0x215d1a0
int GameCore::AI::Operation::Operation::InitializeDefinitionList(const char * listName, GameCore::AI::Operation::OperationDefList & list) {
    /* XP2 assembly
    0x215d1a0: push   rbp
    0x215d1a1: push   r14
    0x215d1a3: push   rbx
    0x215d1a4: mov    rbx,rsi
    0x215d1a7: mov    r14,rdi
    0x215d1aa: mov    rdi,rbx
    0x215d1ad: call   1e6f400 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x215d1b2: mov    rdi,rbx
    0x215d1b5: mov    rsi,r14
    0x215d1b8: call   1e06ee0 <int GameCore::Utilities::LoadSortedList<Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::OperationsListReader>(Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >&, char const*)@plt>
    0x215d1bd: mov    ebp,eax
    0x215d1bf: mov    rdi,rbx
    0x215d1c2: call   1f85510 <GameCore::AI::Operation::Operation::FillInList(Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x215d1c7: mov    eax,ebp
    0x215d1c9: pop    rbx
    0x215d1ca: pop    r14
    0x215d1cc: pop    rbp
    0x215d1cd: ret
    */
    throw "TODO: reconstruct 0x215d1a0";
}
// XP2 pending 0x215d580
int GameCore::AI::Operation::Operation::ModifyDefinitionList(const char * listName, GameCore::AI::Operation::OperationDefList & list) {
    /* XP2 assembly
    0x215d580: push   rbp
    0x215d581: push   rbx
    0x215d582: push   rax
    0x215d583: mov    rbx,rsi
    0x215d586: mov    rax,rdi
    0x215d589: mov    rdi,rbx
    0x215d58c: mov    rsi,rax
    0x215d58f: call   1f7c210 <int GameCore::Utilities::ModifySortedList<Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::OperationsListReader>(Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >&, char const*)@plt>
    0x215d594: mov    ebp,eax
    0x215d596: mov    rdi,rbx
    0x215d599: call   1f85510 <GameCore::AI::Operation::Operation::FillInList(Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x215d59e: mov    eax,ebp
    0x215d5a0: add    rsp,0x8
    0x215d5a4: pop    rbx
    0x215d5a5: pop    rbp
    0x215d5a6: ret
    */
    throw "TODO: reconstruct 0x215d580";
}
// XP2 pending 0x2702ea0
const GameCore::Player::Instance * GameCore::AI::Operation::Operation::GetOwner() const {
    /* XP2 assembly
    0x2702ea0: mov    rax,QWORD PTR [rdi+0x98]
    0x2702ea7: ret
    */
    throw "TODO: reconstruct 0x2702ea0";
}
// XP2 pending 0x208e9c0
const GameCore::PlayerTypes GameCore::AI::Operation::Operation::GetEnemyPlayer() const {
    /* XP2 assembly
    0x208e9c0: mov    eax,DWORD PTR [rdi+0x180]
    0x208e9c6: ret
    */
    throw "TODO: reconstruct 0x208e9c0";
}
// XP2 pending 0x208e9d0
const GameCore::AI::AiTargetType GameCore::AI::Operation::Operation::GetTargetType() const {
    /* XP2 assembly
    0x208e9d0: mov    eax,DWORD PTR [rdi+0x184]
    0x208e9d6: ret
    */
    throw "TODO: reconstruct 0x208e9d0";
}
// XP2 pending 0x206dfc0
const GameCore::PlotCoord & GameCore::AI::Operation::Operation::GetTargetPoint() const {
    /* XP2 assembly
    0x206dfc0: lea    rax,[rdi+0x188]
    0x206dfc7: ret
    */
    throw "TODO: reconstruct 0x206dfc0";
}
// XP2 pending 0x215d5b0
GameCore::UnitTypes GameCore::AI::Operation::Operation::GetNeededUnit() const {
    /* XP2 assembly
    0x215d5b0: push   rbp
    0x215d5b1: push   r14
    0x215d5b3: push   rbx
    0x215d5b4: mov    rbp,rdi
    0x215d5b7: add    rbp,0x158
    0x215d5be: mov    rdi,rbp
    0x215d5c1: call   1f74ed0 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x215d5c6: mov    rbx,rax
    0x215d5c9: mov    rdi,rbp
    0x215d5cc: call   1f78920 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x215d5d1: mov    rbp,rax
    0x215d5d4: mov    r14d,0xffffffff
    0x215d5da: cmp    rbx,rbp
    0x215d5dd: je     215d5fe
    0x215d5df: nop
    0x215d5e0: mov    rdi,rbx
    0x215d5e3: call   1f52b80 <GameCore::AI::Operation::OperationTeam::GetNeededUnit() const@plt>
    0x215d5e8: cmp    eax,0xffffffff
    0x215d5eb: jne    215d5fb
    0x215d5ed: add    rbx,0x118
    0x215d5f4: cmp    rbp,rbx
    0x215d5f7: jne    215d5e0
    0x215d5f9: jmp    215d5fe
    0x215d5fb: mov    r14d,eax
    0x215d5fe: mov    eax,r14d
    0x215d601: pop    rbx
    0x215d602: pop    r14
    0x215d604: pop    rbp
    0x215d605: ret
    */
    throw "TODO: reconstruct 0x215d5b0";
}
// XP2 pending 0x215d620
bool GameCore::AI::Operation::Operation::MatchUnitsForFormation(int teamIndex, uint combatTag, uint civilianTag, uint supportTag, uint navalTag) {
    /* XP2 assembly
    0x215d620: push   rbp
    0x215d621: push   r15
    0x215d623: push   r14
    0x215d625: push   r13
    0x215d627: push   r12
    0x215d629: push   rbx
    0x215d62a: sub    rsp,0x38
    0x215d62e: mov    ebx,ecx
    0x215d630: mov    ebp,edx
    0x215d632: mov    DWORD PTR [rsp+0x28],esi
    0x215d636: mov    QWORD PTR [rsp+0x30],rdi
    0x215d63b: mov    DWORD PTR [rsp+0x2c],ebp
    0x215d63f: mov    DWORD PTR [rsp+0x24],ebx
    0x215d643: mov    DWORD PTR [rsp+0x20],r8d
    0x215d648: mov    DWORD PTR [rsp+0x1c],r9d
    0x215d64d: call   1ebab60 <GameCore::Definitions::GetUnitAiTypeDefinitions()@plt>
    0x215d652: mov    QWORD PTR [rsp],rax
    0x215d656: mov    r13d,0xffffffff
    0x215d65c: mov    r15d,0xffffffff
    0x215d662: cmp    ebp,0xffffffff
    0x215d665: je     215d6e5
    0x215d667: mov    rbp,QWORD PTR [rsp]
    0x215d66b: mov    rdi,rbp
    0x215d66e: call   1f5ad50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::begin() const@plt>
    0x215d673: mov    rbx,rax
    0x215d676: mov    rdi,rbp
    0x215d679: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x215d67e: mov    rbp,rax
    0x215d681: lea    rax,[rsp+0x2c]
    0x215d686: mov    QWORD PTR [rsp+0x10],rax
    0x215d68b: cmp    rbx,rbp
    0x215d68e: je     215d6c0
    0x215d690: lea    r14,[rsp+0x10]
    0x215d695: lea    r15,[rsp+0x8]
    0x215d69a: nop    WORD PTR [rax+rax*1+0x0]
    0x215d6a0: mov    rax,QWORD PTR [rbx]
    0x215d6a3: mov    QWORD PTR [rsp+0x8],rax
    0x215d6a8: mov    rdi,r14
    0x215d6ab: mov    rsi,r15
    0x215d6ae: call   2164220 <GameCore::AI::Operation::Operation::MatchUnitsForFormation(int, unsigned int, unsigned int, unsigned int, unsigned int)::$_0::operator()(GameCore::Definition::UnitAiType const* const&) const>
    0x215d6b3: test   al,al
    0x215d6b5: jne    215d6c0
    0x215d6b7: add    rbx,0x8
    0x215d6bb: cmp    rbp,rbx
    0x215d6be: jne    215d6a0
    0x215d6c0: mov    rdi,QWORD PTR [rsp]
    0x215d6c4: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x215d6c9: cmp    rbx,rax
    0x215d6cc: je     215d6db
    0x215d6ce: mov    rdi,QWORD PTR [rbx]
    0x215d6d1: call   1e85010 <GameCore::Definition::UnitAiType::GetCollectionIndex() const@plt>
    0x215d6d6: mov    r15d,eax
    0x215d6d9: jmp    215d6e1
    0x215d6db: mov    r15d,0xffffffff
    0x215d6e1: mov    ebx,DWORD PTR [rsp+0x24]
    0x215d6e5: cmp    ebx,0xffffffff
    0x215d6e8: je     215d759
    0x215d6ea: mov    rbp,QWORD PTR [rsp]
    0x215d6ee: mov    rdi,rbp
    0x215d6f1: call   1f5ad50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::begin() const@plt>
    0x215d6f6: mov    rbx,rax
    0x215d6f9: mov    rdi,rbp
    0x215d6fc: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x215d701: mov    rbp,rax
    0x215d704: lea    rax,[rsp+0x24]
    0x215d709: mov    QWORD PTR [rsp+0x10],rax
    0x215d70e: cmp    rbx,rbp
    0x215d711: je     215d740
    0x215d713: lea    r14,[rsp+0x10]
    0x215d718: lea    r12,[rsp+0x8]
    0x215d71d: nop    DWORD PTR [rax]
    0x215d720: mov    rax,QWORD PTR [rbx]
    0x215d723: mov    QWORD PTR [rsp+0x8],rax
    0x215d728: mov    rdi,r14
    0x215d72b: mov    rsi,r12
    0x215d72e: call   2164240 <GameCore::AI::Operation::Operation::MatchUnitsForFormation(int, unsigned int, unsigned int, unsigned int, unsigned int)::$_1::operator()(GameCore::Definition::UnitAiType const* const&) const>
    0x215d733: test   al,al
    0x215d735: jne    215d740
    0x215d737: add    rbx,0x8
    0x215d73b: cmp    rbp,rbx
    0x215d73e: jne    215d720
    0x215d740: mov    rdi,QWORD PTR [rsp]
    0x215d744: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x215d749: cmp    rbx,rax
    0x215d74c: je     215d759
    0x215d74e: mov    rdi,QWORD PTR [rbx]
    0x215d751: call   1e85010 <GameCore::Definition::UnitAiType::GetCollectionIndex() const@plt>
    0x215d756: mov    r13d,eax
    0x215d759: mov    r12d,0xffffffff
    0x215d75f: cmp    DWORD PTR [rsp+0x20],0xffffffff
    0x215d764: mov    DWORD PTR [rsp+0x18],r13d
    0x215d769: je     215d7de
    0x215d76b: mov    rbx,QWORD PTR [rsp]
    0x215d76f: mov    rdi,rbx
    0x215d772: call   1f5ad50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::begin() const@plt>
    0x215d777: mov    r14,rax
    0x215d77a: mov    rdi,rbx
    0x215d77d: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x215d782: mov    rbx,rax
    0x215d785: lea    rax,[rsp+0x20]
    0x215d78a: mov    QWORD PTR [rsp+0x10],rax
    0x215d78f: cmp    r14,rbx
    0x215d792: je     215d7c0
    0x215d794: lea    rbp,[rsp+0x10]
    0x215d799: lea    r13,[rsp+0x8]
    0x215d79e: xchg   ax,ax
    0x215d7a0: mov    rax,QWORD PTR [r14]
    0x215d7a3: mov    QWORD PTR [rsp+0x8],rax
    0x215d7a8: mov    rdi,rbp
    0x215d7ab: mov    rsi,r13
    0x215d7ae: call   2164260 <GameCore::AI::Operation::Operation::MatchUnitsForFormation(int, unsigned int, unsigned int, unsigned int, unsigned int)::$_2::operator()(GameCore::Definition::UnitAiType const* const&) const>
    0x215d7b3: test   al,al
    0x215d7b5: jne    215d7c0
    0x215d7b7: add    r14,0x8
    0x215d7bb: cmp    rbx,r14
    0x215d7be: jne    215d7a0
    0x215d7c0: mov    rdi,QWORD PTR [rsp]
    0x215d7c4: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x215d7c9: cmp    r14,rax
    0x215d7cc: mov    r13d,DWORD PTR [rsp+0x18]
    0x215d7d1: je     215d7de
    0x215d7d3: mov    rdi,QWORD PTR [r14]
    0x215d7d6: call   1e85010 <GameCore::Definition::UnitAiType::GetCollectionIndex() const@plt>
    0x215d7db: mov    r12d,eax
    0x215d7de: cmp    DWORD PTR [rsp+0x1c],0xffffffff
    0x215d7e3: je     215d85d
    0x215d7e5: mov    rbx,QWORD PTR [rsp]
    0x215d7e9: mov    rdi,rbx
    0x215d7ec: call   1f5ad50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::begin() const@plt>
    0x215d7f1: mov    rbp,rax
    0x215d7f4: mov    rdi,rbx
    0x215d7f7: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x215d7fc: mov    rbx,rax
    0x215d7ff: lea    rax,[rsp+0x1c]
    0x215d804: mov    QWORD PTR [rsp+0x10],rax
    0x215d809: cmp    rbp,rbx
    0x215d80c: je     215d841
    0x215d80e: lea    r14,[rsp+0x10]
    0x215d813: lea    r13,[rsp+0x8]
    0x215d818: nop    DWORD PTR [rax+rax*1+0x0]
    0x215d820: mov    rax,QWORD PTR [rbp+0x0]
    0x215d824: mov    QWORD PTR [rsp+0x8],rax
    0x215d829: mov    rdi,r14
    0x215d82c: mov    rsi,r13
    0x215d82f: call   2164280 <GameCore::AI::Operation::Operation::MatchUnitsForFormation(int, unsigned int, unsigned int, unsigned int, unsigned int)::$_3::operator()(GameCore::Definition::UnitAiType const* const&) const>
    0x215d834: test   al,al
    0x215d836: jne    215d841
    0x215d838: add    rbp,0x8
    0x215d83c: cmp    rbx,rbp
    0x215d83f: jne    215d820
    0x215d841: mov    rdi,QWORD PTR [rsp]
    0x215d845: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x215d84a: cmp    rbp,rax
    0x215d84d: mov    r13d,DWORD PTR [rsp+0x18]
    0x215d852: je     215d85d
    0x215d854: mov    rdi,QWORD PTR [rbp+0x0]
    0x215d858: call   1e85010 <GameCore::Definition::UnitAiType::GetCollectionIndex() const@plt>
    0x215d85d: mov    rdi,QWORD PTR [rsp+0x30]
    0x215d862: lea    r14,[rdi+0x148]
    0x215d869: mov    ebp,DWORD PTR [rsp+0x28]
    0x215d86d: test   ebp,ebp
    0x215d86f: js     215d8ab
    0x215d871: add    rdi,0x158
    0x215d878: call   1e78070 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215d87d: mov    bl,0x1
    0x215d87f: cmp    eax,ebp
    0x215d881: jle    215d8ff
    0x215d883: mov    rdi,r14
    0x215d886: call   1e647f0 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::edit()@plt>
    0x215d88b: movsxd rsi,ebp
    0x215d88e: mov    rdi,rax
    0x215d891: call   1e2de00 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x215d896: mov    rdi,rax
    0x215d899: mov    esi,r15d
    0x215d89c: mov    edx,r13d
    0x215d89f: mov    ecx,r12d
    0x215d8a2: call   1f265d0 <GameCore::AI::Operation::OperationTeam::MatchUnitsForFormation(GameCore::UnitAITypes, GameCore::UnitAITypes, GameCore::UnitAITypes, GameCore::UnitAITypes)@plt>
    0x215d8a7: mov    ebx,eax
    0x215d8a9: jmp    215d8ff
    0x215d8ab: mov    rdi,r14
    0x215d8ae: call   1e647f0 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::edit()@plt>
    0x215d8b3: mov    rbx,rax
    0x215d8b6: mov    rdi,rbx
    0x215d8b9: call   1e49480 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215d8be: mov    rbp,rax
    0x215d8c1: mov    rdi,rbx
    0x215d8c4: call   1e952e0 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215d8c9: mov    r14,rax
    0x215d8cc: mov    bl,0x1
    0x215d8ce: cmp    rbp,r14
    0x215d8d1: je     215d8ff
    0x215d8d3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x215d8e0: mov    rdi,rbp
    0x215d8e3: mov    esi,r15d
    0x215d8e6: mov    edx,r13d
    0x215d8e9: mov    ecx,r12d
    0x215d8ec: call   1f265d0 <GameCore::AI::Operation::OperationTeam::MatchUnitsForFormation(GameCore::UnitAITypes, GameCore::UnitAITypes, GameCore::UnitAITypes, GameCore::UnitAITypes)@plt>
    0x215d8f1: and    bl,al
    0x215d8f3: add    rbp,0x118
    0x215d8fa: cmp    r14,rbp
    0x215d8fd: jne    215d8e0
    0x215d8ff: mov    eax,ebx
    0x215d901: add    rsp,0x38
    0x215d905: pop    rbx
    0x215d906: pop    r12
    0x215d908: pop    r13
    0x215d90a: pop    r14
    0x215d90c: pop    r15
    0x215d90e: pop    rbp
    0x215d90f: ret
    */
    throw "TODO: reconstruct 0x215d620";
}
// XP2 pending 0x215dd70
bool GameCore::AI::Operation::Operation::DoesUnitNeedFormation(GameCore::IDType unit, GameCore::IDType & partner, GameCore::PlotCoord & location) const {
    /* XP2 assembly
    0x215dd70: push   rbp
    0x215dd71: push   r15
    0x215dd73: push   r14
    0x215dd75: push   r12
    0x215dd77: push   rbx
    0x215dd78: mov    r14,rcx
    0x215dd7b: mov    r15,rdx
    0x215dd7e: mov    r12d,esi
    0x215dd81: mov    rbp,rdi
    0x215dd84: add    rbp,0x158
    0x215dd8b: mov    rdi,rbp
    0x215dd8e: call   1f74ed0 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x215dd93: mov    rbx,rax
    0x215dd96: mov    rdi,rbp
    0x215dd99: call   1f78920 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x215dd9e: mov    rbp,rax
    0x215dda1: cmp    rbx,rbp
    0x215dda4: je     215ddd1
    0x215dda6: cs nop WORD PTR [rax+rax*1+0x0]
    0x215ddb0: mov    rdi,rbx
    0x215ddb3: mov    esi,r12d
    0x215ddb6: mov    rdx,r15
    0x215ddb9: mov    rcx,r14
    0x215ddbc: call   1f781e0 <GameCore::AI::Operation::OperationTeam::DoesUnitNeedFormation(unsigned int, unsigned int&, GameCore::PlotCoord&) const@plt>
    0x215ddc1: test   al,al
    0x215ddc3: jne    215ddd5
    0x215ddc5: add    rbx,0x118
    0x215ddcc: cmp    rbp,rbx
    0x215ddcf: jne    215ddb0
    0x215ddd1: xor    eax,eax
    0x215ddd3: jmp    215ddd7
    0x215ddd5: mov    al,0x1
    0x215ddd7: pop    rbx
    0x215ddd8: pop    r12
    0x215ddda: pop    r14
    0x215dddc: pop    r15
    0x215ddde: pop    rbp
    0x215dddf: ret
    */
    throw "TODO: reconstruct 0x215dd70";
}
// XP2 pending 0x214ee50
int GameCore::AI::Operation::Operation::GetCombatStrength() const {
    /* XP2 assembly
    0x214ee50: mov    eax,DWORD PTR [rdi+0x228]
    0x214ee56: ret
    */
    throw "TODO: reconstruct 0x214ee50";
}
// XP2 pending 0x2702cf0
int GameCore::AI::Operation::Operation::GetTargetStrength() const {
    /* XP2 assembly
    0x2702cf0: mov    eax,DWORD PTR [rdi+0x240]
    0x2702cf6: ret
    */
    throw "TODO: reconstruct 0x2702cf0";
}
// XP2 pending 0x2702c80
bool GameCore::AI::Operation::Operation::HasBackupTarget() const {
    /* XP2 assembly
    0x2702c80: push   rbx
    0x2702c81: mov    rbx,rdi
    0x2702c84: lea    rdi,[rbx+0x1e8]
    0x2702c8b: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2702c90: test   al,al
    0x2702c92: je     2702ca5
    0x2702c94: mov    eax,DWORD PTR [rbx+0x1e4]
    0x2702c9a: cmp    eax,DWORD PTR [rbx+0x184]
    0x2702ca0: sete   al
    0x2702ca3: jmp    2702ca7
    0x2702ca5: xor    eax,eax
    0x2702ca7: pop    rbx
    0x2702ca8: ret
    */
    throw "TODO: reconstruct 0x2702c80";
}
// XP2 pending 0x26e6170
void GameCore::AI::Operation::Operation::ForceTargetSwitch() {
    /* XP2 assembly
    0x26e6170: push   rax
    0x26e6171: mov    BYTE PTR [rsp+0x7],0x1
    0x26e6176: add    rdi,0x200
    0x26e617d: lea    rsi,[rsp+0x7]
    0x26e6182: call   1f1ff10 <FAutoVariable<bool, GameCore::AI::Operation::Operation>::operator=(bool&&)@plt>
    0x26e6187: pop    rax
    0x26e6188: ret
    */
    throw "TODO: reconstruct 0x26e6170";
}
// XP2 pending 0x2163230
void GameCore::AI::Operation::Operation::SwitchToBackupTarget() {
    /* XP2 assembly
    0x2163230: push   rbp
    0x2163231: push   r15
    0x2163233: push   r14
    0x2163235: push   r13
    0x2163237: push   r12
    0x2163239: push   rbx
    0x216323a: sub    rsp,0x18
    0x216323e: mov    r15,rdi
    0x2163241: lea    rbx,[r15+0x1e8]
    0x2163248: mov    rdi,rbx
    0x216324b: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2163250: test   al,al
    0x2163252: je     2163367
    0x2163258: lea    rsi,[r15+0x1e0]
    0x216325f: lea    r14,[r15+0x170]
    0x2163266: mov    ebp,DWORD PTR [r15+0x180]
    0x216326d: mov    rdi,r14
    0x2163270: call   1f2b050 <void CopyAssignment<GameCore::AI::Operation::OperationTarget, FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation> >(FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>&, GameCore::AI::Operation::OperationTarget const&)@plt>
    0x2163275: mov    rdi,r14
    0x2163278: call   1f5fcb0 <FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::edit()@plt>
    0x216327d: mov    DWORD PTR [rax],ebp
    0x216327f: mov    eax,DWORD PTR [r15+0x184]
    0x2163286: mov    rcx,QWORD PTR [rip+0x19b0e8b]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x216328d: cmp    eax,DWORD PTR [rcx]
    0x216328f: je     216329c
    0x2163291: mov    rcx,QWORD PTR [rip+0x19a7ad0]        # 3b0ad68 <GameCore::AI::TARGET_ENEMY_PASSIVE_DISTRICT-0xf5b38>
    0x2163298: cmp    eax,DWORD PTR [rcx]
    0x216329a: jne    21632da
    0x216329c: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21632a1: mov    rcx,QWORD PTR [rax]
    0x21632a4: mov    rdi,rax
    0x21632a7: mov    rsi,rbx
    0x21632aa: call   QWORD PTR [rcx+0x78]
    0x21632ad: mov    rcx,QWORD PTR [rax]
    0x21632b0: mov    rdi,rax
    0x21632b3: call   QWORD PTR [rcx+0x38]
    0x21632b6: lea    rbx,[rsp+0x10]
    0x21632bb: mov    rdi,rbx
    0x21632be: mov    rsi,rax
    0x21632c1: call   1e09c10 <GameCore::Map::Plot::CityAttributes::GetDistrict() const@plt>
    0x21632c6: mov    rdi,r14
    0x21632c9: call   1f5fcb0 <FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::edit()@plt>
    0x21632ce: lea    rdi,[rax+0x18]
    0x21632d2: mov    rsi,rbx
    0x21632d5: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x21632da: lea    rdi,[r15+0x148]
    0x21632e1: call   1e647f0 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::edit()@plt>
    0x21632e6: mov    r14,rax
    0x21632e9: mov    rdi,r14
    0x21632ec: call   1e49480 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21632f1: mov    rbx,rax
    0x21632f4: mov    rdi,r14
    0x21632f7: call   1e952e0 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21632fc: mov    r14,rax
    0x21632ff: cmp    rbx,r14
    0x2163302: je     216334e
    0x2163304: lea    r12,[r15+0x188]
    0x216330b: lea    r13,[r15+0x190]
    0x2163312: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2163320: mov    rdi,rbx
    0x2163323: mov    rsi,r12
    0x2163326: call   1ef6290 <GameCore::AI::Operation::OperationTeam::SetTargetPoint(GameCore::PlotCoord const&)@plt>
    0x216332b: mov    rdi,r13
    0x216332e: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2163333: test   al,al
    0x2163335: je     2163342
    0x2163337: mov    rdi,rbx
    0x216333a: mov    rsi,r13
    0x216333d: call   1f3dfa0 <GameCore::AI::Operation::OperationTeam::SetRallyPoint(GameCore::PlotCoord const&)@plt>
    0x2163342: add    rbx,0x118
    0x2163349: cmp    r14,rbx
    0x216334c: jne    2163320
    0x216334e: mov    BYTE PTR [rsp+0xf],0x0
    0x2163353: add    r15,0x200
    0x216335a: lea    rsi,[rsp+0xf]
    0x216335f: mov    rdi,r15
    0x2163362: call   1f1ff10 <FAutoVariable<bool, GameCore::AI::Operation::Operation>::operator=(bool&&)@plt>
    0x2163367: add    rsp,0x18
    0x216336b: pop    rbx
    0x216336c: pop    r12
    0x216336e: pop    r13
    0x2163370: pop    r14
    0x2163372: pop    r15
    0x2163374: pop    rbp
    0x2163375: ret
    */
    throw "TODO: reconstruct 0x2163230";
}
// XP2 pending 0x2163470
bool GameCore::AI::Operation::Operation::IsTargetValid(bool checkForBlocked) const {
    /* XP2 assembly
    0x2163470: push   rbp
    0x2163471: push   r15
    0x2163473: push   r14
    0x2163475: push   r13
    0x2163477: push   r12
    0x2163479: push   rbx
    0x216347a: sub    rsp,0xfe8
    0x2163481: mov    r12d,esi
    0x2163484: mov    r15,rdi
    0x2163487: mov    eax,DWORD PTR [r15+0x184]
    0x216348e: mov    rcx,QWORD PTR [rip+0x19b0c83]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x2163495: cmp    eax,DWORD PTR [rcx]
    0x2163497: jne    216355f
    0x216349d: lea    rdi,[r15+0x198]
    0x21634a4: call   1e5fb60 <GameCore::City::CManager::EditDistrict(GameCore::Player::ComponentID const&)@plt>
    0x21634a9: mov    r12,rax
    0x21634ac: test   r12,r12
    0x21634af: je     2163866
    0x21634b5: mov    rdi,r12
    0x21634b8: call   1e8ff30 <GameCore::District::Instance::GetCity() const@plt>
    0x21634bd: lea    rbx,[rsp+0x40]
    0x21634c2: mov    rdi,rbx
    0x21634c5: mov    rsi,rax
    0x21634c8: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x21634cd: lea    rdi,[rsp+0x30]
    0x21634d2: mov    rsi,rbx
    0x21634d5: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x21634da: mov    rdi,QWORD PTR [r15+0x98]
    0x21634e1: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x21634e6: mov    rdi,rax
    0x21634e9: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x21634ee: mov    rdi,rax
    0x21634f1: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x21634f6: mov    rbp,rax
    0x21634f9: mov    rdi,rbp
    0x21634fc: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2163501: mov    rbx,rax
    0x2163504: mov    rdi,rbp
    0x2163507: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x216350c: mov    rbp,rax
    0x216350f: cmp    rbx,rbp
    0x2163512: je     2163866
    0x2163518: lea    r14,[rsp+0x38]
    0x216351d: lea    r13,[rsp+0x30]
    0x2163522: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2163530: mov    rdi,r14
    0x2163533: mov    rsi,rbx
    0x2163536: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x216353b: mov    rdi,r14
    0x216353e: mov    rsi,r13
    0x2163541: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x2163546: test   al,al
    0x2163548: jne    216387e
    0x216354e: add    rbx,0xe0
    0x2163555: cmp    rbp,rbx
    0x2163558: jne    2163530
    0x216355a: jmp    2163866
    0x216355f: mov    rcx,QWORD PTR [rip+0x19b85ea]        # 3b1bb50 <GameCore::AI::TARGET_ALLY_SUPPORT-0xe4d84>
    0x2163566: cmp    eax,DWORD PTR [rcx]
    0x2163568: jne    2163685
    0x216356e: lea    r13,[r15+0x188]
    0x2163575: mov    rdi,r13
    0x2163578: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x216357d: test   al,al
    0x216357f: je     2163866
    0x2163585: mov    rdi,QWORD PTR [r15+0x98]
    0x216358c: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2163591: mov    rdi,rax
    0x2163594: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x2163599: mov    r14,rax
    0x216359c: lea    rbp,[rsp+0x40]
    0x21635a1: mov    rdi,rbp
    0x21635a4: call   1effc20 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21635a9: mov    esi,DWORD PTR [r15+0x180]
    0x21635b0: mov    ecx,0x6
    0x21635b5: mov    r9d,0xa
    0x21635bb: mov    rdi,r14
    0x21635be: mov    rdx,r13
    0x21635c1: mov    r8,rbp
    0x21635c4: push   0x0
    0x21635c6: push   0x2
    0x21635c8: call   1e7c6f0 <GameCore::AI::CivKnowledge::GetArmyAt(GameCore::PlayerTypes, GameCore::PlotCoord const&, unsigned int, Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >&, int, unsigned int, bool) const@plt>
    0x21635cd: add    rsp,0x10
    0x21635d1: test   eax,eax
    0x21635d3: jle    21639e9
    0x21635d9: mov    rdi,QWORD PTR [r15+0x98]
    0x21635e0: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21635e5: mov    esi,DWORD PTR [r15+0x180]
    0x21635ec: mov    rdi,rax
    0x21635ef: call   1fb9230 <GameCore::Player::Diplomacy::HasAllied(GameCore::PlayerTypes) const@plt>
    0x21635f4: test   al,al
    0x21635f6: je     2163979
    0x21635fc: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2163601: mov    rdi,rax
    0x2163604: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x2163609: mov    rbx,rax
    0x216360c: mov    rdi,rbx
    0x216360f: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2163614: mov    rbp,rax
    0x2163617: mov    rdi,rbx
    0x216361a: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x216361f: mov    r12,rax
    0x2163622: cmp    rbp,r12
    0x2163625: je     21639e9
    0x216362b: lea    rbx,[rsp+0x40]
    0x2163630: mov    rdi,QWORD PTR [r15+0x98]
    0x2163637: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x216363c: mov    esi,DWORD PTR [rbp+0x0]
    0x216363f: mov    rdi,rax
    0x2163642: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2163647: test   al,al
    0x2163649: je     2163677
    0x216364b: mov    esi,DWORD PTR [rbp+0x0]
    0x216364e: mov    ecx,0x6
    0x2163653: mov    r9d,0xa
    0x2163659: mov    rdi,r14
    0x216365c: mov    rdx,r13
    0x216365f: mov    r8,rbx
    0x2163662: push   0x0
    0x2163664: push   0x2
    0x2163666: call   1e7c6f0 <GameCore::AI::CivKnowledge::GetArmyAt(GameCore::PlayerTypes, GameCore::PlotCoord const&, unsigned int, Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >&, int, unsigned int, bool) const@plt>
    0x216366b: add    rsp,0x10
    0x216366f: test   eax,eax
    0x2163671: jg     2163c15
    0x2163677: add    rbp,0x4
    0x216367b: cmp    r12,rbp
    0x216367e: jne    2163630
    0x2163680: jmp    21639e9
    0x2163685: mov    rcx,QWORD PTR [rip+0x19b992c]        # 3b1cfb8 <GameCore::AI::TARGET_SETTLE_LOCATION-0xe3914>
    0x216368c: cmp    eax,DWORD PTR [rcx]
    0x216368e: jne    21637ea
    0x2163694: mov    rdi,QWORD PTR [r15+0x98]
    0x216369b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21636a0: mov    edi,eax
    0x21636a2: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x21636a7: mov    r14,rax
    0x21636aa: lea    rbx,[r15+0x188]
    0x21636b1: mov    rdi,rbx
    0x21636b4: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x21636b9: test   al,al
    0x21636bb: je     2163866
    0x21636c1: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21636c6: mov    rcx,QWORD PTR [rax]
    0x21636c9: mov    rdi,rax
    0x21636cc: mov    rsi,rbx
    0x21636cf: call   QWORD PTR [rcx+0x78]
    0x21636d2: mov    rbp,rax
    0x21636d5: test   rbp,rbp
    0x21636d8: je     21639fb
    0x21636de: mov    rdi,QWORD PTR [r15+0x98]
    0x21636e5: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21636ea: mov    r13d,eax
    0x21636ed: lea    rdi,[rsp+0x40]
    0x21636f2: mov    rsi,rbp
    0x21636f5: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x21636fa: mov    edi,r13d
    0x21636fd: lea    rsi,[rsp+0x40]
    0x2163702: call   1ec0cc0 <GameCore::City::Placement::IsValidFoundLocation(GameCore::PlayerTypes, GameCore::PlotCoord const&)@plt>
    0x2163707: test   eax,eax
    0x2163709: je     2163866
    0x216370f: mov    rdi,r14
    0x2163712: mov    rsi,rbx
    0x2163715: call   1f16c10 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    0x216371a: mov    r14b,0x1
    0x216371d: test   rbp,rbp
    0x2163720: je     2163869
    0x2163726: test   al,al
    0x2163728: je     2163869
    0x216372e: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2163733: mov    rcx,QWORD PTR [rax]
    0x2163736: mov    rdi,rax
    0x2163739: call   QWORD PTR [rcx+0xc0]
    0x216373f: mov    rbp,rax
    0x2163742: mov    rdi,rbp
    0x2163745: mov    rsi,rbx
    0x2163748: call   1f0c200 <GameCore::Map::UnitContainer::GetUnitCount(GameCore::PlotCoord const&) const@plt>
    0x216374d: test   eax,eax
    0x216374f: jle    2163a06
    0x2163755: xor    edx,edx
    0x2163757: mov    rdi,rbp
    0x216375a: mov    rsi,rbx
    0x216375d: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x2163762: mov    rbx,rax
    0x2163765: mov    rdi,rbx
    0x2163768: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x216376d: mov    rbp,rax
    0x2163770: mov    rdi,rbx
    0x2163773: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2163778: mov    r14,rax
    0x216377b: cmp    rbp,r14
    0x216377e: je     2163a06
    0x2163784: lea    rbx,[rsp+0x40]
    0x2163789: mov    rdi,rbx
    0x216378c: mov    rsi,rbp
    0x216378f: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2163794: mov    rdi,rbx
    0x2163797: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x216379c: mov    rbx,rax
    0x216379f: mov    rdi,QWORD PTR [r15+0x98]
    0x21637a6: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21637ab: mov    r13d,eax
    0x21637ae: mov    rdi,rbx
    0x21637b1: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x21637b6: cmp    r13d,eax
    0x21637b9: je     21637dc
    0x21637bb: mov    r13,QWORD PTR [r15+0x98]
    0x21637c2: mov    rdi,rbx
    0x21637c5: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x21637ca: mov    rdi,r13
    0x21637cd: mov    esi,eax
    0x21637cf: call   1f09ab0 <GameCore::Player::Instance::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x21637d4: test   al,al
    0x21637d6: je     2163c1d
    0x21637dc: add    rbp,0x8
    0x21637e0: cmp    r14,rbp
    0x21637e3: jne    2163784
    0x21637e5: jmp    2163a06
    0x21637ea: mov    rcx,QWORD PTR [rip+0x19a6847]        # 3b0a038 <GameCore::AI::TARGET_BARBARIAN_CAMP-0xf6870>
    0x21637f1: cmp    eax,DWORD PTR [rcx]
    0x21637f3: jne    2163956
    0x21637f9: mov    rdi,QWORD PTR [r15+0x98]
    0x2163800: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2163805: mov    rdi,rax
    0x2163808: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x216380d: mov    rdi,rax
    0x2163810: call   1f0de70 <GameCore::AI::CivKnowledge::GetKnownBarbCamps() const@plt>
    0x2163815: mov    rbp,rax
    0x2163818: mov    rdi,rbp
    0x216381b: call   1f9bba0 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2163820: mov    rbx,rax
    0x2163823: mov    rdi,rbp
    0x2163826: call   1f75e40 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x216382b: mov    rbp,rax
    0x216382e: cmp    rbx,rbp
    0x2163831: je     2163866
    0x2163833: add    r15,0x188
    0x216383a: xor    r14d,r14d
    0x216383d: nop    DWORD PTR [rax]
    0x2163840: mov    rdi,rbx
    0x2163843: call   1fb33f0 <GameCore::AI::BarbarianKnowledge::GetLocation() const@plt>
    0x2163848: mov    rdi,rax
    0x216384b: mov    rsi,r15
    0x216384e: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x2163853: test   al,al
    0x2163855: jne    2163a06
    0x216385b: add    rbx,0x10
    0x216385f: cmp    rbp,rbx
    0x2163862: jne    2163840
    0x2163864: jmp    2163869
    0x2163866: xor    r14d,r14d
    0x2163869: mov    eax,r14d
    0x216386c: add    rsp,0xfe8
    0x2163873: pop    rbx
    0x2163874: pop    r12
    0x2163876: pop    r13
    0x2163878: pop    r14
    0x216387a: pop    r15
    0x216387c: pop    rbp
    0x216387d: ret
    0x216387e: mov    rdi,rbx
    0x2163881: call   1e75fb0 <GameCore::AI::CityKnowledge::GetNumDefenses() const@plt>
    0x2163886: mov    ebp,eax
    0x2163888: mov    rdi,rbx
    0x216388b: call   1e834b0 <GameCore::AI::CityKnowledge::GetNumDefensiveDistricts() const@plt>
    0x2163890: mov    r14b,0x1
    0x2163893: cmp    ebp,eax
    0x2163895: jle    2163869
    0x2163897: cmp    DWORD PTR [r15+0xdc],0x1
    0x216389f: je     2163869
    0x21638a1: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x21638a6: mov    rdi,rax
    0x21638a9: call   1f52320 <GameCore::Game::GlobalParameters::COMBAT_HEAL_CITY_GARRISON() const@plt>
    0x21638ae: mov    r14d,eax
    0x21638b1: lea    rbx,[rsp+0x40]
    0x21638b6: mov    rdi,rbx
    0x21638b9: call   1f47560 <GameCore::Combat::Results::Results()@plt>
    0x21638be: mov    esi,0x1
    0x21638c3: mov    rdi,rbx
    0x21638c6: mov    rdx,r12
    0x21638c9: call   1e9a570 <GameCore::Combat::Results::SetDistrict(GameCore::Combat::CombatMemberTypes, GameCore::District::Instance*)@plt>
    0x21638ce: mov    rdi,r12
    0x21638d1: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x21638d6: mov    ebx,eax
    0x21638d8: mov    edi,ebx
    0x21638da: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x21638df: mov    rdi,rax
    0x21638e2: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21638e7: cmp    ebx,0xffffffff
    0x21638ea: je     2163a0e
    0x21638f0: mov    edi,ebx
    0x21638f2: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x21638f7: mov    rbx,rax
    0x21638fa: mov    rdi,rbx
    0x21638fd: call   1f2c450 <GameCore::Player::Instance::IsFreeCities() const@plt>
    0x2163902: test   al,al
    0x2163904: je     2163a17
    0x216390a: mov    rdi,r12
    0x216390d: call   1f6bb70 <GameCore::District::Instance::IsDefensible() const@plt>
    0x2163912: test   al,al
    0x2163914: je     2163a0e
    0x216391a: mov    rdi,r12
    0x216391d: call   1e8ff30 <GameCore::District::Instance::GetCity() const@plt>
    0x2163922: mov    rbp,rax
    0x2163925: call   1e606c0 <GameCore::FreeCities::Manager::Get()@plt>
    0x216392a: mov    rbx,rax
    0x216392d: mov    rdi,rbp
    0x2163930: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2163935: mov    rdi,rbx
    0x2163938: mov    rsi,rax
    0x216393b: call   1fa18b0 <GameCore::FreeCities::Manager::GetFreeCityAt(GameCore::PlotCoord const&) const@plt>
    0x2163940: test   rax,rax
    0x2163943: je     2163a0e
    0x2163949: mov    rdi,rax
    0x216394c: call   1fb8ce8 <GameCore::FreeCities::Instance::GetUrbanDefenses() const@plt>
    0x2163951: jmp    2163a27
    0x2163956: mov    rcx,QWORD PTR [rip+0x19bc6eb]        # 3b20048 <GameCore::AI::TARGET_SCRIPT_SUPPLIED-0xe0898>
    0x216395d: mov    r14b,0x1
    0x2163960: cmp    eax,DWORD PTR [rcx]
    0x2163962: je     2163869
    0x2163968: mov    rcx,QWORD PTR [rip+0x19a3db9]        # 3b07728 <GameCore::AI::TARGET_DISASTER_CAPABLE-0xf91bc>
    0x216396f: cmp    eax,DWORD PTR [rcx]
    0x2163971: sete   al
    0x2163974: jmp    216386c
    0x2163979: mov    rdi,QWORD PTR [r15+0x98]
    0x2163980: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2163985: mov    esi,DWORD PTR [r15+0x180]
    0x216398c: mov    rdi,rax
    0x216398f: call   1f5daf0 <GameCore::Player::Diplomacy::IsFightingAnyJointWarWith(GameCore::PlayerTypes) const@plt>
    0x2163994: test   al,al
    0x2163996: je     21639e9
    0x2163998: call   1f58e90 <GameCore::Game::DiplomaticRelations::Get()@plt>
    0x216399d: mov    rbp,rax
    0x21639a0: mov    rdi,QWORD PTR [r15+0x98]
    0x21639a7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21639ac: mov    edx,DWORD PTR [r15+0x180]
    0x21639b3: mov    rdi,rbp
    0x21639b6: mov    esi,eax
    0x21639b8: call   1ed95a0 <GameCore::Game::DiplomaticRelations::GetJointWarTarget(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x21639bd: lea    r8,[rsp+0x40]
    0x21639c2: mov    ecx,0x6
    0x21639c7: mov    r9d,0xa
    0x21639cd: mov    rdi,r14
    0x21639d0: mov    esi,eax
    0x21639d2: mov    rdx,r13
    0x21639d5: push   0x0
    0x21639d7: push   0x2
    0x21639d9: call   1e7c6f0 <GameCore::AI::CivKnowledge::GetArmyAt(GameCore::PlayerTypes, GameCore::PlotCoord const&, unsigned int, Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >&, int, unsigned int, bool) const@plt>
    0x21639de: add    rsp,0x10
    0x21639e2: mov    r14b,0x1
    0x21639e5: test   eax,eax
    0x21639e7: jg     21639ec
    0x21639e9: xor    r14d,r14d
    0x21639ec: lea    rdi,[rsp+0x40]
    0x21639f1: call   1e45000 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21639f6: jmp    2163869
    0x21639fb: mov    rdi,r14
    0x21639fe: mov    rsi,rbx
    0x2163a01: call   1f16c10 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    0x2163a06: mov    r14b,0x1
    0x2163a09: jmp    2163869
    0x2163a0e: mov    DWORD PTR [rsp],0x0
    0x2163a15: jmp    2163a2f
    0x2163a17: mov    rdi,rbx
    0x2163a1a: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2163a1f: mov    rdi,rax
    0x2163a22: call   1e1c480 <GameCore::Player::Cities::GetCityUrbanDefenses() const@plt>
    0x2163a27: test   eax,eax
    0x2163a29: setg   al
    0x2163a2c: mov    DWORD PTR [rsp],eax
    0x2163a2f: lea    rbp,[r15+0x158]
    0x2163a36: mov    rdi,rbp
    0x2163a39: call   1f74ed0 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2163a3e: mov    rbx,rax
    0x2163a41: mov    rdi,rbp
    0x2163a44: call   1f78920 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2163a49: mov    DWORD PTR [rsp+0x4],0x0
    0x2163a51: mov    QWORD PTR [rsp+0x18],rax
    0x2163a56: cmp    rbx,rax
    0x2163a59: je     2163c03
    0x2163a5f: mov    eax,r14d
    0x2163a62: sar    eax,1
    0x2163a64: mov    DWORD PTR [rsp+0x14],eax
    0x2163a68: lea    eax,[r14+r14*1]
    0x2163a6c: mov    DWORD PTR [rsp+0x10],eax
    0x2163a70: mov    DWORD PTR [rsp+0xc],0x0
    0x2163a78: mov    DWORD PTR [rsp+0x8],0x0
    0x2163a80: mov    QWORD PTR [rsp+0x20],r14
    0x2163a85: mov    rdi,rbx
    0x2163a88: call   1e68370 <GameCore::AI::Operation::OperationTeam::begin() const@plt>
    0x2163a8d: mov    rbp,rax
    0x2163a90: mov    rdi,rbx
    0x2163a93: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x2163a98: mov    r12,rax
    0x2163a9b: mov    QWORD PTR [rsp+0x28],rbx
    0x2163aa0: cmp    rbp,r12
    0x2163aa3: lea    rbx,[rsp+0x40]
    0x2163aa8: je     2163bec
    0x2163aae: mov    rdi,QWORD PTR [r15+0x98]
    0x2163ab5: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2163aba: mov    esi,DWORD PTR [rbp+0x0]
    0x2163abd: mov    rdi,rax
    0x2163ac0: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2163ac5: mov    r13,rax
    0x2163ac8: test   r13,r13
    0x2163acb: je     2163bdf
    0x2163ad1: mov    rdi,r13
    0x2163ad4: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2163ad9: test   al,al
    0x2163adb: jne    2163bdf
    0x2163ae1: cmp    BYTE PTR [rsp],0x0
    0x2163ae5: jne    2163b3a
    0x2163ae7: mov    rdi,r13
    0x2163aea: call   1ec88e0 <GameCore::Unit::Instance::GetCombatModifiers() const@plt>
    0x2163aef: mov    rdi,rax
    0x2163af2: call   1e0a7b0 <GameCore::Unit::CombatModifiers::IsBypassWalls() const@plt>
    0x2163af7: mov    r14b,0x1
    0x2163afa: test   al,al
    0x2163afc: jne    2163c06
    0x2163b02: mov    rdi,r13
    0x2163b05: call   1ec88e0 <GameCore::Unit::Instance::GetCombatModifiers() const@plt>
    0x2163b0a: mov    rdi,rax
    0x2163b0d: call   1f3ed80 <GameCore::Unit::CombatModifiers::IsEnableWallAttack() const@plt>
    0x2163b12: test   al,al
    0x2163b14: jne    2163c06
    0x2163b1a: mov    rdi,r13
    0x2163b1d: call   1e3e4a0 <GameCore::Unit::Instance::HasAnyBypassWallsPromotionClass() const@plt>
    0x2163b22: test   al,al
    0x2163b24: jne    2163c06
    0x2163b2a: mov    rdi,r13
    0x2163b2d: call   1e2cf10 <GameCore::Unit::Instance::HasAnyEnableWallAttackPromotionClass() const@plt>
    0x2163b32: test   al,al
    0x2163b34: jne    2163c06
    0x2163b3a: xor    esi,esi
    0x2163b3c: mov    rdi,rbx
    0x2163b3f: mov    rdx,r13
    0x2163b42: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x2163b47: mov    rdi,rbx
    0x2163b4a: call   1ea7a40 <GameCore::Combat::Manager::SetCombatTypeFromMembers(GameCore::Combat::Results*)@plt>
    0x2163b4f: mov    esi,0x40
    0x2163b54: mov    rdi,rbx
    0x2163b57: call   1eb4240 <GameCore::Combat::Manager::AddSupportMembers(GameCore::Combat::Results*, unsigned int)@plt>
    0x2163b5c: mov    esi,0x1
    0x2163b61: mov    edx,0x1
    0x2163b66: mov    rdi,rbx
    0x2163b69: call   1f58060 <GameCore::Combat::Manager::GenerateCombatResults(GameCore::Combat::Results*, bool, bool)@plt>
    0x2163b6e: mov    esi,0x1
    0x2163b73: mov    rdi,rbx
    0x2163b76: call   1f16c50 <GameCore::Combat::Results::GetDamageTo(GameCore::Combat::CombatMemberTypes) const@plt>
    0x2163b7b: mov    rdi,rbx
    0x2163b7e: mov    ebx,eax
    0x2163b80: mov    r13,QWORD PTR [rsp+0x20]
    0x2163b85: mov    esi,0x1
    0x2163b8a: call   1e0cec0 <GameCore::Combat::Results::GetDefenseDamageTo(GameCore::Combat::CombatMemberTypes) const@plt>
    0x2163b8f: mov    r14b,0x1
    0x2163b92: cmp    ebx,r13d
    0x2163b95: jge    2163c06
    0x2163b97: cmp    eax,r13d
    0x2163b9a: jge    2163c06
    0x2163b9c: mov    esi,DWORD PTR [rsp+0x8]
    0x2163ba0: add    esi,ebx
    0x2163ba2: mov    edx,DWORD PTR [rsp+0xc]
    0x2163ba6: add    edx,eax
    0x2163ba8: mov    ecx,DWORD PTR [rsp+0x14]
    0x2163bac: cmp    ebx,ecx
    0x2163bae: mov    DWORD PTR [rsp+0xc],edx
    0x2163bb2: mov    DWORD PTR [rsp+0x8],esi
    0x2163bb6: jge    2163bce
    0x2163bb8: cmp    eax,ecx
    0x2163bba: jge    2163bce
    0x2163bbc: cmp    esi,r13d
    0x2163bbf: lea    rbx,[rsp+0x40]
    0x2163bc4: jg     2163c06
    0x2163bc6: cmp    edx,DWORD PTR [rsp+0x10]
    0x2163bca: jle    2163bdf
    0x2163bcc: jmp    2163c06
    0x2163bce: cmp    DWORD PTR [rsp+0x4],0x0
    0x2163bd3: lea    rbx,[rsp+0x40]
    0x2163bd8: jg     2163c06
    0x2163bda: add    DWORD PTR [rsp+0x4],0x1
    0x2163bdf: add    rbp,0x4
    0x2163be3: cmp    r12,rbp
    0x2163be6: jne    2163aae
    0x2163bec: mov    rbx,QWORD PTR [rsp+0x28]
    0x2163bf1: add    rbx,0x118
    0x2163bf8: cmp    rbx,QWORD PTR [rsp+0x18]
    0x2163bfd: jne    2163a85
    0x2163c03: xor    r14d,r14d
    0x2163c06: lea    rdi,[rsp+0x40]
    0x2163c0b: call   1f904e0 <GameCore::Combat::Results::~Results()@plt>
    0x2163c10: jmp    2163869
    0x2163c15: mov    r14b,0x1
    0x2163c18: jmp    21639ec
    0x2163c1d: xor    r14d,r14d
    0x2163c20: cmp    DWORD PTR [r15+0x1c8],0x2
    0x2163c28: jg     2163869
    0x2163c2e: test   r12b,r12b
    0x2163c31: je     2163a06
    0x2163c37: jmp    2163869
    0x2163c3c: jmp    2163c58
    0x2163c3e: jmp    2163c58
    0x2163c40: jmp    2163c58
    0x2163c42: jmp    2163c58
    0x2163c44: jmp    2163c58
    0x2163c46: jmp    2163c58
    0x2163c48: jmp    2163c58
    0x2163c4a: jmp    2163c67
    0x2163c4c: jmp    2163c67
    0x2163c4e: jmp    2163c67
    0x2163c50: jmp    2163c58
    0x2163c52: jmp    2163c58
    0x2163c54: jmp    2163c58
    0x2163c56: jmp    2163c58
    0x2163c58: mov    rbx,rax
    0x2163c5b: lea    rdi,[rsp+0x40]
    0x2163c60: call   1f904e0 <GameCore::Combat::Results::~Results()@plt>
    0x2163c65: jmp    2163c74
    0x2163c67: mov    rbx,rax
    0x2163c6a: lea    rdi,[rsp+0x40]
    0x2163c6f: call   1e45000 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2163c74: mov    rdi,rbx
    0x2163c77: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2163470";
}
// XP2 pending 0x214f610
FAutoArchive & GameCore::AI::Operation::Operation::GetAutoArchive() {
    /* XP2 assembly
    0x214f610: mov    rax,rdi
    0x214f613: ret
    */
    throw "TODO: reconstruct 0x214f610";
}
// XP2 pending 0x215c970
AutoVariableString GameCore::AI::Operation::Operation::toString() const {
    /* XP2 assembly
    0x215c970: push   rbp
    0x215c971: push   r15
    0x215c973: push   r14
    0x215c975: push   r13
    0x215c977: push   r12
    0x215c979: push   rbx
    0x215c97a: sub    rsp,0x18
    0x215c97e: mov    r15,rsi
    0x215c981: mov    rbx,rdi
    0x215c984: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x215c989: mov    esi,0x40
    0x215c98e: mov    QWORD PTR [rsp+0x8],rbx
    0x215c993: mov    rdi,rbx
    0x215c996: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x215c99b: lea    rdi,[r15+0xb0]
    0x215c9a2: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x215c9a7: mov    rdx,rax
    0x215c9aa: mov    ecx,DWORD PTR [r15+0x180]
    0x215c9b1: mov    r8d,DWORD PTR [r15+0x188]
    0x215c9b8: mov    r9d,DWORD PTR [r15+0x18c]
    0x215c9bf: mov    r10d,DWORD PTR [r15+0x228]
    0x215c9c6: mov    ebx,DWORD PTR [r15+0x258]
    0x215c9cd: mov    ebp,DWORD PTR [r15+0x240]
    0x215c9d4: sub    rsp,0x8
    0x215c9d8: lea    rsi,[rip+0xccff8a]        # 2e2c969 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x509>
    0x215c9df: mov    eax,0x0
    0x215c9e4: mov    rdi,QWORD PTR [rsp+0x10]
    0x215c9e9: push   rbp
    0x215c9ea: push   rbx
    0x215c9eb: push   r10
    0x215c9ed: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x215c9f2: add    rsp,0x20
    0x215c9f6: cmp    BYTE PTR [r15+0x288],0x0
    0x215c9fe: lea    rax,[rip+0xca12b3]        # 2dfdcb8 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x188>
    0x215ca05: lea    rbx,[rip+0xca11d4]        # 2dfdbe0 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xb0>
    0x215ca0c: cmove  rbx,rax
    0x215ca10: mov    r14d,DWORD PTR [r15+0x1e8]
    0x215ca17: mov    r13d,DWORD PTR [r15+0x1ec]
    0x215ca1e: lea    rdi,[r15+0x2a8]
    0x215ca25: call   1eb6390 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215ca2a: mov    r12d,eax
    0x215ca2d: lea    rdi,[r15+0x2c0]
    0x215ca34: call   1f93a60 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215ca39: mov    ebp,eax
    0x215ca3b: sub    rsp,0x8
    0x215ca3f: lea    rsi,[rip+0xccff66]        # 2e2c9ac <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x54c>
    0x215ca46: xor    eax,eax
    0x215ca48: mov    rdi,QWORD PTR [rsp+0x10]
    0x215ca4d: mov    rdx,rbx
    0x215ca50: mov    ecx,r14d
    0x215ca53: mov    r8d,r13d
    0x215ca56: mov    r9d,r12d
    0x215ca59: push   rbp
    0x215ca5a: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x215ca5f: add    rsp,0x10
    0x215ca63: add    r15,0x158
    0x215ca6a: mov    rdi,r15
    0x215ca6d: call   1f74ed0 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x215ca72: mov    rbx,rax
    0x215ca75: mov    rdi,r15
    0x215ca78: call   1f78920 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x215ca7d: mov    r15,rax
    0x215ca80: cmp    rbx,r15
    0x215ca83: je     215cb38
    0x215ca89: sub    r15,rbx
    0x215ca8c: add    rbx,0xa0
    0x215ca93: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x215caa0: cmp    BYTE PTR [rbx-0x8f],0x0
    0x215caa7: lea    r13,[rip+0xca1132]        # 2dfdbe0 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xb0>
    0x215caae: lea    rax,[rip+0xca1203]        # 2dfdcb8 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x188>
    0x215cab5: cmove  r13,rax
    0x215cab9: cmp    BYTE PTR [rbx-0x90],0x0
    0x215cac0: lea    rbp,[rip+0xcba21a]        # 2e16ce1 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x271>
    0x215cac7: lea    rax,[rip+0xca1118]        # 2dfdbe6 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xb6>
    0x215cace: cmove  rbp,rax
    0x215cad2: lea    rdi,[rbx-0x88]
    0x215cad9: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215cade: mov    r12d,eax
    0x215cae1: mov    r14d,DWORD PTR [rbx-0xc]
    0x215cae5: mov    eax,DWORD PTR [rbx-0x8]
    0x215cae8: mov    QWORD PTR [rsp+0x10],rax
    0x215caed: mov    rdi,rbx
    0x215caf0: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215caf5: mov    r10d,eax
    0x215caf8: mov    eax,0x0
    0x215cafd: mov    rdi,QWORD PTR [rsp+0x8]
    0x215cb02: lea    rsi,[rip+0xccfed5]        # 2e2c9de <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x57e>
    0x215cb09: mov    rdx,r13
    0x215cb0c: mov    rcx,rbp
    0x215cb0f: mov    r8d,r12d
    0x215cb12: mov    r9d,r14d
    0x215cb15: push   r10
    0x215cb17: push   QWORD PTR [rsp+0x18]
    0x215cb1b: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x215cb20: add    rsp,0x10
    0x215cb24: add    rbx,0x118
    0x215cb2b: add    r15,0xfffffffffffffee8
    0x215cb32: jne    215caa0
    0x215cb38: mov    rax,QWORD PTR [rsp+0x8]
    0x215cb3d: add    rsp,0x18
    0x215cb41: pop    rbx
    0x215cb42: pop    r12
    0x215cb44: pop    r13
    0x215cb46: pop    r14
    0x215cb48: pop    r15
    0x215cb4a: pop    rbp
    0x215cb4b: ret
    0x215cb4c: jmp    215cb4e
    0x215cb4e: mov    rbx,rax
    0x215cb51: mov    rdi,QWORD PTR [rsp+0x8]
    0x215cb56: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x215cb5b: mov    rdi,rbx
    0x215cb5e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x215c970";
}
// XP2 pending 0x26d7620
GameCore::AI::Operation::Operation::iterator GameCore::AI::Operation::Operation::begin() {
    /* XP2 assembly
    0x26d7620: push   rax
    0x26d7621: add    rdi,0x148
    0x26d7628: call   1e647f0 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::edit()@plt>
    0x26d762d: mov    rdi,rax
    0x26d7630: pop    rax
    0x26d7631: jmp    1e49480 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    */
    throw "TODO: reconstruct 0x26d7620";
}
// XP2 pending 0x214f340
GameCore::AI::Operation::Operation::const_iterator GameCore::AI::Operation::Operation::begin() const {
    /* XP2 assembly
    0x214f340: add    rdi,0x158
    0x214f347: jmp    1f74ed0 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    */
    throw "TODO: reconstruct 0x214f340";
}
// XP2 pending 0x26d7640
GameCore::AI::Operation::Operation::iterator GameCore::AI::Operation::Operation::end() {
    /* XP2 assembly
    0x26d7640: push   rax
    0x26d7641: add    rdi,0x148
    0x26d7648: call   1e647f0 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::edit()@plt>
    0x26d764d: mov    rdi,rax
    0x26d7650: pop    rax
    0x26d7651: jmp    1e952e0 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    */
    throw "TODO: reconstruct 0x26d7640";
}
// XP2 pending 0x214f350
GameCore::AI::Operation::Operation::const_iterator GameCore::AI::Operation::Operation::end() const {
    /* XP2 assembly
    0x214f350: add    rdi,0x158
    0x214f357: jmp    1f78920 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    */
    throw "TODO: reconstruct 0x214f350";
}
// XP2 pending 0x215dec0
void GameCore::AI::Operation::Operation::InitializeTeamDefs() {
    /* XP2 assembly
    0x215dec0: push   rbp
    0x215dec1: push   r15
    0x215dec3: push   r14
    0x215dec5: push   r13
    0x215dec7: push   r12
    0x215dec9: push   rbx
    0x215deca: push   rax
    0x215decb: mov    r15,rdi
    0x215dece: lea    rbx,[r15+0x148]
    0x215ded5: mov    rdi,rbx
    0x215ded8: call   1e647f0 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::edit()@plt>
    0x215dedd: mov    rdi,rax
    0x215dee0: call   1e6bb00 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x215dee5: mov    QWORD PTR [rsp],rbx
    0x215dee9: mov    rdi,rbx
    0x215deec: call   1e647f0 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::edit()@plt>
    0x215def1: mov    rbx,rax
    0x215def4: lea    r13,[r15+0xf8]
    0x215defb: mov    rdi,r13
    0x215defe: call   1e70ea0 <Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215df03: mov    esi,eax
    0x215df05: mov    rdi,rbx
    0x215df08: call   1f40090 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x215df0d: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x215df12: mov    rdi,rax
    0x215df15: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x215df1a: mov    rdi,rax
    0x215df1d: call   1f85450 <GameCore::AI::GlobalAi::GetOperationsSupport()@plt>
    0x215df22: mov    r12,rax
    0x215df25: mov    rdi,r13
    0x215df28: call   1e70ea0 <Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215df2d: test   eax,eax
    0x215df2f: je     215dfa9
    0x215df31: xor    ebx,ebx
    0x215df33: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x215df40: mov    rdi,r13
    0x215df43: mov    rsi,rbx
    0x215df46: call   1ebe330 <Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x215df4b: mov    esi,DWORD PTR [rax+0x14]
    0x215df4e: cmp    esi,0xffffffff
    0x215df51: je     215df62
    0x215df53: mov    rdi,r12
    0x215df56: mov    rdx,r15
    0x215df59: call   1fb3cf0 <GameCore::AI::Operation::OperationConditionFunctions::MeetsCondition(unsigned int, GameCore::AI::Operation::Operation const*)@plt>
    0x215df5e: test   al,al
    0x215df60: je     215df96
    0x215df62: mov    rdi,QWORD PTR [rsp]
    0x215df66: call   1e647f0 <FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Operation::Operation>::edit()@plt>
    0x215df6b: mov    rdi,rax
    0x215df6e: call   1ea1d10 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x215df73: mov    rbp,rax
    0x215df76: mov    r14,QWORD PTR [r15+0x98]
    0x215df7d: mov    rdi,r13
    0x215df80: mov    rsi,rbx
    0x215df83: call   1ebe330 <Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x215df88: mov    rdi,rbp
    0x215df8b: mov    rsi,r14
    0x215df8e: mov    rdx,rax
    0x215df91: call   1efc560 <GameCore::AI::Operation::OperationTeam::Initialize(GameCore::Player::Instance*, GameCore::AI::Operation::TeamDefinition const&)@plt>
    0x215df96: add    rbx,0x1
    0x215df9a: mov    rdi,r13
    0x215df9d: call   1e70ea0 <Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215dfa2: mov    eax,eax
    0x215dfa4: cmp    rbx,rax
    0x215dfa7: jb     215df40
    0x215dfa9: add    rsp,0x8
    0x215dfad: pop    rbx
    0x215dfae: pop    r12
    0x215dfb0: pop    r13
    0x215dfb2: pop    r14
    0x215dfb4: pop    r15
    0x215dfb6: pop    rbp
    0x215dfb7: ret
    */
    throw "TODO: reconstruct 0x215dec0";
}
// XP2 pending 0x215d1d0
void GameCore::AI::Operation::Operation::FillInList(GameCore::AI::Operation::OperationDefList & list) {
    /* XP2 assembly
    0x215d1d0: push   rbp
    0x215d1d1: push   r15
    0x215d1d3: push   r14
    0x215d1d5: push   r13
    0x215d1d7: push   r12
    0x215d1d9: push   rbx
    0x215d1da: sub    rsp,0x18
    0x215d1de: mov    rbp,rdi
    0x215d1e1: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x215d1e6: mov    rdi,rax
    0x215d1e9: call   1ef19a0 <GameCore::Context::Instance::GetGameplayDatabase()@plt>
    0x215d1ee: mov    rbx,rax
    0x215d1f1: mov    rax,QWORD PTR [rbx]
    0x215d1f4: lea    rsi,[rip+0xccf2ad]        # 2e2c4a8 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x48>
    0x215d1fb: mov    edx,0xffffffff
    0x215d200: mov    rdi,rbx
    0x215d203: call   QWORD PTR [rax+0x18]
    0x215d206: mov    r14,rax
    0x215d209: mov    rax,QWORD PTR [rbx]
    0x215d20c: lea    rsi,[rip+0xccf363]        # 2e2c576 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x116>
    0x215d213: mov    edx,0xffffffff
    0x215d218: mov    rdi,rbx
    0x215d21b: call   QWORD PTR [rax+0x18]
    0x215d21e: mov    r13,rax
    0x215d221: test   r14,r14
    0x215d224: je     215d4fe
    0x215d22a: test   r13,r13
    0x215d22d: je     215d510
    0x215d233: mov    rdi,rbp
    0x215d236: call   1f23ad0 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215d23b: mov    rbx,rax
    0x215d23e: mov    rdi,rbp
    0x215d241: call   1ee66f0 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215d246: cmp    rbx,rax
    0x215d249: je     215d503
    0x215d24f: mov    QWORD PTR [rsp+0x8],rax
    0x215d254: lea    rdi,[rbx+0x48]
    0x215d258: mov    r15,rdi
    0x215d25b: call   1ed77d0 <Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x215d260: mov    rax,QWORD PTR [r14]
    0x215d263: mov    rbp,QWORD PTR [rax+0x90]
    0x215d26a: mov    QWORD PTR [rsp+0x10],rbx
    0x215d26f: mov    rdi,rbx
    0x215d272: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x215d277: mov    esi,0x1
    0x215d27c: mov    ecx,0xffffffff
    0x215d281: mov    rdi,r14
    0x215d284: mov    rdx,rax
    0x215d287: call   rbp
    0x215d289: mov    rbx,r15
    0x215d28c: mov    rax,QWORD PTR [r14]
    0x215d28f: mov    rdi,r14
    0x215d292: call   QWORD PTR [rax+0x20]
    0x215d295: test   al,al
    0x215d297: je     215d4de
    0x215d29d: mov    rdi,rbx
    0x215d2a0: call   1ee40a0 <Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x215d2a5: mov    rdi,rbx
    0x215d2a8: call   1ed4ab0 <Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x215d2ad: mov    r15,rax
    0x215d2b0: mov    rax,QWORD PTR [r14]
    0x215d2b3: mov    esi,0x1
    0x215d2b8: mov    rdi,r14
    0x215d2bb: call   QWORD PTR [rax+0xf8]
    0x215d2c1: mov    DWORD PTR [r15],eax
    0x215d2c4: mov    rax,QWORD PTR [r14]
    0x215d2c7: mov    esi,0x2
    0x215d2cc: mov    rdi,r14
    0x215d2cf: call   QWORD PTR [rax+0xf8]
    0x215d2d5: mov    DWORD PTR [r15+0x4],eax
    0x215d2d9: mov    rax,QWORD PTR [r14]
    0x215d2dc: mov    esi,0x3
    0x215d2e1: mov    rdi,r14
    0x215d2e4: call   QWORD PTR [rax+0x108]
    0x215d2ea: cvtsd2ss xmm0,xmm0
    0x215d2ee: movss  DWORD PTR [r15+0x8],xmm0
    0x215d2f4: mov    rax,QWORD PTR [r14]
    0x215d2f7: mov    esi,0x4
    0x215d2fc: mov    rdi,r14
    0x215d2ff: call   QWORD PTR [rax+0x108]
    0x215d305: cvtsd2ss xmm0,xmm0
    0x215d309: movss  DWORD PTR [r15+0xc],xmm0
    0x215d30f: mov    rax,QWORD PTR [r14]
    0x215d312: mov    esi,0x5
    0x215d317: mov    rdi,r14
    0x215d31a: call   QWORD PTR [rax+0xf0]
    0x215d320: mov    BYTE PTR [r15+0x10],al
    0x215d324: mov    rax,QWORD PTR [r14]
    0x215d327: mov    esi,0x6
    0x215d32c: mov    rdi,r14
    0x215d32f: call   QWORD PTR [rax+0xe8]
    0x215d335: test   rax,rax
    0x215d338: je     215d355
    0x215d33a: mov    rax,QWORD PTR [r14]
    0x215d33d: mov    esi,0x6
    0x215d342: mov    rdi,r14
    0x215d345: call   QWORD PTR [rax+0xe8]
    0x215d34b: mov    rdi,rax
    0x215d34e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x215d353: jmp    215d35a
    0x215d355: mov    eax,0xffffffff
    0x215d35a: mov    DWORD PTR [r15+0x14],eax
    0x215d35e: add    r15,0x18
    0x215d362: mov    rdi,r15
    0x215d365: call   1f5e9e0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x215d36a: mov    rax,QWORD PTR [r13+0x0]
    0x215d36e: mov    rbp,QWORD PTR [rax+0x90]
    0x215d375: mov    rax,QWORD PTR [r14]
    0x215d378: xor    esi,esi
    0x215d37a: mov    rdi,r14
    0x215d37d: call   QWORD PTR [rax+0xe8]
    0x215d383: mov    esi,0x1
    0x215d388: mov    ecx,0xffffffff
    0x215d38d: mov    rdi,r13
    0x215d390: mov    rdx,rax
    0x215d393: call   rbp
    0x215d395: jmp    215d3a5
    0x215d397: nop    WORD PTR [rax+rax*1+0x0]
    0x215d3a0: mov    BYTE PTR [r12+0x18],al
    0x215d3a5: mov    rax,QWORD PTR [r13+0x0]
    0x215d3a9: mov    rdi,r13
    0x215d3ac: call   QWORD PTR [rax+0x20]
    0x215d3af: test   al,al
    0x215d3b1: je     215d4cf
    0x215d3b7: mov    rdi,r15
    0x215d3ba: call   1edc680 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x215d3bf: mov    rdi,r15
    0x215d3c2: call   1e3bb40 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x215d3c7: mov    r12,rax
    0x215d3ca: mov    rax,QWORD PTR [r13+0x0]
    0x215d3ce: xor    esi,esi
    0x215d3d0: mov    rdi,r13
    0x215d3d3: call   QWORD PTR [rax+0xe8]
    0x215d3d9: mov    rdi,rax
    0x215d3dc: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x215d3e1: mov    DWORD PTR [r12],eax
    0x215d3e5: mov    rax,QWORD PTR [r13+0x0]
    0x215d3e9: mov    esi,0x6
    0x215d3ee: mov    rdi,r13
    0x215d3f1: call   QWORD PTR [rax+0xe8]
    0x215d3f7: test   rax,rax
    0x215d3fa: je     215d418
    0x215d3fc: mov    rax,QWORD PTR [r13+0x0]
    0x215d400: mov    esi,0x6
    0x215d405: mov    rdi,r13
    0x215d408: call   QWORD PTR [rax+0xe8]
    0x215d40e: mov    rdi,rax
    0x215d411: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x215d416: jmp    215d41d
    0x215d418: mov    eax,0xffffffff
    0x215d41d: mov    DWORD PTR [r12+0x4],eax
    0x215d422: mov    rax,QWORD PTR [r13+0x0]
    0x215d426: mov    esi,0x1
    0x215d42b: mov    rdi,r13
    0x215d42e: call   QWORD PTR [rax+0xd0]
    0x215d434: cmp    eax,0x5
    0x215d437: je     215d450
    0x215d439: mov    rax,QWORD PTR [r13+0x0]
    0x215d43d: mov    esi,0x1
    0x215d442: mov    rdi,r13
    0x215d445: call   QWORD PTR [rax+0xf8]
    0x215d44b: mov    DWORD PTR [r12+0x8],eax
    0x215d450: mov    rax,QWORD PTR [r13+0x0]
    0x215d454: mov    esi,0x2
    0x215d459: mov    rdi,r13
    0x215d45c: call   QWORD PTR [rax+0xd0]
    0x215d462: cmp    eax,0x5
    0x215d465: je     215d47e
    0x215d467: mov    rax,QWORD PTR [r13+0x0]
    0x215d46b: mov    esi,0x2
    0x215d470: mov    rdi,r13
    0x215d473: call   QWORD PTR [rax+0xf8]
    0x215d479: mov    DWORD PTR [r12+0xc],eax
    0x215d47e: mov    rax,QWORD PTR [r13+0x0]
    0x215d482: mov    esi,0x3
    0x215d487: mov    rdi,r13
    0x215d48a: call   QWORD PTR [rax+0x108]
    0x215d490: cvtsd2ss xmm0,xmm0
    0x215d494: movss  DWORD PTR [r12+0x10],xmm0
    0x215d49b: mov    rax,QWORD PTR [r13+0x0]
    0x215d49f: mov    esi,0x4
    0x215d4a4: mov    rdi,r13
    0x215d4a7: call   QWORD PTR [rax+0x108]
    0x215d4ad: cvtsd2ss xmm0,xmm0
    0x215d4b1: movss  DWORD PTR [r12+0x14],xmm0
    0x215d4b8: mov    rax,QWORD PTR [r13+0x0]
    0x215d4bc: mov    esi,0x5
    0x215d4c1: mov    rdi,r13
    0x215d4c4: call   QWORD PTR [rax+0xf0]
    0x215d4ca: jmp    215d3a0
    0x215d4cf: mov    rax,QWORD PTR [r13+0x0]
    0x215d4d3: mov    rdi,r13
    0x215d4d6: call   QWORD PTR [rax+0x38]
    0x215d4d9: jmp    215d28c
    0x215d4de: mov    rax,QWORD PTR [r14]
    0x215d4e1: mov    rdi,r14
    0x215d4e4: call   QWORD PTR [rax+0x38]
    0x215d4e7: mov    rbx,QWORD PTR [rsp+0x10]
    0x215d4ec: sub    rbx,0xffffffffffffff80
    0x215d4f0: mov    rax,QWORD PTR [rsp+0x8]
    0x215d4f5: cmp    rbx,rax
    0x215d4f8: jne    215d254
    0x215d4fe: test   r13,r13
    0x215d501: je     215d50b
    0x215d503: mov    rdi,r13
    0x215d506: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x215d50b: test   r14,r14
    0x215d50e: je     215d526
    0x215d510: mov    rdi,r14
    0x215d513: add    rsp,0x18
    0x215d517: pop    rbx
    0x215d518: pop    r12
    0x215d51a: pop    r13
    0x215d51c: pop    r14
    0x215d51e: pop    r15
    0x215d520: pop    rbp
    0x215d521: jmp    1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x215d526: add    rsp,0x18
    0x215d52a: pop    rbx
    0x215d52b: pop    r12
    0x215d52d: pop    r13
    0x215d52f: pop    r14
    0x215d531: pop    r15
    0x215d533: pop    rbp
    0x215d534: ret
    0x215d535: jmp    215d55c
    0x215d537: mov    rbp,rax
    0x215d53a: test   r14,r14
    0x215d53d: je     215d554
    0x215d53f: jmp    215d56c
    0x215d541: jmp    215d547
    0x215d543: jmp    215d547
    0x215d545: jmp    215d547
    0x215d547: mov    rbp,rax
    0x215d54a: test   r13,r13
    0x215d54d: jne    215d55f
    0x215d54f: test   r14,r14
    0x215d552: jne    215d56c
    0x215d554: mov    rdi,rbp
    0x215d557: call   1f76d40 <_Unwind_Resume@plt>
    0x215d55c: mov    rbp,rax
    0x215d55f: mov    rdi,r13
    0x215d562: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x215d567: test   r14,r14
    0x215d56a: je     215d554
    0x215d56c: mov    rdi,r14
    0x215d56f: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x215d574: mov    rdi,rbp
    0x215d577: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x215d1d0";
}
// XP2 pending 0x215c8c0
void GameCore::AI::Operation::Operation::InitArchive() {
    /* XP2 assembly
    0x215c8c0: push   r14
    0x215c8c2: push   rbx
    0x215c8c3: push   rax
    0x215c8c4: mov    rbx,rdi
    0x215c8c7: mov    rdi,QWORD PTR [rbx+0x98]
    0x215c8ce: test   rdi,rdi
    0x215c8d1: je     215c8dc
    0x215c8d3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x215c8d8: mov    esi,eax
    0x215c8da: jmp    215c8e1
    0x215c8dc: mov    esi,0xffffffff
    0x215c8e1: mov    edx,DWORD PTR [rbx+0x140]
    0x215c8e7: mov    r14,rsp
    0x215c8ea: mov    ecx,0x38
    0x215c8ef: mov    rdi,r14
    0x215c8f2: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x215c8f7: mov    rdi,r14
    0x215c8fa: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x215c8ff: mov    rdi,rbx
    0x215c902: mov    rsi,rax
    0x215c905: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x215c90a: add    rsp,0x8
    0x215c90e: pop    rbx
    0x215c90f: pop    r14
    0x215c911: ret
    */
    throw "TODO: reconstruct 0x215c8c0";
}
// XP2 pending 0x215de60
void GameCore::AI::Operation::Operation::SyncTeamDefs(FAutoVariableBase * teams) {
    /* XP2 assembly
    0x215de60: push   rbp
    0x215de61: push   rbx
    0x215de62: push   rax
    0x215de63: mov    rax,QWORD PTR [rdi]
    0x215de66: call   QWORD PTR [rax+0x58]
    0x215de69: mov    rbx,rsp
    0x215de6c: mov    rdi,rbx
    0x215de6f: mov    rsi,rax
    0x215de72: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x215de77: mov    rdi,rbx
    0x215de7a: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x215de7f: mov    ebp,eax
    0x215de81: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x215de86: mov    rdi,rax
    0x215de89: mov    esi,ebp
    0x215de8b: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x215de90: mov    rdi,rax
    0x215de93: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x215de98: mov    rbp,rax
    0x215de9b: mov    rdi,rbx
    0x215de9e: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x215dea3: mov    rdi,rbp
    0x215dea6: mov    esi,eax
    0x215dea8: call   1e404a0 <GameCore::AI::Military::EditOperation(unsigned int)@plt>
    0x215dead: mov    rdi,rax
    0x215deb0: call   1f4ca70 <GameCore::AI::Operation::Operation::InitializeTeamDefs()@plt>
    0x215deb5: add    rsp,0x8
    0x215deb9: pop    rbx
    0x215deba: pop    rbp
    0x215debb: ret
    */
    throw "TODO: reconstruct 0x215de60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Operation::OperationConditionFunctions
// XP2 pending 0x21018b0
GameCore::AI::Operation::OperationConditionFunctions::~OperationConditionFunctions() {
    /* XP2 assembly
    0x21018b0: jmp    1ed5350 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, std::__1::function<bool (GameCore::AI::Operation::Operation const*)> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::AI::Operation::Operation const*)> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::~hashtable()@plt>
    */
    throw "TODO: reconstruct 0x21018b0";
}
// XP2 pending 0x215e070
GameCore::AI::Operation::OperationConditionFunctions::OperationConditionFunctions() {
    /* XP2 assembly
    0x215e070: push   r14
    0x215e072: push   rbx
    0x215e073: push   rax
    0x215e074: mov    rbx,rdi
    0x215e077: lea    rsi,[rip+0xc9cc06]        # 2dfac84 <_fini+0xcb0>
    0x215e07e: mov    r14,rsp
    0x215e081: mov    rdi,r14
    0x215e084: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x215e089: mov    rdi,rbx
    0x215e08c: mov    rsi,r14
    0x215e08f: call   1e712e0 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::AI::Operation::Operation const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::hash_map(eastl::allocator const&)@plt>
    0x215e094: add    rsp,0x8
    0x215e098: pop    rbx
    0x215e099: pop    r14
    0x215e09b: ret
    */
    throw "TODO: reconstruct 0x215e070";
}
// XP2 pending 0x215e0a0
void GameCore::AI::Operation::OperationConditionFunctions::Initialize() {
    /* XP2 assembly
    0x215e0a0: push   rbx
    0x215e0a1: sub    rsp,0x40
    0x215e0a5: mov    rbx,rdi
    0x215e0a8: mov    rdx,QWORD PTR [rip+0x19b9211]        # 3b172c0 <GameCore::AI::Operation::OperationConditionFunctions::IsCoastalTarget(GameCore::AI::Operation::Operation const*)+0x19b91b0>
    0x215e0af: lea    rdi,[rsp+0x10]
    0x215e0b4: xor    ecx,ecx
    0x215e0b6: mov    rsi,rbx
    0x215e0b9: call   1fb1180 <std::__1::function<bool (GameCore::AI::Operation::Operation const*)> GameCore::Message::Slot<GameCore::AI::Operation::OperationConditionFunctions, bool, GameCore::AI::Operation::Operation const*>(GameCore::AI::Operation::OperationConditionFunctions*, bool (GameCore::AI::Operation::OperationConditionFunctions::*)(GameCore::AI::Operation::Operation const*))@plt>
    0x215e0be: lea    rdi,[rip+0xcce594]        # 2e2c659 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x1f9>
    0x215e0c5: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x215e0ca: mov    DWORD PTR [rsp+0xc],eax
    0x215e0ce: lea    rsi,[rsp+0xc]
    0x215e0d3: mov    rdi,rbx
    0x215e0d6: call   1eadb80 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::AI::Operation::Operation const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x215e0db: lea    rbx,[rsp+0x10]
    0x215e0e0: mov    rdi,rax
    0x215e0e3: mov    rsi,rbx
    0x215e0e6: call   1e7f570 <std::__1::function<bool (GameCore::AI::Operation::Operation const*)>::operator=(std::__1::function<bool (GameCore::AI::Operation::Operation const*)>&&)@plt>
    0x215e0eb: mov    rdi,rbx
    0x215e0ee: call   1e30c10 <std::__1::function<bool (GameCore::AI::Operation::Operation const*)>::~function()@plt>
    0x215e0f3: add    rsp,0x40
    0x215e0f7: pop    rbx
    0x215e0f8: ret
    0x215e0f9: mov    rbx,rax
    0x215e0fc: lea    rdi,[rsp+0x10]
    0x215e101: call   1e30c10 <std::__1::function<bool (GameCore::AI::Operation::Operation const*)>::~function()@plt>
    0x215e106: mov    rdi,rbx
    0x215e109: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x215e0a0";
}
// XP2 pending 0x215e170
void GameCore::AI::Operation::OperationConditionFunctions::Uninitialize() {
    /* XP2 assembly
    0x215e170: jmp    1e8cbe0 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, std::__1::function<bool (GameCore::AI::Operation::Operation const*)> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::AI::Operation::Operation const*)> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::clear()@plt>
    */
    throw "TODO: reconstruct 0x215e170";
}
// XP2 pending 0x215dfc0
bool GameCore::AI::Operation::OperationConditionFunctions::MeetsCondition(uint conditionHash, const GameCore::AI::Operation::Operation * operation) {
    /* XP2 assembly
    0x215dfc0: push   r15
    0x215dfc2: push   r14
    0x215dfc4: push   r12
    0x215dfc6: push   rbx
    0x215dfc7: sub    rsp,0x28
    0x215dfcb: mov    r14,rdx
    0x215dfce: mov    rbx,rdi
    0x215dfd1: mov    DWORD PTR [rsp+0x4],esi
    0x215dfd5: lea    r15,[rsp+0x18]
    0x215dfda: lea    rdx,[rsp+0x4]
    0x215dfdf: mov    rdi,r15
    0x215dfe2: mov    rsi,rbx
    0x215dfe5: call   1eef1f0 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, std::__1::function<bool (GameCore::AI::Operation::Operation const*)> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::AI::Operation::Operation const*)> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::find(unsigned int const&)@plt>
    0x215dfea: lea    r12,[rsp+0x8]
    0x215dfef: mov    rdi,r12
    0x215dff2: mov    rsi,rbx
    0x215dff5: call   1f65e80 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, std::__1::function<bool (GameCore::AI::Operation::Operation const*)> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::AI::Operation::Operation const*)> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::end()@plt>
    0x215dffa: mov    rdi,r15
    0x215dffd: mov    rsi,r12
    0x215e000: call   1ec9250 <bool eastl::operator!=<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::AI::Operation::Operation const*)> >, false>(eastl::hashtable_iterator_base<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::AI::Operation::Operation const*)> >, false> const&, eastl::hashtable_iterator_base<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::AI::Operation::Operation const*)> >, false> const&)@plt>
    0x215e005: test   al,al
    0x215e007: je     215e023
    0x215e009: lea    rsi,[rsp+0x4]
    0x215e00e: mov    rdi,rbx
    0x215e011: call   1eadb80 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::AI::Operation::Operation const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x215e016: mov    rdi,rax
    0x215e019: mov    rsi,r14
    0x215e01c: call   1fb4d00 <std::__1::function<bool (GameCore::AI::Operation::Operation const*)>::operator()(GameCore::AI::Operation::Operation const*) const@plt>
    0x215e021: jmp    215e025
    0x215e023: xor    eax,eax
    0x215e025: add    rsp,0x28
    0x215e029: pop    rbx
    0x215e02a: pop    r12
    0x215e02c: pop    r14
    0x215e02e: pop    r15
    0x215e030: ret
    */
    throw "TODO: reconstruct 0x215dfc0";
}
// XP2 pending 0x215e110
bool GameCore::AI::Operation::OperationConditionFunctions::IsCoastalTarget(const GameCore::AI::Operation::Operation * op) {
    /* XP2 assembly
    0x215e110: push   rbx
    0x215e111: sub    rsp,0x10
    0x215e115: test   rsi,rsi
    0x215e118: je     215e15d
    0x215e11a: mov    rdi,rsi
    0x215e11d: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x215e122: lea    rbx,[rsp+0x8]
    0x215e127: mov    rdi,rbx
    0x215e12a: mov    rsi,rax
    0x215e12d: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x215e132: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x215e137: mov    rcx,QWORD PTR [rax]
    0x215e13a: mov    rdi,rax
    0x215e13d: mov    rsi,rbx
    0x215e140: call   QWORD PTR [rcx+0x78]
    0x215e143: test   rax,rax
    0x215e146: je     215e15d
    0x215e148: mov    esi,0xffffffff
    0x215e14d: mov    rdi,rax
    0x215e150: call   1fb8ea8 <GameCore::Map::Plot::Instance::IsCoastalLand(int) const@plt>
    0x215e155: test   al,al
    0x215e157: je     215e15d
    0x215e159: mov    al,0x1
    0x215e15b: jmp    215e15f
    0x215e15d: xor    eax,eax
    0x215e15f: add    rsp,0x10
    0x215e163: pop    rbx
    0x215e164: ret
    */
    throw "TODO: reconstruct 0x215e110";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Operation::OperationDef
// XP2 pending 0x21591e0
GameCore::AI::Operation::OperationDef::~OperationDef() {
    /* XP2 assembly
    0x21591e0: push   rbx
    0x21591e1: mov    rbx,rdi
    0x21591e4: lea    rdi,[rbx+0x48]
    0x21591e8: call   1e40e70 <Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21591ed: lea    rdi,[rbx+0x38]
    0x21591f1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21591f6: lea    rdi,[rbx+0x18]
    0x21591fa: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21591ff: lea    rdi,[rbx+0x10]
    0x2159203: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2159208: lea    rdi,[rbx+0x8]
    0x215920c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2159211: mov    rdi,rbx
    0x2159214: pop    rbx
    0x2159215: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    throw "TODO: reconstruct 0x21591e0";
}
// XP2 pending 0x2169ab0
GameCore::AI::Operation::OperationDef & GameCore::AI::Operation::OperationDef::operator=(const GameCore::AI::Operation::OperationDef &) {
    /* XP2 assembly
    0x2169ab0: push   r14
    0x2169ab2: push   rbx
    0x2169ab3: push   rax
    0x2169ab4: mov    r14,rsi
    0x2169ab7: mov    rbx,rdi
    0x2169aba: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2169abf: lea    rdi,[rbx+0x8]
    0x2169ac3: lea    rsi,[r14+0x8]
    0x2169ac7: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2169acc: lea    rdi,[rbx+0x10]
    0x2169ad0: lea    rsi,[r14+0x10]
    0x2169ad4: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2169ad9: lea    rdi,[rbx+0x18]
    0x2169add: lea    rsi,[r14+0x18]
    0x2169ae1: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2169ae6: movups xmm0,XMMWORD PTR [r14+0x20]
    0x2169aeb: movups XMMWORD PTR [rbx+0x20],xmm0
    0x2169aef: mov    al,BYTE PTR [r14+0x30]
    0x2169af3: mov    BYTE PTR [rbx+0x30],al
    0x2169af6: lea    rdi,[rbx+0x38]
    0x2169afa: lea    rsi,[r14+0x38]
    0x2169afe: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2169b03: mov    eax,DWORD PTR [r14+0x40]
    0x2169b07: mov    DWORD PTR [rbx+0x40],eax
    0x2169b0a: lea    rdi,[rbx+0x48]
    0x2169b0e: lea    rsi,[r14+0x48]
    0x2169b12: call   1f416a0 <Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2169b17: movups xmm0,XMMWORD PTR [r14+0x60]
    0x2169b1c: movups xmm1,XMMWORD PTR [r14+0x70]
    0x2169b21: movups XMMWORD PTR [rbx+0x60],xmm0
    0x2169b25: movups XMMWORD PTR [rbx+0x70],xmm1
    0x2169b29: mov    rax,rbx
    0x2169b2c: add    rsp,0x8
    0x2169b30: pop    rbx
    0x2169b31: pop    r14
    0x2169b33: ret
    */
    throw "TODO: reconstruct 0x2169ab0";
}
// XP2 pending 0x215cec0
GameCore::AI::Operation::OperationDef::OperationDef() {
    /* XP2 assembly
    0x215cec0: push   rbp
    0x215cec1: push   r15
    0x215cec3: push   r14
    0x215cec5: push   r13
    0x215cec7: push   r12
    0x215cec9: push   rbx
    0x215ceca: push   rax
    0x215cecb: mov    rbx,rdi
    0x215cece: xor    esi,esi
    0x215ced0: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x215ced5: lea    r14,[rbx+0x8]
    0x215ced9: mov    rdi,r14
    0x215cedc: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x215cee1: lea    r15,[rbx+0x10]
    0x215cee5: mov    rdi,r15
    0x215cee8: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x215ceed: lea    r12,[rbx+0x18]
    0x215cef1: mov    rdi,r12
    0x215cef4: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x215cef9: movaps xmm0,XMMWORD PTR [rip+0xccf360]        # 2e2c260 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Military, void, GameCore::PlayerTypes>(GameCore::AI::Military*, void (GameCore::AI::Military::*)(GameCore::PlayerTypes))::{lambda(GameCore::PlayerTypes)#1}+0x80>
    0x215cf00: movups XMMWORD PTR [rbx+0x20],xmm0
    0x215cf04: mov    BYTE PTR [rbx+0x30],0x1
    0x215cf08: lea    rbp,[rbx+0x38]
    0x215cf0c: xor    esi,esi
    0x215cf0e: mov    rdi,rbp
    0x215cf11: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x215cf16: mov    DWORD PTR [rbx+0x40],0x3
    0x215cf1d: lea    rdi,[rbx+0x48]
    0x215cf21: call   1eedac0 <Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215cf26: xorps  xmm0,xmm0
    0x215cf29: movups XMMWORD PTR [rbx+0x69],xmm0
    0x215cf2d: movups XMMWORD PTR [rbx+0x60],xmm0
    0x215cf31: add    rsp,0x8
    0x215cf35: pop    rbx
    0x215cf36: pop    r12
    0x215cf38: pop    r13
    0x215cf3a: pop    r14
    0x215cf3c: pop    r15
    0x215cf3e: pop    rbp
    0x215cf3f: ret
    0x215cf40: mov    r13,rax
    0x215cf43: mov    rdi,rbp
    0x215cf46: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x215cf4b: jmp    215cf50
    0x215cf4d: mov    r13,rax
    0x215cf50: mov    rdi,r12
    0x215cf53: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x215cf58: jmp    215cf5d
    0x215cf5a: mov    r13,rax
    0x215cf5d: mov    rdi,r15
    0x215cf60: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x215cf65: jmp    215cf6a
    0x215cf67: mov    r13,rax
    0x215cf6a: mov    rdi,r14
    0x215cf6d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x215cf72: jmp    215cf77
    0x215cf74: mov    r13,rax
    0x215cf77: mov    rdi,rbx
    0x215cf7a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x215cf7f: mov    rdi,r13
    0x215cf82: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x215cec0";
}
// XP2 pending 0x215cf90
GameCore::AI::Operation::OperationDef::OperationDef(const char * opName, int nameHash, GameCore::AI::AiTargetType targetType, const char * treeName) {
    /* XP2 assembly
    0x215cf90: push   rbp
    0x215cf91: push   r15
    0x215cf93: push   r14
    0x215cf95: push   r13
    0x215cf97: push   r12
    0x215cf99: push   rbx
    0x215cf9a: sub    rsp,0x18
    0x215cf9e: mov    r13,r8
    0x215cfa1: mov    r15d,ecx
    0x215cfa4: mov    r14d,edx
    0x215cfa7: mov    rbx,rdi
    0x215cfaa: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x215cfaf: lea    rbp,[rbx+0x8]
    0x215cfb3: mov    rdi,rbp
    0x215cfb6: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x215cfbb: mov    QWORD PTR [rsp+0x10],rbp
    0x215cfc0: lea    rbp,[rbx+0x10]
    0x215cfc4: mov    rdi,rbp
    0x215cfc7: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x215cfcc: mov    QWORD PTR [rsp+0x8],rbp
    0x215cfd1: lea    r12,[rbx+0x18]
    0x215cfd5: mov    rdi,r12
    0x215cfd8: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x215cfdd: mov    DWORD PTR [rbx+0x20],r14d
    0x215cfe1: mov    DWORD PTR [rbx+0x24],0xffffffff
    0x215cfe8: mov    DWORD PTR [rbx+0x28],r15d
    0x215cfec: mov    DWORD PTR [rbx+0x2c],0x0
    0x215cff3: mov    BYTE PTR [rbx+0x30],0x1
    0x215cff7: lea    rbp,[rbx+0x38]
    0x215cffb: mov    rdi,rbp
    0x215cffe: mov    rsi,r13
    0x215d001: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x215d006: mov    DWORD PTR [rbx+0x40],0x3
    0x215d00d: lea    rdi,[rbx+0x48]
    0x215d011: call   1eedac0 <Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215d016: xorps  xmm0,xmm0
    0x215d019: movups XMMWORD PTR [rbx+0x69],xmm0
    0x215d01d: movups XMMWORD PTR [rbx+0x60],xmm0
    0x215d021: add    rsp,0x18
    0x215d025: pop    rbx
    0x215d026: pop    r12
    0x215d028: pop    r13
    0x215d02a: pop    r14
    0x215d02c: pop    r15
    0x215d02e: pop    rbp
    0x215d02f: ret
    0x215d030: mov    r13,rax
    0x215d033: mov    rdi,rbp
    0x215d036: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x215d03b: jmp    215d040
    0x215d03d: mov    r13,rax
    0x215d040: mov    rdi,r12
    0x215d043: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x215d048: jmp    215d04d
    0x215d04a: mov    r13,rax
    0x215d04d: mov    rdi,QWORD PTR [rsp+0x8]
    0x215d052: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x215d057: jmp    215d05c
    0x215d059: mov    r13,rax
    0x215d05c: mov    rdi,QWORD PTR [rsp+0x10]
    0x215d061: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x215d066: jmp    215d06b
    0x215d068: mov    r13,rax
    0x215d06b: mov    rdi,rbx
    0x215d06e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x215d073: mov    rdi,r13
    0x215d076: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x215cf90";
}
// XP2 pending 0x215d080
GameCore::AI::Operation::OperationDef::OperationDef(const GameCore::AI::Operation::OperationDef & rhs) {
    /* XP2 assembly
    0x215d080: push   rbp
    0x215d081: push   r15
    0x215d083: push   r14
    0x215d085: push   r13
    0x215d087: push   r12
    0x215d089: push   rbx
    0x215d08a: push   rax
    0x215d08b: mov    rbx,rsi
    0x215d08e: mov    r12,rdi
    0x215d091: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x215d096: lea    r14,[r12+0x8]
    0x215d09b: mov    rdi,r14
    0x215d09e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x215d0a3: lea    r15,[r12+0x10]
    0x215d0a8: mov    rdi,r15
    0x215d0ab: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x215d0b0: lea    r13,[r12+0x18]
    0x215d0b5: mov    rdi,r13
    0x215d0b8: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x215d0bd: mov    eax,DWORD PTR [rbx+0x20]
    0x215d0c0: mov    DWORD PTR [r12+0x20],eax
    0x215d0c5: mov    eax,DWORD PTR [rbx+0x24]
    0x215d0c8: mov    DWORD PTR [r12+0x24],eax
    0x215d0cd: mov    eax,DWORD PTR [rbx+0x28]
    0x215d0d0: mov    DWORD PTR [r12+0x28],eax
    0x215d0d5: mov    eax,DWORD PTR [rbx+0x2c]
    0x215d0d8: mov    DWORD PTR [r12+0x2c],eax
    0x215d0dd: mov    al,BYTE PTR [rbx+0x30]
    0x215d0e0: mov    BYTE PTR [r12+0x30],al
    0x215d0e5: lea    rbp,[r12+0x38]
    0x215d0ea: lea    rsi,[rbx+0x38]
    0x215d0ee: mov    rdi,rbp
    0x215d0f1: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x215d0f6: mov    eax,DWORD PTR [rbx+0x40]
    0x215d0f9: mov    DWORD PTR [r12+0x40],eax
    0x215d0fe: lea    rdi,[r12+0x48]
    0x215d103: lea    rsi,[rbx+0x48]
    0x215d107: call   1ee4a80 <Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x215d10c: mov    eax,DWORD PTR [rbx+0x60]
    0x215d10f: mov    DWORD PTR [r12+0x60],eax
    0x215d114: mov    eax,DWORD PTR [rbx+0x64]
    0x215d117: mov    DWORD PTR [r12+0x64],eax
    0x215d11c: mov    eax,DWORD PTR [rbx+0x68]
    0x215d11f: mov    DWORD PTR [r12+0x68],eax
    0x215d124: mov    eax,DWORD PTR [rbx+0x6c]
    0x215d127: mov    DWORD PTR [r12+0x6c],eax
    0x215d12c: mov    eax,DWORD PTR [rbx+0x70]
    0x215d12f: mov    DWORD PTR [r12+0x70],eax
    0x215d134: mov    eax,DWORD PTR [rbx+0x74]
    0x215d137: mov    DWORD PTR [r12+0x74],eax
    0x215d13c: mov    al,BYTE PTR [rbx+0x78]
    0x215d13f: mov    BYTE PTR [r12+0x78],al
    0x215d144: add    rsp,0x8
    0x215d148: pop    rbx
    0x215d149: pop    r12
    0x215d14b: pop    r13
    0x215d14d: pop    r14
    0x215d14f: pop    r15
    0x215d151: pop    rbp
    0x215d152: ret
    0x215d153: mov    rbx,rax
    0x215d156: mov    rdi,rbp
    0x215d159: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x215d15e: jmp    215d163
    0x215d160: mov    rbx,rax
    0x215d163: mov    rdi,r13
    0x215d166: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x215d16b: jmp    215d170
    0x215d16d: mov    rbx,rax
    0x215d170: mov    rdi,r15
    0x215d173: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x215d178: jmp    215d17d
    0x215d17a: mov    rbx,rax
    0x215d17d: mov    rdi,r14
    0x215d180: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x215d185: jmp    215d18a
    0x215d187: mov    rbx,rax
    0x215d18a: mov    rdi,r12
    0x215d18d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x215d192: mov    rdi,rbx
    0x215d195: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x215d080";
}
// XP2 pending 0x215cbc0
AutoVariableString GameCore::AI::Operation::OperationDef::toString() const {
    /* XP2 assembly
    0x215cbc0: push   r14
    0x215cbc2: push   rbx
    0x215cbc3: push   rax
    0x215cbc4: mov    r14,rsi
    0x215cbc7: mov    rbx,rdi
    0x215cbca: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x215cbcf: mov    esi,0x40
    0x215cbd4: mov    rdi,rbx
    0x215cbd7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x215cbdc: mov    rdi,r14
    0x215cbdf: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x215cbe4: mov    rcx,rax
    0x215cbe7: lea    rsi,[rip+0xccf8b4]        # 2e2c4a2 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x42>
    0x215cbee: xor    eax,eax
    0x215cbf0: mov    rdi,rbx
    0x215cbf3: mov    rdx,rcx
    0x215cbf6: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x215cbfb: mov    rax,rbx
    0x215cbfe: add    rsp,0x8
    0x215cc02: pop    rbx
    0x215cc03: pop    r14
    0x215cc05: ret
    0x215cc06: mov    r14,rax
    0x215cc09: mov    rdi,rbx
    0x215cc0c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x215cc11: mov    rdi,r14
    0x215cc14: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x215cbc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Operation::OperationTarget
// XP2 pending 0x216d740
GameCore::AI::Operation::OperationTarget & GameCore::AI::Operation::OperationTarget::operator=(GameCore::AI::Operation::OperationTarget &&) {
    /* XP2 assembly
    0x216d740: push   rbx
    0x216d741: mov    rbx,rdi
    0x216d744: mov    rax,QWORD PTR [rsi]
    0x216d747: mov    QWORD PTR [rbx],rax
    0x216d74a: mov    rax,QWORD PTR [rsi+0x8]
    0x216d74e: mov    QWORD PTR [rbx+0x8],rax
    0x216d752: mov    rax,QWORD PTR [rsi+0x10]
    0x216d756: mov    QWORD PTR [rbx+0x10],rax
    0x216d75a: lea    rdi,[rbx+0x18]
    0x216d75e: add    rsi,0x18
    0x216d762: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x216d767: mov    rax,rbx
    0x216d76a: pop    rbx
    0x216d76b: ret
    */
    throw "TODO: reconstruct 0x216d740";
}
// XP2 pending 0x216fdb0
GameCore::AI::Operation::OperationTarget & GameCore::AI::Operation::OperationTarget::operator=(const GameCore::AI::Operation::OperationTarget &) {
    /* XP2 assembly
    0x216fdb0: push   rbx
    0x216fdb1: mov    rbx,rdi
    0x216fdb4: mov    rax,QWORD PTR [rsi+0x10]
    0x216fdb8: mov    QWORD PTR [rbx+0x10],rax
    0x216fdbc: movups xmm0,XMMWORD PTR [rsi]
    0x216fdbf: movups XMMWORD PTR [rbx],xmm0
    0x216fdc2: lea    rdi,[rbx+0x18]
    0x216fdc6: add    rsi,0x18
    0x216fdca: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x216fdcf: mov    rax,rbx
    0x216fdd2: pop    rbx
    0x216fdd3: ret
    */
    throw "TODO: reconstruct 0x216fdb0";
}
// XP2 pending 0x215e040
GameCore::AI::Operation::OperationTarget::OperationTarget() {
    /* XP2 assembly
    0x215e040: push   rbx
    0x215e041: mov    rbx,rdi
    0x215e044: mov    QWORD PTR [rbx],0xffffffffffffffff
    0x215e04b: lea    rdi,[rbx+0x8]
    0x215e04f: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x215e054: lea    rdi,[rbx+0x10]
    0x215e058: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x215e05d: add    rbx,0x18
    0x215e061: mov    rdi,rbx
    0x215e064: pop    rbx
    0x215e065: jmp    1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    */
    throw "TODO: reconstruct 0x215e040";
}
// XP2 pending 0x215cc70
AutoVariableString GameCore::AI::Operation::OperationTarget::toString() const {
    /* XP2 assembly
    0x215cc70: push   rbp
    0x215cc71: push   r15
    0x215cc73: push   r14
    0x215cc75: push   r13
    0x215cc77: push   r12
    0x215cc79: push   rbx
    0x215cc7a: push   rax
    0x215cc7b: mov    rbx,rsi
    0x215cc7e: mov    r14,rdi
    0x215cc81: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x215cc86: mov    esi,0x40
    0x215cc8b: mov    rdi,r14
    0x215cc8e: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x215cc93: mov    r15d,DWORD PTR [rbx]
    0x215cc96: mov    r12d,DWORD PTR [rbx+0x4]
    0x215cc9a: mov    r13d,DWORD PTR [rbx+0x8]
    0x215cc9e: mov    ebp,DWORD PTR [rbx+0xc]
    0x215cca1: add    rbx,0x18
    0x215cca5: mov    rdi,rbx
    0x215cca8: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x215ccad: mov    DWORD PTR [rsp],eax
    0x215ccb0: lea    rsi,[rip+0xccf97c]        # 2e2c633 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x1d3>
    0x215ccb7: xor    eax,eax
    0x215ccb9: mov    rdi,r14
    0x215ccbc: mov    edx,r15d
    0x215ccbf: mov    ecx,r12d
    0x215ccc2: mov    r8d,r13d
    0x215ccc5: mov    r9d,ebp
    0x215ccc8: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x215cccd: mov    rax,r14
    0x215ccd0: add    rsp,0x8
    0x215ccd4: pop    rbx
    0x215ccd5: pop    r12
    0x215ccd7: pop    r13
    0x215ccd9: pop    r14
    0x215ccdb: pop    r15
    0x215ccdd: pop    rbp
    0x215ccde: ret
    0x215ccdf: mov    rbx,rax
    0x215cce2: mov    rdi,r14
    0x215cce5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x215ccea: mov    rdi,rbx
    0x215cced: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x215cc70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Operation::OperationTeam
// XP2 pending 0x21676d0
GameCore::AI::Operation::OperationTeam::OperationTeam(const GameCore::AI::Operation::OperationTeam &) {
    /* XP2 assembly
    0x21676d0: push   rbp
    0x21676d1: push   r15
    0x21676d3: push   r14
    0x21676d5: push   r13
    0x21676d7: push   r12
    0x21676d9: push   rbx
    0x21676da: sub    rsp,0x18
    0x21676de: mov    r13,rsi
    0x21676e1: mov    rbx,rdi
    0x21676e4: mov    rax,QWORD PTR [r13+0x10]
    0x21676e8: mov    QWORD PTR [rbx+0x10],rax
    0x21676ec: movups xmm0,XMMWORD PTR [r13+0x0]
    0x21676f1: movups XMMWORD PTR [rbx],xmm0
    0x21676f4: lea    rdi,[rbx+0x18]
    0x21676f8: lea    rsi,[r13+0x18]
    0x21676fc: mov    QWORD PTR [rsp+0x10],rdi
    0x2167701: call   1e357a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2167706: lea    r14,[rbx+0x30]
    0x216770a: lea    rsi,[r13+0x30]
    0x216770e: mov    rdi,r14
    0x2167711: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2167716: lea    rbp,[rbx+0x48]
    0x216771a: lea    rsi,[r13+0x48]
    0x216771e: mov    rdi,rbp
    0x2167721: mov    QWORD PTR [rsp+0x8],r14
    0x2167726: call   1e357a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x216772b: mov    QWORD PTR [rsp],rbp
    0x216772f: lea    rbp,[rbx+0x60]
    0x2167733: lea    rsi,[r13+0x60]
    0x2167737: mov    rdi,rbp
    0x216773a: call   1e476d0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x216773f: lea    r14,[rbx+0x78]
    0x2167743: lea    rsi,[r13+0x78]
    0x2167747: mov    rdi,r14
    0x216774a: call   1ef60e0 <Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x216774f: mov    eax,DWORD PTR [r13+0x98]
    0x2167756: mov    DWORD PTR [rbx+0x98],eax
    0x216775c: mov    rax,QWORD PTR [r13+0x90]
    0x2167763: mov    QWORD PTR [rbx+0x90],rax
    0x216776a: lea    r15,[rbx+0xa0]
    0x2167771: lea    rsi,[r13+0xa0]
    0x2167778: mov    rdi,r15
    0x216777b: call   1e357a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2167780: lea    r12,[rbx+0xb8]
    0x2167787: lea    rsi,[r13+0xb8]
    0x216778e: mov    rdi,r12
    0x2167791: call   1e35e20 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2167796: lea    rdi,[rbx+0xd0]
    0x216779d: lea    rsi,[r13+0xd0]
    0x21677a4: call   1e1ba10 <Types::Vector<GameCore::AI::Operation::OperationTeam::FormationPairs, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::Operation::OperationTeam::FormationPairs, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21677a9: add    r13,0xe8
    0x21677b0: add    rbx,0xe8
    0x21677b7: mov    ebp,0x6
    0x21677bc: nop    DWORD PTR [rax+0x0]
    0x21677c0: mov    rdi,rbx
    0x21677c3: mov    rsi,r13
    0x21677c6: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21677cb: add    r13,0x8
    0x21677cf: add    rbx,0x8
    0x21677d3: add    rbp,0xffffffffffffffff
    0x21677d7: jne    21677c0
    0x21677d9: add    rsp,0x18
    0x21677dd: pop    rbx
    0x21677de: pop    r12
    0x21677e0: pop    r13
    0x21677e2: pop    r14
    0x21677e4: pop    r15
    0x21677e6: pop    rbp
    0x21677e7: ret
    0x21677e8: mov    rbx,rax
    0x21677eb: mov    rdi,r12
    0x21677ee: call   1ec7130 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21677f3: jmp    21677f8
    0x21677f5: mov    rbx,rax
    0x21677f8: mov    rdi,r15
    0x21677fb: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2167800: jmp    2167805
    0x2167802: mov    rbx,rax
    0x2167805: mov    rdi,r14
    0x2167808: call   1e67340 <Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x216780d: jmp    2167812
    0x216780f: mov    rbx,rax
    0x2167812: mov    rdi,rbp
    0x2167815: call   1f47f30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x216781a: jmp    216781f
    0x216781c: mov    rbx,rax
    0x216781f: mov    rdi,QWORD PTR [rsp]
    0x2167823: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2167828: mov    rdi,QWORD PTR [rsp+0x8]
    0x216782d: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2167832: mov    rdi,QWORD PTR [rsp+0x10]
    0x2167837: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x216783c: mov    rdi,rbx
    0x216783f: call   1f76d40 <_Unwind_Resume@plt>
    0x2167844: mov    rbx,rax
    0x2167847: jmp    2167828
    0x2167849: mov    rbx,rax
    0x216784c: jmp    2167832
    */
    throw "TODO: reconstruct 0x21676d0";
}
// XP2 pending 0x215e180
GameCore::AI::Operation::OperationTeam::OperationTeam() {
    /* XP2 assembly
    0x215e180: push   rbp
    0x215e181: push   r15
    0x215e183: push   r14
    0x215e185: push   r13
    0x215e187: push   r12
    0x215e189: push   rbx
    0x215e18a: sub    rsp,0x28
    0x215e18e: mov    rbp,rdi
    0x215e191: xorps  xmm0,xmm0
    0x215e194: movups XMMWORD PTR [rbp+0x0],xmm0
    0x215e198: mov    BYTE PTR [rbp+0x12],0x0
    0x215e19c: mov    WORD PTR [rbp+0x10],0x0
    0x215e1a2: mov    DWORD PTR [rbp+0x14],0xffffffff
    0x215e1a9: lea    r12,[rbp+0x18]
    0x215e1ad: mov    rdi,r12
    0x215e1b0: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215e1b5: lea    r13,[rbp+0x30]
    0x215e1b9: mov    rdi,r13
    0x215e1bc: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215e1c1: lea    r14,[rbp+0x48]
    0x215e1c5: mov    rdi,r14
    0x215e1c8: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215e1cd: lea    r15,[rbp+0x60]
    0x215e1d1: mov    rdi,r15
    0x215e1d4: call   1f42af0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215e1d9: lea    rbx,[rbp+0x78]
    0x215e1dd: mov    rdi,rbx
    0x215e1e0: call   1e53940 <Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215e1e5: mov    QWORD PTR [rsp+0x8],rbx
    0x215e1ea: mov    QWORD PTR [rsp+0x10],r15
    0x215e1ef: mov    BYTE PTR [rbp+0x90],0x0
    0x215e1f6: lea    rbx,[rbp+0xa0]
    0x215e1fd: mov    rdi,rbx
    0x215e200: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215e205: lea    r15,[rbp+0xb8]
    0x215e20c: mov    rdi,r15
    0x215e20f: call   1edc4f0 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215e214: mov    QWORD PTR [rsp+0x18],r14
    0x215e219: mov    QWORD PTR [rsp+0x20],r13
    0x215e21e: mov    r14,r12
    0x215e221: lea    r12,[rbp+0xd0]
    0x215e228: mov    rdi,r12
    0x215e22b: call   1e4a3f0 <Types::Vector<GameCore::AI::Operation::OperationTeam::FormationPairs, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215e230: add    rbp,0xe8
    0x215e237: mov    r13d,0x30
    0x215e23d: nop    DWORD PTR [rax]
    0x215e240: mov    rdi,rbp
    0x215e243: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x215e248: add    rbp,0x8
    0x215e24c: add    r13,0xfffffffffffffff8
    0x215e250: jne    215e240
    0x215e252: add    rsp,0x28
    0x215e256: pop    rbx
    0x215e257: pop    r12
    0x215e259: pop    r13
    0x215e25b: pop    r14
    0x215e25d: pop    r15
    0x215e25f: pop    rbp
    0x215e260: ret
    0x215e261: mov    rbp,rax
    0x215e264: jmp    215e28f
    0x215e266: mov    rbp,rax
    0x215e269: jmp    215e2a4
    0x215e26b: mov    rbp,rax
    0x215e26e: jmp    215e2ac
    0x215e270: mov    rbp,rax
    0x215e273: jmp    215e2bb
    0x215e275: mov    rbp,rax
    0x215e278: jmp    215e2c3
    0x215e27a: mov    rbp,rax
    0x215e27d: jmp    215e2cb
    0x215e27f: mov    rbp,rax
    0x215e282: jmp    215e2d3
    0x215e284: mov    rbp,rax
    0x215e287: mov    rdi,r12
    0x215e28a: call   1ee9a20 <Types::Vector<GameCore::AI::Operation::OperationTeam::FormationPairs, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215e28f: mov    rdi,r15
    0x215e292: call   1ec7130 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215e297: mov    r12,r14
    0x215e29a: mov    r13,QWORD PTR [rsp+0x20]
    0x215e29f: mov    r14,QWORD PTR [rsp+0x18]
    0x215e2a4: mov    rdi,rbx
    0x215e2a7: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215e2ac: mov    r15,QWORD PTR [rsp+0x10]
    0x215e2b1: mov    rdi,QWORD PTR [rsp+0x8]
    0x215e2b6: call   1e67340 <Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215e2bb: mov    rdi,r15
    0x215e2be: call   1f47f30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215e2c3: mov    rdi,r14
    0x215e2c6: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215e2cb: mov    rdi,r13
    0x215e2ce: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215e2d3: mov    rdi,r12
    0x215e2d6: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215e2db: mov    rdi,rbp
    0x215e2de: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x215e180";
}
// XP2 pending 0x215e2f0
GameCore::AI::Operation::OperationTeam::~OperationTeam() {
    /* XP2 assembly
    0x215e2f0: push   rbx
    0x215e2f1: mov    rbx,rdi
    0x215e2f4: lea    rdi,[rbx+0xd0]
    0x215e2fb: call   1ee9a20 <Types::Vector<GameCore::AI::Operation::OperationTeam::FormationPairs, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215e300: lea    rdi,[rbx+0xb8]
    0x215e307: call   1ec7130 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215e30c: lea    rdi,[rbx+0xa0]
    0x215e313: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215e318: lea    rdi,[rbx+0x78]
    0x215e31c: call   1e67340 <Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215e321: lea    rdi,[rbx+0x60]
    0x215e325: call   1f47f30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215e32a: lea    rdi,[rbx+0x48]
    0x215e32e: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215e333: lea    rdi,[rbx+0x30]
    0x215e337: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215e33c: add    rbx,0x18
    0x215e340: mov    rdi,rbx
    0x215e343: pop    rbx
    0x215e344: jmp    1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x215e2f0";
}
// XP2 pending 0x215c8b0
void GameCore::AI::Operation::OperationTeam::Initialize(GameCore::Player::Instance * player, const GameCore::AI::Operation::TeamDefinition & def) {
    /* XP2 assembly
    0x215c8b0: mov    QWORD PTR [rdi],rsi
    0x215c8b3: mov    QWORD PTR [rdi+0x8],rdx
    0x215c8b7: ret
    */
    throw "TODO: reconstruct 0x215c8b0";
}
// XP2 pending 0x215e350
bool GameCore::AI::Operation::OperationTeam::IsReady(const GameCore::Player::Instance * player, bool isEmergency) const {
    /* XP2 assembly
    0x215e350: push   rbp
    0x215e351: push   r15
    0x215e353: push   r14
    0x215e355: push   r13
    0x215e357: push   r12
    0x215e359: push   rbx
    0x215e35a: push   rax
    0x215e35b: mov    rbx,rsi
    0x215e35e: mov    r14,rdi
    0x215e361: test   edx,edx
    0x215e363: je     215e36c
    0x215e365: cmp    BYTE PTR [r14+0x11],0x0
    0x215e36a: je     215e383
    0x215e36c: cmp    BYTE PTR [r14+0x11],0x0
    0x215e371: setne  al
    0x215e374: add    rsp,0x8
    0x215e378: pop    rbx
    0x215e379: pop    r12
    0x215e37b: pop    r13
    0x215e37d: pop    r14
    0x215e37f: pop    r15
    0x215e381: pop    rbp
    0x215e382: ret
    0x215e383: lea    rsi,[r14+0xf0]
    0x215e38a: mov    rdi,rsp
    0x215e38d: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x215e392: mov    rdi,rbx
    0x215e395: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x215e39a: mov    r12,rax
    0x215e39d: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x215e3a2: mov    r15,rax
    0x215e3a5: lea    rbp,[r14+0x18]
    0x215e3a9: mov    rdi,rbp
    0x215e3ac: call   1e683b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x215e3b1: mov    rbx,rax
    0x215e3b4: mov    rdi,rbp
    0x215e3b7: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x215e3bc: mov    r13,rax
    0x215e3bf: cmp    rbx,r13
    0x215e3c2: je     215e36c
    0x215e3c4: mov    rbp,rsp
    0x215e3c7: nop    WORD PTR [rax+rax*1+0x0]
    0x215e3d0: mov    esi,DWORD PTR [rbx]
    0x215e3d2: mov    rdi,r12
    0x215e3d5: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x215e3da: test   rax,rax
    0x215e3dd: je     215e3fa
    0x215e3df: mov    rdi,rax
    0x215e3e2: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x215e3e7: mov    rdi,r15
    0x215e3ea: mov    rsi,rbp
    0x215e3ed: mov    rdx,rax
    0x215e3f0: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x215e3f5: cmp    eax,0x4
    0x215e3f8: jl     215e408
    0x215e3fa: add    rbx,0x4
    0x215e3fe: cmp    r13,rbx
    0x215e401: jne    215e3d0
    0x215e403: jmp    215e36c
    0x215e408: mov    al,0x1
    0x215e40a: jmp    215e374
    */
    throw "TODO: reconstruct 0x215e350";
}
// XP2 pending 0x215e410
bool GameCore::AI::Operation::OperationTeam::IsFullStrengfth(const GameCore::Player::Instance * player, bool isEmergency) const {
    /* XP2 assembly
    0x215e410: mov    al,BYTE PTR [rdi+0x12]
    0x215e413: ret
    */
    throw "TODO: reconstruct 0x215e410";
}
// XP2 pending 0x2167510
bool GameCore::AI::Operation::OperationTeam::MeetsMinimumRequirements() const {
    /* XP2 assembly
    0x2167510: mov    al,BYTE PTR [rdi+0x10]
    0x2167513: ret
    */
    throw "TODO: reconstruct 0x2167510";
}
// XP2 pending 0x215e420
int GameCore::AI::Operation::OperationTeam::UpdateUnits(GameCore::IDType controllingTree, GameCore::FixedPoint enemyStrength, const GameCore::Player::Instance * enemy, bool lockTeams, bool clearNewUnits) {
    /* XP2 assembly
    0x215e420: push   rbp
    0x215e421: push   r15
    0x215e423: push   r14
    0x215e425: push   r13
    0x215e427: push   r12
    0x215e429: push   rbx
    0x215e42a: sub    rsp,0x178
    0x215e431: mov    r14d,r9d
    0x215e434: mov    r13d,r8d
    0x215e437: mov    r15,rcx
    0x215e43a: mov    r12,rdi
    0x215e43d: mov    DWORD PTR [rsp+0x84],esi
    0x215e444: cmp    QWORD PTR [r12],0x0
    0x215e449: je     215e88c
    0x215e44f: mov    QWORD PTR [rsp+0x38],rdx
    0x215e454: cmp    esi,0xffffffff
    0x215e457: je     215e4b2
    0x215e459: lea    rbx,[r12+0x18]
    0x215e45e: mov    rdi,rbx
    0x215e461: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215e466: mov    rbp,rax
    0x215e469: mov    rdi,rbx
    0x215e46c: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215e471: lea    rcx,[rsp+0x84]
    0x215e479: mov    rdi,rbp
    0x215e47c: mov    rsi,rax
    0x215e47f: mov    rdx,r12
    0x215e482: call   215eec0 <unsigned int* std::__1::remove_if<unsigned int*, GameCore::AI::Operation::OperationTeam::UpdateUnits(unsigned int, FixedPointT<8u>, GameCore::Player::Instance const*, bool, bool)::$_4>(unsigned int*, unsigned int*, GameCore::AI::Operation::OperationTeam::UpdateUnits(unsigned int, FixedPointT<8u>, GameCore::Player::Instance const*, bool, bool)::$_4)>
    0x215e487: mov    rbp,rax
    0x215e48a: mov    rdi,rbx
    0x215e48d: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215e492: sub    rbp,rax
    0x215e495: shr    rbp,0x2
    0x215e499: mov    esi,ebp
    0x215e49b: mov    rdi,rbx
    0x215e49e: call   1fb54d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x215e4a3: test   r14b,r14b
    0x215e4a6: je     215e4b2
    0x215e4a8: lea    rdi,[r12+0x48]
    0x215e4ad: call   1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x215e4b2: lea    rbx,[r12+0x30]
    0x215e4b7: mov    rdi,QWORD PTR [r12+0x8]
    0x215e4bc: add    rdi,0x18
    0x215e4c0: call   1eb86b0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215e4c5: mov    DWORD PTR [rsp+0xb8],0x0
    0x215e4d0: lea    rdx,[rsp+0xb8]
    0x215e4d8: mov    QWORD PTR [rsp+0xb0],rbx
    0x215e4e0: mov    rdi,rbx
    0x215e4e3: mov    esi,eax
    0x215e4e5: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x215e4ea: lea    rbx,[rsp+0xb8]
    0x215e4f2: mov    rdi,rbx
    0x215e4f5: call   1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215e4fa: mov    rdi,QWORD PTR [r12+0x8]
    0x215e4ff: add    rdi,0x18
    0x215e503: call   1eb86b0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215e508: mov    BYTE PTR [rsp+0x88],0x1
    0x215e510: lea    rdx,[rsp+0x88]
    0x215e518: mov    rdi,rbx
    0x215e51b: mov    esi,eax
    0x215e51d: call   1e30190 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, bool const&)@plt>
    0x215e522: mov    QWORD PTR [rsp+0xa0],r15
    0x215e52a: mov    al,BYTE PTR [r12+0x11]
    0x215e52f: mov    BYTE PTR [rsp+0xf],al
    0x215e533: mov    BYTE PTR [r12+0x11],0x0
    0x215e539: mov    BYTE PTR [r12+0x10],0x1
    0x215e53f: lea    rbx,[r12+0x18]
    0x215e544: mov    rdi,rbx
    0x215e547: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215e54c: mov    rbp,rax
    0x215e54f: mov    QWORD PTR [rsp+0xa8],rbx
    0x215e557: mov    rdi,rbx
    0x215e55a: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215e55f: mov    QWORD PTR [rsp+0x100],rax
    0x215e567: cmp    rbp,rax
    0x215e56a: mov    QWORD PTR [rsp+0x28],r12
    0x215e56f: je     215e893
    0x215e575: xor    eax,eax
    0x215e577: mov    QWORD PTR [rsp+0x20],rax
    0x215e57c: lea    r15,[rsp+0x88]
    0x215e584: mov    QWORD PTR [rsp+0x108],rbp
    0x215e58c: mov    ebx,DWORD PTR [rbp+0x0]
    0x215e58f: mov    rdi,QWORD PTR [r12]
    0x215e593: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x215e598: mov    rdi,rax
    0x215e59b: mov    esi,ebx
    0x215e59d: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x215e5a2: test   rax,rax
    0x215e5a5: je     215e870
    0x215e5ab: xor    esi,esi
    0x215e5ad: mov    QWORD PTR [rsp+0x10],rax
    0x215e5b2: mov    rdi,QWORD PTR [rsp+0x10]
    0x215e5b7: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x215e5bc: mov    ebx,eax
    0x215e5be: mov    rdi,QWORD PTR [rsp+0x10]
    0x215e5c3: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x215e5c8: cmp    ebx,eax
    0x215e5ca: jle    215e5e0
    0x215e5cc: xor    esi,esi
    0x215e5ce: mov    rdi,QWORD PTR [rsp+0x10]
    0x215e5d3: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x215e5d8: mov    r14d,eax
    0x215e5db: jmp    215e5ed
    0x215e5dd: nop    DWORD PTR [rax]
    0x215e5e0: mov    rdi,QWORD PTR [rsp+0x10]
    0x215e5e5: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x215e5ea: mov    r14d,eax
    0x215e5ed: mov    rdi,QWORD PTR [rsp+0x10]
    0x215e5f2: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x215e5f7: mov    ebp,eax
    0x215e5f9: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x215e5fe: mov    rbx,rax
    0x215e601: mov    rdi,QWORD PTR [rsp+0x10]
    0x215e606: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x215e60b: mov    rdx,QWORD PTR [rsp+0x20]
    0x215e610: add    edx,r14d
    0x215e613: cvtsi2ss xmm0,ebp
    0x215e617: mulss  xmm0,DWORD PTR [rip+0xcac7b1]        # 2e0add0 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x30>
    0x215e61f: cvttss2si ecx,xmm0
    0x215e623: sub    edx,ecx
    0x215e625: mov    QWORD PTR [rsp+0x20],rdx
    0x215e62a: mov    rdi,rbx
    0x215e62d: mov    esi,eax
    0x215e62f: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x215e634: mov    rdi,rax
    0x215e637: call   1e7d7a0 <GameCore::Definition::Unit::GetAiInfoCollection() const@plt>
    0x215e63c: mov    QWORD PTR [rsp+0x110],rax
    0x215e644: mov    rdi,QWORD PTR [r12+0x8]
    0x215e649: add    rdi,0x18
    0x215e64d: call   1eb86b0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215e652: test   eax,eax
    0x215e654: je     215e870
    0x215e65a: mov    DWORD PTR [rsp+0x34],r13d
    0x215e65f: xor    r14d,r14d
    0x215e662: mov    rdi,QWORD PTR [r12+0x8]
    0x215e667: add    rdi,0x18
    0x215e66b: mov    rsi,r14
    0x215e66e: call   1eb8af0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x215e673: mov    r13,rax
    0x215e676: mov    rbp,QWORD PTR [rsp+0x110]
    0x215e67e: mov    rdi,rbp
    0x215e681: call   1f0e7b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::begin() const@plt>
    0x215e686: mov    rbx,rax
    0x215e689: mov    rdi,rbp
    0x215e68c: call   1e15290 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::end() const@plt>
    0x215e691: mov    r12,rax
    0x215e694: mov    QWORD PTR [rsp+0x88],r13
    0x215e69c: cmp    rbx,r12
    0x215e69f: je     215e723
    0x215e6a5: xor    ebp,ebp
    0x215e6a7: nop    WORD PTR [rax+rax*1+0x0]
    0x215e6b0: mov    rdi,r15
    0x215e6b3: mov    rsi,rbx
    0x215e6b6: call   2164320 <GameCore::AI::Operation::OperationTeam::UpdateUnits(unsigned int, FixedPointT<8u>, GameCore::Player::Instance const*, bool, bool)::$_5::operator()(GameCore::Definition::UnitAiInfo const* const&) const>
    0x215e6bb: movzx  eax,al
    0x215e6be: add    rbp,rax
    0x215e6c1: add    rbx,0x8
    0x215e6c5: cmp    r12,rbx
    0x215e6c8: jne    215e6b0
    0x215e6ca: test   rbp,rbp
    0x215e6cd: je     215e723
    0x215e6cf: cmp    BYTE PTR [r13+0x18],0x0
    0x215e6d4: je     215e710
    0x215e6d6: cmp    BYTE PTR [rsp+0x34],0x0
    0x215e6db: jne    215e710
    0x215e6dd: mov    rdi,QWORD PTR [rsp+0x10]
    0x215e6e2: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x215e6e7: mov    rdi,rax
    0x215e6ea: call   1f05c80 <GameCore::Formation::Instance::GetUnitCount() const@plt>
    0x215e6ef: cmp    eax,0x1
    0x215e6f2: jne    215e710
    0x215e6f4: mov    esi,0xffffffff
    0x215e6f9: mov    rdi,QWORD PTR [rsp+0x10]
    0x215e6fe: call   1e67db0 <GameCore::Unit::Instance::SetAiController(unsigned int)@plt>
    0x215e703: jmp    215e723
    0x215e705: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x215e710: mov    rdi,QWORD PTR [rsp+0xb0]
    0x215e718: mov    rsi,r14
    0x215e71b: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x215e720: add    DWORD PTR [rax],0x1
    0x215e723: cmp    DWORD PTR [r13+0x4],0xffffffff
    0x215e728: je     215e840
    0x215e72e: lea    rdi,[rsp+0xb8]
    0x215e736: mov    rsi,r14
    0x215e739: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x215e73e: mov    BYTE PTR [rax],0x0
    0x215e741: mov    rbx,QWORD PTR [rsp+0xa8]
    0x215e749: mov    rdi,rbx
    0x215e74c: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215e751: mov    r12,rax
    0x215e754: mov    rdi,rbx
    0x215e757: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215e75c: mov    QWORD PTR [rsp+0x60],rax
    0x215e761: cmp    r12,rax
    0x215e764: je     215e840
    0x215e76a: mov    QWORD PTR [rsp+0x40],r13
    0x215e76f: nop
    0x215e770: mov    ebx,DWORD PTR [r12]
    0x215e774: mov    rax,QWORD PTR [rsp+0x28]
    0x215e779: mov    rdi,QWORD PTR [rax]
    0x215e77c: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x215e781: mov    rdi,rax
    0x215e784: mov    esi,ebx
    0x215e786: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x215e78b: mov    rbx,rax
    0x215e78e: test   rbx,rbx
    0x215e791: je     215e817
    0x215e797: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x215e79c: mov    rbp,rax
    0x215e79f: mov    rdi,rbx
    0x215e7a2: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x215e7a7: mov    rdi,rbp
    0x215e7aa: mov    esi,eax
    0x215e7ac: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x215e7b1: mov    rdi,rax
    0x215e7b4: call   1e7d7a0 <GameCore::Definition::Unit::GetAiInfoCollection() const@plt>
    0x215e7b9: mov    rbp,rax
    0x215e7bc: mov    rdi,rbp
    0x215e7bf: call   1f0e7b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::begin() const@plt>
    0x215e7c4: mov    rbx,rax
    0x215e7c7: mov    rdi,rbp
    0x215e7ca: call   1e15290 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::end() const@plt>
    0x215e7cf: mov    rbp,rax
    0x215e7d2: mov    QWORD PTR [rsp+0x88],r13
    0x215e7da: cmp    rbx,rbp
    0x215e7dd: je     215e817
    0x215e7df: mov    r13,r14
    0x215e7e2: xor    r14d,r14d
    0x215e7e5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x215e7f0: mov    rdi,r15
    0x215e7f3: mov    rsi,rbx
    0x215e7f6: call   2164340 <GameCore::AI::Operation::OperationTeam::UpdateUnits(unsigned int, FixedPointT<8u>, GameCore::Player::Instance const*, bool, bool)::$_6::operator()(GameCore::Definition::UnitAiInfo const* const&) const>
    0x215e7fb: movzx  eax,al
    0x215e7fe: add    r14,rax
    0x215e801: add    rbx,0x8
    0x215e805: cmp    rbp,rbx
    0x215e808: jne    215e7f0
    0x215e80a: test   r14,r14
    0x215e80d: mov    r14,r13
    0x215e810: mov    r13,QWORD PTR [rsp+0x40]
    0x215e815: jne    215e828
    0x215e817: add    r12,0x4
    0x215e81b: cmp    r12,QWORD PTR [rsp+0x60]
    0x215e820: jne    215e770
    0x215e826: jmp    215e840
    0x215e828: lea    rdi,[rsp+0xb8]
    0x215e830: mov    rsi,r14
    0x215e833: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x215e838: mov    BYTE PTR [rax],0x1
    0x215e83b: nop    DWORD PTR [rax+rax*1+0x0]
    0x215e840: add    r14,0x1
    0x215e844: mov    r12,QWORD PTR [rsp+0x28]
    0x215e849: mov    rdi,QWORD PTR [r12+0x8]
    0x215e84e: add    rdi,0x18
    0x215e852: call   1eb86b0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215e857: mov    eax,eax
    0x215e859: cmp    r14,rax
    0x215e85c: jb     215e662
    0x215e862: mov    r13d,DWORD PTR [rsp+0x34]
    0x215e867: nop    WORD PTR [rax+rax*1+0x0]
    0x215e870: mov    rbp,QWORD PTR [rsp+0x108]
    0x215e878: add    rbp,0x4
    0x215e87c: cmp    rbp,QWORD PTR [rsp+0x100]
    0x215e884: jne    215e584
    0x215e88a: jmp    215e89a
    0x215e88c: xor    ebx,ebx
    0x215e88e: jmp    215edd6
    0x215e893: xor    eax,eax
    0x215e895: mov    QWORD PTR [rsp+0x20],rax
    0x215e89a: mov    ebx,DWORD PTR [r12+0x14]
    0x215e89f: mov    DWORD PTR [r12+0x14],0xffffffff
    0x215e8a8: mov    rdi,QWORD PTR [rsp+0xa8]
    0x215e8b0: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215e8b5: mov    ebp,eax
    0x215e8b7: lea    rdi,[rsp+0x88]
    0x215e8bf: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215e8c4: lea    rdi,[rsp+0xe8]
    0x215e8cc: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215e8d1: mov    DWORD PTR [rsp+0x40],ebx
    0x215e8d5: lea    rdi,[rsp+0xd0]
    0x215e8dd: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215e8e2: mov    rdi,QWORD PTR [r12+0x8]
    0x215e8e7: add    rdi,0x18
    0x215e8eb: call   1eb86b0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215e8f0: test   eax,eax
    0x215e8f2: je     215eac2
    0x215e8f8: mov    eax,ebp
    0x215e8fa: xorps  xmm0,xmm0
    0x215e8fd: cvtsi2ss xmm0,rax
    0x215e902: movss  DWORD PTR [rsp+0x60],xmm0
    0x215e908: add    ebp,0x1
    0x215e90b: xorps  xmm0,xmm0
    0x215e90e: cvtsi2ss xmm0,rbp
    0x215e913: movss  DWORD PTR [rsp+0x10],xmm0
    0x215e919: xor    ebp,ebp
    0x215e91b: lea    r15,[rsp+0xb8]
    0x215e923: lea    r13,[rsp+0x48]
    0x215e928: lea    r14,[rsp+0x88]
    0x215e930: mov    rdi,QWORD PTR [r12+0x8]
    0x215e935: add    rdi,0x18
    0x215e939: mov    rsi,rbp
    0x215e93c: call   1eb8af0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x215e941: mov    r12,rax
    0x215e944: mov    rdi,r15
    0x215e947: mov    rsi,rbp
    0x215e94a: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x215e94f: cmp    BYTE PTR [rax],0x0
    0x215e952: je     215eaa0
    0x215e958: mov    rdi,QWORD PTR [rsp+0xb0]
    0x215e960: mov    rsi,rbp
    0x215e963: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x215e968: mov    ebx,DWORD PTR [rax]
    0x215e96a: mov    eax,DWORD PTR [r12+0x8]
    0x215e96f: test   eax,eax
    0x215e971: js     215e9b0
    0x215e973: cmp    ebx,eax
    0x215e975: setge  al
    0x215e978: mov    rcx,QWORD PTR [rsp+0x28]
    0x215e97d: and    BYTE PTR [rcx+0x10],al
    0x215e980: cmp    ebx,DWORD PTR [r12+0x8]
    0x215e985: jge    215ea03
    0x215e987: mov    eax,DWORD PTR [r12]
    0x215e98b: mov    DWORD PTR [rsp+0x48],eax
    0x215e98f: lea    rdi,[rsp+0xe8]
    0x215e997: mov    rsi,r13
    0x215e99a: call   1e3cad0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int&&)@plt>
    0x215e99f: jmp    215ea30
    0x215e9a4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x215e9b0: movss  xmm0,DWORD PTR [r12+0x10]
    0x215e9b7: movss  xmm2,DWORD PTR [rsp+0x60]
    0x215e9bd: mulss  xmm0,xmm2
    0x215e9c1: cvttss2si eax,xmm0
    0x215e9c5: cmp    ebx,eax
    0x215e9c7: setge  al
    0x215e9ca: mov    rcx,QWORD PTR [rsp+0x28]
    0x215e9cf: and    BYTE PTR [rcx+0x10],al
    0x215e9d2: xorps  xmm0,xmm0
    0x215e9d5: cvtsi2ss xmm0,ebx
    0x215e9d9: movss  xmm1,DWORD PTR [r12+0x10]
    0x215e9e0: mulss  xmm1,xmm2
    0x215e9e4: ucomiss xmm1,xmm0
    0x215e9e7: jbe    215ea18
    0x215e9e9: mov    eax,DWORD PTR [r12]
    0x215e9ed: mov    DWORD PTR [rsp+0x48],eax
    0x215e9f1: lea    rdi,[rsp+0xe8]
    0x215e9f9: mov    rsi,r13
    0x215e9fc: call   1e3cad0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int&&)@plt>
    0x215ea01: jmp    215ea30
    0x215ea03: mov    eax,DWORD PTR [r12]
    0x215ea07: mov    DWORD PTR [rsp+0x48],eax
    0x215ea0b: mov    rdi,r14
    0x215ea0e: mov    rsi,r13
    0x215ea11: call   1e3cad0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int&&)@plt>
    0x215ea16: jmp    215ea30
    0x215ea18: mov    eax,DWORD PTR [r12]
    0x215ea1c: mov    DWORD PTR [rsp+0x48],eax
    0x215ea20: mov    rdi,r14
    0x215ea23: mov    rsi,r13
    0x215ea26: call   1e3cad0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int&&)@plt>
    0x215ea2b: nop    DWORD PTR [rax+rax*1+0x0]
    0x215ea30: mov    eax,DWORD PTR [r12+0xc]
    0x215ea35: test   eax,eax
    0x215ea37: js     215ea60
    0x215ea39: cmp    ebx,eax
    0x215ea3b: jl     215eaa0
    0x215ea3d: mov    eax,DWORD PTR [r12]
    0x215ea41: mov    DWORD PTR [rsp+0x48],eax
    0x215ea45: lea    rdi,[rsp+0xd0]
    0x215ea4d: mov    rsi,r13
    0x215ea50: call   1e3cad0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int&&)@plt>
    0x215ea55: jmp    215eaa0
    0x215ea57: nop    WORD PTR [rax+rax*1+0x0]
    0x215ea60: add    ebx,0x1
    0x215ea63: xorps  xmm0,xmm0
    0x215ea66: cvtsi2ss xmm0,ebx
    0x215ea6a: movss  xmm1,DWORD PTR [r12+0x14]
    0x215ea71: mulss  xmm1,DWORD PTR [rsp+0x10]
    0x215ea77: ucomiss xmm0,xmm1
    0x215ea7a: jbe    215eaa0
    0x215ea7c: mov    eax,DWORD PTR [r12]
    0x215ea80: mov    DWORD PTR [rsp+0x48],eax
    0x215ea84: lea    rdi,[rsp+0xd0]
    0x215ea8c: mov    rsi,r13
    0x215ea8f: call   1e3cad0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int&&)@plt>
    0x215ea94: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x215eaa0: add    rbp,0x1
    0x215eaa4: mov    r12,QWORD PTR [rsp+0x28]
    0x215eaa9: mov    rdi,QWORD PTR [r12+0x8]
    0x215eaae: add    rdi,0x18
    0x215eab2: call   1eb86b0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215eab7: mov    eax,eax
    0x215eab9: cmp    rbp,rax
    0x215eabc: jb     215e930
    0x215eac2: mov    al,BYTE PTR [r12+0x10]
    0x215eac7: test   al,al
    0x215eac9: je     215eb7c
    0x215eacf: mov    rcx,QWORD PTR [r12+0x8]
    0x215ead4: movss  xmm0,DWORD PTR [rcx+0x8]
    0x215ead9: xorps  xmm1,xmm1
    0x215eadc: ucomiss xmm0,xmm1
    0x215eadf: jne    215eae7
    0x215eae1: jnp    215eb7c
    0x215eae7: mov    rdi,QWORD PTR [r12]
    0x215eaeb: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x215eaf0: mov    rbp,rax
    0x215eaf3: mov    rax,QWORD PTR [r12+0x8]
    0x215eaf8: movss  xmm0,DWORD PTR [rax+0x8]
    0x215eafd: lea    rdi,[rsp+0x80]
    0x215eb05: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x215eb0a: mov    r14,QWORD PTR [rsp+0xa0]
    0x215eb12: mov    rbx,QWORD PTR [rsp+0x20]
    0x215eb17: mov    r15b,BYTE PTR [rsp+0xf]
    0x215eb1c: mov    r13d,DWORD PTR [rsp+0x40]
    0x215eb21: lea    rdi,[rsp+0x78]
    0x215eb26: mov    rsi,QWORD PTR [rsp+0x38]
    0x215eb2b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x215eb30: lea    rdi,[rsp+0x48]
    0x215eb35: lea    rdx,[rsp+0x80]
    0x215eb3d: lea    r8,[rsp+0x78]
    0x215eb42: mov    rsi,rbp
    0x215eb45: mov    rcx,r14
    0x215eb48: call   1e71c40 <GameCore::AI::Military::GetOperationAdvantage(FixedPointT<8u>, GameCore::Player::Instance const*, FixedPointT<8u>) const@plt>
    0x215eb4d: lea    rdi,[rsp+0x18]
    0x215eb52: lea    rsi,[rsp+0x48]
    0x215eb57: mov    rdx,QWORD PTR [rsp+0x38]
    0x215eb5c: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x215eb61: lea    rdi,[rsp+0x18]
    0x215eb66: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x215eb6b: cmp    ebx,eax
    0x215eb6d: jl     215eb75
    0x215eb6f: mov    BYTE PTR [r12+0x11],0x1
    0x215eb75: mov    al,BYTE PTR [r12+0x11]
    0x215eb7a: jmp    215eb98
    0x215eb7c: mov    BYTE PTR [r12+0x11],al
    0x215eb81: mov    r14,QWORD PTR [rsp+0xa0]
    0x215eb89: mov    rbx,QWORD PTR [rsp+0x20]
    0x215eb8e: mov    r15b,BYTE PTR [rsp+0xf]
    0x215eb93: mov    r13d,DWORD PTR [rsp+0x40]
    0x215eb98: mov    BYTE PTR [r12+0x12],al
    0x215eb9d: test   al,al
    0x215eb9f: je     215ec28
    0x215eba5: mov    rax,QWORD PTR [r12+0x8]
    0x215ebaa: movss  xmm0,DWORD PTR [rax+0xc]
    0x215ebaf: xorps  xmm1,xmm1
    0x215ebb2: ucomiss xmm0,xmm1
    0x215ebb5: jne    215ebb9
    0x215ebb7: jnp    215ec28
    0x215ebb9: mov    rdi,QWORD PTR [r12]
    0x215ebbd: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x215ebc2: mov    rbp,rax
    0x215ebc5: mov    rax,QWORD PTR [r12+0x8]
    0x215ebca: movss  xmm0,DWORD PTR [rax+0xc]
    0x215ebcf: lea    rdi,[rsp+0x70]
    0x215ebd4: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x215ebd9: lea    rdi,[rsp+0x68]
    0x215ebde: mov    rsi,QWORD PTR [rsp+0x38]
    0x215ebe3: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x215ebe8: lea    rdi,[rsp+0x48]
    0x215ebed: lea    rdx,[rsp+0x70]
    0x215ebf2: lea    r8,[rsp+0x68]
    0x215ebf7: mov    rsi,rbp
    0x215ebfa: mov    rcx,r14
    0x215ebfd: call   1e71c40 <GameCore::AI::Military::GetOperationAdvantage(FixedPointT<8u>, GameCore::Player::Instance const*, FixedPointT<8u>) const@plt>
    0x215ec02: lea    rdi,[rsp+0x18]
    0x215ec07: lea    rsi,[rsp+0x48]
    0x215ec0c: mov    rdx,QWORD PTR [rsp+0x38]
    0x215ec11: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x215ec16: lea    rdi,[rsp+0x18]
    0x215ec1b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x215ec20: cmp    ebx,eax
    0x215ec22: setge  BYTE PTR [r12+0x12]
    0x215ec28: cmp    r13d,0xffffffff
    0x215ec2c: je     215ecee
    0x215ec32: cmp    r15b,BYTE PTR [r12+0x11]
    0x215ec37: jne    215ecee
    0x215ec3d: lea    rbp,[rsp+0xe8]
    0x215ec45: mov    rdi,rbp
    0x215ec48: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215ec4d: test   eax,eax
    0x215ec4f: lea    rax,[rsp+0x88]
    0x215ec57: cmove  rbp,rax
    0x215ec5b: lea    rdi,[rsp+0x48]
    0x215ec60: mov    rsi,rbp
    0x215ec63: call   1e357a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x215ec68: mov    rdi,QWORD PTR [r12]
    0x215ec6c: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x215ec71: mov    rdi,rax
    0x215ec74: call   1ee9f70 <GameCore::AI::GrandStrategic::GetUnitProduction()@plt>
    0x215ec79: mov    rbp,rax
    0x215ec7c: lea    rdi,[rsp+0x160]
    0x215ec84: lea    rsi,[rsp+0x48]
    0x215ec89: call   1e357a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x215ec8e: lea    rdi,[rsp+0x148]
    0x215ec96: lea    rsi,[rsp+0xd0]
    0x215ec9e: call   1e357a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x215eca3: lea    rdx,[rsp+0x160]
    0x215ecab: lea    rcx,[rsp+0x148]
    0x215ecb3: mov    rdi,rbp
    0x215ecb6: mov    esi,r13d
    0x215ecb9: call   1e7a520 <GameCore::AI::UnitProduction::HasUnitTagHashes(GameCore::UnitTypes, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >)@plt>
    0x215ecbe: mov    ebp,eax
    0x215ecc0: lea    rdi,[rsp+0x148]
    0x215ecc8: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215eccd: lea    rdi,[rsp+0x160]
    0x215ecd5: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215ecda: test   bpl,bpl
    0x215ecdd: je     215ece4
    0x215ecdf: mov    DWORD PTR [r12+0x14],r13d
    0x215ece4: lea    rdi,[rsp+0x48]
    0x215ece9: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215ecee: cmp    DWORD PTR [r12+0x14],0xffffffff
    0x215ecf4: je     215ed01
    0x215ecf6: cmp    r15b,BYTE PTR [r12+0x11]
    0x215ecfb: je     215eda2
    0x215ed01: mov    rdi,QWORD PTR [r12]
    0x215ed05: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x215ed0a: mov    rdi,rax
    0x215ed0d: call   1ee9f70 <GameCore::AI::GrandStrategic::GetUnitProduction()@plt>
    0x215ed12: mov    r15,rax
    0x215ed15: lea    rbp,[rsp+0xe8]
    0x215ed1d: mov    rdi,rbp
    0x215ed20: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215ed25: test   eax,eax
    0x215ed27: lea    rsi,[rsp+0x88]
    0x215ed2f: cmovne rsi,rbp
    0x215ed33: lea    rdi,[rsp+0x130]
    0x215ed3b: call   1e357a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x215ed40: lea    rdi,[rsp+0x118]
    0x215ed48: lea    rsi,[rsp+0xd0]
    0x215ed50: call   1e357a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x215ed55: test   r14,r14
    0x215ed58: je     215ed66
    0x215ed5a: mov    rdi,r14
    0x215ed5d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x215ed62: mov    ecx,eax
    0x215ed64: jmp    215ed6b
    0x215ed66: mov    ecx,0xffffffff
    0x215ed6b: lea    rsi,[rsp+0x130]
    0x215ed73: lea    rdx,[rsp+0x118]
    0x215ed7b: mov    rdi,r15
    0x215ed7e: call   1f73e40 <GameCore::AI::UnitProduction::GetBestUnitWith(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::PlayerTypes) const@plt>
    0x215ed83: mov    DWORD PTR [r12+0x14],eax
    0x215ed88: lea    rdi,[rsp+0x118]
    0x215ed90: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215ed95: lea    rdi,[rsp+0x130]
    0x215ed9d: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215eda2: lea    rdi,[rsp+0xd0]
    0x215edaa: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215edaf: lea    rdi,[rsp+0xe8]
    0x215edb7: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215edbc: lea    rdi,[rsp+0x88]
    0x215edc4: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215edc9: lea    rdi,[rsp+0xb8]
    0x215edd1: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215edd6: mov    eax,ebx
    0x215edd8: add    rsp,0x178
    0x215eddf: pop    rbx
    0x215ede0: pop    r12
    0x215ede2: pop    r13
    0x215ede4: pop    r14
    0x215ede6: pop    r15
    0x215ede8: pop    rbp
    0x215ede9: ret
    0x215edea: mov    rbx,rax
    0x215eded: lea    rdi,[rsp+0x148]
    0x215edf5: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215edfa: jmp    215edff
    0x215edfc: mov    rbx,rax
    0x215edff: lea    rdi,[rsp+0x160]
    0x215ee07: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215ee0c: jmp    215ee11
    0x215ee0e: mov    rbx,rax
    0x215ee11: lea    rdi,[rsp+0x48]
    0x215ee16: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215ee1b: jmp    215ee70
    0x215ee1d: jmp    215ee6d
    0x215ee1f: jmp    215ee6d
    0x215ee21: jmp    215ee6d
    0x215ee23: mov    rbx,rax
    0x215ee26: jmp    215ee3a
    0x215ee28: jmp    215ee6d
    0x215ee2a: mov    rbx,rax
    0x215ee2d: lea    rdi,[rsp+0x118]
    0x215ee35: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215ee3a: lea    rdi,[rsp+0x130]
    0x215ee42: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215ee47: jmp    215ee70
    0x215ee49: jmp    215ee6d
    0x215ee4b: jmp    215ee6d
    0x215ee4d: mov    rbx,rax
    0x215ee50: jmp    215ee7d
    0x215ee52: mov    rbx,rax
    0x215ee55: jmp    215ee8a
    0x215ee57: jmp    215ee9d
    0x215ee59: jmp    215ee9d
    0x215ee5b: jmp    215ee9d
    0x215ee5d: jmp    215ee6d
    0x215ee5f: jmp    215ee6d
    0x215ee61: jmp    215ee6d
    0x215ee63: jmp    215ee6d
    0x215ee65: jmp    215ee6d
    0x215ee67: jmp    215ee6d
    0x215ee69: jmp    215ee9d
    0x215ee6b: jmp    215ee9d
    0x215ee6d: mov    rbx,rax
    0x215ee70: lea    rdi,[rsp+0xd0]
    0x215ee78: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215ee7d: lea    rdi,[rsp+0xe8]
    0x215ee85: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215ee8a: lea    rdi,[rsp+0x88]
    0x215ee92: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215ee97: jmp    215eea0
    0x215ee99: jmp    215ee9d
    0x215ee9b: jmp    215ee9d
    0x215ee9d: mov    rbx,rax
    0x215eea0: lea    rdi,[rsp+0xb8]
    0x215eea8: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215eead: mov    rdi,rbx
    0x215eeb0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x215e420";
}
// XP2 pending 0x2161420
void GameCore::AI::Operation::OperationTeam::UpdateMovePoints() {
    /* XP2 assembly
    0x2161420: push   rbp
    0x2161421: push   r15
    0x2161423: push   r14
    0x2161425: push   r13
    0x2161427: push   r12
    0x2161429: push   rbx
    0x216142a: sub    rsp,0xd8
    0x2161431: mov    rbx,rdi
    0x2161434: cmp    QWORD PTR [rbx],0x0
    0x2161438: je     2161891
    0x216143e: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2161443: mov    rbp,rbx
    0x2161446: mov    rbx,rax
    0x2161449: mov    rdi,rbx
    0x216144c: call   1f26a80 <GameCore::Map::IInstance::GetGridWidth() const@plt>
    0x2161451: mov    r12d,eax
    0x2161454: mov    rdi,rbx
    0x2161457: call   1e381e0 <GameCore::Map::IInstance::GetGridHeight() const@plt>
    0x216145c: mov    DWORD PTR [rsp+0x3c],eax
    0x2161460: mov    rdi,rbx
    0x2161463: call   1f37530 <GameCore::Map::IInstance::IsWrapX() const@plt>
    0x2161468: mov    r14d,eax
    0x216146b: mov    QWORD PTR [rsp+0x80],rbx
    0x2161473: mov    rdi,rbx
    0x2161476: call   1ea6e30 <GameCore::Map::IInstance::IsWrapY() const@plt>
    0x216147b: mov    r15d,eax
    0x216147e: lea    rbx,[rbp+0xe8]
    0x2161485: mov    QWORD PTR [rsp+0x28],rbp
    0x216148a: lea    rbp,[rbp+0xf0]
    0x2161491: mov    rdi,rbx
    0x2161494: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2161499: test   al,al
    0x216149b: jne    21614a4
    0x216149d: mov    rax,QWORD PTR [rbp+0x0]
    0x21614a1: mov    QWORD PTR [rbx],rax
    0x21614a4: movzx  r15d,r15b
    0x21614a8: mov    DWORD PTR [rsp],r15d
    0x21614ac: movzx  r9d,r14b
    0x21614b0: lea    r14,[rsp+0x40]
    0x21614b5: mov    rdi,r14
    0x21614b8: mov    QWORD PTR [rsp+0x68],rbp
    0x21614bd: mov    rsi,rbp
    0x21614c0: mov    rdx,rbx
    0x21614c3: mov    DWORD PTR [rsp+0x64],r12d
    0x21614c8: mov    ecx,r12d
    0x21614cb: mov    r8d,DWORD PTR [rsp+0x3c]
    0x21614d0: mov    DWORD PTR [rsp+0x60],r9d
    0x21614d5: call   1e2b460 <GameCore::Map::GetPlotDelta(GameCore::PlotCoord const&, GameCore::PlotCoord const&, int, int, bool, bool)@plt>
    0x21614da: mov    rdi,r14
    0x21614dd: call   1f5a6a0 <GameCore::Map::HexMagnitudeSq(GameCore::PlotCoord const&)@plt>
    0x21614e2: movss  DWORD PTR [rsp+0x24],xmm0
    0x21614e8: lea    rbp,[rsp+0x50]
    0x21614ed: mov    rdi,rbp
    0x21614f0: mov    QWORD PTR [rsp+0x78],rbx
    0x21614f5: mov    rsi,rbx
    0x21614f8: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21614fd: mov    r12,QWORD PTR [rsp+0x28]
    0x2161502: mov    edi,DWORD PTR [r12+0xe8]
    0x216150a: mov    esi,DWORD PTR [r12+0xec]
    0x2161512: call   1e79890 <GameCore::Map::Hexspace::PlotXToX(int, int)@plt>
    0x2161517: mov    DWORD PTR [rsp+0x50],eax
    0x216151b: lea    rdi,[rsp+0x18]
    0x2161520: mov    rsi,rbp
    0x2161523: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2161528: lea    rbp,[r12+0x18]
    0x216152d: mov    rdi,rbp
    0x2161530: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2161535: mov    r14,rax
    0x2161538: mov    rdi,rbp
    0x216153b: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2161540: mov    rbx,rax
    0x2161543: cmp    r14,rbx
    0x2161546: je     216170c
    0x216154c: mov    DWORD PTR [rsp+0x5c],r15d
    0x2161551: movss  xmm0,DWORD PTR [rsp+0x24]
    0x2161557: cvtss2sd xmm0,xmm0
    0x216155b: movsd  QWORD PTR [rsp+0x88],xmm0
    0x2161564: xor    r15d,r15d
    0x2161567: xorpd  xmm0,xmm0
    0x216156b: movsd  QWORD PTR [rsp+0x70],xmm0
    0x2161571: mov    QWORD PTR [rsp+0x48],rbx
    0x2161576: cs nop WORD PTR [rax+rax*1+0x0]
    0x2161580: mov    ebp,DWORD PTR [r14]
    0x2161583: mov    rdi,QWORD PTR [r12]
    0x2161587: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x216158c: mov    rdi,rax
    0x216158f: mov    esi,ebp
    0x2161591: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2161596: mov    r13,rax
    0x2161599: test   r13,r13
    0x216159c: je     21616fd
    0x21615a2: mov    rdi,r13
    0x21615a5: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x21615aa: test   al,al
    0x21615ac: jne    21616fd
    0x21615b2: mov    rdi,r13
    0x21615b5: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x21615ba: test   eax,eax
    0x21615bc: sete   BYTE PTR [rsp+0x17]
    0x21615c1: and    r15b,0x1
    0x21615c5: mov    DWORD PTR [rsp+0x24],r15d
    0x21615ca: mov    rdi,r13
    0x21615cd: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x21615d2: mov    r12d,DWORD PTR [rsp+0x5c]
    0x21615d7: mov    DWORD PTR [rsp],r12d
    0x21615db: lea    rcx,[rsp+0x30]
    0x21615e0: mov    rdi,rcx
    0x21615e3: mov    rsi,QWORD PTR [rsp+0x78]
    0x21615e8: mov    rdx,rax
    0x21615eb: mov    ebp,DWORD PTR [rsp+0x64]
    0x21615ef: mov    ecx,ebp
    0x21615f1: mov    r15d,DWORD PTR [rsp+0x3c]
    0x21615f6: mov    r8d,r15d
    0x21615f9: mov    ebx,DWORD PTR [rsp+0x60]
    0x21615fd: mov    r9d,ebx
    0x2161600: call   1e2b460 <GameCore::Map::GetPlotDelta(GameCore::PlotCoord const&, GameCore::PlotCoord const&, int, int, bool, bool)@plt>
    0x2161605: lea    rdi,[rsp+0x30]
    0x216160a: lea    rax,[rsp+0x40]
    0x216160f: mov    rsi,rax
    0x2161612: call   1ed01d0 <GameCore::Map::HexDotProduct(GameCore::PlotCoord const&, GameCore::PlotCoord const&)@plt>
    0x2161617: ucomiss xmm0,DWORD PTR [rip+0xc9c562]        # 2dfdb80 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x50>
    0x216161e: jbe    216162f
    0x2161620: mov    r15d,DWORD PTR [rsp+0x24]
    0x2161625: mov    rbx,QWORD PTR [rsp+0x48]
    0x216162a: jmp    21616f3
    0x216162f: cvtss2sd xmm0,xmm0
    0x2161633: movsd  QWORD PTR [rsp+0x90],xmm0
    0x216163c: mov    rdi,r13
    0x216163f: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2161644: mov    DWORD PTR [rsp],r12d
    0x2161648: lea    r12,[rsp+0x98]
    0x2161650: mov    rdi,r12
    0x2161653: mov    rsi,QWORD PTR [rsp+0x68]
    0x2161658: mov    rdx,rax
    0x216165b: mov    ecx,ebp
    0x216165d: mov    r8d,r15d
    0x2161660: mov    r9d,ebx
    0x2161663: call   1e2b460 <GameCore::Map::GetPlotDelta(GameCore::PlotCoord const&, GameCore::PlotCoord const&, int, int, bool, bool)@plt>
    0x2161668: mov    rdi,r12
    0x216166b: lea    rsi,[rsp+0x40]
    0x2161670: call   1ed01d0 <GameCore::Map::HexDotProduct(GameCore::PlotCoord const&, GameCore::PlotCoord const&)@plt>
    0x2161675: movsd  xmm2,QWORD PTR [rsp+0x90]
    0x216167e: movsd  xmm1,QWORD PTR [rsp+0x70]
    0x2161684: ucomisd xmm1,xmm2
    0x2161688: jbe    2161620
    0x216168a: cvtss2sd xmm0,xmm0
    0x216168e: mulsd  xmm0,xmm2
    0x2161692: ucomisd xmm0,QWORD PTR [rip+0xccac0e]        # 2e2c2a8 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Military, void, GameCore::PlayerTypes>(GameCore::AI::Military*, void (GameCore::AI::Military::*)(GameCore::PlayerTypes))::{lambda(GameCore::PlayerTypes)#1}+0xc8>
    0x216169a: mov    r15d,DWORD PTR [rsp+0x24]
    0x216169f: mov    rbx,QWORD PTR [rsp+0x48]
    0x21616a4: ja     21616f3
    0x21616a6: xorps  xmm0,xmm0
    0x21616a9: cvtsi2sd xmm0,DWORD PTR [rsp+0x40]
    0x21616af: mulsd  xmm0,xmm2
    0x21616b3: movsd  xmm1,QWORD PTR [rsp+0x88]
    0x21616bc: divsd  xmm0,xmm1
    0x21616c0: cvttsd2si eax,xmm0
    0x21616c4: mov    ecx,DWORD PTR [rsp+0x50]
    0x21616c8: sub    ecx,eax
    0x21616ca: mov    DWORD PTR [rsp+0x18],ecx
    0x21616ce: xorps  xmm0,xmm0
    0x21616d1: cvtsi2sd xmm0,DWORD PTR [rsp+0x44]
    0x21616d7: mulsd  xmm0,xmm2
    0x21616db: divsd  xmm0,xmm1
    0x21616df: cvttsd2si eax,xmm0
    0x21616e3: mov    ecx,DWORD PTR [rsp+0x54]
    0x21616e7: sub    ecx,eax
    0x21616e9: mov    DWORD PTR [rsp+0x1c],ecx
    0x21616ed: movsd  QWORD PTR [rsp+0x70],xmm2
    0x21616f3: or     r15b,BYTE PTR [rsp+0x17]
    0x21616f8: mov    r12,QWORD PTR [rsp+0x28]
    0x21616fd: add    r14,0x4
    0x2161701: cmp    rbx,r14
    0x2161704: jne    2161580
    0x216170a: jmp    216170f
    0x216170c: xor    r15d,r15d
    0x216170f: mov    edi,DWORD PTR [rsp+0x18]
    0x2161713: mov    esi,DWORD PTR [rsp+0x1c]
    0x2161717: call   1e1f390 <GameCore::Map::Hexspace::XToPlotX(int, int)@plt>
    0x216171c: mov    edx,DWORD PTR [rsp+0x1c]
    0x2161720: lea    rdi,[rsp+0x30]
    0x2161725: mov    esi,eax
    0x2161727: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x216172c: mov    rax,QWORD PTR [rsp+0x30]
    0x2161731: mov    QWORD PTR [rsp+0x18],rax
    0x2161736: mov    rbx,QWORD PTR [rsp+0x80]
    0x216173e: mov    rax,QWORD PTR [rbx]
    0x2161741: lea    rbp,[rsp+0x18]
    0x2161746: mov    rdi,rbx
    0x2161749: mov    rsi,rbp
    0x216174c: call   QWORD PTR [rax+0x78]
    0x216174f: mov    r14,rax
    0x2161752: mov    rdi,rbp
    0x2161755: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x216175a: test   al,al
    0x216175c: mov    rbp,QWORD PTR [rsp+0x78]
    0x2161761: je     21617d3
    0x2161763: test   r14,r14
    0x2161766: je     21617d3
    0x2161768: mov    rdi,r14
    0x216176b: call   1fb9140 <GameCore::Map::Plot::Instance::IsImpassable() const@plt>
    0x2161770: test   al,al
    0x2161772: jne    21617d3
    0x2161774: mov    rdi,r14
    0x2161777: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x216177c: cmp    eax,0xffffffff
    0x216177f: je     216179e
    0x2161781: mov    rdi,r14
    0x2161784: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2161789: mov    r12d,eax
    0x216178c: mov    rax,QWORD PTR [rsp+0x28]
    0x2161791: mov    rdi,QWORD PTR [rax]
    0x2161794: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2161799: cmp    r12d,eax
    0x216179c: jne    21617d3
    0x216179e: mov    rax,QWORD PTR [rsp+0x28]
    0x21617a3: mov    rax,QWORD PTR [rax+0x8]
    0x21617a7: cmp    BYTE PTR [rax+0x10],0x0
    0x21617ab: je     21617ca
    0x21617ad: mov    rdi,r14
    0x21617b0: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x21617b5: mov    r12d,eax
    0x21617b8: mov    rax,QWORD PTR [rsp+0x28]
    0x21617bd: mov    rdi,QWORD PTR [rax]
    0x21617c0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21617c5: cmp    r12d,eax
    0x21617c8: jne    21617d3
    0x21617ca: mov    rax,QWORD PTR [rsp+0x18]
    0x21617cf: mov    QWORD PTR [rbp+0x0],rax
    0x21617d3: test   r15b,0x1
    0x21617d7: je     2161852
    0x21617d9: test   r14,r14
    0x21617dc: je     2161852
    0x21617de: mov    rdi,r14
    0x21617e1: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x21617e6: test   al,al
    0x21617e8: jne    2161852
    0x21617ea: lea    r14,[rsp+0x18]
    0x21617ef: mov    rdi,r14
    0x21617f2: call   1e3dd70 <GameCore::PlotCoord::SetInvalid()@plt>
    0x21617f7: mov    rax,QWORD PTR [rbx]
    0x21617fa: mov    rdi,rbx
    0x21617fd: mov    rsi,QWORD PTR [rsp+0x68]
    0x2161802: call   QWORD PTR [rax+0x78]
    0x2161805: mov    r12,rax
    0x2161808: lea    r15,[rsp+0xa0]
    0x2161810: mov    rdi,r15
    0x2161813: mov    rsi,r14
    0x2161816: call   21618c0 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14, void>(GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14)>
    0x216181b: mov    edx,0x3
    0x2161820: mov    rdi,rbx
    0x2161823: mov    rsi,r12
    0x2161826: mov    rcx,r15
    0x2161829: call   1f7fbd0 <GameCore::Map::IInstance::IterateNeighbors(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x216182e: lea    rdi,[rsp+0xa0]
    0x2161836: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x216183b: lea    rdi,[rsp+0x18]
    0x2161840: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2161845: test   al,al
    0x2161847: je     2161852
    0x2161849: mov    rax,QWORD PTR [rsp+0x18]
    0x216184e: mov    QWORD PTR [rbp+0x0],rax
    0x2161852: mov    rdi,rbp
    0x2161855: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x216185a: test   al,al
    0x216185c: je     2161891
    0x216185e: mov    rax,QWORD PTR [rbx]
    0x2161861: mov    rdi,rbx
    0x2161864: mov    rsi,rbp
    0x2161867: call   QWORD PTR [rax+0x78]
    0x216186a: test   rax,rax
    0x216186d: je     2161891
    0x216186f: mov    rax,QWORD PTR [rbx]
    0x2161872: mov    rdi,rbx
    0x2161875: mov    rsi,rbp
    0x2161878: call   QWORD PTR [rax+0x78]
    0x216187b: lea    rdi,[rsp+0x30]
    0x2161880: mov    rsi,rax
    0x2161883: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2161888: mov    rax,QWORD PTR [rsp+0x30]
    0x216188d: mov    QWORD PTR [rbp+0x0],rax
    0x2161891: add    rsp,0xd8
    0x2161898: pop    rbx
    0x2161899: pop    r12
    0x216189b: pop    r13
    0x216189d: pop    r14
    0x216189f: pop    r15
    0x21618a1: pop    rbp
    0x21618a2: ret
    0x21618a3: mov    rbx,rax
    0x21618a6: lea    rdi,[rsp+0xa0]
    0x21618ae: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x21618b3: mov    rdi,rbx
    0x21618b6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2161420";
}
// XP2 pending 0x215ef50
bool GameCore::AI::Operation::OperationTeam::ChooseForRecruiting(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & possibleUnits, GameCore::FixedPoint enemyStrength, const GameCore::Player::Instance * enemy, bool ongoingRecruitment, int range, const String::Basic & opName) {
    /* XP2 assembly
    0x215ef50: push   rbp
    0x215ef51: push   r15
    0x215ef53: push   r14
    0x215ef55: push   r13
    0x215ef57: push   r12
    0x215ef59: push   rbx
    0x215ef5a: sub    rsp,0x78
    0x215ef5e: mov    ebp,r9d
    0x215ef61: mov    DWORD PTR [rsp+0x4],r8d
    0x215ef66: mov    r15,rcx
    0x215ef69: mov    r13,rdx
    0x215ef6c: mov    r12,rsi
    0x215ef6f: mov    r14,rdi
    0x215ef72: cmp    QWORD PTR [r14+0x8],0x0
    0x215ef77: je     215f1ea
    0x215ef7d: lea    rdi,[r14+0x18]
    0x215ef81: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215ef86: lea    rbx,[rsp+0x30]
    0x215ef8b: mov    rdi,rbx
    0x215ef8e: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215ef93: mov    rdi,r12
    0x215ef96: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215ef9b: mov    esi,eax
    0x215ef9d: mov    rdi,rbx
    0x215efa0: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x215efa5: test   ebp,ebp
    0x215efa7: jle    215f049
    0x215efad: mov    QWORD PTR [rsp+0x48],r13
    0x215efb2: mov    QWORD PTR [rsp+0x50],r15
    0x215efb7: lea    rax,[r14+0xf0]
    0x215efbe: lea    rsi,[r14+0xe8]
    0x215efc5: cmp    BYTE PTR [rsp+0x4],0x0
    0x215efca: cmovne rsi,rax
    0x215efce: lea    rdi,[rsp+0x28]
    0x215efd3: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x215efd8: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x215efdd: mov    QWORD PTR [rsp+0x58],rax
    0x215efe2: mov    rdi,r12
    0x215efe5: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215efea: mov    rbx,rax
    0x215efed: mov    rdi,r12
    0x215eff0: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215eff5: mov    r15,rax
    0x215eff8: lea    r13,[rsp+0x60]
    0x215effd: lea    rsi,[rsp+0x28]
    0x215f002: mov    rdi,r13
    0x215f005: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x215f00a: lea    rax,[rsp+0x58]
    0x215f00f: mov    QWORD PTR [rsp+0x68],rax
    0x215f014: mov    DWORD PTR [rsp+0x70],ebp
    0x215f018: mov    rdi,rbx
    0x215f01b: mov    rsi,r15
    0x215f01e: mov    rdx,r13
    0x215f021: call   215f220 <GameCore::Unit::Instance** std::__1::remove_if<GameCore::Unit::Instance**, GameCore::AI::Operation::OperationTeam::ChooseForRecruiting(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, GameCore::Player::Instance const*, bool, int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)::$_7>(GameCore::Unit::Instance**, GameCore::Unit::Instance**, GameCore::AI::Operation::OperationTeam::ChooseForRecruiting(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, GameCore::Player::Instance const*, bool, int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)::$_7)>
    0x215f026: mov    rbx,rax
    0x215f029: mov    rdi,r12
    0x215f02c: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215f031: mov    rdi,r12
    0x215f034: mov    rsi,rbx
    0x215f037: mov    rdx,rax
    0x215f03a: call   1ed1ff0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::Unit::Instance**, GameCore::Unit::Instance**)@plt>
    0x215f03f: mov    r15,QWORD PTR [rsp+0x50]
    0x215f044: mov    r13,QWORD PTR [rsp+0x48]
    0x215f049: mov    rbx,QWORD PTR [r14]
    0x215f04c: test   rbx,rbx
    0x215f04f: je     215f149
    0x215f055: mov    rdi,r12
    0x215f058: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215f05d: mov    rbp,rax
    0x215f060: mov    rdi,r12
    0x215f063: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215f068: mov    rdi,rbp
    0x215f06b: mov    rsi,rax
    0x215f06e: mov    rdx,rbx
    0x215f071: call   215f2b0 <GameCore::Unit::Instance** std::__1::remove_if<GameCore::Unit::Instance**, GameCore::AI::Operation::OperationTeam::ChooseForRecruiting(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, GameCore::Player::Instance const*, bool, int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)::$_8>(GameCore::Unit::Instance**, GameCore::Unit::Instance**, GameCore::AI::Operation::OperationTeam::ChooseForRecruiting(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, GameCore::Player::Instance const*, bool, int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)::$_8)>
    0x215f076: mov    rbx,rax
    0x215f079: mov    rdi,r12
    0x215f07c: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215f081: mov    rdi,r12
    0x215f084: mov    rsi,rbx
    0x215f087: mov    rdx,rax
    0x215f08a: call   1ed1ff0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::Unit::Instance**, GameCore::Unit::Instance**)@plt>
    0x215f08f: cmp    QWORD PTR [r14],0x0
    0x215f093: je     215f149
    0x215f099: mov    rcx,QWORD PTR [rsp+0xb0]
    0x215f0a1: lea    rdx,[rsp+0x30]
    0x215f0a6: mov    rdi,r14
    0x215f0a9: mov    rsi,r12
    0x215f0ac: call   1f9d1a0 <GameCore::AI::Operation::OperationTeam::RecruitToMinimums(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x215f0b1: or     al,BYTE PTR [rsp+0x4]
    0x215f0b5: cmp    al,0x1
    0x215f0b7: jne    215f149
    0x215f0bd: mov    rdi,QWORD PTR [r14]
    0x215f0c0: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x215f0c5: mov    rbp,rax
    0x215f0c8: mov    rax,QWORD PTR [r14+0x8]
    0x215f0cc: lea    rcx,[rax+0xc]
    0x215f0d0: add    rax,0x8
    0x215f0d4: cmp    BYTE PTR [rsp+0x4],0x0
    0x215f0d9: cmovne rax,rcx
    0x215f0dd: movss  xmm0,DWORD PTR [rax]
    0x215f0e1: lea    rdi,[rsp+0x20]
    0x215f0e6: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x215f0eb: lea    rdi,[rsp+0x18]
    0x215f0f0: xor    esi,esi
    0x215f0f2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x215f0f7: lea    rdi,[rsp+0x28]
    0x215f0fc: lea    rdx,[rsp+0x20]
    0x215f101: lea    r8,[rsp+0x18]
    0x215f106: mov    rsi,rbp
    0x215f109: mov    rcx,r15
    0x215f10c: call   1e71c40 <GameCore::AI::Military::GetOperationAdvantage(FixedPointT<8u>, GameCore::Player::Instance const*, FixedPointT<8u>) const@plt>
    0x215f111: mov    rdi,r13
    0x215f114: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x215f119: mov    ebx,eax
    0x215f11b: lea    rdi,[rsp+0x10]
    0x215f120: lea    rsi,[rsp+0x28]
    0x215f125: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x215f12a: lea    rdx,[rsp+0x30]
    0x215f12f: lea    r8,[rsp+0x10]
    0x215f134: mov    rdi,r14
    0x215f137: mov    rsi,r12
    0x215f13a: mov    ecx,ebx
    0x215f13c: mov    r9,QWORD PTR [rsp+0xb0]
    0x215f144: call   1ee36a0 <GameCore::AI::Operation::OperationTeam::RecruitToStrength(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, int, FixedPointT<8u>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x215f149: lea    rsi,[rsp+0x30]
    0x215f14e: mov    rdi,r12
    0x215f151: call   1fb5450 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x215f156: lea    rbx,[rsp+0x30]
    0x215f15b: mov    rdi,rbx
    0x215f15e: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215f163: mov    rbp,rax
    0x215f166: mov    rdi,rbx
    0x215f169: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215f16e: mov    rbx,rax
    0x215f171: cmp    rbp,rbx
    0x215f174: je     215f195
    0x215f176: cs nop WORD PTR [rax+rax*1+0x0]
    0x215f180: mov    rsi,QWORD PTR [rbp+0x0]
    0x215f184: mov    rdi,r14
    0x215f187: call   1f65f40 <GameCore::AI::Operation::OperationTeam::AssignToTeam(GameCore::Unit::Instance*)@plt>
    0x215f18c: add    rbp,0x8
    0x215f190: cmp    rbx,rbp
    0x215f193: jne    215f180
    0x215f195: lea    rdi,[rsp+0x30]
    0x215f19a: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f19f: test   eax,eax
    0x215f1a1: je     215f1ce
    0x215f1a3: lea    rdi,[rsp+0x8]
    0x215f1a8: mov    rsi,r13
    0x215f1ab: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x215f1b0: lea    rdx,[rsp+0x8]
    0x215f1b5: mov    esi,0xffffffff
    0x215f1ba: mov    r8d,0x1
    0x215f1c0: xor    r9d,r9d
    0x215f1c3: mov    rdi,r14
    0x215f1c6: mov    rcx,r15
    0x215f1c9: call   1f765b0 <GameCore::AI::Operation::OperationTeam::UpdateUnits(unsigned int, FixedPointT<8u>, GameCore::Player::Instance const*, bool, bool)@plt>
    0x215f1ce: lea    rbp,[rsp+0x30]
    0x215f1d3: mov    rdi,rbp
    0x215f1d6: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f1db: test   eax,eax
    0x215f1dd: setne  bl
    0x215f1e0: mov    rdi,rbp
    0x215f1e3: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215f1e8: jmp    215f1ec
    0x215f1ea: xor    ebx,ebx
    0x215f1ec: mov    eax,ebx
    0x215f1ee: add    rsp,0x78
    0x215f1f2: pop    rbx
    0x215f1f3: pop    r12
    0x215f1f5: pop    r13
    0x215f1f7: pop    r14
    0x215f1f9: pop    r15
    0x215f1fb: pop    rbp
    0x215f1fc: ret
    0x215f1fd: jmp    215f207
    0x215f1ff: jmp    215f207
    0x215f201: jmp    215f207
    0x215f203: jmp    215f207
    0x215f205: jmp    215f207
    0x215f207: mov    rbx,rax
    0x215f20a: lea    rdi,[rsp+0x30]
    0x215f20f: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215f214: mov    rdi,rbx
    0x215f217: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x215ef50";
}
// XP2 pending 0x21601c0
void GameCore::AI::Operation::OperationTeam::AssignToTeam(GameCore::Unit::Instance * unit) {
    /* XP2 assembly
    0x21601c0: push   r15
    0x21601c2: push   r14
    0x21601c4: push   r13
    0x21601c6: push   r12
    0x21601c8: push   rbx
    0x21601c9: sub    rsp,0x10
    0x21601cd: mov    r14,rsi
    0x21601d0: mov    r15,rdi
    0x21601d3: lea    r12,[r15+0x18]
    0x21601d7: mov    rdi,r12
    0x21601da: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21601df: mov    rbx,rax
    0x21601e2: mov    rdi,r12
    0x21601e5: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21601ea: mov    r13,rax
    0x21601ed: mov    rdi,r14
    0x21601f0: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x21601f5: cmp    rbx,r13
    0x21601f8: je     216020d
    0x21601fa: nop    WORD PTR [rax+rax*1+0x0]
    0x2160200: cmp    DWORD PTR [rbx],eax
    0x2160202: je     216020d
    0x2160204: add    rbx,0x4
    0x2160208: cmp    r13,rbx
    0x216020b: jne    2160200
    0x216020d: mov    rdi,r12
    0x2160210: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2160215: cmp    rbx,rax
    0x2160218: jne    2160250
    0x216021a: mov    rdi,r14
    0x216021d: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2160222: mov    DWORD PTR [rsp+0xc],eax
    0x2160226: lea    rsi,[rsp+0xc]
    0x216022b: mov    rdi,r12
    0x216022e: call   1e3cad0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int&&)@plt>
    0x2160233: add    r15,0x48
    0x2160237: mov    rdi,r14
    0x216023a: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x216023f: mov    DWORD PTR [rsp+0x8],eax
    0x2160243: lea    rsi,[rsp+0x8]
    0x2160248: mov    rdi,r15
    0x216024b: call   1e3cad0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int&&)@plt>
    0x2160250: add    rsp,0x10
    0x2160254: pop    rbx
    0x2160255: pop    r12
    0x2160257: pop    r13
    0x2160259: pop    r14
    0x216025b: pop    r15
    0x216025d: ret
    */
    throw "TODO: reconstruct 0x21601c0";
}
// XP2 pending 0x2160260
bool GameCore::AI::Operation::OperationTeam::HasUnit(const GameCore::Unit::Instance * unit) const {
    /* XP2 assembly
    0x2160260: push   r15
    0x2160262: push   r14
    0x2160264: push   r12
    0x2160266: push   rbx
    0x2160267: push   rax
    0x2160268: mov    r12,rsi
    0x216026b: mov    r14,rdi
    0x216026e: add    r14,0x18
    0x2160272: mov    rdi,r14
    0x2160275: call   1e683b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x216027a: mov    rbx,rax
    0x216027d: mov    rdi,r14
    0x2160280: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2160285: mov    r15,rax
    0x2160288: mov    rdi,r12
    0x216028b: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2160290: cmp    rbx,r15
    0x2160293: je     21602ad
    0x2160295: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21602a0: cmp    DWORD PTR [rbx],eax
    0x21602a2: je     21602ad
    0x21602a4: add    rbx,0x4
    0x21602a8: cmp    r15,rbx
    0x21602ab: jne    21602a0
    0x21602ad: mov    rdi,r14
    0x21602b0: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21602b5: cmp    rbx,rax
    0x21602b8: setne  al
    0x21602bb: add    rsp,0x8
    0x21602bf: pop    rbx
    0x21602c0: pop    r12
    0x21602c2: pop    r14
    0x21602c4: pop    r15
    0x21602c6: ret
    */
    throw "TODO: reconstruct 0x2160260";
}
// XP2 pending 0x21602d0
void GameCore::AI::Operation::OperationTeam::RemoveUnit(GameCore::IDType unitId) {
    /* XP2 assembly
    0x21602d0: push   r14
    0x21602d2: push   rbx
    0x21602d3: push   rax
    0x21602d4: mov    rbx,rdi
    0x21602d7: mov    DWORD PTR [rsp+0x4],esi
    0x21602db: add    rbx,0x18
    0x21602df: mov    rdi,rbx
    0x21602e2: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21602e7: mov    r14,rax
    0x21602ea: mov    rdi,rbx
    0x21602ed: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21602f2: lea    rdx,[rsp+0x4]
    0x21602f7: mov    rdi,r14
    0x21602fa: mov    rsi,rax
    0x21602fd: call   1fa6f40 <unsigned int* std::__1::remove<unsigned int*, unsigned int>(unsigned int*, unsigned int*, unsigned int const&)@plt>
    0x2160302: mov    r14,rax
    0x2160305: mov    rdi,rbx
    0x2160308: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x216030d: mov    rdi,rbx
    0x2160310: mov    rsi,r14
    0x2160313: mov    rdx,rax
    0x2160316: call   1e08e60 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::erase(unsigned int*, unsigned int*)@plt>
    0x216031b: add    rsp,0x8
    0x216031f: pop    rbx
    0x2160320: pop    r14
    0x2160322: ret
    */
    throw "TODO: reconstruct 0x21602d0";
}
// XP2 pending 0x215d610
GameCore::UnitTypes GameCore::AI::Operation::OperationTeam::GetNeededUnit() const {
    /* XP2 assembly
    0x215d610: mov    eax,DWORD PTR [rdi+0x14]
    0x215d613: ret
    */
    throw "TODO: reconstruct 0x215d610";
}
// XP2 pending 0x2160330
void GameCore::AI::Operation::OperationTeam::LogStatus(int gameTurn, GameCore::PlayerTypes playerId, const char * opName, uint teamNumber) const {
    /* XP2 assembly
    0x2160330: push   rbp
    0x2160331: push   r15
    0x2160333: push   r14
    0x2160335: push   r13
    0x2160337: push   r12
    0x2160339: push   rbx
    0x216033a: sub    rsp,0x28
    0x216033e: mov    r12d,r8d
    0x2160341: mov    r15,rcx
    0x2160344: mov    ebx,edx
    0x2160346: mov    r13d,esi
    0x2160349: mov    rbp,rdi
    0x216034c: mov    edi,ebx
    0x216034e: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2160353: mov    r14,rax
    0x2160356: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x216035b: mov    rcx,QWORD PTR [rax]
    0x216035e: mov    esi,0x52137a3f
    0x2160363: mov    rdi,rax
    0x2160366: call   QWORD PTR [rcx+0x48]
    0x2160369: test   rax,rax
    0x216036c: je     2160487
    0x2160372: mov    DWORD PTR [rsp+0x14],r12d
    0x2160377: mov    QWORD PTR [rsp+0x20],rax
    0x216037c: mov    DWORD PTR [rsp+0xc],r13d
    0x2160381: mov    DWORD PTR [rsp+0x10],ebx
    0x2160385: mov    QWORD PTR [rsp+0x18],r15
    0x216038a: lea    rsi,[rip+0xc9c9c1]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2160391: mov    rdi,rsp
    0x2160394: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2160399: mov    rbx,rbp
    0x216039c: lea    rbp,[rbp+0x18]
    0x21603a0: mov    rdi,rbp
    0x21603a3: call   1e683b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21603a8: mov    r15,rax
    0x21603ab: mov    rdi,rbp
    0x21603ae: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21603b3: mov    r12,rax
    0x21603b6: cmp    r15,r12
    0x21603b9: je     2160422
    0x21603bb: nop    DWORD PTR [rax+rax*1+0x0]
    0x21603c0: mov    ebp,DWORD PTR [r15]
    0x21603c3: mov    rdi,r14
    0x21603c6: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21603cb: mov    rdi,rax
    0x21603ce: mov    esi,ebp
    0x21603d0: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x21603d5: mov    rbp,rax
    0x21603d8: test   rbp,rbp
    0x21603db: je     2160419
    0x21603dd: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x21603e2: mov    r13,rax
    0x21603e5: mov    rdi,rbp
    0x21603e8: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x21603ed: mov    rdi,r13
    0x21603f0: mov    esi,eax
    0x21603f2: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x21603f7: mov    rdi,rax
    0x21603fa: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x21603ff: mov    rdi,rsp
    0x2160402: mov    rsi,rax
    0x2160405: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x216040a: mov    rdi,rsp
    0x216040d: lea    rsi,[rip+0xdd7f0d]        # 2f38321 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x781>
    0x2160414: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2160419: add    r15,0x4
    0x216041d: cmp    r12,r15
    0x2160420: jne    21603c0
    0x2160422: mov    r15d,DWORD PTR [rsp+0x14]
    0x2160427: mov    rbp,QWORD PTR [rsp+0x20]
    0x216042c: mov    rax,QWORD PTR [rbp+0x0]
    0x2160430: mov    r14,QWORD PTR [rax+0x10]
    0x2160434: mov    bl,BYTE PTR [rbx+0x11]
    0x2160437: mov    rdi,rsp
    0x216043a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x216043f: mov    r10,rax
    0x2160442: test   bl,bl
    0x2160444: lea    rax,[rip+0xccc236]        # 2e2c681 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x221>
    0x216044b: lea    rbx,[rip+0xda438c]        # 2f047de <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x29e>
    0x2160452: cmove  rbx,rax
    0x2160456: lea    rsi,[rip+0xccc20c]        # 2e2c669 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x209>
    0x216045d: mov    eax,0x0
    0x2160462: mov    rdi,rbp
    0x2160465: mov    edx,DWORD PTR [rsp+0xc]
    0x2160469: mov    ecx,DWORD PTR [rsp+0x10]
    0x216046d: mov    r8,QWORD PTR [rsp+0x18]
    0x2160472: mov    r9d,r15d
    0x2160475: push   r10
    0x2160477: push   rbx
    0x2160478: call   r14
    0x216047b: add    rsp,0x10
    0x216047f: mov    rdi,rsp
    0x2160482: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2160487: add    rsp,0x28
    0x216048b: pop    rbx
    0x216048c: pop    r12
    0x216048e: pop    r13
    0x2160490: pop    r14
    0x2160492: pop    r15
    0x2160494: pop    rbp
    0x2160495: ret
    0x2160496: jmp    2160498
    0x2160498: mov    rbx,rax
    0x216049b: mov    rdi,rsp
    0x216049e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21604a3: mov    rdi,rbx
    0x21604a6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2160330";
}
// XP2 pending 0x214f360
const GameCore::PlotCoord & GameCore::AI::Operation::OperationTeam::GetOpPosition(GameCore::AI::Operation::OPERATION_POINTS point) const {
    /* XP2 assembly
    0x214f360: movsxd rax,esi
    0x214f363: lea    rax,[rdi+rax*8]
    0x214f367: add    rax,0xe8
    0x214f36d: ret
    */
    throw "TODO: reconstruct 0x214f360";
}
// XP2 pending 0x21674e0
void GameCore::AI::Operation::OperationTeam::SetRallyPoint(const GameCore::PlotCoord & rally) {
    /* XP2 assembly
    0x21674e0: mov    rax,QWORD PTR [rsi]
    0x21674e3: mov    QWORD PTR [rdi+0xe8],rax
    0x21674ea: ret
    */
    throw "TODO: reconstruct 0x21674e0";
}
// XP2 pending 0x21674f0
void GameCore::AI::Operation::OperationTeam::SetTargetPoint(const GameCore::PlotCoord & target) {
    /* XP2 assembly
    0x21674f0: mov    rax,QWORD PTR [rsi]
    0x21674f3: mov    QWORD PTR [rdi+0xf0],rax
    0x21674fa: ret
    */
    throw "TODO: reconstruct 0x21674f0";
}
// XP2 pending 0x21604b0
int GameCore::AI::Operation::OperationTeam::FindBattleLinesAgainst(GameCore::PlayerTypes enemyPlayer, const char * operationName) {
    /* XP2 assembly
    0x21604b0: push   rbp
    0x21604b1: push   r15
    0x21604b3: push   r14
    0x21604b5: push   r13
    0x21604b7: push   r12
    0x21604b9: push   rbx
    0x21604ba: sub    rsp,0x1b8
    0x21604c1: mov    rbp,rdx
    0x21604c4: mov    r12d,esi
    0x21604c7: mov    r13,rdi
    0x21604ca: cmp    QWORD PTR [r13+0x0],0x0
    0x21604cf: je     2160e18
    0x21604d5: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21604da: mov    rcx,QWORD PTR [rax]
    0x21604dd: mov    esi,0x52137a3f
    0x21604e2: mov    rdi,rax
    0x21604e5: call   QWORD PTR [rcx+0x48]
    0x21604e8: mov    r15,rax
    0x21604eb: mov    BYTE PTR [r13+0x90],0x0
    0x21604f3: lea    rdi,[r13+0xb8]
    0x21604fa: mov    QWORD PTR [rsp+0x90],rdi
    0x2160502: call   1f92260 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2160507: lea    rdi,[r13+0xa0]
    0x216050e: mov    QWORD PTR [rsp+0x50],rdi
    0x2160513: call   1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2160518: lea    rdi,[rsp+0x168]
    0x2160520: call   1effc20 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2160525: mov    rdi,QWORD PTR [r13+0x0]
    0x2160529: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x216052e: mov    edi,eax
    0x2160530: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x2160535: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x216053a: mov    QWORD PTR [rsp+0x38],rax
    0x216053f: mov    rdi,QWORD PTR [r13+0x0]
    0x2160543: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x2160548: mov    QWORD PTR [rsp+0x128],rax
    0x2160550: mov    rdi,QWORD PTR [r13+0x0]
    0x2160554: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2160559: mov    rbx,rax
    0x216055c: lea    rdi,[rsp+0x100]
    0x2160564: call   1f42af0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2160569: mov    QWORD PTR [rsp+0x138],rbx
    0x2160571: lea    rbx,[r13+0x18]
    0x2160575: mov    rdi,rbx
    0x2160578: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x216057d: mov    esi,eax
    0x216057f: lea    rdi,[rsp+0x100]
    0x2160587: call   1f616d0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x216058c: mov    QWORD PTR [r13+0x94],0x0
    0x2160597: mov    rdi,rbx
    0x216059a: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x216059f: mov    r14,rax
    0x21605a2: mov    rdi,rbx
    0x21605a5: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21605aa: mov    QWORD PTR [rsp+0x140],rax
    0x21605b2: cmp    r14,rax
    0x21605b5: je     2160e1c
    0x21605bb: mov    QWORD PTR [rsp+0x120],r15
    0x21605c3: mov    QWORD PTR [rsp+0x118],rbp
    0x21605cb: xor    eax,eax
    0x21605cd: mov    QWORD PTR [rsp+0x98],rax
    0x21605d5: mov    DWORD PTR [rsp+0x44],0x0
    0x21605dd: mov    DWORD PTR [rsp+0x7c],0x0
    0x21605e5: mov    DWORD PTR [rsp+0x74],r12d
    0x21605ea: mov    ebx,DWORD PTR [r14]
    0x21605ed: mov    rdi,QWORD PTR [r13+0x0]
    0x21605f1: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21605f6: mov    rdi,rax
    0x21605f9: mov    esi,ebx
    0x21605fb: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2160600: mov    r15,rax
    0x2160603: test   r15,r15
    0x2160606: je     2160d10
    0x216060c: mov    rdi,r15
    0x216060f: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2160614: test   al,al
    0x2160616: jne    2160d10
    0x216061c: mov    rdi,r15
    0x216061f: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2160624: mov    rdi,rax
    0x2160627: call   1ebac80 <GameCore::Map::Hexspace::PlotXToX(GameCore::PlotCoord const&)@plt>
    0x216062c: mov    ebx,eax
    0x216062e: mov    rdi,r15
    0x2160631: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2160636: mov    ecx,DWORD PTR [rsp+0x44]
    0x216063a: add    ecx,DWORD PTR [rax+0x4]
    0x216063d: mov    DWORD PTR [rsp+0x44],ecx
    0x2160641: mov    rdi,r15
    0x2160644: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2160649: mov    rbp,QWORD PTR [rsp+0x138]
    0x2160651: mov    rdi,rbp
    0x2160654: call   1f0e640 <GameCore::AI::Targets::begin() const@plt>
    0x2160659: mov    r12,rax
    0x216065c: mov    rdi,rbp
    0x216065f: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x2160664: mov    rcx,rax
    0x2160667: add    DWORD PTR [rsp+0x7c],0x1
    0x216066c: mov    rax,QWORD PTR [rsp+0x98]
    0x2160674: add    eax,ebx
    0x2160676: mov    QWORD PTR [rsp+0x98],rax
    0x216067e: cmp    r12,rcx
    0x2160681: je     2160d05
    0x2160687: mov    DWORD PTR [rsp+0x78],0x0
    0x216068f: mov    DWORD PTR [rsp+0x40],0x0
    0x2160697: mov    QWORD PTR [rsp+0x130],rcx
    0x216069f: mov    QWORD PTR [rsp+0x48],r13
    0x21606a4: jmp    2160810
    0x21606a9: nop    DWORD PTR [rax+0x0]
    0x21606b0: cmp    DWORD PTR [rsp+0x40],0x0
    0x21606b5: jle    21606c3
    0x21606b7: mov    rdi,r15
    0x21606ba: call   1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x21606bf: test   al,al
    0x21606c1: je     2160701
    0x21606c3: mov    rdi,r15
    0x21606c6: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x21606cb: mov    ebx,eax
    0x21606cd: mov    rdi,r15
    0x21606d0: call   1f5a5b0 <GameCore::Unit::Instance::GetMaxDamage() const@plt>
    0x21606d5: add    ebx,DWORD PTR [rsp+0x40]
    0x21606d9: cmp    ebx,eax
    0x21606db: jle    2160cf8
    0x21606e1: mov    rdi,r15
    0x21606e4: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x21606e9: mov    DWORD PTR [rsp+0x20],eax
    0x21606ed: mov    rdi,QWORD PTR [rsp+0x50]
    0x21606f2: lea    rsi,[rsp+0x20]
    0x21606f7: call   1e3cad0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int&&)@plt>
    0x21606fc: jmp    2160cf8
    0x2160701: mov    rdi,r15
    0x2160704: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x2160709: mov    rdi,rax
    0x216070c: call   1f05c80 <GameCore::Formation::Instance::GetUnitCount() const@plt>
    0x2160711: cmp    eax,0x1
    0x2160714: jne    2160cf8
    0x216071a: mov    rdi,r15
    0x216071d: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2160722: mov    rdi,rax
    0x2160725: call   1fb95c8 <GameCore::Map::Plot::Instance::GetUnitCount() const@plt>
    0x216072a: cmp    eax,0x1
    0x216072d: jne    2160cf8
    0x2160733: mov    rdi,r15
    0x2160736: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x216073b: mov    DWORD PTR [rsp+0x20],eax
    0x216073f: mov    rdi,QWORD PTR [rsp+0x50]
    0x2160744: lea    rsi,[rsp+0x20]
    0x2160749: call   1e3cad0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int&&)@plt>
    0x216074e: jmp    2160cf8
    0x2160753: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x2160758: mov    r13,rax
    0x216075b: xor    esi,esi
    0x216075d: mov    rdi,r15
    0x2160760: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x2160765: lea    rdi,[rsp+0xd8]
    0x216076d: mov    esi,eax
    0x216076f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2160774: xor    esi,esi
    0x2160776: lea    rdi,[rsp+0xd0]
    0x216077e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2160783: xor    esi,esi
    0x2160785: mov    rdi,rbp
    0x2160788: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x216078d: mov    ebx,eax
    0x216078f: mov    rdi,rbp
    0x2160792: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x2160797: cmp    ebx,eax
    0x2160799: jle    21607a7
    0x216079b: xor    esi,esi
    0x216079d: mov    rdi,rbp
    0x21607a0: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x21607a5: jmp    21607af
    0x21607a7: mov    rdi,rbp
    0x21607aa: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x21607af: lea    rdi,[rsp+0xc8]
    0x21607b7: mov    esi,eax
    0x21607b9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21607be: xor    esi,esi
    0x21607c0: lea    rdi,[rsp+0xc0]
    0x21607c8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21607cd: mov    r9d,0x1
    0x21607d3: mov    rdi,r13
    0x21607d6: lea    rsi,[rsp+0xd8]
    0x21607de: lea    rdx,[rsp+0xd0]
    0x21607e6: lea    rcx,[rsp+0xc8]
    0x21607ee: lea    r8,[rsp+0xc0]
    0x21607f6: call   1e0c410 <GameCore::Rules::Combat::Instance::CalculateUnitVsUnitDamage(FixedPointT<8u>, FixedPointT<8u>, FixedPointT<8u>, FixedPointT<8u>, bool)@plt>
    0x21607fb: mov    QWORD PTR [rsp+0x30],rbp
    0x2160800: add    DWORD PTR [rsp+0x40],eax
    0x2160804: xor    ebp,ebp
    0x2160806: jmp    2160b85
    0x216080b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2160810: mov    eax,DWORD PTR [r12]
    0x2160814: mov    rcx,QWORD PTR [rip+0x19bb3e5]        # 3b1bc00 <GameCore::AI::TARGET_CIVILIAN-0xe4cb8>
    0x216081b: cmp    eax,DWORD PTR [rcx]
    0x216081d: jl     21608f0
    0x2160823: mov    rcx,QWORD PTR [rip+0x19a5b1e]        # 3b06348 <GameCore::AI::TARGET_HIGH_PRIORITY_UNIT-0xfa57c>
    0x216082a: cmp    eax,DWORD PTR [rcx]
    0x216082c: jg     21608f0
    0x2160832: mov    rdi,r15
    0x2160835: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x216083a: lea    rbp,[r12+0x4]
    0x216083f: mov    rdi,QWORD PTR [rsp+0x38]
    0x2160844: mov    rsi,rax
    0x2160847: mov    rdx,rbp
    0x216084a: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x216084f: mov    ebx,eax
    0x2160851: mov    esi,0xffffffff
    0x2160856: mov    rdi,r15
    0x2160859: call   1fb9338 <GameCore::Unit::Instance::GetBaseMoves(GameCore::DomainTypes) const@plt>
    0x216085e: add    eax,eax
    0x2160860: cmp    ebx,eax
    0x2160862: jg     2160ca0
    0x2160868: test   BYTE PTR [rsp+0x78],0x1
    0x216086d: mov    QWORD PTR [rsp+0xe8],rbp
    0x2160875: jne    2160930
    0x216087b: mov    rdi,r15
    0x216087e: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x2160883: mov    rbx,rax
    0x2160886: test   rbx,rbx
    0x2160889: je     2160930
    0x216088f: mov    rdi,r15
    0x2160892: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x2160897: mov    ebp,eax
    0x2160899: mov    rdi,r15
    0x216089c: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x21608a1: xor    ecx,ecx
    0x21608a3: test   ebp,ebp
    0x21608a5: setg   cl
    0x21608a8: mov    edx,0x1
    0x21608ad: xor    r9d,r9d
    0x21608b0: mov    rdi,rbx
    0x21608b3: mov    rsi,QWORD PTR [rsp+0xe8]
    0x21608bb: mov    r8d,eax
    0x21608be: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x21608c3: test   al,al
    0x21608c5: je     2160930
    0x21608c7: xor    esi,esi
    0x21608c9: mov    rdi,r15
    0x21608cc: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x21608d1: mov    ebx,eax
    0x21608d3: mov    rdi,r15
    0x21608d6: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x21608db: cmp    ebx,eax
    0x21608dd: jle    2160913
    0x21608df: xor    esi,esi
    0x21608e1: mov    rdi,r15
    0x21608e4: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x21608e9: jmp    216091b
    0x21608eb: nop    DWORD PTR [rax+rax*1+0x0]
    0x21608f0: mov    rcx,QWORD PTR [rip+0x19b3821]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x21608f7: cmp    eax,DWORD PTR [rcx]
    0x21608f9: je     2160832
    0x21608ff: mov    rcx,QWORD PTR [rip+0x19aa462]        # 3b0ad68 <GameCore::AI::TARGET_ENEMY_PASSIVE_DISTRICT-0xf5b38>
    0x2160906: cmp    eax,DWORD PTR [rcx]
    0x2160908: jne    2160ca0
    0x216090e: jmp    2160832
    0x2160913: mov    rdi,r15
    0x2160916: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x216091b: add    DWORD PTR [r13+0x98],eax
    0x2160922: mov    al,0x1
    0x2160924: mov    DWORD PTR [rsp+0x78],eax
    0x2160928: nop    DWORD PTR [rax+rax*1+0x0]
    0x2160930: mov    rdi,r15
    0x2160933: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2160938: mov    ebp,eax
    0x216093a: mov    BYTE PTR [rsp+0x80],0x0
    0x2160942: mov    rdi,r15
    0x2160945: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x216094a: mov    r13d,eax
    0x216094d: mov    rdi,r15
    0x2160950: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2160955: mov    rbx,rax
    0x2160958: mov    DWORD PTR [rsp+0x148],ebp
    0x216095f: lea    rax,[rsp+0x80]
    0x2160967: mov    QWORD PTR [rsp+0x150],rax
    0x216096f: mov    rax,QWORD PTR [rsp+0x38]
    0x2160974: mov    QWORD PTR [rsp+0x158],rax
    0x216097c: mov    DWORD PTR [rsp+0x160],r13d
    0x2160984: movups xmm0,XMMWORD PTR [rsp+0x148]
    0x216098c: movups xmm1,XMMWORD PTR [rsp+0x158]
    0x2160994: movups XMMWORD PTR [rsp+0x10],xmm1
    0x2160999: movups XMMWORD PTR [rsp],xmm0
    0x216099d: lea    rdi,[rsp+0x180]
    0x21609a5: call   21612d0 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::Operation::OperationTeam::FindBattleLinesAgainst(GameCore::PlayerTypes, char const*)::$_9, void>(GameCore::AI::Operation::OperationTeam::FindBattleLinesAgainst(GameCore::PlayerTypes, char const*)::$_9)>
    0x21609aa: mov    edx,0x1
    0x21609af: mov    rdi,QWORD PTR [rsp+0x38]
    0x21609b4: mov    rsi,rbx
    0x21609b7: lea    rbx,[rsp+0x180]
    0x21609bf: mov    rcx,rbx
    0x21609c2: call   1e8b0a0 <GameCore::Map::IInstance::IterateRing(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x21609c7: mov    rdi,rbx
    0x21609ca: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x21609cf: lea    rbx,[r12+0x10]
    0x21609d4: mov    rdi,rbx
    0x21609d7: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x21609dc: cmp    eax,0x1
    0x21609df: jne    2160a8e
    0x21609e5: mov    rdi,rbx
    0x21609e8: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x21609ed: mov    rbp,rax
    0x21609f0: test   rbp,rbp
    0x21609f3: je     2160b7c
    0x21609f9: mov    rdi,rbp
    0x21609fc: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2160a01: mov    rbx,rax
    0x2160a04: mov    rdi,r15
    0x2160a07: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2160a0c: mov    rdi,QWORD PTR [rsp+0x38]
    0x2160a11: mov    rsi,rbx
    0x2160a14: mov    rdx,rax
    0x2160a17: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2160a1c: mov    ebx,eax
    0x2160a1e: mov    rdi,rbp
    0x2160a21: call   1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x2160a26: cmp    BYTE PTR [rsp+0x80],0x0
    0x2160a2e: sete   cl
    0x2160a31: and    al,cl
    0x2160a33: cmp    al,0x1
    0x2160a35: jne    2160a82
    0x2160a37: mov    rdi,r15
    0x2160a3a: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2160a3f: mov    rdi,QWORD PTR [rsp+0x128]
    0x2160a47: mov    rsi,rax
    0x2160a4a: call   1f9ac50 <GameCore::AI::InfluenceMap::GetInfluence(GameCore::PlotCoord const&) const@plt>
    0x2160a4f: test   eax,eax
    0x2160a51: jg     2160a62
    0x2160a53: mov    eax,DWORD PTR [r12]
    0x2160a57: mov    rcx,QWORD PTR [rip+0x19a58ea]        # 3b06348 <GameCore::AI::TARGET_HIGH_PRIORITY_UNIT-0xfa57c>
    0x2160a5e: cmp    eax,DWORD PTR [rcx]
    0x2160a60: jne    2160a82
    0x2160a62: mov    rdi,rbp
    0x2160a65: call   1fb8db0 <GameCore::Unit::Instance::GetMaxMoves() const@plt>
    0x2160a6a: cmp    ebx,eax
    0x2160a6c: jle    2160753
    0x2160a72: mov    rdi,rbp
    0x2160a75: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x2160a7a: cmp    ebx,eax
    0x2160a7c: jle    2160753
    0x2160a82: mov    QWORD PTR [rsp+0x30],rbp
    0x2160a87: xor    ebp,ebp
    0x2160a89: jmp    2160b85
    0x2160a8e: mov    rdi,rbx
    0x2160a91: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x2160a96: cmp    eax,0x3
    0x2160a99: jne    2160b7c
    0x2160a9f: mov    rdi,rbx
    0x2160aa2: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2160aa7: mov    edi,eax
    0x2160aa9: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2160aae: mov    rdi,rax
    0x2160ab1: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x2160ab6: mov    rbp,rax
    0x2160ab9: mov    rdi,rbx
    0x2160abc: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2160ac1: mov    rdi,rbp
    0x2160ac4: mov    esi,eax
    0x2160ac6: call   1f92290 <GameCore::Player::Districts::Find(unsigned int) const@plt>
    0x2160acb: mov    rbp,rax
    0x2160ace: test   rbp,rbp
    0x2160ad1: je     2160b7c
    0x2160ad7: mov    rdi,rbp
    0x2160ada: call   1f72090 <GameCore::District::Instance::CanAttack() const@plt>
    0x2160adf: test   al,al
    0x2160ae1: je     2160b7e
    0x2160ae7: mov    rdi,r15
    0x2160aea: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2160aef: mov    rbx,rax
    0x2160af2: mov    rdi,rbp
    0x2160af5: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x2160afa: mov    rdi,QWORD PTR [rsp+0x38]
    0x2160aff: mov    rsi,rbx
    0x2160b02: mov    rdx,rax
    0x2160b05: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2160b0a: mov    ebx,eax
    0x2160b0c: mov    rdi,rbp
    0x2160b0f: call   1f497f0 <GameCore::District::Instance::GetAttackRange() const@plt>
    0x2160b14: cmp    ebx,eax
    0x2160b16: jg     2160b7e
    0x2160b18: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x2160b1d: mov    rbx,rax
    0x2160b20: xor    edx,edx
    0x2160b22: lea    rdi,[rsp+0xb8]
    0x2160b2a: mov    rsi,rbp
    0x2160b2d: call   1e76b50 <GameCore::District::Instance::GetAttackStrength(bool) const@plt>
    0x2160b32: xor    esi,esi
    0x2160b34: mov    rdi,r15
    0x2160b37: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x2160b3c: lea    rdi,[rsp+0xb0]
    0x2160b44: mov    esi,eax
    0x2160b46: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2160b4b: mov    DWORD PTR [rsp],0x1
    0x2160b52: mov    r9d,0x2ec4ce4d
    0x2160b58: mov    rdi,rbx
    0x2160b5b: mov    rsi,rbp
    0x2160b5e: lea    rdx,[rsp+0xb8]
    0x2160b66: mov    rcx,r15
    0x2160b69: lea    r8,[rsp+0xb0]
    0x2160b71: call   1e00410 <GameCore::Rules::Combat::Instance::CalculateDamage(GameCore::District::Instance const*, FixedPointT<8u>, GameCore::Unit::Instance const*, FixedPointT<8u>, GameCore::CombatTypes, bool)@plt>
    0x2160b76: add    DWORD PTR [rsp+0x40],eax
    0x2160b7a: jmp    2160b7e
    0x2160b7c: xor    ebp,ebp
    0x2160b7e: xor    eax,eax
    0x2160b80: mov    QWORD PTR [rsp+0x30],rax
    0x2160b85: mov    QWORD PTR [rsp+0xe0],rbp
    0x2160b8d: mov    rbp,QWORD PTR [rsp+0x90]
    0x2160b95: mov    rdi,rbp
    0x2160b98: call   1ed6a60 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2160b9d: mov    rbx,rax
    0x2160ba0: mov    rdi,rbp
    0x2160ba3: call   1e0f700 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2160ba8: mov    rbp,rax
    0x2160bab: mov    QWORD PTR [rsp+0x20],r12
    0x2160bb0: cmp    rbx,rbp
    0x2160bb3: je     2160bdc
    0x2160bb5: mov    r13,QWORD PTR [rsp+0x48]
    0x2160bba: nop    WORD PTR [rax+rax*1+0x0]
    0x2160bc0: lea    rdi,[rsp+0x20]
    0x2160bc5: mov    rsi,rbx
    0x2160bc8: call   2164550 <GameCore::AI::Operation::OperationTeam::FindBattleLinesAgainst(GameCore::PlayerTypes, char const*)::$_10::operator()(GameCore::AI::AiTarget const&) const>
    0x2160bcd: test   al,al
    0x2160bcf: jne    2160be1
    0x2160bd1: add    rbx,0x28
    0x2160bd5: cmp    rbp,rbx
    0x2160bd8: jne    2160bc0
    0x2160bda: jmp    2160be1
    0x2160bdc: mov    r13,QWORD PTR [rsp+0x48]
    0x2160be1: mov    rdi,QWORD PTR [rsp+0x90]
    0x2160be9: call   1e0f700 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2160bee: cmp    rbx,rax
    0x2160bf1: jne    2160ca0
    0x2160bf7: mov    rdi,QWORD PTR [rsp+0x90]
    0x2160bff: mov    rsi,r12
    0x2160c02: call   1fb1ab0 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::AiTarget const&)@plt>
    0x2160c07: mov    rbp,QWORD PTR [rsp+0x30]
    0x2160c0c: mov    rbx,QWORD PTR [rsp+0xe0]
    0x2160c14: lea    rdi,[rsp+0x100]
    0x2160c1c: mov    rsi,QWORD PTR [rsp+0xe8]
    0x2160c24: call   1e8bc10 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlotCoord const&)@plt>
    0x2160c29: test   rbp,rbp
    0x2160c2c: je     2160c52
    0x2160c2e: xor    esi,esi
    0x2160c30: mov    rdi,rbp
    0x2160c33: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x2160c38: mov    ebx,eax
    0x2160c3a: mov    rdi,rbp
    0x2160c3d: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x2160c42: cmp    ebx,eax
    0x2160c44: jle    2160c7d
    0x2160c46: xor    esi,esi
    0x2160c48: mov    rdi,rbp
    0x2160c4b: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x2160c50: jmp    2160c85
    0x2160c52: test   rbx,rbx
    0x2160c55: mov    r13,QWORD PTR [rsp+0x48]
    0x2160c5a: je     2160ca0
    0x2160c5c: xor    edx,edx
    0x2160c5e: lea    rbx,[rsp+0x20]
    0x2160c63: mov    rdi,rbx
    0x2160c66: mov    rsi,QWORD PTR [rsp+0xe0]
    0x2160c6e: call   1e76b50 <GameCore::District::Instance::GetAttackStrength(bool) const@plt>
    0x2160c73: mov    rdi,rbx
    0x2160c76: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2160c7b: jmp    2160c8a
    0x2160c7d: mov    rdi,rbp
    0x2160c80: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x2160c85: mov    r13,QWORD PTR [rsp+0x48]
    0x2160c8a: add    DWORD PTR [r13+0x94],eax
    0x2160c91: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2160ca0: mov    rbp,QWORD PTR [rsp+0x50]
    0x2160ca5: mov    rdi,rbp
    0x2160ca8: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2160cad: mov    rbx,rax
    0x2160cb0: mov    rdi,rbp
    0x2160cb3: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2160cb8: mov    rbp,rax
    0x2160cbb: mov    rdi,r15
    0x2160cbe: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2160cc3: cmp    rbx,rbp
    0x2160cc6: je     2160cdd
    0x2160cc8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2160cd0: cmp    DWORD PTR [rbx],eax
    0x2160cd2: je     2160cdd
    0x2160cd4: add    rbx,0x4
    0x2160cd8: cmp    rbp,rbx
    0x2160cdb: jne    2160cd0
    0x2160cdd: mov    rdi,QWORD PTR [rsp+0x50]
    0x2160ce2: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2160ce7: cmp    rbx,rax
    0x2160cea: mov    rbp,QWORD PTR [rsp+0x130]
    0x2160cf2: je     21606b0
    0x2160cf8: add    r12,0x28
    0x2160cfc: cmp    r12,rbp
    0x2160cff: jne    2160810
    0x2160d05: mov    r12d,DWORD PTR [rsp+0x74]
    0x2160d0a: nop    WORD PTR [rax+rax*1+0x0]
    0x2160d10: add    r14,0x4
    0x2160d14: cmp    r14,QWORD PTR [rsp+0x140]
    0x2160d1c: jne    21605ea
    0x2160d22: mov    esi,DWORD PTR [rsp+0x7c]
    0x2160d26: test   esi,esi
    0x2160d28: je     2160e1c
    0x2160d2e: mov    rax,QWORD PTR [rsp+0x98]
    0x2160d36: cdq
    0x2160d37: idiv   esi
    0x2160d39: mov    ecx,eax
    0x2160d3b: mov    eax,DWORD PTR [rsp+0x44]
    0x2160d3f: cdq
    0x2160d40: idiv   esi
    0x2160d42: lea    rdi,[rsp+0x68]
    0x2160d47: mov    esi,ecx
    0x2160d49: mov    edx,eax
    0x2160d4b: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x2160d50: mov    edi,DWORD PTR [rsp+0x68]
    0x2160d54: mov    esi,DWORD PTR [rsp+0x6c]
    0x2160d58: call   1e1f390 <GameCore::Map::Hexspace::XToPlotX(int, int)@plt>
    0x2160d5d: mov    edx,DWORD PTR [rsp+0x6c]
    0x2160d61: lea    rdi,[rsp+0x20]
    0x2160d66: mov    esi,eax
    0x2160d68: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x2160d6d: mov    rax,QWORD PTR [rsp+0x20]
    0x2160d72: mov    QWORD PTR [r13+0x100],rax
    0x2160d79: cmp    r12d,0xffffffff
    0x2160d7d: je     2160d93
    0x2160d7f: mov    rdi,QWORD PTR [r13+0x0]
    0x2160d83: mov    esi,r12d
    0x2160d86: call   1f09ab0 <GameCore::Player::Instance::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2160d8b: test   al,al
    0x2160d8d: je     2160e4c
    0x2160d93: mov    rax,QWORD PTR [r13+0xf0]
    0x2160d9a: mov    QWORD PTR [r13+0x110],rax
    0x2160da1: lea    rdi,[rsp+0x100]
    0x2160da9: call   1e3cd30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2160dae: test   eax,eax
    0x2160db0: je     2160e1c
    0x2160db2: mov    BYTE PTR [r13+0x90],0x1
    0x2160dba: lea    rbx,[rsp+0x100]
    0x2160dc2: mov    rdi,rbx
    0x2160dc5: call   1e08160 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2160dca: mov    rbp,rax
    0x2160dcd: mov    rdi,rbx
    0x2160dd0: call   1edd650 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2160dd5: mov    r15,rax
    0x2160dd8: cmp    rbp,r15
    0x2160ddb: je     2161128
    0x2160de1: xor    ebx,ebx
    0x2160de3: lea    r12,[rsp+0x20]
    0x2160de8: xor    r14d,r14d
    0x2160deb: nop    DWORD PTR [rax+rax*1+0x0]
    0x2160df0: mov    rdi,r12
    0x2160df3: mov    rsi,rbp
    0x2160df6: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2160dfb: mov    rdi,r12
    0x2160dfe: call   1ebac80 <GameCore::Map::Hexspace::PlotXToX(GameCore::PlotCoord const&)@plt>
    0x2160e03: add    ebx,eax
    0x2160e05: add    r14d,DWORD PTR [rsp+0x24]
    0x2160e0a: add    rbp,0x8
    0x2160e0e: cmp    r15,rbp
    0x2160e11: jne    2160df0
    0x2160e13: jmp    216112d
    0x2160e18: xor    ebx,ebx
    0x2160e1a: jmp    2160e38
    0x2160e1c: xor    ebx,ebx
    0x2160e1e: lea    rdi,[rsp+0x100]
    0x2160e26: call   1f47f30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2160e2b: lea    rdi,[rsp+0x168]
    0x2160e33: call   1e45000 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2160e38: mov    eax,ebx
    0x2160e3a: add    rsp,0x1b8
    0x2160e41: pop    rbx
    0x2160e42: pop    r12
    0x2160e44: pop    r13
    0x2160e46: pop    r14
    0x2160e48: pop    r15
    0x2160e4a: pop    rbp
    0x2160e4b: ret
    0x2160e4c: lea    rbx,[r13+0xe8]
    0x2160e53: lea    rdi,[r13+0xf0]
    0x2160e5a: call   1ebac80 <GameCore::Map::Hexspace::PlotXToX(GameCore::PlotCoord const&)@plt>
    0x2160e5f: cvtsi2ss xmm0,eax
    0x2160e63: cvtsi2ss xmm1,DWORD PTR [r13+0xf4]
    0x2160e6c: lea    r14,[rsp+0x20]
    0x2160e71: mov    rdi,r14
    0x2160e74: call   1f83fc0 <HEXVec::HEXVec(float, float)@plt>
    0x2160e79: mov    rdi,rbx
    0x2160e7c: call   1ebac80 <GameCore::Map::Hexspace::PlotXToX(GameCore::PlotCoord const&)@plt>
    0x2160e81: xorps  xmm0,xmm0
    0x2160e84: cvtsi2ss xmm0,eax
    0x2160e88: xorps  xmm1,xmm1
    0x2160e8b: cvtsi2ss xmm1,DWORD PTR [r13+0xec]
    0x2160e94: lea    rdi,[rsp+0x80]
    0x2160e9c: call   1f83fc0 <HEXVec::HEXVec(float, float)@plt>
    0x2160ea1: movss  xmm0,DWORD PTR [rsp+0x20]
    0x2160ea7: movss  xmm1,DWORD PTR [rsp+0x24]
    0x2160ead: subss  xmm0,DWORD PTR [rsp+0x80]
    0x2160eb6: subss  xmm1,DWORD PTR [rsp+0x84]
    0x2160ebf: lea    rbp,[rsp+0xa0]
    0x2160ec7: mov    rdi,rbp
    0x2160eca: call   1f83fc0 <HEXVec::HEXVec(float, float)@plt>
    0x2160ecf: movss  xmm0,DWORD PTR [rsp+0xa0]
    0x2160ed8: movss  xmm1,DWORD PTR [rsp+0xa4]
    0x2160ee1: movaps xmm2,XMMWORD PTR [rip+0xccb388]        # 2e2c270 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Military, void, GameCore::PlayerTypes>(GameCore::AI::Military*, void (GameCore::AI::Military::*)(GameCore::PlayerTypes))::{lambda(GameCore::PlayerTypes)#1}+0x90>
    0x2160ee8: movaps xmm5,xmm0
    0x2160eeb: andps  xmm5,xmm2
    0x2160eee: movaps xmm6,xmm1
    0x2160ef1: andps  xmm6,xmm2
    0x2160ef4: movaps xmm3,xmm0
    0x2160ef7: addss  xmm3,xmm1
    0x2160efb: andps  xmm3,xmm2
    0x2160efe: movaps xmm2,xmm3
    0x2160f01: cmpltss xmm2,xmm6
    0x2160f06: movaps xmm4,xmm6
    0x2160f09: maxss  xmm4,xmm3
    0x2160f0d: ucomiss xmm5,xmm4
    0x2160f10: cmpltss xmm4,xmm5
    0x2160f15: movaps xmm7,xmm4
    0x2160f18: andps  xmm7,xmm5
    0x2160f1b: andnps xmm4,xmm6
    0x2160f1e: orps   xmm4,xmm7
    0x2160f21: movaps xmm5,xmm2
    0x2160f24: andps  xmm5,xmm4
    0x2160f27: ja     2160f2c
    0x2160f29: movaps xmm4,xmm3
    0x2160f2c: andnps xmm2,xmm4
    0x2160f2f: orps   xmm2,xmm5
    0x2160f32: cvttss2si eax,xmm2
    0x2160f36: xorps  xmm2,xmm2
    0x2160f39: cvtsi2ss xmm2,eax
    0x2160f3d: divss  xmm0,xmm2
    0x2160f41: movss  DWORD PTR [rsp+0xa0],xmm0
    0x2160f4a: divss  xmm1,xmm2
    0x2160f4e: movss  DWORD PTR [rsp+0xa4],xmm1
    0x2160f57: xorps  xmm0,XMMWORD PTR [rip+0xccb322]        # 2e2c280 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Military, void, GameCore::PlayerTypes>(GameCore::AI::Military*, void (GameCore::AI::Military::*)(GameCore::PlayerTypes))::{lambda(GameCore::PlayerTypes)#1}+0xa0>
    0x2160f5e: subss  xmm0,xmm1
    0x2160f62: movss  DWORD PTR [rsp+0xa8],xmm0
    0x2160f6b: lea    rdi,[rsp+0xf0]
    0x2160f73: mov    rsi,rbp
    0x2160f76: call   1f7dba0 <HEXVec::HEXVec(HEXVec const&)@plt>
    0x2160f7b: lea    rdi,[rsp+0x58]
    0x2160f80: mov    rsi,r14
    0x2160f83: call   1f8ab70 <Hex::RoundToInt(HEXVec const&)@plt>
    0x2160f88: mov    rbp,QWORD PTR [rsp+0x38]
    0x2160f8d: mov    rax,QWORD PTR [rbp+0x0]
    0x2160f91: mov    rbx,QWORD PTR [rax+0x68]
    0x2160f95: mov    edi,DWORD PTR [rsp+0x58]
    0x2160f99: mov    esi,DWORD PTR [rsp+0x5c]
    0x2160f9d: call   1e1f390 <GameCore::Map::Hexspace::XToPlotX(int, int)@plt>
    0x2160fa2: mov    edx,DWORD PTR [rsp+0x5c]
    0x2160fa6: mov    rdi,rbp
    0x2160fa9: mov    esi,eax
    0x2160fab: call   rbx
    0x2160fad: mov    rbp,rax
    0x2160fb0: mov    rax,QWORD PTR [r13+0xe8]
    0x2160fb7: mov    QWORD PTR [r13+0x110],rax
    0x2160fbe: lea    r14,[rsp+0xf0]
    0x2160fc6: lea    r15,[rsp+0x20]
    0x2160fcb: movss  xmm0,DWORD PTR [rsp+0x20]
    0x2160fd1: mov    al,0x1
    0x2160fd3: ucomiss xmm0,DWORD PTR [rsp+0x80]
    0x2160fdb: jne    2161008
    0x2160fdd: jp     2161008
    0x2160fdf: movss  xmm0,DWORD PTR [rsp+0x24]
    0x2160fe5: ucomiss xmm0,DWORD PTR [rsp+0x84]
    0x2160fed: jne    2161008
    0x2160fef: jp     2161008
    0x2160ff1: movss  xmm0,DWORD PTR [rsp+0x88]
    0x2160ffa: cmpneqss xmm0,DWORD PTR [rsp+0x28]
    0x2161001: movd   eax,xmm0
    0x2161005: and    eax,0x1
    0x2161008: test   rbp,rbp
    0x216100b: je     2160da1
    0x2161011: test   al,al
    0x2161013: je     2160da1
    0x2161019: mov    rdi,rbp
    0x216101c: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2161021: mov    ebx,eax
    0x2161023: mov    rdi,QWORD PTR [r13+0x0]
    0x2161027: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x216102c: cmp    ebx,eax
    0x216102e: je     216123f
    0x2161034: mov    rdi,rbp
    0x2161037: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x216103c: cmp    eax,0xffffffff
    0x216103f: je     216123f
    0x2161045: mov    rdi,QWORD PTR [r13+0x0]
    0x2161049: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x216104e: mov    rbx,rax
    0x2161051: mov    rdi,rbp
    0x2161054: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2161059: mov    rdi,rbx
    0x216105c: mov    esi,eax
    0x216105e: call   1f39730 <GameCore::Player::Diplomacy::HasOpenBordersFrom(GameCore::PlayerTypes) const@plt>
    0x2161063: test   al,al
    0x2161065: jne    216123f
    0x216106b: mov    rdi,rbp
    0x216106e: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2161073: mov    edi,eax
    0x2161075: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x216107a: mov    rdi,rax
    0x216107d: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2161082: mov    rdi,rax
    0x2161085: call   1fa3460 <GameCore::Player::Diplomacy::CanEnforceBorders() const@plt>
    0x216108a: test   al,al
    0x216108c: je     216123f
    0x2161092: movss  xmm0,DWORD PTR [rsp+0x20]
    0x2161098: movss  xmm1,DWORD PTR [rsp+0x24]
    0x216109e: subss  xmm0,DWORD PTR [rsp+0xa0]
    0x21610a7: movss  DWORD PTR [rsp+0x20],xmm0
    0x21610ad: subss  xmm1,DWORD PTR [rsp+0xa4]
    0x21610b6: movss  DWORD PTR [rsp+0x24],xmm1
    0x21610bc: xorps  xmm0,XMMWORD PTR [rip+0xccb1bd]        # 2e2c280 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Military, void, GameCore::PlayerTypes>(GameCore::AI::Military*, void (GameCore::AI::Military::*)(GameCore::PlayerTypes))::{lambda(GameCore::PlayerTypes)#1}+0xa0>
    0x21610c3: subss  xmm0,xmm1
    0x21610c7: movss  DWORD PTR [rsp+0x28],xmm0
    0x21610cd: mov    rdi,r14
    0x21610d0: mov    rsi,r15
    0x21610d3: call   1f7dba0 <HEXVec::HEXVec(HEXVec const&)@plt>
    0x21610d8: mov    rdi,r14
    0x21610db: mov    rsi,r15
    0x21610de: call   1f8ab70 <Hex::RoundToInt(HEXVec const&)@plt>
    0x21610e3: mov    eax,DWORD PTR [rsp+0xf8]
    0x21610ea: mov    DWORD PTR [rsp+0x60],eax
    0x21610ee: mov    rax,QWORD PTR [rsp+0xf0]
    0x21610f6: mov    QWORD PTR [rsp+0x58],rax
    0x21610fb: mov    rbp,QWORD PTR [rsp+0x38]
    0x2161100: mov    rax,QWORD PTR [rbp+0x0]
    0x2161104: mov    rbx,QWORD PTR [rax+0x68]
    0x2161108: mov    edi,DWORD PTR [rsp+0x58]
    0x216110c: mov    esi,DWORD PTR [rsp+0x5c]
    0x2161110: call   1e1f390 <GameCore::Map::Hexspace::XToPlotX(int, int)@plt>
    0x2161115: mov    edx,DWORD PTR [rsp+0x5c]
    0x2161119: mov    rdi,rbp
    0x216111c: mov    esi,eax
    0x216111e: call   rbx
    0x2161120: mov    rbp,rax
    0x2161123: jmp    2160fcb
    0x2161128: xor    r14d,r14d
    0x216112b: xor    ebx,ebx
    0x216112d: lea    rbp,[rsp+0x100]
    0x2161135: mov    rdi,rbp
    0x2161138: call   1e3cd30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x216113d: mov    ecx,eax
    0x216113f: xor    edx,edx
    0x2161141: mov    eax,ebx
    0x2161143: div    ecx
    0x2161145: mov    ebx,eax
    0x2161147: mov    rdi,rbp
    0x216114a: call   1e3cd30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x216114f: mov    ecx,eax
    0x2161151: xor    edx,edx
    0x2161153: mov    eax,r14d
    0x2161156: div    ecx
    0x2161158: lea    rdi,[rsp+0x20]
    0x216115d: mov    esi,ebx
    0x216115f: mov    edx,eax
    0x2161161: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x2161166: mov    eax,DWORD PTR [rsp+0x20]
    0x216116a: mov    ecx,DWORD PTR [rsp+0x24]
    0x216116e: add    eax,DWORD PTR [rsp+0x68]
    0x2161172: mov    esi,eax
    0x2161174: shr    esi,0x1f
    0x2161177: add    esi,eax
    0x2161179: add    ecx,DWORD PTR [rsp+0x6c]
    0x216117d: sar    esi,1
    0x216117f: mov    edx,ecx
    0x2161181: shr    edx,0x1f
    0x2161184: add    edx,ecx
    0x2161186: sar    edx,1
    0x2161188: lea    rdi,[rsp+0x80]
    0x2161190: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x2161195: mov    rax,QWORD PTR [rsp+0x80]
    0x216119d: mov    QWORD PTR [r13+0x108],rax
    0x21611a4: mov    edi,DWORD PTR [r13+0x108]
    0x21611ab: mov    esi,DWORD PTR [r13+0x10c]
    0x21611b2: call   1e1f390 <GameCore::Map::Hexspace::XToPlotX(int, int)@plt>
    0x21611b7: mov    DWORD PTR [r13+0x108],eax
    0x21611be: mov    r15,QWORD PTR [rsp+0x120]
    0x21611c6: test   r15,r15
    0x21611c9: je     2161233
    0x21611cb: mov    rax,QWORD PTR [r15]
    0x21611ce: mov    rax,QWORD PTR [rax+0x10]
    0x21611d2: mov    QWORD PTR [rsp+0x38],rax
    0x21611d7: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21611dc: mov    rdi,rax
    0x21611df: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x21611e4: mov    r14d,eax
    0x21611e7: mov    rdi,QWORD PTR [r13+0x0]
    0x21611eb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21611f0: mov    r12d,eax
    0x21611f3: mov    ebx,DWORD PTR [r13+0x108]
    0x21611fa: mov    ebp,DWORD PTR [r13+0x10c]
    0x2161201: mov    rdi,QWORD PTR [rsp+0x50]
    0x2161206: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x216120b: mov    DWORD PTR [rsp+0x8],eax
    0x216120f: mov    DWORD PTR [rsp],ebp
    0x2161212: lea    rsi,[rip+0xccb472]        # 2e2c68b <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x22b>
    0x2161219: xor    eax,eax
    0x216121b: mov    rdi,r15
    0x216121e: mov    edx,r14d
    0x2161221: mov    rcx,QWORD PTR [rsp+0x118]
    0x2161229: mov    r8d,r12d
    0x216122c: mov    r9d,ebx
    0x216122f: call   QWORD PTR [rsp+0x38]
    0x2161233: mov    ebx,DWORD PTR [r13+0x94]
    0x216123a: jmp    2160e1e
    0x216123f: lea    rdi,[rsp+0xf0]
    0x2161247: mov    rsi,rbp
    0x216124a: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x216124f: mov    rax,QWORD PTR [rsp+0xf0]
    0x2161257: jmp    2160d9a
    0x216125c: jmp    21612a9
    0x216125e: jmp    21612a9
    0x2161260: jmp    21612a9
    0x2161262: jmp    21612a9
    0x2161264: jmp    21612a9
    0x2161266: jmp    21612a9
    0x2161268: mov    rbx,rax
    0x216126b: jmp    21612b9
    0x216126d: mov    rbx,rax
    0x2161270: jmp    21612b9
    0x2161272: mov    rbx,rax
    0x2161275: jmp    21612b9
    0x2161277: jmp    21612a9
    0x2161279: jmp    21612a9
    0x216127b: jmp    21612a9
    0x216127d: jmp    21612a9
    0x216127f: jmp    21612a9
    0x2161281: mov    rbx,rax
    0x2161284: lea    rdi,[rsp+0x180]
    0x216128c: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2161291: jmp    21612ac
    0x2161293: jmp    21612a9
    0x2161295: jmp    21612a9
    0x2161297: jmp    21612a9
    0x2161299: jmp    21612a9
    0x216129b: jmp    21612a9
    0x216129d: jmp    21612a9
    0x216129f: jmp    21612a9
    0x21612a1: jmp    21612a9
    0x21612a3: jmp    21612a9
    0x21612a5: jmp    21612a9
    0x21612a7: jmp    21612a9
    0x21612a9: mov    rbx,rax
    0x21612ac: lea    rdi,[rsp+0x100]
    0x21612b4: call   1f47f30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21612b9: lea    rdi,[rsp+0x168]
    0x21612c1: call   1e45000 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21612c6: mov    rdi,rbx
    0x21612c9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21604b0";
}
// XP2 pending 0x26f4a60
bool GameCore::AI::Operation::OperationTeam::HasEnemiesInArea() const {
    /* XP2 assembly
    0x26f4a60: mov    al,BYTE PTR [rdi+0x90]
    0x26f4a66: ret
    */
    throw "TODO: reconstruct 0x26f4a60";
}
// XP2 pending 0x26f4ab0
int GameCore::AI::Operation::OperationTeam::GetStrengthAdvantage() const {
    /* XP2 assembly
    0x26f4ab0: mov    eax,DWORD PTR [rdi+0x98]
    0x26f4ab6: sub    eax,DWORD PTR [rdi+0x94]
    0x26f4abc: ret
    */
    throw "TODO: reconstruct 0x26f4ab0";
}
// XP2 pending 0x26d8160
void GameCore::AI::Operation::OperationTeam::AddEndangeredUnit(GameCore::IDType unitId) {
    /* XP2 assembly
    0x26d8160: push   rax
    0x26d8161: mov    DWORD PTR [rsp+0x4],esi
    0x26d8165: add    rdi,0xa0
    0x26d816c: lea    rsi,[rsp+0x4]
    0x26d8171: call   1edbc90 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int const&)@plt>
    0x26d8176: pop    rax
    0x26d8177: ret
    */
    throw "TODO: reconstruct 0x26d8160";
}
// XP2 pending 0x26f4aa0
const GameCore::IdList & GameCore::AI::Operation::OperationTeam::GetEndangeredMembers() const {
    /* XP2 assembly
    0x26f4aa0: lea    rax,[rdi+0xa0]
    0x26f4aa7: ret
    */
    throw "TODO: reconstruct 0x26f4aa0";
}
// XP2 pending 0x215d910
bool GameCore::AI::Operation::OperationTeam::MatchUnitsForFormation(GameCore::UnitAITypes combatTag, GameCore::UnitAITypes civilianTag, GameCore::UnitAITypes supportTag, GameCore::UnitAITypes navalTag) {
    /* XP2 assembly
    0x215d910: push   rbp
    0x215d911: push   r15
    0x215d913: push   r14
    0x215d915: push   r13
    0x215d917: push   r12
    0x215d919: push   rbx
    0x215d91a: sub    rsp,0xb8
    0x215d921: mov    DWORD PTR [rsp+0x10],ecx
    0x215d925: mov    DWORD PTR [rsp+0x14],edx
    0x215d929: mov    r14d,esi
    0x215d92c: mov    r12,rdi
    0x215d92f: lea    r15,[r12+0xd0]
    0x215d937: mov    rdi,r15
    0x215d93a: call   1f58850 <Types::Vector<GameCore::AI::Operation::OperationTeam::FormationPairs, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x215d93f: lea    rbp,[rsp+0x50]
    0x215d944: xor    ebx,ebx
    0x215d946: cs nop WORD PTR [rax+rax*1+0x0]
    0x215d950: mov    rdi,rbp
    0x215d953: call   1f691f0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215d958: add    rbx,0xffffffffffffffe8
    0x215d95c: add    rbp,0x18
    0x215d960: cmp    rbx,0xffffffffffffffa0
    0x215d964: jne    215d950
    0x215d966: mov    QWORD PTR [rsp+0x40],r15
    0x215d96b: mov    DWORD PTR [rsp+0x34],r14d
    0x215d970: cmp    r14d,0xffffffff
    0x215d974: je     215da5e
    0x215d97a: lea    rbp,[r12+0x18]
    0x215d97f: mov    rdi,rbp
    0x215d982: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215d987: mov    rbx,rax
    0x215d98a: mov    rdi,rbp
    0x215d98d: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215d992: mov    rbp,rax
    0x215d995: cmp    rbx,rbp
    0x215d998: je     215da5e
    0x215d99e: mov    r13d,DWORD PTR [rsp+0x10]
    0x215d9a3: and    r13d,DWORD PTR [rsp+0x14]
    0x215d9a8: lea    r15,[rsp+0x20]
    0x215d9ad: nop    DWORD PTR [rax]
    0x215d9b0: mov    rdi,QWORD PTR [r12]
    0x215d9b4: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x215d9b9: mov    esi,DWORD PTR [rbx]
    0x215d9bb: mov    rdi,rax
    0x215d9be: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x215d9c3: mov    r14,rax
    0x215d9c6: test   r14,r14
    0x215d9c9: je     215d9f0
    0x215d9cb: mov    rdi,r14
    0x215d9ce: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x215d9d3: test   al,al
    0x215d9d5: jne    215d9f0
    0x215d9d7: mov    rdi,r14
    0x215d9da: call   1faa410 <GameCore::Unit::CInstance::GetFormationClass() const@plt>
    0x215d9df: test   eax,eax
    0x215d9e1: je     215d9fb
    0x215d9e3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x215d9f0: add    rbx,0x4
    0x215d9f4: cmp    rbp,rbx
    0x215d9f7: jne    215d9b0
    0x215d9f9: jmp    215da5e
    0x215d9fb: mov    rdi,r14
    0x215d9fe: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x215da03: mov    edi,eax
    0x215da05: mov    esi,DWORD PTR [rsp+0x34]
    0x215da09: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x215da0e: cmp    r13d,0xffffffff
    0x215da12: je     215d9f0
    0x215da14: xor    al,0x1
    0x215da16: jne    215d9f0
    0x215da18: mov    rdi,r14
    0x215da1b: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x215da20: mov    esi,0x2
    0x215da25: mov    rdi,rax
    0x215da28: call   1fb4810 <GameCore::Formation::Instance::IncludesUnitOfClass(GameCore::FormationClassTypes) const@plt>
    0x215da2d: test   al,al
    0x215da2f: jne    215d9f0
    0x215da31: mov    rdi,r14
    0x215da34: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x215da39: mov    esi,0x1
    0x215da3e: mov    rdi,rax
    0x215da41: call   1fb4810 <GameCore::Formation::Instance::IncludesUnitOfClass(GameCore::FormationClassTypes) const@plt>
    0x215da46: test   al,al
    0x215da48: jne    215d9f0
    0x215da4a: mov    QWORD PTR [rsp+0x20],r14
    0x215da4f: lea    rdi,[rsp+0x50]
    0x215da54: mov    rsi,r15
    0x215da57: call   1f25cc0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance const*&&)@plt>
    0x215da5c: jmp    215d9f0
    0x215da5e: mov    eax,DWORD PTR [rsp+0x10]
    0x215da62: and    eax,DWORD PTR [rsp+0x14]
    0x215da66: mov    r13b,0x1
    0x215da69: cmp    eax,0xffffffff
    0x215da6c: je     215dccd
    0x215da72: lea    rbx,[r12+0x18]
    0x215da77: mov    rdi,rbx
    0x215da7a: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215da7f: mov    r14,rax
    0x215da82: mov    rdi,rbx
    0x215da85: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215da8a: mov    rbx,rax
    0x215da8d: cmp    r14,rbx
    0x215da90: je     215dccd
    0x215da96: mov    r13b,0x1
    0x215da99: mov    QWORD PTR [rsp+0x18],rbx
    0x215da9e: xchg   ax,ax
    0x215daa0: mov    rdi,QWORD PTR [r12]
    0x215daa4: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x215daa9: mov    esi,DWORD PTR [r14]
    0x215daac: mov    rdi,rax
    0x215daaf: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x215dab4: mov    r15,rax
    0x215dab7: test   r15,r15
    0x215daba: je     215dcc0
    0x215dac0: mov    rdi,r15
    0x215dac3: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x215dac8: test   al,al
    0x215daca: jne    215dcc0
    0x215dad0: mov    rdi,r15
    0x215dad3: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x215dad8: mov    edi,eax
    0x215dada: mov    esi,DWORD PTR [rsp+0x14]
    0x215dade: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x215dae3: mov    bpl,0x1
    0x215dae6: test   al,al
    0x215dae8: jne    215daff
    0x215daea: mov    rdi,r15
    0x215daed: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x215daf2: mov    edi,eax
    0x215daf4: mov    esi,DWORD PTR [rsp+0x10]
    0x215daf8: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x215dafd: mov    ebp,eax
    0x215daff: mov    rdi,r15
    0x215db02: call   1faa410 <GameCore::Unit::CInstance::GetFormationClass() const@plt>
    0x215db07: mov    bl,0x1
    0x215db09: cmp    eax,0x2
    0x215db0c: je     215db1c
    0x215db0e: mov    rdi,r15
    0x215db11: call   1faa410 <GameCore::Unit::CInstance::GetFormationClass() const@plt>
    0x215db16: cmp    eax,0x1
    0x215db19: sete   bl
    0x215db1c: mov    rdi,r15
    0x215db1f: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x215db24: cmp    DWORD PTR [rsp+0x34],0xffffffff
    0x215db29: setne  cl
    0x215db2c: and    cl,bpl
    0x215db2f: cmp    cl,0x1
    0x215db32: jne    215dcb9
    0x215db38: xor    al,0x1
    0x215db3a: and    bl,al
    0x215db3c: mov    rbx,QWORD PTR [rsp+0x18]
    0x215db41: je     215dcc0
    0x215db47: mov    rdi,r15
    0x215db4a: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x215db4f: xor    esi,esi
    0x215db51: mov    rdi,rax
    0x215db54: call   1fb4810 <GameCore::Formation::Instance::IncludesUnitOfClass(GameCore::FormationClassTypes) const@plt>
    0x215db59: test   al,al
    0x215db5b: mov    rbx,QWORD PTR [rsp+0x18]
    0x215db60: jne    215dcc0
    0x215db66: xor    esi,esi
    0x215db68: lea    rdi,[rsp+0x30]
    0x215db6d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x215db72: lea    rbx,[rsp+0x50]
    0x215db77: mov    rdi,rbx
    0x215db7a: call   1f0a7a0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215db7f: mov    rbp,rax
    0x215db82: mov    rdi,rbx
    0x215db85: call   1e5ea00 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215db8a: mov    QWORD PTR [rsp+0x48],rax
    0x215db8f: cmp    rbp,rax
    0x215db92: je     215dca5
    0x215db98: mov    DWORD PTR [rsp+0xc],0x4
    0x215dba0: xor    eax,eax
    0x215dba2: mov    QWORD PTR [rsp+0x38],rax
    0x215dba7: nop    WORD PTR [rax+rax*1+0x0]
    0x215dbb0: lea    rdi,[rsp+0x8]
    0x215dbb5: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x215dbba: mov    rdi,QWORD PTR [rbp+0x0]
    0x215dbbe: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x215dbc3: test   rax,rax
    0x215dbc6: je     215dc3f
    0x215dbc8: mov    ebx,r13d
    0x215dbcb: mov    rdi,QWORD PTR [rbp+0x0]
    0x215dbcf: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x215dbd4: mov    r13,rax
    0x215dbd7: mov    rdi,r15
    0x215dbda: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x215dbdf: mov    rdi,r13
    0x215dbe2: mov    rsi,rax
    0x215dbe5: lea    rdx,[rsp+0x20]
    0x215dbea: lea    rcx,[rsp+0x8]
    0x215dbef: call   1f45c30 <GameCore::AI::Planning::Instance::TurnsTo(GameCore::PlotCoord const&, unsigned int&, FixedPointT<8u>&) const@plt>
    0x215dbf4: test   al,al
    0x215dbf6: je     215dc3c
    0x215dbf8: mov    eax,DWORD PTR [rsp+0xc]
    0x215dbfc: cmp    DWORD PTR [rsp+0x20],eax
    0x215dc00: mov    r13d,ebx
    0x215dc03: jb     215dc1a
    0x215dc05: jne    215dc3f
    0x215dc07: lea    rdi,[rsp+0x8]
    0x215dc0c: lea    rsi,[rsp+0x30]
    0x215dc11: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x215dc16: test   al,al
    0x215dc18: je     215dc3f
    0x215dc1a: mov    eax,DWORD PTR [rsp+0x20]
    0x215dc1e: mov    DWORD PTR [rsp+0xc],eax
    0x215dc22: lea    rdi,[rsp+0x30]
    0x215dc27: lea    rsi,[rsp+0x8]
    0x215dc2c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x215dc31: mov    rax,QWORD PTR [rbp+0x0]
    0x215dc35: mov    QWORD PTR [rsp+0x38],rax
    0x215dc3a: jmp    215dc3f
    0x215dc3c: mov    r13d,ebx
    0x215dc3f: add    rbp,0x8
    0x215dc43: cmp    QWORD PTR [rsp+0x48],rbp
    0x215dc48: jne    215dbb0
    0x215dc4e: mov    rbx,QWORD PTR [rsp+0x38]
    0x215dc53: test   rbx,rbx
    0x215dc56: je     215dca5
    0x215dc58: lea    rdi,[rsp+0x20]
    0x215dc5d: call   1ef15b0 <GameCore::AI::Operation::OperationTeam::FormationPairs::FormationPairs()@plt>
    0x215dc62: mov    rdi,r15
    0x215dc65: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x215dc6a: mov    DWORD PTR [rsp+0x20],eax
    0x215dc6e: mov    rdi,rbx
    0x215dc71: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x215dc76: mov    DWORD PTR [rsp+0x24],eax
    0x215dc7a: mov    rdi,r15
    0x215dc7d: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x215dc82: mov    rax,QWORD PTR [rax]
    0x215dc85: mov    QWORD PTR [rsp+0x28],rax
    0x215dc8a: mov    rdi,QWORD PTR [rsp+0x40]
    0x215dc8f: lea    rsi,[rsp+0x20]
    0x215dc94: call   1e85320 <Types::Vector<GameCore::AI::Operation::OperationTeam::FormationPairs, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::Operation::OperationTeam::FormationPairs const&)@plt>
    0x215dc99: cmp    DWORD PTR [rsp+0xc],0x1
    0x215dc9e: jbe    215dcb9
    0x215dca0: xor    r13d,r13d
    0x215dca3: jmp    215dcb9
    0x215dca5: mov    QWORD PTR [rsp+0x20],r15
    0x215dcaa: lea    rdi,[rsp+0x68]
    0x215dcaf: lea    rsi,[rsp+0x20]
    0x215dcb4: call   1f25cc0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance const*&&)@plt>
    0x215dcb9: mov    rbx,QWORD PTR [rsp+0x18]
    0x215dcbe: xchg   ax,ax
    0x215dcc0: add    r14,0x4
    0x215dcc4: cmp    r14,rbx
    0x215dcc7: jne    215daa0
    0x215dccd: lea    rbx,[rsp+0x98]
    0x215dcd5: mov    rbp,0xffffffffffffffa0
    0x215dcdc: nop    DWORD PTR [rax+0x0]
    0x215dce0: mov    rdi,rbx
    0x215dce3: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215dce8: add    rbx,0xffffffffffffffe8
    0x215dcec: add    rbp,0x18
    0x215dcf0: jne    215dce0
    0x215dcf2: and    r13b,0x1
    0x215dcf6: mov    eax,r13d
    0x215dcf9: add    rsp,0xb8
    0x215dd00: pop    rbx
    0x215dd01: pop    r12
    0x215dd03: pop    r13
    0x215dd05: pop    r14
    0x215dd07: pop    r15
    0x215dd09: pop    rbp
    0x215dd0a: ret
    0x215dd0b: jmp    215dd1b
    0x215dd0d: jmp    215dd1b
    0x215dd0f: jmp    215dd1b
    0x215dd11: jmp    215dd1b
    0x215dd13: jmp    215dd1b
    0x215dd15: jmp    215dd1b
    0x215dd17: jmp    215dd1b
    0x215dd19: jmp    215dd1b
    0x215dd1b: mov    r14,rax
    0x215dd1e: lea    rbp,[rsp+0x98]
    0x215dd26: mov    rbx,0xffffffffffffffa0
    0x215dd2d: nop    DWORD PTR [rax]
    0x215dd30: mov    rdi,rbp
    0x215dd33: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215dd38: add    rbp,0xffffffffffffffe8
    0x215dd3c: add    rbx,0x18
    0x215dd40: jne    215dd30
    0x215dd42: jmp    215dd62
    0x215dd44: mov    r14,rax
    0x215dd47: test   rbx,rbx
    0x215dd4a: je     215dd62
    0x215dd4c: add    rbp,0xffffffffffffffe8
    0x215dd50: mov    rdi,rbp
    0x215dd53: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215dd58: add    rbp,0xffffffffffffffe8
    0x215dd5c: add    rbx,0x18
    0x215dd60: jne    215dd50
    0x215dd62: mov    rdi,r14
    0x215dd65: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x215d910";
}
// XP2 pending 0x215dde0
bool GameCore::AI::Operation::OperationTeam::DoesUnitNeedFormation(GameCore::IDType unit, GameCore::IDType & partner, GameCore::PlotCoord & location) const {
    /* XP2 assembly
    0x215dde0: push   rbp
    0x215dde1: push   r15
    0x215dde3: push   r14
    0x215dde5: push   r12
    0x215dde7: push   rbx
    0x215dde8: mov    r14,rcx
    0x215ddeb: mov    r15,rdx
    0x215ddee: mov    ebp,esi
    0x215ddf0: mov    r12,rdi
    0x215ddf3: add    r12,0xd0
    0x215ddfa: mov    rdi,r12
    0x215ddfd: call   1f42080 <Types::Vector<GameCore::AI::Operation::OperationTeam::FormationPairs, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x215de02: mov    rbx,rax
    0x215de05: mov    rdi,r12
    0x215de08: call   1ebac40 <Types::Vector<GameCore::AI::Operation::OperationTeam::FormationPairs, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x215de0d: cmp    rbx,rax
    0x215de10: je     215de3f
    0x215de12: add    rbx,0x8
    0x215de16: cs nop WORD PTR [rax+rax*1+0x0]
    0x215de20: mov    ecx,DWORD PTR [rbx-0x8]
    0x215de23: mov    edx,DWORD PTR [rbx-0x4]
    0x215de26: cmp    ecx,ebp
    0x215de28: je     215de43
    0x215de2a: cmp    edx,ebp
    0x215de2c: je     215de48
    0x215de2e: lea    rcx,[rbx-0x8]
    0x215de32: add    rbx,0x10
    0x215de36: add    rcx,0x10
    0x215de3a: cmp    rcx,rax
    0x215de3d: jne    215de20
    0x215de3f: xor    eax,eax
    0x215de41: jmp    215de53
    0x215de43: mov    DWORD PTR [r15],edx
    0x215de46: jmp    215de4b
    0x215de48: mov    DWORD PTR [r15],ecx
    0x215de4b: mov    rax,QWORD PTR [rbx]
    0x215de4e: mov    QWORD PTR [r14],rax
    0x215de51: mov    al,0x1
    0x215de53: pop    rbx
    0x215de54: pop    r12
    0x215de56: pop    r14
    0x215de58: pop    r15
    0x215de5a: pop    rbp
    0x215de5b: ret
    */
    throw "TODO: reconstruct 0x215dde0";
}
// XP2 pending 0x26f4a70
const GameCore::IdList & GameCore::AI::Operation::OperationTeam::GetNewUnits() const {
    /* XP2 assembly
    0x26f4a70: lea    rax,[rdi+0x48]
    0x26f4a74: ret
    */
    throw "TODO: reconstruct 0x26f4a70";
}
// XP2 pending 0x2161310
int GameCore::AI::Operation::OperationTeam::AddUnitList() {
    /* XP2 assembly
    0x2161310: push   r14
    0x2161312: push   rbx
    0x2161313: push   rax
    0x2161314: mov    rbx,rdi
    0x2161317: lea    r14,[rbx+0x78]
    0x216131b: mov    rdi,r14
    0x216131e: call   1f70c70 <Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2161323: test   eax,eax
    0x2161325: jne    2161338
    0x2161327: mov    rdi,r14
    0x216132a: call   1e0fec0 <Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x216132f: lea    rdi,[rbx+0x60]
    0x2161333: call   1dff860 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x2161338: mov    rdi,r14
    0x216133b: call   1e0fec0 <Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x2161340: add    rbx,0x60
    0x2161344: mov    rdi,rbx
    0x2161347: call   1dff860 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x216134c: mov    rdi,r14
    0x216134f: call   1f70c70 <Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2161354: add    eax,0xffffffff
    0x2161357: add    rsp,0x8
    0x216135b: pop    rbx
    0x216135c: pop    r14
    0x216135e: ret
    */
    throw "TODO: reconstruct 0x2161310";
}
// XP2 pending 0x2702c40
bool GameCore::AI::Operation::OperationTeam::HasUnitList(uint list) const {
    /* XP2 assembly
    0x2702c40: push   rbx
    0x2702c41: mov    ebx,esi
    0x2702c43: add    rdi,0x78
    0x2702c47: call   1f70c70 <Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2702c4c: cmp    eax,ebx
    0x2702c4e: seta   al
    0x2702c51: pop    rbx
    0x2702c52: ret
    */
    throw "TODO: reconstruct 0x2702c40";
}
// XP2 pending 0x2161360
GameCore::IdList & GameCore::AI::Operation::OperationTeam::GetUnitList(uint list) {
    /* XP2 assembly
    0x2161360: push   rbp
    0x2161361: push   rbx
    0x2161362: push   rax
    0x2161363: mov    ebp,esi
    0x2161365: mov    rbx,rdi
    0x2161368: add    rbx,0x78
    0x216136c: mov    rdi,rbx
    0x216136f: call   1f70c70 <Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2161374: xor    esi,esi
    0x2161376: cmp    eax,ebp
    0x2161378: mov    eax,ebp
    0x216137a: cmova  rsi,rax
    0x216137e: mov    rdi,rbx
    0x2161381: call   1e24830 <Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2161386: add    rsp,0x8
    0x216138a: pop    rbx
    0x216138b: pop    rbp
    0x216138c: ret
    */
    throw "TODO: reconstruct 0x2161360";
}
// XP2 pending 0x2161390
const GameCore::IdList & GameCore::AI::Operation::OperationTeam::GetUnitList(uint list) const {
    /* XP2 assembly
    0x2161390: push   rbp
    0x2161391: push   rbx
    0x2161392: push   rax
    0x2161393: mov    ebp,esi
    0x2161395: mov    rbx,rdi
    0x2161398: add    rbx,0x78
    0x216139c: mov    rdi,rbx
    0x216139f: call   1f70c70 <Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21613a4: xor    esi,esi
    0x21613a6: cmp    eax,ebp
    0x21613a8: mov    eax,ebp
    0x21613aa: cmova  rsi,rax
    0x21613ae: mov    rdi,rbx
    0x21613b1: call   1f8a840 <Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x21613b6: add    rsp,0x8
    0x21613ba: pop    rbx
    0x21613bb: pop    rbp
    0x21613bc: ret
    */
    throw "TODO: reconstruct 0x2161390";
}
// XP2 pending 0x21613c0
GameCore::PlotCoord & GameCore::AI::Operation::OperationTeam::GetUnitListLocation(uint list) {
    /* XP2 assembly
    0x21613c0: push   rbp
    0x21613c1: push   rbx
    0x21613c2: push   rax
    0x21613c3: mov    ebp,esi
    0x21613c5: mov    rbx,rdi
    0x21613c8: add    rbx,0x60
    0x21613cc: mov    rdi,rbx
    0x21613cf: call   1e3cd30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21613d4: xor    esi,esi
    0x21613d6: cmp    eax,ebp
    0x21613d8: mov    eax,ebp
    0x21613da: cmova  rsi,rax
    0x21613de: mov    rdi,rbx
    0x21613e1: call   1f1a1a0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21613e6: add    rsp,0x8
    0x21613ea: pop    rbx
    0x21613eb: pop    rbp
    0x21613ec: ret
    */
    throw "TODO: reconstruct 0x21613c0";
}
// XP2 pending 0x21613f0
const GameCore::PlotCoord & GameCore::AI::Operation::OperationTeam::GetUnitListLocation(uint list) const {
    /* XP2 assembly
    0x21613f0: push   rbp
    0x21613f1: push   rbx
    0x21613f2: push   rax
    0x21613f3: mov    ebp,esi
    0x21613f5: mov    rbx,rdi
    0x21613f8: add    rbx,0x60
    0x21613fc: mov    rdi,rbx
    0x21613ff: call   1e3cd30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2161404: xor    esi,esi
    0x2161406: cmp    eax,ebp
    0x2161408: mov    eax,ebp
    0x216140a: cmova  rsi,rax
    0x216140e: mov    rdi,rbx
    0x2161411: call   1f47cb0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2161416: add    rsp,0x8
    0x216141a: pop    rbx
    0x216141b: pop    rbp
    0x216141c: ret
    */
    throw "TODO: reconstruct 0x21613f0";
}
// XP2 pending 0x2702cb0
bool GameCore::AI::Operation::OperationTeam::HasUnitListLocation(uint list) const {
    /* XP2 assembly
    0x2702cb0: push   rbx
    0x2702cb1: mov    ebx,esi
    0x2702cb3: add    rdi,0x60
    0x2702cb7: call   1e3cd30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2702cbc: cmp    eax,ebx
    0x2702cbe: seta   al
    0x2702cc1: pop    rbx
    0x2702cc2: ret
    */
    throw "TODO: reconstruct 0x2702cb0";
}
// XP2 pending 0x26d7660
GameCore::AI::Operation::OperationTeam::iterator GameCore::AI::Operation::OperationTeam::begin() {
    /* XP2 assembly
    0x26d7660: add    rdi,0x18
    0x26d7664: jmp    1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    */
    throw "TODO: reconstruct 0x26d7660";
}
// XP2 pending 0x214f370
GameCore::AI::Operation::OperationTeam::const_iterator GameCore::AI::Operation::OperationTeam::begin() const {
    /* XP2 assembly
    0x214f370: add    rdi,0x18
    0x214f374: jmp    1e683b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    */
    throw "TODO: reconstruct 0x214f370";
}
// XP2 pending 0x26d7670
GameCore::AI::Operation::OperationTeam::iterator GameCore::AI::Operation::OperationTeam::end() {
    /* XP2 assembly
    0x26d7670: add    rdi,0x18
    0x26d7674: jmp    1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    */
    throw "TODO: reconstruct 0x26d7670";
}
// XP2 pending 0x214f380
GameCore::AI::Operation::OperationTeam::const_iterator GameCore::AI::Operation::OperationTeam::end() const {
    /* XP2 assembly
    0x214f380: add    rdi,0x18
    0x214f384: jmp    1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    */
    throw "TODO: reconstruct 0x214f380";
}
// XP2 pending 0x26f4a80
uint GameCore::AI::Operation::OperationTeam::size() const {
    /* XP2 assembly
    0x26f4a80: add    rdi,0x18
    0x26f4a84: jmp    1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x26f4a80";
}
// XP2 pending 0x215cd50
AutoVariableString GameCore::AI::Operation::OperationTeam::toString() const {
    /* XP2 assembly
    0x215cd50: push   r15
    0x215cd52: push   r14
    0x215cd54: push   r12
    0x215cd56: push   rbx
    0x215cd57: push   rax
    0x215cd58: mov    r12,rsi
    0x215cd5b: mov    r14,rdi
    0x215cd5e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x215cd63: mov    esi,0x40
    0x215cd68: mov    rdi,r14
    0x215cd6b: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x215cd70: cmp    BYTE PTR [r12+0x11],0x0
    0x215cd76: lea    rax,[rip+0xca0e69]        # 2dfdbe6 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xb6>
    0x215cd7d: lea    rcx,[rip+0xcb9f5d]        # 2e16ce1 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x271>
    0x215cd84: mov    rdx,rcx
    0x215cd87: cmove  rdx,rax
    0x215cd8b: cmp    BYTE PTR [r12+0x10],0x0
    0x215cd91: cmove  rcx,rax
    0x215cd95: cmp    BYTE PTR [r12+0x90],0x0
    0x215cd9e: lea    rax,[rip+0xe3fa23]        # 2f9c7c8 <typeinfo name for GameCore::Map::Feature::Volcano::StoreVolcanoData()::$_0+0x478>
    0x215cda5: lea    r9,[rip+0xccf95a]        # 2e2c706 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2a6>
    0x215cdac: cmove  r9,rax
    0x215cdb0: mov    r8d,DWORD PTR [r12+0x14]
    0x215cdb5: mov    r10d,DWORD PTR [r12+0x94]
    0x215cdbd: mov    ebx,DWORD PTR [r12+0x98]
    0x215cdc5: lea    rsi,[rip+0xccf8ef]        # 2e2c6bb <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x25b>
    0x215cdcc: mov    eax,0x0
    0x215cdd1: mov    rdi,r14
    0x215cdd4: push   rbx
    0x215cdd5: push   r10
    0x215cdd7: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x215cddc: add    rsp,0x10
    0x215cde0: lea    r15,[rip+0xccf923]        # 2e2c70a <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2aa>
    0x215cde7: xor    ebx,ebx
    0x215cde9: nop    DWORD PTR [rax+0x0]
    0x215cdf0: mov    ecx,DWORD PTR [r12+rbx*8+0xe8]
    0x215cdf8: mov    r8d,DWORD PTR [r12+rbx*8+0xec]
    0x215ce00: xor    eax,eax
    0x215ce02: mov    rdi,r14
    0x215ce05: mov    rsi,r15
    0x215ce08: mov    edx,ebx
    0x215ce0a: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x215ce0f: add    rbx,0x1
    0x215ce13: cmp    rbx,0x6
    0x215ce17: jb     215cdf0
    0x215ce19: lea    rbx,[r12+0x18]
    0x215ce1e: mov    rdi,rbx
    0x215ce21: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215ce26: mov    ecx,eax
    0x215ce28: lea    rsi,[rip+0xccf8ea]        # 2e2c719 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2b9>
    0x215ce2f: xor    eax,eax
    0x215ce31: mov    rdi,r14
    0x215ce34: mov    edx,ecx
    0x215ce36: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x215ce3b: mov    rdi,r14
    0x215ce3e: mov    rsi,rbx
    0x215ce41: call   1dfff20 <AutoVariableString& operator<< <unsigned int, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x215ce46: lea    rsi,[rip+0xccf8de]        # 2e2c72b <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2cb>
    0x215ce4d: xor    eax,eax
    0x215ce4f: mov    rdi,r14
    0x215ce52: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x215ce57: add    r12,0xa0
    0x215ce5e: mov    rdi,r14
    0x215ce61: mov    rsi,r12
    0x215ce64: call   1dfff20 <AutoVariableString& operator<< <unsigned int, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x215ce69: mov    rax,r14
    0x215ce6c: add    rsp,0x8
    0x215ce70: pop    rbx
    0x215ce71: pop    r12
    0x215ce73: pop    r14
    0x215ce75: pop    r15
    0x215ce77: ret
    0x215ce78: jmp    215ce7a
    0x215ce7a: mov    rbx,rax
    0x215ce7d: mov    rdi,r14
    0x215ce80: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x215ce85: mov    rdi,rbx
    0x215ce88: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x215cd50";
}
// XP2 pending 0x215f340
bool GameCore::AI::Operation::OperationTeam::RecruitToMinimums(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & recruitFrom, Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & desiredUnits, const String::Basic & opName) {
    /* XP2 assembly
    0x215f340: push   rbp
    0x215f341: push   r15
    0x215f343: push   r14
    0x215f345: push   r13
    0x215f347: push   r12
    0x215f349: push   rbx
    0x215f34a: sub    rsp,0xa8
    0x215f351: mov    QWORD PTR [rsp+0x58],rcx
    0x215f356: mov    r15,rdx
    0x215f359: mov    rbp,rsi
    0x215f35c: mov    r13,rdi
    0x215f35f: mov    rdi,rbp
    0x215f362: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f367: test   eax,eax
    0x215f369: je     215f888
    0x215f36f: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x215f374: mov    rcx,QWORD PTR [rax]
    0x215f377: mov    esi,0x52137a3f
    0x215f37c: mov    rdi,rax
    0x215f37f: call   QWORD PTR [rcx+0x48]
    0x215f382: mov    r14,rax
    0x215f385: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x215f38a: mov    QWORD PTR [rsp+0x98],rax
    0x215f392: lea    rdi,[r13+0x18]
    0x215f396: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f39b: mov    QWORD PTR [rsp+0x38],rax
    0x215f3a0: mov    rdi,r15
    0x215f3a3: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f3a8: mov    ebx,eax
    0x215f3aa: mov    rdi,rbp
    0x215f3ad: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f3b2: lea    esi,[rax+rbx*1]
    0x215f3b5: mov    rdi,r15
    0x215f3b8: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x215f3bd: lea    rdi,[r13+0x30]
    0x215f3c1: mov    QWORD PTR [rsp+0x30],rdi
    0x215f3c6: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f3cb: mov    ebx,eax
    0x215f3cd: mov    rdi,QWORD PTR [r13+0x8]
    0x215f3d1: add    rdi,0x18
    0x215f3d5: call   1eb86b0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f3da: cmp    ebx,eax
    0x215f3dc: je     215f404
    0x215f3de: mov    rdi,QWORD PTR [r13+0x8]
    0x215f3e2: add    rdi,0x18
    0x215f3e6: call   1eb86b0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f3eb: mov    DWORD PTR [rsp+0x70],0x0
    0x215f3f3: lea    rdx,[rsp+0x70]
    0x215f3f8: mov    rdi,QWORD PTR [rsp+0x30]
    0x215f3fd: mov    esi,eax
    0x215f3ff: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x215f404: mov    QWORD PTR [rsp+0x28],r15
    0x215f409: mov    QWORD PTR [rsp+0x40],rbp
    0x215f40e: mov    rdi,QWORD PTR [r13+0x8]
    0x215f412: add    rdi,0x18
    0x215f416: call   1eb86b0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f41b: test   eax,eax
    0x215f41d: mov    QWORD PTR [rsp+0x48],r13
    0x215f422: mov    QWORD PTR [rsp+0x18],r14
    0x215f427: je     215f891
    0x215f42d: mov    rax,QWORD PTR [rsp+0x38]
    0x215f432: cvtsi2ss xmm0,eax
    0x215f436: movss  DWORD PTR [rsp+0x50],xmm0
    0x215f43c: lea    rax,[r13+0xe8]
    0x215f443: mov    QWORD PTR [rsp+0x90],rax
    0x215f44b: mov    al,0x1
    0x215f44d: mov    DWORD PTR [rsp+0xc],eax
    0x215f451: xor    ebp,ebp
    0x215f453: lea    r12,[rsp+0x88]
    0x215f45b: mov    rdi,QWORD PTR [r13+0x8]
    0x215f45f: add    rdi,0x18
    0x215f463: mov    rsi,rbp
    0x215f466: call   1eb8af0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x215f46b: mov    rbx,rax
    0x215f46e: mov    rdi,QWORD PTR [rsp+0x30]
    0x215f473: mov    rsi,rbp
    0x215f476: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x215f47b: mov    r15d,DWORD PTR [rax]
    0x215f47e: mov    QWORD PTR [rsp+0x60],rbx
    0x215f483: mov    eax,DWORD PTR [rbx+0x8]
    0x215f486: cmp    eax,r15d
    0x215f489: jg     215f4d0
    0x215f48b: xorps  xmm0,xmm0
    0x215f48e: cvtsi2ss xmm0,r15d
    0x215f493: movss  DWORD PTR [rsp],xmm0
    0x215f498: mov    rdi,QWORD PTR [rsp+0x28]
    0x215f49d: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f4a2: add    eax,DWORD PTR [rsp+0x38]
    0x215f4a6: xorps  xmm1,xmm1
    0x215f4a9: cvtsi2ss xmm1,rax
    0x215f4ae: mov    rax,QWORD PTR [rsp+0x60]
    0x215f4b3: movss  xmm0,DWORD PTR [rax+0x10]
    0x215f4b8: mulss  xmm1,xmm0
    0x215f4bc: ucomiss xmm1,DWORD PTR [rsp]
    0x215f4c0: jbe    215f86a
    0x215f4c6: mulss  xmm0,DWORD PTR [rsp+0x50]
    0x215f4cc: cvttss2si eax,xmm0
    0x215f4d0: mov    DWORD PTR [rsp],r15d
    0x215f4d4: mov    QWORD PTR [rsp+0x10],rax
    0x215f4d9: mov    QWORD PTR [rsp+0x20],rbp
    0x215f4de: lea    rbx,[rsp+0x70]
    0x215f4e3: mov    rdi,rbx
    0x215f4e6: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215f4eb: mov    r15,QWORD PTR [rsp+0x40]
    0x215f4f0: mov    rdi,r15
    0x215f4f3: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f4f8: mov    esi,eax
    0x215f4fa: mov    rdi,rbx
    0x215f4fd: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x215f502: mov    rax,QWORD PTR [rsp+0x10]
    0x215f507: sub    eax,DWORD PTR [rsp]
    0x215f50a: mov    QWORD PTR [rsp+0x10],rax
    0x215f50f: mov    rdi,r15
    0x215f512: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215f517: mov    rbp,rax
    0x215f51a: mov    rdi,r15
    0x215f51d: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215f522: mov    QWORD PTR [rsp+0xa0],rax
    0x215f52a: cmp    rbp,rax
    0x215f52d: je     215f737
    0x215f533: mov    rax,QWORD PTR [rsp+0x38]
    0x215f538: mov    rcx,QWORD PTR [rsp+0x10]
    0x215f53d: lea    eax,[rcx+rax*1]
    0x215f540: xorps  xmm0,xmm0
    0x215f543: cvtsi2ss xmm0,rax
    0x215f548: movss  DWORD PTR [rsp+0x54],xmm0
    0x215f54e: xchg   ax,ax
    0x215f550: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x215f555: mov    rbx,rax
    0x215f558: mov    rdi,QWORD PTR [rbp+0x0]
    0x215f55c: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x215f561: mov    rdi,rbx
    0x215f564: mov    esi,eax
    0x215f566: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x215f56b: mov    rdi,rax
    0x215f56e: call   1e7d7a0 <GameCore::Definition::Unit::GetAiInfoCollection() const@plt>
    0x215f573: mov    r14,rax
    0x215f576: mov    rdi,r14
    0x215f579: call   1f0e7b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::begin() const@plt>
    0x215f57e: mov    rbx,rax
    0x215f581: mov    QWORD PTR [rsp],r14
    0x215f585: mov    rdi,r14
    0x215f588: call   1e15290 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::end() const@plt>
    0x215f58d: mov    r14,rax
    0x215f590: mov    rax,QWORD PTR [rsp+0x60]
    0x215f595: mov    QWORD PTR [rsp+0x88],rax
    0x215f59d: cmp    rbx,r14
    0x215f5a0: mov    QWORD PTR [rsp+0x68],rbp
    0x215f5a5: je     215f71b
    0x215f5ab: xor    ebp,ebp
    0x215f5ad: nop    DWORD PTR [rax]
    0x215f5b0: mov    rdi,r12
    0x215f5b3: mov    rsi,rbx
    0x215f5b6: call   2164570 <GameCore::AI::Operation::OperationTeam::RecruitToMinimums(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)::$_11::operator()(GameCore::Definition::UnitAiInfo const* const&) const>
    0x215f5bb: movzx  eax,al
    0x215f5be: add    rbp,rax
    0x215f5c1: add    rbx,0x8
    0x215f5c5: cmp    r14,rbx
    0x215f5c8: jne    215f5b0
    0x215f5ca: test   rbp,rbp
    0x215f5cd: mov    rbx,QWORD PTR [rsp+0x20]
    0x215f5d2: je     215f71b
    0x215f5d8: mov    rdi,QWORD PTR [r13+0x8]
    0x215f5dc: add    rdi,0x18
    0x215f5e0: call   1eb86b0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f5e5: test   eax,eax
    0x215f5e7: je     215f70c
    0x215f5ed: xor    r14d,r14d
    0x215f5f0: cmp    rbx,r14
    0x215f5f3: je     215f6f0
    0x215f5f9: mov    rdi,QWORD PTR [r13+0x8]
    0x215f5fd: add    rdi,0x18
    0x215f601: mov    rsi,r14
    0x215f604: call   1eb8af0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x215f609: mov    r15,rax
    0x215f60c: mov    rbp,QWORD PTR [rsp]
    0x215f610: mov    rdi,rbp
    0x215f613: call   1f0e7b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::begin() const@plt>
    0x215f618: mov    rbx,rax
    0x215f61b: mov    rdi,rbp
    0x215f61e: call   1e15290 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::end() const@plt>
    0x215f623: mov    rbp,rax
    0x215f626: mov    QWORD PTR [rsp+0x88],r15
    0x215f62e: cmp    rbx,rbp
    0x215f631: je     215f6d0
    0x215f637: xor    r13d,r13d
    0x215f63a: nop    WORD PTR [rax+rax*1+0x0]
    0x215f640: mov    rdi,r12
    0x215f643: mov    rsi,rbx
    0x215f646: call   2164590 <GameCore::AI::Operation::OperationTeam::RecruitToMinimums(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)::$_12::operator()(GameCore::Definition::UnitAiInfo const* const&) const>
    0x215f64b: movzx  eax,al
    0x215f64e: add    r13,rax
    0x215f651: add    rbx,0x8
    0x215f655: cmp    rbp,rbx
    0x215f658: jne    215f640
    0x215f65a: test   r13,r13
    0x215f65d: mov    r13,QWORD PTR [rsp+0x48]
    0x215f662: je     215f6d0
    0x215f664: cmp    DWORD PTR [r15+0xc],0x0
    0x215f669: mov    rbx,QWORD PTR [rsp+0x20]
    0x215f66e: js     215f689
    0x215f670: mov    rdi,QWORD PTR [rsp+0x30]
    0x215f675: mov    rsi,r14
    0x215f678: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x215f67d: mov    eax,DWORD PTR [rax]
    0x215f67f: cmp    eax,DWORD PTR [r15+0xc]
    0x215f683: jge    215f71b
    0x215f689: movss  xmm0,DWORD PTR [r15+0x14]
    0x215f68f: ucomiss xmm0,DWORD PTR [rip+0xc9e4ea]        # 2dfdb80 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x50>
    0x215f696: jb     215f6f0
    0x215f698: mov    rdi,QWORD PTR [rsp+0x30]
    0x215f69d: mov    rsi,r14
    0x215f6a0: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x215f6a5: mov    eax,DWORD PTR [rax]
    0x215f6a7: add    eax,DWORD PTR [rsp+0x10]
    0x215f6ab: xorps  xmm0,xmm0
    0x215f6ae: cvtsi2ss xmm0,rax
    0x215f6b3: movss  xmm1,DWORD PTR [r15+0x14]
    0x215f6b9: mulss  xmm1,DWORD PTR [rsp+0x54]
    0x215f6bf: ucomiss xmm0,xmm1
    0x215f6c2: jbe    215f6f0
    0x215f6c4: jmp    215f71b
    0x215f6c6: cs nop WORD PTR [rax+rax*1+0x0]
    0x215f6d0: movss  xmm0,DWORD PTR [r15+0x10]
    0x215f6d6: ucomiss xmm0,DWORD PTR [rip+0xc9e4a3]        # 2dfdb80 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x50>
    0x215f6dd: mov    rbx,QWORD PTR [rsp+0x20]
    0x215f6e2: jbe    215f6f0
    0x215f6e4: ucomiss xmm0,DWORD PTR [rip+0xc9b581]        # 2dfac6c <_fini+0xc98>
    0x215f6eb: jne    215f6f0
    0x215f6ed: jnp    215f71b
    0x215f6ef: nop
    0x215f6f0: add    r14,0x1
    0x215f6f4: mov    rdi,QWORD PTR [r13+0x8]
    0x215f6f8: add    rdi,0x18
    0x215f6fc: call   1eb86b0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f701: mov    eax,eax
    0x215f703: cmp    r14,rax
    0x215f706: jb     215f5f0
    0x215f70c: lea    rdi,[rsp+0x70]
    0x215f711: mov    rsi,QWORD PTR [rsp+0x68]
    0x215f716: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x215f71b: mov    rbp,QWORD PTR [rsp+0x68]
    0x215f720: add    rbp,0x8
    0x215f724: cmp    rbp,QWORD PTR [rsp+0xa0]
    0x215f72c: mov    r14,QWORD PTR [rsp+0x18]
    0x215f731: jne    215f550
    0x215f737: lea    rbx,[rsp+0x70]
    0x215f73c: mov    rdi,rbx
    0x215f73f: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f744: mov    rcx,QWORD PTR [rsp+0x10]
    0x215f749: cmp    eax,ecx
    0x215f74b: mov    rax,rcx
    0x215f74e: jbe    215f822
    0x215f754: test   eax,eax
    0x215f756: je     215f85b
    0x215f75c: xor    ebp,ebp
    0x215f75e: mov    rdi,rbx
    0x215f761: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215f766: mov    r14,rax
    0x215f769: mov    rdi,rbx
    0x215f76c: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215f771: mov    rdi,rbx
    0x215f774: mov    rbx,rax
    0x215f777: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215f77c: cmp    rbx,rax
    0x215f77f: mov    DWORD PTR [rsp],ebp
    0x215f782: je     215f7e6
    0x215f784: mov    r13d,0xffffffff
    0x215f78a: nop    WORD PTR [rax+rax*1+0x0]
    0x215f790: mov    rdi,QWORD PTR [rbx]
    0x215f793: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x215f798: mov    rdi,QWORD PTR [rsp+0x98]
    0x215f7a0: mov    rsi,rax
    0x215f7a3: mov    rdx,QWORD PTR [rsp+0x90]
    0x215f7ab: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x215f7b0: mov    ebp,eax
    0x215f7b2: test   r13d,r13d
    0x215f7b5: sets   al
    0x215f7b8: cmp    ebp,r13d
    0x215f7bb: setl   cl
    0x215f7be: or     cl,al
    0x215f7c0: mov    r15,rbx
    0x215f7c3: jne    215f7cb
    0x215f7c5: mov    ebp,r13d
    0x215f7c8: mov    r15,r14
    0x215f7cb: add    rbx,0x8
    0x215f7cf: lea    rdi,[rsp+0x70]
    0x215f7d4: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215f7d9: mov    r14,r15
    0x215f7dc: mov    r13d,ebp
    0x215f7df: cmp    rbx,rax
    0x215f7e2: jne    215f790
    0x215f7e4: jmp    215f7e9
    0x215f7e6: mov    r15,r14
    0x215f7e9: mov    rdi,QWORD PTR [rsp+0x28]
    0x215f7ee: mov    rsi,r15
    0x215f7f1: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x215f7f6: mov    r13,QWORD PTR [rsp+0x48]
    0x215f7fb: lea    rbx,[rsp+0x70]
    0x215f800: mov    rdi,rbx
    0x215f803: mov    rsi,r15
    0x215f806: call   1e394e0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::Unit::Instance**)@plt>
    0x215f80b: mov    ebp,DWORD PTR [rsp]
    0x215f80e: add    ebp,0x1
    0x215f811: cmp    ebp,DWORD PTR [rsp+0x10]
    0x215f815: jb     215f75e
    0x215f81b: mov    r14,QWORD PTR [rsp+0x18]
    0x215f820: jmp    215f85b
    0x215f822: mov    rdi,rbx
    0x215f825: mov    rbp,rax
    0x215f828: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f82d: cmp    eax,ebp
    0x215f82f: jae    215f839
    0x215f831: mov    DWORD PTR [rsp+0xc],0x0
    0x215f839: mov    rdi,rbx
    0x215f83c: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215f841: mov    rdi,rbx
    0x215f844: mov    rbx,rax
    0x215f847: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f84c: mov    rdi,QWORD PTR [rsp+0x28]
    0x215f851: mov    rsi,rbx
    0x215f854: mov    edx,eax
    0x215f856: call   1e85a00 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const*, unsigned int)@plt>
    0x215f85b: lea    rdi,[rsp+0x70]
    0x215f860: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215f865: mov    rbp,QWORD PTR [rsp+0x20]
    0x215f86a: add    rbp,0x1
    0x215f86e: mov    rdi,QWORD PTR [r13+0x8]
    0x215f872: add    rdi,0x18
    0x215f876: call   1eb86b0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f87b: mov    eax,eax
    0x215f87d: cmp    rbp,rax
    0x215f880: jb     215f45b
    0x215f886: jmp    215f897
    0x215f888: mov    al,BYTE PTR [r13+0x10]
    0x215f88c: jmp    215fa09
    0x215f891: mov    al,0x1
    0x215f893: mov    DWORD PTR [rsp+0xc],eax
    0x215f897: mov    rdi,QWORD PTR [rsp+0x28]
    0x215f89c: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f8a1: test   r14,r14
    0x215f8a4: mov    r12,QWORD PTR [rsp+0x40]
    0x215f8a9: je     215f8fc
    0x215f8ab: test   eax,eax
    0x215f8ad: jne    215f8fc
    0x215f8af: mov    rax,QWORD PTR [r14]
    0x215f8b2: mov    r15,QWORD PTR [rax+0x10]
    0x215f8b6: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x215f8bb: mov    rdi,rax
    0x215f8be: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x215f8c3: mov    r14d,eax
    0x215f8c6: mov    rdi,QWORD PTR [r13+0x0]
    0x215f8ca: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x215f8cf: mov    ebp,eax
    0x215f8d1: mov    rdi,QWORD PTR [rsp+0x58]
    0x215f8d6: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x215f8db: mov    rbx,rax
    0x215f8de: lea    rsi,[rip+0xccce53]        # 2e2c738 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2d8>
    0x215f8e5: xor    eax,eax
    0x215f8e7: mov    rdi,QWORD PTR [rsp+0x18]
    0x215f8ec: mov    edx,r14d
    0x215f8ef: mov    r14,QWORD PTR [rsp+0x18]
    0x215f8f4: mov    ecx,ebp
    0x215f8f6: mov    r8,rbx
    0x215f8f9: call   r15
    0x215f8fc: mov    rbx,QWORD PTR [rsp+0x28]
    0x215f901: mov    rdi,rbx
    0x215f904: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215f909: mov    rbp,rax
    0x215f90c: mov    rdi,rbx
    0x215f90f: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215f914: mov    QWORD PTR [rsp+0x20],rax
    0x215f919: cmp    rbp,rax
    0x215f91c: je     215fa03
    0x215f922: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x215f930: mov    rdi,r12
    0x215f933: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215f938: mov    rbx,rax
    0x215f93b: jmp    215f944
    0x215f93d: nop    DWORD PTR [rax]
    0x215f940: add    rbx,0x8
    0x215f944: mov    rdi,r12
    0x215f947: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215f94c: cmp    rbx,rax
    0x215f94f: je     215f965
    0x215f951: mov    rax,QWORD PTR [rbx]
    0x215f954: cmp    rax,QWORD PTR [rbp+0x0]
    0x215f958: jne    215f940
    0x215f95a: mov    rdi,r12
    0x215f95d: mov    rsi,rbx
    0x215f960: call   1e394e0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::Unit::Instance**)@plt>
    0x215f965: test   r14,r14
    0x215f968: je     215f9f4
    0x215f96e: mov    rax,QWORD PTR [r14]
    0x215f971: mov    rax,QWORD PTR [rax+0x10]
    0x215f975: mov    QWORD PTR [rsp],rax
    0x215f979: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x215f97e: mov    rdi,rax
    0x215f981: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x215f986: mov    r15d,eax
    0x215f989: mov    rdi,QWORD PTR [r13+0x0]
    0x215f98d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x215f992: mov    r13d,eax
    0x215f995: mov    rdi,QWORD PTR [rsp+0x58]
    0x215f99a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x215f99f: mov    r14,rax
    0x215f9a2: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x215f9a7: mov    r12,rax
    0x215f9aa: mov    rdi,QWORD PTR [rbp+0x0]
    0x215f9ae: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x215f9b3: mov    rdi,r12
    0x215f9b6: mov    r12,QWORD PTR [rsp+0x40]
    0x215f9bb: mov    esi,eax
    0x215f9bd: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x215f9c2: mov    rdi,rax
    0x215f9c5: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x215f9ca: mov    rbx,rax
    0x215f9cd: xor    eax,eax
    0x215f9cf: mov    rdi,QWORD PTR [rsp+0x18]
    0x215f9d4: lea    rsi,[rip+0xcccd8c]        # 2e2c767 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x307>
    0x215f9db: mov    edx,r15d
    0x215f9de: mov    ecx,r13d
    0x215f9e1: mov    r13,QWORD PTR [rsp+0x48]
    0x215f9e6: mov    r8,r14
    0x215f9e9: mov    r14,QWORD PTR [rsp+0x18]
    0x215f9ee: mov    r9,rbx
    0x215f9f1: call   QWORD PTR [rsp]
    0x215f9f4: add    rbp,0x8
    0x215f9f8: cmp    rbp,QWORD PTR [rsp+0x20]
    0x215f9fd: jne    215f930
    0x215fa03: mov    eax,DWORD PTR [rsp+0xc]
    0x215fa07: and    al,0x1
    0x215fa09: add    rsp,0xa8
    0x215fa10: pop    rbx
    0x215fa11: pop    r12
    0x215fa13: pop    r13
    0x215fa15: pop    r14
    0x215fa17: pop    r15
    0x215fa19: pop    rbp
    0x215fa1a: ret
    0x215fa1b: jmp    215fa23
    0x215fa1d: jmp    215fa23
    0x215fa1f: jmp    215fa23
    0x215fa21: jmp    215fa23
    0x215fa23: mov    rbx,rax
    0x215fa26: lea    rdi,[rsp+0x70]
    0x215fa2b: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215fa30: mov    rdi,rbx
    0x215fa33: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x215f340";
}
// XP2 pending 0x215fa40
bool GameCore::AI::Operation::OperationTeam::RecruitToStrength(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & recruitFrom, Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & desiredUnits, int enemyStrength, GameCore::FixedPoint advantageNeeded, const String::Basic & opName) {
    /* XP2 assembly
    0x215fa40: push   rbp
    0x215fa41: push   r15
    0x215fa43: push   r14
    0x215fa45: push   r13
    0x215fa47: push   r12
    0x215fa49: push   rbx
    0x215fa4a: sub    rsp,0xa8
    0x215fa51: mov    QWORD PTR [rsp+0x60],r9
    0x215fa56: mov    r14,r8
    0x215fa59: mov    r15d,ecx
    0x215fa5c: mov    QWORD PTR [rsp+0x40],rdx
    0x215fa61: mov    r12,rsi
    0x215fa64: mov    QWORD PTR [rsp+0x10],rdi
    0x215fa69: lea    rbx,[rsp+0x88]
    0x215fa71: mov    rdi,rbx
    0x215fa74: mov    esi,r15d
    0x215fa77: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x215fa7c: lea    rbp,[rsp+0xa0]
    0x215fa84: mov    rdi,rbp
    0x215fa87: mov    rsi,r14
    0x215fa8a: mov    rdx,rbx
    0x215fa8d: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x215fa92: lea    rbx,[rsp+0x38]
    0x215fa97: xorps  xmm0,xmm0
    0x215fa9a: mov    rdi,rbx
    0x215fa9d: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x215faa2: mov    rdi,rbp
    0x215faa5: mov    rsi,rbx
    0x215faa8: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x215faad: test   al,al
    0x215faaf: jne    215fe5b
    0x215fab5: mov    QWORD PTR [rsp+0x58],r12
    0x215faba: mov    rdi,r12
    0x215fabd: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215fac2: test   eax,eax
    0x215fac4: je     215fe5b
    0x215faca: mov    DWORD PTR [rsp+0x18],r15d
    0x215facf: mov    QWORD PTR [rsp+0x48],r14
    0x215fad4: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x215fad9: mov    rcx,QWORD PTR [rax]
    0x215fadc: mov    esi,0x52137a3f
    0x215fae1: mov    rdi,rax
    0x215fae4: call   QWORD PTR [rcx+0x48]
    0x215fae7: mov    QWORD PTR [rsp+0x30],rax
    0x215faec: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x215faf1: mov    QWORD PTR [rsp+0x78],rax
    0x215faf6: mov    rax,QWORD PTR [rsp+0x10]
    0x215fafb: lea    rbp,[rax+0x18]
    0x215faff: mov    rdi,rbp
    0x215fb02: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215fb07: mov    QWORD PTR [rsp+0x20],rax
    0x215fb0c: mov    rdi,QWORD PTR [rsp+0x40]
    0x215fb11: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215fb16: mov    r15d,eax
    0x215fb19: mov    rdi,rbp
    0x215fb1c: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215fb21: mov    rbx,rax
    0x215fb24: mov    rdi,rbp
    0x215fb27: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215fb2c: mov    r14,rax
    0x215fb2f: xor    r12d,r12d
    0x215fb32: cmp    rbx,r14
    0x215fb35: je     215fb9c
    0x215fb37: nop    WORD PTR [rax+rax*1+0x0]
    0x215fb40: mov    r13d,r12d
    0x215fb43: mov    ebp,DWORD PTR [rbx]
    0x215fb45: mov    rax,QWORD PTR [rsp+0x10]
    0x215fb4a: mov    rdi,QWORD PTR [rax]
    0x215fb4d: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x215fb52: mov    rdi,rax
    0x215fb55: mov    esi,ebp
    0x215fb57: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x215fb5c: mov    r12,rax
    0x215fb5f: test   r12,r12
    0x215fb62: je     215fb90
    0x215fb64: xor    esi,esi
    0x215fb66: mov    rdi,r12
    0x215fb69: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x215fb6e: mov    ebp,eax
    0x215fb70: mov    rdi,r12
    0x215fb73: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x215fb78: cmp    ebp,eax
    0x215fb7a: cmovl  ebp,eax
    0x215fb7d: mov    r12d,r13d
    0x215fb80: add    r12d,ebp
    0x215fb83: jmp    215fb93
    0x215fb85: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x215fb90: mov    r12d,r13d
    0x215fb93: add    rbx,0x4
    0x215fb97: cmp    r14,rbx
    0x215fb9a: jne    215fb40
    0x215fb9c: mov    rbp,QWORD PTR [rsp+0x40]
    0x215fba1: mov    rdi,rbp
    0x215fba4: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215fba9: mov    rbx,rax
    0x215fbac: mov    rdi,rbp
    0x215fbaf: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215fbb4: mov    r14,rax
    0x215fbb7: cmp    rbx,r14
    0x215fbba: je     215fbe5
    0x215fbbc: nop    DWORD PTR [rax+0x0]
    0x215fbc0: mov    rdi,QWORD PTR [rbx]
    0x215fbc3: xor    esi,esi
    0x215fbc5: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x215fbca: mov    ebp,eax
    0x215fbcc: mov    rdi,QWORD PTR [rbx]
    0x215fbcf: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x215fbd4: cmp    ebp,eax
    0x215fbd6: cmovl  ebp,eax
    0x215fbd9: add    r12d,ebp
    0x215fbdc: add    rbx,0x8
    0x215fbe0: cmp    r14,rbx
    0x215fbe3: jne    215fbc0
    0x215fbe5: lea    rbx,[rsp+0x88]
    0x215fbed: mov    rdi,rbx
    0x215fbf0: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215fbf5: mov    rbp,QWORD PTR [rsp+0x58]
    0x215fbfa: mov    rdi,rbp
    0x215fbfd: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215fc02: mov    esi,eax
    0x215fc04: mov    rdi,rbx
    0x215fc07: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x215fc0c: mov    rdi,rbp
    0x215fc0f: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215fc14: mov    rbx,rax
    0x215fc17: mov    rdi,rbp
    0x215fc1a: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215fc1f: mov    QWORD PTR [rsp+0x8],rbx
    0x215fc24: mov    QWORD PTR [rsp+0x80],rax
    0x215fc2c: cmp    rbx,rax
    0x215fc2f: mov    rax,QWORD PTR [rsp+0x10]
    0x215fc34: je     215fe31
    0x215fc3a: lea    rax,[rax+0x30]
    0x215fc3e: mov    QWORD PTR [rsp+0x68],rax
    0x215fc43: mov    rax,QWORD PTR [rsp+0x20]
    0x215fc48: lea    eax,[rax+r15*1]
    0x215fc4c: add    eax,0x1
    0x215fc4f: cvtsi2ss xmm0,rax
    0x215fc54: movss  DWORD PTR [rsp+0x54],xmm0
    0x215fc5a: lea    r13,[rsp+0x38]
    0x215fc5f: mov    DWORD PTR [rsp+0x1c],r12d
    0x215fc64: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x215fc70: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x215fc75: mov    rbx,rax
    0x215fc78: mov    rbp,QWORD PTR [rsp+0x8]
    0x215fc7d: mov    rdi,QWORD PTR [rbp+0x0]
    0x215fc81: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x215fc86: mov    rdi,rbx
    0x215fc89: mov    esi,eax
    0x215fc8b: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x215fc90: mov    rdi,rax
    0x215fc93: call   1e7d7a0 <GameCore::Definition::Unit::GetAiInfoCollection() const@plt>
    0x215fc98: mov    QWORD PTR [rsp+0x20],rax
    0x215fc9d: mov    rdi,QWORD PTR [rbp+0x0]
    0x215fca1: test   rdi,rdi
    0x215fca4: mov    rbx,QWORD PTR [rsp+0x10]
    0x215fca9: je     215fe10
    0x215fcaf: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x215fcb4: test   al,al
    0x215fcb6: jne    215fe10
    0x215fcbc: mov    rdi,QWORD PTR [rbx+0x8]
    0x215fcc0: add    rdi,0x18
    0x215fcc4: call   1eb86b0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215fcc9: test   eax,eax
    0x215fccb: je     215fe10
    0x215fcd1: xor    r15d,r15d
    0x215fcd4: xor    eax,eax
    0x215fcd6: mov    QWORD PTR [rsp+0x70],rax
    0x215fcdb: nop    DWORD PTR [rax+rax*1+0x0]
    0x215fce0: mov    rdi,QWORD PTR [rbx+0x8]
    0x215fce4: add    rdi,0x18
    0x215fce8: mov    rsi,r15
    0x215fceb: call   1eb8af0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x215fcf0: mov    r12,rax
    0x215fcf3: mov    rbx,QWORD PTR [rsp+0x20]
    0x215fcf8: mov    rdi,rbx
    0x215fcfb: call   1f0e7b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::begin() const@plt>
    0x215fd00: mov    rbp,rax
    0x215fd03: mov    rdi,rbx
    0x215fd06: call   1e15290 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::end() const@plt>
    0x215fd0b: mov    r14,rax
    0x215fd0e: mov    QWORD PTR [rsp+0x38],r12
    0x215fd13: cmp    rbp,r14
    0x215fd16: je     215fdb0
    0x215fd1c: xor    ebx,ebx
    0x215fd1e: xchg   ax,ax
    0x215fd20: mov    rdi,r13
    0x215fd23: mov    rsi,rbp
    0x215fd26: call   21645b0 <GameCore::AI::Operation::OperationTeam::RecruitToStrength(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, int, FixedPointT<8u>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)::$_13::operator()(GameCore::Definition::UnitAiInfo const* const&) const>
    0x215fd2b: movzx  eax,al
    0x215fd2e: add    rbx,rax
    0x215fd31: add    rbp,0x8
    0x215fd35: cmp    r14,rbp
    0x215fd38: jne    215fd20
    0x215fd3a: test   rbx,rbx
    0x215fd3d: mov    rbx,QWORD PTR [rsp+0x10]
    0x215fd42: je     215fdb5
    0x215fd44: cmp    DWORD PTR [r12+0xc],0x0
    0x215fd4a: js     215fd66
    0x215fd4c: mov    rdi,QWORD PTR [rsp+0x68]
    0x215fd51: mov    rsi,r15
    0x215fd54: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x215fd59: mov    eax,DWORD PTR [rax]
    0x215fd5b: cmp    eax,DWORD PTR [r12+0xc]
    0x215fd60: jge    215fe10
    0x215fd66: movss  xmm0,DWORD PTR [r12+0x14]
    0x215fd6d: mov    al,0x1
    0x215fd6f: mov    QWORD PTR [rsp+0x70],rax
    0x215fd74: ucomiss xmm0,DWORD PTR [rip+0xc9de05]        # 2dfdb80 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x50>
    0x215fd7b: jb     215fdd0
    0x215fd7d: mov    rdi,QWORD PTR [rsp+0x68]
    0x215fd82: mov    rsi,r15
    0x215fd85: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x215fd8a: mov    eax,DWORD PTR [rax]
    0x215fd8c: add    eax,0x1
    0x215fd8f: xorps  xmm0,xmm0
    0x215fd92: cvtsi2ss xmm0,eax
    0x215fd96: movss  xmm1,DWORD PTR [r12+0x14]
    0x215fd9d: mulss  xmm1,DWORD PTR [rsp+0x54]
    0x215fda3: ucomiss xmm0,xmm1
    0x215fda6: jbe    215fdd0
    0x215fda8: jmp    215fe10
    0x215fdaa: nop    WORD PTR [rax+rax*1+0x0]
    0x215fdb0: mov    rbx,QWORD PTR [rsp+0x10]
    0x215fdb5: movss  xmm0,DWORD PTR [r12+0x10]
    0x215fdbc: ucomiss xmm0,DWORD PTR [rip+0xc9ddbd]        # 2dfdb80 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x50>
    0x215fdc3: jbe    215fdd0
    0x215fdc5: ucomiss xmm0,DWORD PTR [rip+0xc9aea0]        # 2dfac6c <_fini+0xc98>
    0x215fdcc: jne    215fdd0
    0x215fdce: jnp    215fe10
    0x215fdd0: add    r15,0x1
    0x215fdd4: mov    rdi,QWORD PTR [rbx+0x8]
    0x215fdd8: add    rdi,0x18
    0x215fddc: call   1eb86b0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215fde1: mov    eax,eax
    0x215fde3: cmp    r15,rax
    0x215fde6: jb     215fce0
    0x215fdec: test   BYTE PTR [rsp+0x70],0x1
    0x215fdf1: je     215fe10
    0x215fdf3: lea    rdi,[rsp+0x88]
    0x215fdfb: mov    rsi,QWORD PTR [rsp+0x8]
    0x215fe00: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x215fe05: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x215fe10: mov    rax,QWORD PTR [rsp+0x8]
    0x215fe15: add    rax,0x8
    0x215fe19: mov    QWORD PTR [rsp+0x8],rax
    0x215fe1e: cmp    rax,QWORD PTR [rsp+0x80]
    0x215fe26: mov    r12d,DWORD PTR [rsp+0x1c]
    0x215fe2b: jne    215fc70
    0x215fe31: call   1eb1b40 <GameCore::Game::HeroesManager::Get()@plt>
    0x215fe36: mov    rax,QWORD PTR [rsp+0x10]
    0x215fe3b: lea    rax,[rax+0xe8]
    0x215fe42: mov    QWORD PTR [rsp+0x20],rax
    0x215fe47: lea    rbx,[rsp+0x28]
    0x215fe4c: lea    rbp,[rsp+0x38]
    0x215fe51: lea    r13,[rsp+0x88]
    0x215fe59: jmp    215fe8e
    0x215fe5b: mov    bl,0x1
    0x215fe5d: mov    eax,ebx
    0x215fe5f: add    rsp,0xa8
    0x215fe66: pop    rbx
    0x215fe67: pop    r12
    0x215fe69: pop    r13
    0x215fe6b: pop    r14
    0x215fe6d: pop    r15
    0x215fe6f: pop    rbp
    0x215fe70: ret
    0x215fe71: cmp    ebp,ebx
    0x215fe73: cmovl  ebp,ebx
    0x215fe76: add    r12d,ebp
    0x215fe79: mov    rdi,r13
    0x215fe7c: mov    rsi,r14
    0x215fe7f: call   1e394e0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::Unit::Instance**)@plt>
    0x215fe84: lea    rbx,[rsp+0x28]
    0x215fe89: lea    rbp,[rsp+0x38]
    0x215fe8e: mov    rdi,rbx
    0x215fe91: mov    esi,DWORD PTR [rsp+0x18]
    0x215fe95: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x215fe9a: mov    rsi,QWORD PTR [rsp+0x48]
    0x215fe9f: mov    rdi,rbp
    0x215fea2: mov    rdx,rbx
    0x215fea5: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x215feaa: mov    rdi,rbp
    0x215fead: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x215feb2: cmp    r12d,eax
    0x215feb5: mov    DWORD PTR [rsp+0x1c],r12d
    0x215feba: jge    215ffb6
    0x215fec0: mov    rdi,r13
    0x215fec3: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215fec8: test   eax,eax
    0x215feca: je     215ffb6
    0x215fed0: mov    rdi,r13
    0x215fed3: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215fed8: mov    QWORD PTR [rsp+0x8],rax
    0x215fedd: mov    rdi,r13
    0x215fee0: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215fee5: mov    r15,rax
    0x215fee8: mov    rdi,r13
    0x215feeb: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215fef0: cmp    r15,rax
    0x215fef3: je     215ff84
    0x215fef9: mov    ebx,0xffffffff
    0x215fefe: xor    r12d,r12d
    0x215ff01: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x215ff10: mov    rdi,QWORD PTR [r15]
    0x215ff13: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x215ff18: mov    edi,eax
    0x215ff1a: call   1e253f0 <GameCore::Game::HeroesManager::GetUnitHeroClassType(GameCore::UnitTypes)@plt>
    0x215ff1f: mov    ebp,eax
    0x215ff21: mov    r14,r13
    0x215ff24: cmp    ebp,0xffffffff
    0x215ff27: setne  r13b
    0x215ff2b: mov    rdi,QWORD PTR [r15]
    0x215ff2e: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x215ff33: mov    rdi,QWORD PTR [rsp+0x78]
    0x215ff38: mov    rsi,rax
    0x215ff3b: mov    rdx,QWORD PTR [rsp+0x20]
    0x215ff40: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x215ff45: cmp    ebp,0xffffffff
    0x215ff48: je     215ff60
    0x215ff4a: mov    ebx,eax
    0x215ff4c: mov    r12d,r13d
    0x215ff4f: mov    QWORD PTR [rsp+0x8],r15
    0x215ff54: jmp    215ff70
    0x215ff56: cs nop WORD PTR [rax+rax*1+0x0]
    0x215ff60: test   r12b,0x1
    0x215ff64: jne    215ff70
    0x215ff66: test   ebx,ebx
    0x215ff68: js     215ff4a
    0x215ff6a: cmp    eax,ebx
    0x215ff6c: jl     215ff4a
    0x215ff6e: xchg   ax,ax
    0x215ff70: add    r15,0x8
    0x215ff74: mov    r13,r14
    0x215ff77: mov    rdi,r13
    0x215ff7a: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215ff7f: cmp    r15,rax
    0x215ff82: jne    215ff10
    0x215ff84: mov    r14,QWORD PTR [rsp+0x8]
    0x215ff89: mov    rdi,QWORD PTR [r14]
    0x215ff8c: xor    esi,esi
    0x215ff8e: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x215ff93: mov    ebp,eax
    0x215ff95: mov    r12d,DWORD PTR [rsp+0x1c]
    0x215ff9a: mov    rdi,QWORD PTR [r14]
    0x215ff9d: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x215ffa2: mov    ebx,eax
    0x215ffa4: mov    rdi,QWORD PTR [rsp+0x40]
    0x215ffa9: mov    rsi,r14
    0x215ffac: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x215ffb1: jmp    215fe71
    0x215ffb6: mov    rdi,QWORD PTR [rsp+0x40]
    0x215ffbb: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215ffc0: cmp    QWORD PTR [rsp+0x30],0x0
    0x215ffc6: je     2160030
    0x215ffc8: test   eax,eax
    0x215ffca: jne    2160030
    0x215ffcc: mov    rax,QWORD PTR [rsp+0x30]
    0x215ffd1: mov    rax,QWORD PTR [rax]
    0x215ffd4: mov    r15,QWORD PTR [rax+0x10]
    0x215ffd8: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x215ffdd: mov    rdi,rax
    0x215ffe0: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x215ffe5: mov    r14d,eax
    0x215ffe8: mov    rax,QWORD PTR [rsp+0x10]
    0x215ffed: mov    rdi,QWORD PTR [rax]
    0x215fff0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x215fff5: mov    ebp,eax
    0x215fff7: mov    rdi,QWORD PTR [rsp+0x60]
    0x215fffc: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2160001: mov    rbx,rax
    0x2160004: mov    rdi,QWORD PTR [rsp+0x48]
    0x2160009: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x216000e: cvtss2sd xmm0,xmm0
    0x2160012: lea    rsi,[rip+0xccc776]        # 2e2c78f <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x32f>
    0x2160019: mov    al,0x1
    0x216001b: mov    rdi,QWORD PTR [rsp+0x30]
    0x2160020: mov    edx,r14d
    0x2160023: mov    ecx,ebp
    0x2160025: mov    r8,rbx
    0x2160028: mov    r9d,DWORD PTR [rsp+0x18]
    0x216002d: call   r15
    0x2160030: mov    rbx,QWORD PTR [rsp+0x40]
    0x2160035: mov    rdi,rbx
    0x2160038: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x216003d: mov    r14,rax
    0x2160040: mov    rdi,rbx
    0x2160043: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2160048: mov    QWORD PTR [rsp+0x20],rax
    0x216004d: cmp    r14,rax
    0x2160050: je     216014c
    0x2160056: mov    rbx,QWORD PTR [rsp+0x58]
    0x216005b: mov    rdi,rbx
    0x216005e: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2160063: mov    rbp,rax
    0x2160066: jmp    2160074
    0x2160068: nop    DWORD PTR [rax+rax*1+0x0]
    0x2160070: add    rbp,0x8
    0x2160074: mov    rdi,rbx
    0x2160077: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x216007c: cmp    rbp,rax
    0x216007f: je     2160095
    0x2160081: mov    rax,QWORD PTR [rbp+0x0]
    0x2160085: cmp    rax,QWORD PTR [r14]
    0x2160088: jne    2160070
    0x216008a: mov    rdi,rbx
    0x216008d: mov    rsi,rbp
    0x2160090: call   1e394e0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::Unit::Instance**)@plt>
    0x2160095: cmp    QWORD PTR [rsp+0x30],0x0
    0x216009b: je     2160138
    0x21600a1: mov    rax,QWORD PTR [rsp+0x30]
    0x21600a6: mov    rax,QWORD PTR [rax]
    0x21600a9: mov    rbx,QWORD PTR [rax+0x10]
    0x21600ad: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21600b2: mov    rdi,rax
    0x21600b5: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x21600ba: mov    r12d,eax
    0x21600bd: mov    rax,QWORD PTR [rsp+0x10]
    0x21600c2: mov    rdi,QWORD PTR [rax]
    0x21600c5: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21600ca: mov    r13d,eax
    0x21600cd: mov    rdi,QWORD PTR [rsp+0x60]
    0x21600d2: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21600d7: mov    r15,rax
    0x21600da: mov    rdi,QWORD PTR [rsp+0x48]
    0x21600df: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x21600e4: movss  DWORD PTR [rsp+0x8],xmm0
    0x21600ea: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x21600ef: mov    rbp,rax
    0x21600f2: mov    rdi,QWORD PTR [r14]
    0x21600f5: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x21600fa: mov    rdi,rbp
    0x21600fd: mov    esi,eax
    0x21600ff: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2160104: mov    rdi,rax
    0x2160107: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x216010c: movss  xmm0,DWORD PTR [rsp+0x8]
    0x2160112: cvtss2sd xmm0,xmm0
    0x2160116: mov    QWORD PTR [rsp],rax
    0x216011a: mov    al,0x1
    0x216011c: mov    rdi,QWORD PTR [rsp+0x30]
    0x2160121: lea    rsi,[rip+0xccc6ac]        # 2e2c7d4 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x374>
    0x2160128: mov    edx,r12d
    0x216012b: mov    ecx,r13d
    0x216012e: mov    r8,r15
    0x2160131: mov    r9d,DWORD PTR [rsp+0x18]
    0x2160136: call   rbx
    0x2160138: add    r14,0x8
    0x216013c: cmp    r14,QWORD PTR [rsp+0x20]
    0x2160141: mov    r12d,DWORD PTR [rsp+0x1c]
    0x2160146: jne    2160056
    0x216014c: lea    rdi,[rsp+0x28]
    0x2160151: mov    esi,DWORD PTR [rsp+0x18]
    0x2160155: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x216015a: mov    rsi,QWORD PTR [rsp+0x48]
    0x216015f: lea    rdi,[rsp+0x38]
    0x2160164: lea    rdx,[rsp+0x28]
    0x2160169: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x216016e: lea    rdi,[rsp+0x38]
    0x2160173: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2160178: cmp    r12d,eax
    0x216017b: setge  bl
    0x216017e: lea    rdi,[rsp+0x88]
    0x2160186: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x216018b: jmp    215fe5d
    0x2160190: jmp    21601a6
    0x2160192: jmp    21601a6
    0x2160194: jmp    21601a6
    0x2160196: jmp    21601a6
    0x2160198: jmp    21601a6
    0x216019a: jmp    21601a6
    0x216019c: jmp    21601a6
    0x216019e: jmp    21601a6
    0x21601a0: jmp    21601a6
    0x21601a2: jmp    21601a6
    0x21601a4: jmp    21601a6
    0x21601a6: mov    rbx,rax
    0x21601a9: lea    rdi,[rsp+0x88]
    0x21601b1: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21601b6: mov    rdi,rbx
    0x21601b9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x215fa40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Operation::OperationTeam::FormationPairs
// XP2 pending 0x2166c80
GameCore::AI::Operation::OperationTeam::FormationPairs::FormationPairs() {
    /* XP2 assembly
    0x2166c80: add    rdi,0x8
    0x2166c84: jmp    1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    */
    throw "TODO: reconstruct 0x2166c80";
}
// XP2 pending 0x2168240
GameCore::AI::Operation::OperationTeam::FormationPairs::FormationPairs(const GameCore::AI::Operation::OperationTeam::FormationPairs &) {
    /* XP2 assembly
    0x2168240: mov    rax,QWORD PTR [rsi]
    0x2168243: mov    QWORD PTR [rdi],rax
    0x2168246: add    rdi,0x8
    0x216824a: add    rsi,0x8
    0x216824e: jmp    1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    */
    throw "TODO: reconstruct 0x2168240";
}
// XP2 pending 0x21682e0
GameCore::AI::Operation::OperationTeam::FormationPairs::FormationPairs(GameCore::AI::Operation::OperationTeam::FormationPairs &&) {
    /* XP2 assembly
    0x21682e0: mov    rax,QWORD PTR [rsi]
    0x21682e3: mov    QWORD PTR [rdi],rax
    0x21682e6: add    rdi,0x8
    0x21682ea: add    rsi,0x8
    0x21682ee: jmp    1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    */
    throw "TODO: reconstruct 0x21682e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Operation::OperationsListReader
// XP2 pending 0x21693b0
const char * GameCore::AI::Operation::OperationsListReader::GetBaseListQuery() {
    /* XP2 assembly
    0x21693b0: lea    rax,[rip+0xcc36bd]        # 2e2ca74 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x614>
    0x21693b7: ret
    */
    throw "TODO: reconstruct 0x21693b0";
}
// XP2 pending 0x2169380
const char * GameCore::AI::Operation::OperationsListReader::GetListSizeQuery() {
    /* XP2 assembly
    0x2169380: lea    rax,[rip+0xcc36a2]        # 2e2ca29 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x5c9>
    0x2169387: ret
    */
    throw "TODO: reconstruct 0x2169380";
}
// XP2 pending 0x21693c0
const char * GameCore::AI::Operation::OperationsListReader::GetValueQuery() {
    /* XP2 assembly
    0x21693c0: lea    rax,[rip+0xcc36e6]        # 2e2caad <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x64d>
    0x21693c7: ret
    */
    throw "TODO: reconstruct 0x21693c0";
}
// XP2 pending 0x21693d0
void GameCore::AI::Operation::OperationsListReader::Apply(Database::IDatabaseQuery1 * query, GameCore::AI::Operation::OperationDefList & curList) {
    /* XP2 assembly
    0x21693d0: push   rbp
    0x21693d1: push   r15
    0x21693d3: push   r14
    0x21693d5: push   r13
    0x21693d7: push   r12
    0x21693d9: push   rbx
    0x21693da: sub    rsp,0x88
    0x21693e1: mov    r14,rsi
    0x21693e4: mov    rbx,rdi
    0x21693e7: mov    rax,QWORD PTR [rbx]
    0x21693ea: xor    esi,esi
    0x21693ec: call   QWORD PTR [rax+0xe8]
    0x21693f2: mov    rdi,rax
    0x21693f5: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21693fa: mov    DWORD PTR [rsp],eax
    0x21693fd: mov    rax,QWORD PTR [rbx]
    0x2169400: mov    esi,0x1
    0x2169405: mov    rdi,rbx
    0x2169408: call   QWORD PTR [rax+0xf0]
    0x216940e: test   al,al
    0x2169410: je     2169479
    0x2169412: mov    rdi,r14
    0x2169415: call   1f23ad0 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x216941a: mov    rbx,rax
    0x216941d: mov    rdi,r14
    0x2169420: call   1ee66f0 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2169425: mov    rbp,rax
    0x2169428: mov    rax,rsp
    0x216942b: mov    QWORD PTR [rsp+0x8],rax
    0x2169430: cmp    rbx,rbp
    0x2169433: je     2169458
    0x2169435: lea    r15,[rsp+0x8]
    0x216943a: nop    WORD PTR [rax+rax*1+0x0]
    0x2169440: mov    rdi,r15
    0x2169443: mov    rsi,rbx
    0x2169446: call   1e19470 <GameCore::AI::Operation::OperationsListReader::Apply(Database::IDatabaseQuery1*, Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >&)::{lambda(GameCore::AI::Operation::OperationDef const&)#1}::operator()(GameCore::AI::Operation::OperationDef const&) const@plt>
    0x216944b: test   al,al
    0x216944d: jne    2169458
    0x216944f: sub    rbx,0xffffffffffffff80
    0x2169453: cmp    rbp,rbx
    0x2169456: jne    2169440
    0x2169458: mov    rdi,r14
    0x216945b: call   1ee66f0 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2169460: cmp    rbx,rax
    0x2169463: je     216975b
    0x2169469: mov    rdi,r14
    0x216946c: mov    rsi,rbx
    0x216946f: call   1f09f60 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::AI::Operation::OperationDef*)@plt>
    0x2169474: jmp    216975b
    0x2169479: call   1f5b490 <GameCore::Definitions::GetTargetTypeDefinitions()@plt>
    0x216947e: mov    rbp,rax
    0x2169481: mov    rax,QWORD PTR [rbx]
    0x2169484: mov    esi,0x2
    0x2169489: mov    rdi,rbx
    0x216948c: call   QWORD PTR [rax+0xe8]
    0x2169492: mov    rdi,rax
    0x2169495: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x216949a: mov    rdi,rbp
    0x216949d: mov    esi,eax
    0x216949f: call   1f67350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>::Find(unsigned int) const@plt>
    0x21694a4: test   rax,rax
    0x21694a7: je     21694b6
    0x21694a9: mov    rdi,rax
    0x21694ac: call   1eb1ca0 <GameCore::Definition::TargetType::GetCollectionIndex() const@plt>
    0x21694b1: mov    r15d,eax
    0x21694b4: jmp    21694bc
    0x21694b6: mov    r15d,0xffffffff
    0x21694bc: mov    rax,QWORD PTR [rbx]
    0x21694bf: xor    esi,esi
    0x21694c1: mov    rdi,rbx
    0x21694c4: call   QWORD PTR [rax+0xe8]
    0x21694ca: mov    rbp,rax
    0x21694cd: mov    r12d,DWORD PTR [rsp]
    0x21694d1: mov    rax,QWORD PTR [rbx]
    0x21694d4: mov    esi,0x3
    0x21694d9: mov    rdi,rbx
    0x21694dc: call   QWORD PTR [rax+0xe8]
    0x21694e2: lea    r13,[rsp+0x8]
    0x21694e7: mov    rdi,r13
    0x21694ea: mov    rsi,rbp
    0x21694ed: mov    edx,r12d
    0x21694f0: mov    ecx,r15d
    0x21694f3: mov    r8,rax
    0x21694f6: call   1f0cd70 <GameCore::AI::Operation::OperationDef::OperationDef(char const*, int, GameCore::AI::AiTargetType, char const*)@plt>
    0x21694fb: mov    rdi,r14
    0x21694fe: mov    rsi,r13
    0x2169501: call   1e79a40 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::Operation::OperationDef&&)@plt>
    0x2169506: lea    rdi,[rsp+0x8]
    0x216950b: call   1f590a0 <GameCore::AI::Operation::OperationDef::~OperationDef()@plt>
    0x2169510: mov    rax,QWORD PTR [rbx]
    0x2169513: mov    esi,0x4
    0x2169518: mov    rdi,rbx
    0x216951b: call   QWORD PTR [rax+0xf8]
    0x2169521: mov    ebp,eax
    0x2169523: mov    rdi,r14
    0x2169526: call   1e02830 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x216952b: mov    DWORD PTR [rax+0x40],ebp
    0x216952e: mov    rax,QWORD PTR [rbx]
    0x2169531: mov    esi,0x5
    0x2169536: mov    rdi,rbx
    0x2169539: call   QWORD PTR [rax+0xf8]
    0x216953f: mov    ebp,eax
    0x2169541: mov    rdi,r14
    0x2169544: call   1e02830 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2169549: mov    DWORD PTR [rax+0x60],ebp
    0x216954c: mov    rax,QWORD PTR [rbx]
    0x216954f: mov    esi,0x6
    0x2169554: mov    rdi,rbx
    0x2169557: call   QWORD PTR [rax+0xf8]
    0x216955d: mov    ebp,eax
    0x216955f: mov    rdi,r14
    0x2169562: call   1e02830 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2169567: mov    DWORD PTR [rax+0x64],ebp
    0x216956a: mov    rax,QWORD PTR [rbx]
    0x216956d: mov    esi,0x7
    0x2169572: mov    rdi,rbx
    0x2169575: call   QWORD PTR [rax+0xf8]
    0x216957b: mov    ebp,eax
    0x216957d: mov    rdi,r14
    0x2169580: call   1e02830 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2169585: mov    DWORD PTR [rax+0x68],ebp
    0x2169588: mov    rax,QWORD PTR [rbx]
    0x216958b: mov    esi,0x8
    0x2169590: mov    rdi,rbx
    0x2169593: call   QWORD PTR [rax+0xf8]
    0x2169599: mov    ebp,eax
    0x216959b: mov    rdi,r14
    0x216959e: call   1e02830 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x21695a3: mov    DWORD PTR [rax+0x6c],ebp
    0x21695a6: mov    rax,QWORD PTR [rbx]
    0x21695a9: mov    esi,0x9
    0x21695ae: mov    rdi,rbx
    0x21695b1: call   QWORD PTR [rax+0xf8]
    0x21695b7: mov    ebp,eax
    0x21695b9: mov    rdi,r14
    0x21695bc: call   1e02830 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x21695c1: mov    DWORD PTR [rax+0x70],ebp
    0x21695c4: mov    rax,QWORD PTR [rbx]
    0x21695c7: mov    esi,0xa
    0x21695cc: mov    rdi,rbx
    0x21695cf: call   QWORD PTR [rax+0x108]
    0x21695d5: cvtsd2ss xmm0,xmm0
    0x21695d9: movss  DWORD PTR [rsp+0x4],xmm0
    0x21695df: mov    rdi,r14
    0x21695e2: call   1e02830 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x21695e7: movss  xmm0,DWORD PTR [rsp+0x4]
    0x21695ed: movss  DWORD PTR [rax+0x74],xmm0
    0x21695f2: mov    rax,QWORD PTR [rbx]
    0x21695f5: mov    esi,0xb
    0x21695fa: mov    rdi,rbx
    0x21695fd: call   QWORD PTR [rax+0xf0]
    0x2169603: mov    ebp,eax
    0x2169605: mov    rdi,r14
    0x2169608: call   1e02830 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x216960d: mov    BYTE PTR [rax+0x78],bpl
    0x2169611: mov    rax,QWORD PTR [rbx]
    0x2169614: mov    esi,0xc
    0x2169619: mov    rdi,rbx
    0x216961c: call   QWORD PTR [rax+0xd0]
    0x2169622: mov    ebp,0xffffffff
    0x2169627: cmp    eax,0x5
    0x216962a: je     216963f
    0x216962c: mov    rax,QWORD PTR [rbx]
    0x216962f: mov    esi,0xc
    0x2169634: mov    rdi,rbx
    0x2169637: call   QWORD PTR [rax+0xf8]
    0x216963d: mov    ebp,eax
    0x216963f: mov    rdi,r14
    0x2169642: call   1e02830 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2169647: mov    DWORD PTR [rax+0x24],ebp
    0x216964a: mov    rax,QWORD PTR [rbx]
    0x216964d: mov    esi,0xd
    0x2169652: mov    rdi,rbx
    0x2169655: call   QWORD PTR [rax+0xf8]
    0x216965b: mov    ebp,eax
    0x216965d: mov    rdi,r14
    0x2169660: call   1e02830 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2169665: mov    DWORD PTR [rax+0x2c],ebp
    0x2169668: mov    rax,QWORD PTR [rbx]
    0x216966b: mov    esi,0xe
    0x2169670: mov    rdi,rbx
    0x2169673: call   QWORD PTR [rax+0xf0]
    0x2169679: mov    ebp,eax
    0x216967b: mov    rdi,r14
    0x216967e: call   1e02830 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2169683: mov    BYTE PTR [rax+0x30],bpl
    0x2169687: mov    rax,QWORD PTR [rbx]
    0x216968a: mov    esi,0xf
    0x216968f: mov    rdi,rbx
    0x2169692: call   QWORD PTR [rax+0xf0]
    0x2169698: mov    ebp,eax
    0x216969a: mov    rdi,r14
    0x216969d: call   1e02830 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x21696a2: mov    BYTE PTR [rax+0x79],bpl
    0x21696a6: mov    rax,QWORD PTR [rbx]
    0x21696a9: mov    esi,0x10
    0x21696ae: mov    rdi,rbx
    0x21696b1: call   QWORD PTR [rax+0xf0]
    0x21696b7: mov    ebp,eax
    0x21696b9: mov    rdi,r14
    0x21696bc: call   1e02830 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x21696c1: mov    BYTE PTR [rax+0x7a],bpl
    0x21696c5: mov    rax,QWORD PTR [rbx]
    0x21696c8: mov    esi,0x11
    0x21696cd: mov    rdi,rbx
    0x21696d0: call   QWORD PTR [rax+0xf8]
    0x21696d6: mov    ebp,eax
    0x21696d8: mov    rdi,r14
    0x21696db: call   1e02830 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x21696e0: mov    DWORD PTR [rax+0x7c],ebp
    0x21696e3: mov    rax,QWORD PTR [rbx]
    0x21696e6: mov    esi,0x12
    0x21696eb: mov    rdi,rbx
    0x21696ee: call   QWORD PTR [rax+0xe8]
    0x21696f4: mov    rbp,rax
    0x21696f7: mov    rdi,r14
    0x21696fa: call   1e02830 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x21696ff: lea    rdi,[rax+0x8]
    0x2169703: mov    rsi,rbp
    0x2169706: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x216970b: mov    rax,QWORD PTR [rbx]
    0x216970e: mov    esi,0x13
    0x2169713: mov    rdi,rbx
    0x2169716: call   QWORD PTR [rax+0xe8]
    0x216971c: mov    rbp,rax
    0x216971f: mov    rdi,r14
    0x2169722: call   1e02830 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2169727: lea    rdi,[rax+0x10]
    0x216972b: mov    rsi,rbp
    0x216972e: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2169733: mov    rax,QWORD PTR [rbx]
    0x2169736: mov    esi,0x14
    0x216973b: mov    rdi,rbx
    0x216973e: call   QWORD PTR [rax+0xe8]
    0x2169744: mov    rbx,rax
    0x2169747: mov    rdi,r14
    0x216974a: call   1e02830 <Types::Vector<GameCore::AI::Operation::OperationDef, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x216974f: lea    rdi,[rax+0x18]
    0x2169753: mov    rsi,rbx
    0x2169756: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x216975b: add    rsp,0x88
    0x2169762: pop    rbx
    0x2169763: pop    r12
    0x2169765: pop    r13
    0x2169767: pop    r14
    0x2169769: pop    r15
    0x216976b: pop    rbp
    0x216976c: ret
    0x216976d: mov    rbx,rax
    0x2169770: lea    rdi,[rsp+0x8]
    0x2169775: call   1f590a0 <GameCore::AI::Operation::OperationDef::~OperationDef()@plt>
    0x216977a: mov    rdi,rbx
    0x216977d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21693d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Operation::TeamDefinition
// XP2 pending 0x21592b0
GameCore::AI::Operation::TeamDefinition::~TeamDefinition() {
    /* XP2 assembly
    0x21592b0: add    rdi,0x18
    0x21592b4: jmp    1e8b260 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x21592b0";
}
// XP2 pending 0x2168ba0
GameCore::AI::Operation::TeamDefinition::TeamDefinition(GameCore::AI::Operation::TeamDefinition &&) {
    /* XP2 assembly
    0x2168ba0: mov    rax,QWORD PTR [rsi+0x10]
    0x2168ba4: mov    QWORD PTR [rdi+0x10],rax
    0x2168ba8: movups xmm0,XMMWORD PTR [rsi]
    0x2168bab: movups XMMWORD PTR [rdi],xmm0
    0x2168bae: add    rdi,0x18
    0x2168bb2: add    rsi,0x18
    0x2168bb6: jmp    1f5f980 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    */
    throw "TODO: reconstruct 0x2168ba0";
}
// XP2 pending 0x2169260
GameCore::AI::Operation::TeamDefinition::TeamDefinition(const GameCore::AI::Operation::TeamDefinition &) {
    /* XP2 assembly
    0x2169260: mov    rax,QWORD PTR [rsi+0x10]
    0x2169264: mov    QWORD PTR [rdi+0x10],rax
    0x2169268: movups xmm0,XMMWORD PTR [rsi]
    0x216926b: movups XMMWORD PTR [rdi],xmm0
    0x216926e: add    rdi,0x18
    0x2169272: add    rsi,0x18
    0x2169276: jmp    1e02840 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    */
    throw "TODO: reconstruct 0x2169260";
}
// XP2 pending 0x215ce90
GameCore::AI::Operation::TeamDefinition::TeamDefinition() {
    /* XP2 assembly
    0x215ce90: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x215ce97: mov    BYTE PTR [rdi+0x10],0x0
    0x215ce9b: mov    QWORD PTR [rdi+0x8],0x0
    0x215cea3: mov    DWORD PTR [rdi+0x14],0xffffffff
    0x215ceaa: add    rdi,0x18
    0x215ceae: jmp    1f75900 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    throw "TODO: reconstruct 0x215ce90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Operation::TeamRequirement
// XP2 pending 0x2169d00
GameCore::AI::Operation::TeamRequirement::TeamRequirement() {
    /* XP2 assembly
    0x2169d00: pcmpeqd xmm0,xmm0
    0x2169d04: movdqu XMMWORD PTR [rdi],xmm0
    0x2169d08: movabs rax,0x3f80000000000000
    0x2169d12: mov    QWORD PTR [rdi+0x10],rax
    0x2169d16: mov    BYTE PTR [rdi+0x18],0x0
    0x2169d1a: ret
    */
    throw "TODO: reconstruct 0x2169d00";
}
#endif // XP2 scaffold
