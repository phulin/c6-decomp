#include "xp2/GameCore/Player/Congress.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2a65ae0
GameCore::Player::Congress * Congress::Create() {
    /* XP2 assembly
    0x2a65ae0: push   rbp
    0x2a65ae1: push   r14
    0x2a65ae3: push   rbx
    0x2a65ae4: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2a65ae9: mov    ebp,eax
    0x2a65aeb: lea    rdx,[rip+0x4f172a]        # 2f5721c <typeinfo name for GameCore::Player::Congress+0x1c>
    0x2a65af2: mov    edi,0x2d8
    0x2a65af7: mov    ecx,0x7a
    0x2a65afc: mov    r8d,0x33
    0x2a65b02: xor    r9d,r9d
    0x2a65b05: mov    esi,ebp
    0x2a65b07: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2a65b0c: mov    rbx,rax
    0x2a65b0f: mov    rdi,rbx
    0x2a65b12: call   1e89710 <GameCore::Player::Congress::Congress()@plt>
    0x2a65b17: mov    rax,rbx
    0x2a65b1a: pop    rbx
    0x2a65b1b: pop    r14
    0x2a65b1d: pop    rbp
    0x2a65b1e: ret
    0x2a65b1f: mov    r14,rax
    0x2a65b22: lea    rdx,[rip+0x4f16f3]        # 2f5721c <typeinfo name for GameCore::Player::Congress+0x1c>
    0x2a65b29: mov    ecx,0x7a
    0x2a65b2e: mov    r8d,0x33
    0x2a65b34: xor    r9d,r9d
    0x2a65b37: mov    rdi,rbx
    0x2a65b3a: mov    esi,ebp
    0x2a65b3c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2a65b41: mov    rdi,r14
    0x2a65b44: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a65ae0);
}

// XP2 pending 0x2a65b50
Congress::Congress() {
    /* XP2 assembly
    0x2a65b50: push   rbp
    0x2a65b51: push   r15
    0x2a65b53: push   r14
    0x2a65b55: push   r13
    0x2a65b57: push   r12
    0x2a65b59: push   rbx
    0x2a65b5a: sub    rsp,0xa8
    0x2a65b61: mov    rbx,rdi
    0x2a65b64: call   1ea9d10 <GameCore::Player::Component::IInstance::IInstance()@plt>
    0x2a65b69: mov    rax,QWORD PTR [rip+0x10b6bc8]        # 3b1c738 <vtable for GameCore::Player::Congress+0x46368>
    0x2a65b70: add    rax,0x10
    0x2a65b74: mov    QWORD PTR [rbx],rax
    0x2a65b77: lea    rdi,[rbx+0x18]
    0x2a65b7b: mov    QWORD PTR [rsp+0xa0],rdi
    0x2a65b83: call   1efd710 <GameCore::ParentPtr<GameCore::Player::Instance>::ParentPtr()@plt>
    0x2a65b88: lea    rsi,[rip+0x4f16d8]        # 2f57267 <typeinfo name for GameCore::Player::Congress+0x67>
    0x2a65b8f: lea    rdi,[rsp+0x10]
    0x2a65b94: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65b99: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x2a65b9e: lea    r15,[rbx+0x20]
    0x2a65ba2: lea    rdx,[rsp+0x10]
    0x2a65ba7: mov    rdi,r15
    0x2a65baa: mov    rsi,rbx
    0x2a65bad: mov    rcx,rax
    0x2a65bb0: call   1e4ea40 <FAutoArchiveClassContainer<GameCore::Player::Congress>::FAutoArchiveClassContainer(GameCore::Player::Congress&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x2a65bb5: lea    rdi,[rsp+0x10]
    0x2a65bba: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a65bbf: lea    rsi,[rip+0x4f16b2]        # 2f57278 <typeinfo name for GameCore::Player::Congress+0x78>
    0x2a65bc6: lea    rdi,[rsp+0x10]
    0x2a65bcb: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65bd0: lea    r14,[rbx+0xb8]
    0x2a65bd7: mov    DWORD PTR [rsp+0xc],0x0
    0x2a65bdf: lea    rsi,[rsp+0x10]
    0x2a65be4: lea    rcx,[rsp+0xc]
    0x2a65be9: xor    r8d,r8d
    0x2a65bec: mov    rdi,r14
    0x2a65bef: mov    rdx,r15
    0x2a65bf2: call   1e7e850 <FAutoVariable<int, GameCore::Player::Congress>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2a65bf7: lea    rdi,[rsp+0x10]
    0x2a65bfc: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a65c01: lea    rsi,[rip+0x4f167f]        # 2f57287 <typeinfo name for GameCore::Player::Congress+0x87>
    0x2a65c08: lea    rdi,[rsp+0x10]
    0x2a65c0d: mov    QWORD PTR [rsp+0x98],r14
    0x2a65c15: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65c1a: lea    r12,[rbx+0xd0]
    0x2a65c21: mov    DWORD PTR [rsp+0xc],0x0
    0x2a65c29: lea    rsi,[rsp+0x10]
    0x2a65c2e: lea    rcx,[rsp+0xc]
    0x2a65c33: xor    r8d,r8d
    0x2a65c36: mov    rdi,r12
    0x2a65c39: mov    rdx,r15
    0x2a65c3c: call   1e7e850 <FAutoVariable<int, GameCore::Player::Congress>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2a65c41: lea    rdi,[rsp+0x10]
    0x2a65c46: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a65c4b: lea    rsi,[rip+0x4f1646]        # 2f57298 <typeinfo name for GameCore::Player::Congress+0x98>
    0x2a65c52: lea    rdi,[rsp+0x10]
    0x2a65c57: mov    QWORD PTR [rsp+0x90],r12
    0x2a65c5f: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65c64: lea    r13,[rbx+0xe8]
    0x2a65c6b: mov    DWORD PTR [rsp+0xc],0x0
    0x2a65c73: lea    rsi,[rsp+0x10]
    0x2a65c78: lea    rcx,[rsp+0xc]
    0x2a65c7d: xor    r8d,r8d
    0x2a65c80: mov    rdi,r13
    0x2a65c83: mov    rdx,r15
    0x2a65c86: call   1e7e850 <FAutoVariable<int, GameCore::Player::Congress>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2a65c8b: lea    rdi,[rsp+0x10]
    0x2a65c90: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a65c95: lea    rsi,[rip+0x4f161b]        # 2f572b7 <typeinfo name for GameCore::Player::Congress+0xb7>
    0x2a65c9c: lea    rdi,[rsp+0x10]
    0x2a65ca1: mov    QWORD PTR [rsp+0x88],r13
    0x2a65ca9: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65cae: lea    rbp,[rbx+0x100]
    0x2a65cb5: mov    DWORD PTR [rsp+0xc],0x0
    0x2a65cbd: lea    rsi,[rsp+0x10]
    0x2a65cc2: lea    rcx,[rsp+0xc]
    0x2a65cc7: xor    r8d,r8d
    0x2a65cca: mov    rdi,rbp
    0x2a65ccd: mov    rdx,r15
    0x2a65cd0: call   1e7e850 <FAutoVariable<int, GameCore::Player::Congress>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2a65cd5: lea    rdi,[rsp+0x10]
    0x2a65cda: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a65cdf: lea    rsi,[rip+0x4f15e6]        # 2f572cc <typeinfo name for GameCore::Player::Congress+0xcc>
    0x2a65ce6: lea    rdi,[rsp+0x10]
    0x2a65ceb: mov    QWORD PTR [rsp+0x80],rbp
    0x2a65cf3: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65cf8: lea    rdi,[rbx+0x118]
    0x2a65cff: mov    DWORD PTR [rsp+0xc],0x0
    0x2a65d07: lea    rsi,[rsp+0x10]
    0x2a65d0c: lea    rcx,[rsp+0xc]
    0x2a65d11: xor    r8d,r8d
    0x2a65d14: mov    QWORD PTR [rsp+0x78],rdi
    0x2a65d19: mov    rdx,r15
    0x2a65d1c: call   1e7e850 <FAutoVariable<int, GameCore::Player::Congress>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2a65d21: lea    rdi,[rsp+0x10]
    0x2a65d26: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a65d2b: lea    rsi,[rip+0x4f15b5]        # 2f572e7 <typeinfo name for GameCore::Player::Congress+0xe7>
    0x2a65d32: lea    rdi,[rsp+0x10]
    0x2a65d37: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65d3c: lea    rdi,[rbx+0x130]
    0x2a65d43: mov    DWORD PTR [rsp+0xc],0x0
    0x2a65d4b: lea    rsi,[rsp+0x10]
    0x2a65d50: lea    rcx,[rsp+0xc]
    0x2a65d55: xor    r8d,r8d
    0x2a65d58: mov    QWORD PTR [rsp+0x70],rdi
    0x2a65d5d: mov    rdx,r15
    0x2a65d60: call   1e7e850 <FAutoVariable<int, GameCore::Player::Congress>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2a65d65: lea    rdi,[rsp+0x10]
    0x2a65d6a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a65d6f: lea    rsi,[rip+0x4f158c]        # 2f57302 <typeinfo name for GameCore::Player::Congress+0x102>
    0x2a65d76: lea    rdi,[rsp+0x10]
    0x2a65d7b: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65d80: lea    rdi,[rbx+0x148]
    0x2a65d87: lea    rsi,[rsp+0x10]
    0x2a65d8c: mov    QWORD PTR [rsp+0x68],rdi
    0x2a65d91: mov    rdx,r15
    0x2a65d94: call   1e0c290 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Congress>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2a65d99: lea    rdi,[rsp+0x10]
    0x2a65d9e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a65da3: lea    rsi,[rip+0x4f1570]        # 2f5731a <typeinfo name for GameCore::Player::Congress+0x11a>
    0x2a65daa: lea    rdi,[rsp+0x10]
    0x2a65daf: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65db4: lea    rdi,[rbx+0x170]
    0x2a65dbb: lea    rsi,[rsp+0x10]
    0x2a65dc0: mov    QWORD PTR [rsp+0x60],rdi
    0x2a65dc5: mov    rdx,r15
    0x2a65dc8: call   1e0c290 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Congress>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2a65dcd: lea    rdi,[rsp+0x10]
    0x2a65dd2: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a65dd7: lea    rsi,[rip+0x4f155a]        # 2f57338 <typeinfo name for GameCore::Player::Congress+0x138>
    0x2a65dde: lea    rdi,[rsp+0x10]
    0x2a65de3: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65de8: lea    rdi,[rbx+0x198]
    0x2a65def: lea    rsi,[rsp+0x10]
    0x2a65df4: mov    QWORD PTR [rsp+0x58],rdi
    0x2a65df9: mov    rdx,r15
    0x2a65dfc: call   1e0c290 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Congress>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2a65e01: lea    rdi,[rsp+0x10]
    0x2a65e06: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a65e0b: lea    rsi,[rip+0x4f1540]        # 2f57352 <typeinfo name for GameCore::Player::Congress+0x152>
    0x2a65e12: lea    rdi,[rsp+0x10]
    0x2a65e17: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65e1c: lea    rdi,[rbx+0x1c0]
    0x2a65e23: lea    rsi,[rsp+0x10]
    0x2a65e28: mov    QWORD PTR [rsp+0x50],rdi
    0x2a65e2d: mov    rdx,r15
    0x2a65e30: call   1e0c290 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Congress>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2a65e35: lea    rdi,[rsp+0x10]
    0x2a65e3a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a65e3f: lea    rsi,[rip+0x4f1528]        # 2f5736e <typeinfo name for GameCore::Player::Congress+0x16e>
    0x2a65e46: lea    rdi,[rsp+0x10]
    0x2a65e4b: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65e50: lea    rdi,[rbx+0x1e8]
    0x2a65e57: lea    rsi,[rsp+0x10]
    0x2a65e5c: mov    QWORD PTR [rsp+0x48],rdi
    0x2a65e61: mov    rdx,r15
    0x2a65e64: call   1e0c290 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Congress>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2a65e69: lea    rdi,[rsp+0x10]
    0x2a65e6e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a65e73: lea    rsi,[rip+0x4f1511]        # 2f5738b <typeinfo name for GameCore::Player::Congress+0x18b>
    0x2a65e7a: lea    rdi,[rsp+0x10]
    0x2a65e7f: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65e84: lea    rdi,[rbx+0x210]
    0x2a65e8b: mov    DWORD PTR [rsp+0xc],0x0
    0x2a65e93: lea    rsi,[rsp+0x10]
    0x2a65e98: lea    rcx,[rsp+0xc]
    0x2a65e9d: xor    r8d,r8d
    0x2a65ea0: mov    QWORD PTR [rsp+0x40],rdi
    0x2a65ea5: mov    rdx,r15
    0x2a65ea8: call   1e7e850 <FAutoVariable<int, GameCore::Player::Congress>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2a65ead: lea    rdi,[rsp+0x10]
    0x2a65eb2: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a65eb7: lea    rsi,[rip+0x4f14ed]        # 2f573ab <typeinfo name for GameCore::Player::Congress+0x1ab>
    0x2a65ebe: lea    rdi,[rsp+0x10]
    0x2a65ec3: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65ec8: lea    rdi,[rbx+0x228]
    0x2a65ecf: mov    DWORD PTR [rsp+0xc],0x0
    0x2a65ed7: lea    rsi,[rsp+0x10]
    0x2a65edc: lea    rcx,[rsp+0xc]
    0x2a65ee1: xor    r8d,r8d
    0x2a65ee4: mov    QWORD PTR [rsp+0x38],rdi
    0x2a65ee9: mov    rdx,r15
    0x2a65eec: call   1e7e850 <FAutoVariable<int, GameCore::Player::Congress>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2a65ef1: lea    rdi,[rsp+0x10]
    0x2a65ef6: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a65efb: lea    rsi,[rip+0x4f14c9]        # 2f573cb <typeinfo name for GameCore::Player::Congress+0x1cb>
    0x2a65f02: lea    rdi,[rsp+0x10]
    0x2a65f07: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65f0c: lea    rdi,[rbx+0x240]
    0x2a65f13: mov    DWORD PTR [rsp+0xc],0x0
    0x2a65f1b: lea    rsi,[rsp+0x10]
    0x2a65f20: lea    rcx,[rsp+0xc]
    0x2a65f25: xor    r8d,r8d
    0x2a65f28: mov    QWORD PTR [rsp+0x30],rdi
    0x2a65f2d: mov    rdx,r15
    0x2a65f30: call   1e7e850 <FAutoVariable<int, GameCore::Player::Congress>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2a65f35: lea    rdi,[rsp+0x10]
    0x2a65f3a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a65f3f: lea    rsi,[rip+0x4f14a1]        # 2f573e7 <typeinfo name for GameCore::Player::Congress+0x1e7>
    0x2a65f46: lea    rdi,[rsp+0x10]
    0x2a65f4b: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65f50: lea    rbp,[rbx+0x258]
    0x2a65f57: mov    DWORD PTR [rsp+0xc],0x0
    0x2a65f5f: lea    rsi,[rsp+0x10]
    0x2a65f64: lea    rcx,[rsp+0xc]
    0x2a65f69: xor    r8d,r8d
    0x2a65f6c: mov    rdi,rbp
    0x2a65f6f: mov    rdx,r15
    0x2a65f72: call   1e7e850 <FAutoVariable<int, GameCore::Player::Congress>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2a65f77: lea    rdi,[rsp+0x10]
    0x2a65f7c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a65f81: lea    rsi,[rip+0x4f1472]        # 2f573fa <typeinfo name for GameCore::Player::Congress+0x1fa>
    0x2a65f88: lea    rdi,[rsp+0x10]
    0x2a65f8d: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65f92: lea    r14,[rbx+0x270]
    0x2a65f99: lea    rsi,[rsp+0x10]
    0x2a65f9e: mov    rdi,r14
    0x2a65fa1: mov    rdx,r15
    0x2a65fa4: call   1f05f10 <FAutoVariable<eastl::vector<GameCore::Player::ResolutionEffectRefund, eastl::allocator>, GameCore::Player::Congress>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2a65fa9: lea    rdi,[rsp+0x10]
    0x2a65fae: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a65fb3: lea    rsi,[rip+0x4f145b]        # 2f57415 <typeinfo name for GameCore::Player::Congress+0x215>
    0x2a65fba: lea    rdi,[rsp+0x10]
    0x2a65fbf: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65fc4: lea    r12,[rbx+0x2a0]
    0x2a65fcb: lea    rsi,[rsp+0x10]
    0x2a65fd0: mov    rdi,r12
    0x2a65fd3: mov    rdx,r15
    0x2a65fd6: call   1ec4e40 <FAutoVariable<bool, GameCore::Player::Congress>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2a65fdb: lea    rdi,[rsp+0x10]
    0x2a65fe0: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a65fe5: lea    rsi,[rip+0x4f1440]        # 2f5742c <typeinfo name for GameCore::Player::Congress+0x22c>
    0x2a65fec: lea    rdi,[rsp+0x10]
    0x2a65ff1: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65ff6: lea    r13,[rbx+0x2b8]
    0x2a65ffd: lea    rsi,[rsp+0x10]
    0x2a66002: mov    rdi,r13
    0x2a66005: mov    rdx,r15
    0x2a66008: call   1e5bfe0 <FAutoVariable<int, GameCore::Player::Congress>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2a6600d: lea    rdi,[rsp+0x10]
    0x2a66012: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a66017: mov    rax,QWORD PTR [rbx]
    0x2a6601a: mov    rdi,rbx
    0x2a6601d: call   QWORD PTR [rax+0x20]
    0x2a66020: add    rsp,0xa8
    0x2a66027: pop    rbx
    0x2a66028: pop    r12
    0x2a6602a: pop    r13
    0x2a6602c: pop    r14
    0x2a6602e: pop    r15
    0x2a66030: pop    rbp
    0x2a66031: ret
    0x2a66032: mov    QWORD PTR [rsp],rax
    0x2a66036: mov    rdi,r13
    0x2a66039: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a6603e: jmp    2a66054
    0x2a66040: mov    QWORD PTR [rsp],rax
    0x2a66044: lea    rdi,[rsp+0x10]
    0x2a66049: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a6604e: jmp    2a66054
    0x2a66050: mov    QWORD PTR [rsp],rax
    0x2a66054: mov    rdi,r12
    0x2a66057: call   1ea4410 <FAutoVariable<bool, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a6605c: jmp    2a66072
    0x2a6605e: mov    QWORD PTR [rsp],rax
    0x2a66062: lea    rdi,[rsp+0x10]
    0x2a66067: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a6606c: jmp    2a66072
    0x2a6606e: mov    QWORD PTR [rsp],rax
    0x2a66072: mov    rdi,r14
    0x2a66075: call   1e87cb0 <FAutoVariable<eastl::vector<GameCore::Player::ResolutionEffectRefund, eastl::allocator>, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a6607a: mov    rdi,rbp
    0x2a6607d: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a66082: mov    rdi,QWORD PTR [rsp+0x30]
    0x2a66087: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a6608c: mov    rdi,QWORD PTR [rsp+0x38]
    0x2a66091: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a66096: mov    rdi,QWORD PTR [rsp+0x40]
    0x2a6609b: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a660a0: mov    rdi,QWORD PTR [rsp+0x48]
    0x2a660a5: call   1ee56d0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a660aa: mov    rdi,QWORD PTR [rsp+0x50]
    0x2a660af: call   1ee56d0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a660b4: mov    rdi,QWORD PTR [rsp+0x58]
    0x2a660b9: call   1ee56d0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a660be: mov    rdi,QWORD PTR [rsp+0x60]
    0x2a660c3: call   1ee56d0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a660c8: mov    rdi,QWORD PTR [rsp+0x68]
    0x2a660cd: call   1ee56d0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a660d2: mov    rdi,QWORD PTR [rsp+0x70]
    0x2a660d7: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a660dc: mov    rdi,QWORD PTR [rsp+0x78]
    0x2a660e1: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a660e6: mov    rdi,QWORD PTR [rsp+0x80]
    0x2a660ee: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a660f3: mov    rdi,QWORD PTR [rsp+0x88]
    0x2a660fb: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a66100: mov    rdi,QWORD PTR [rsp+0x90]
    0x2a66108: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a6610d: mov    rdi,QWORD PTR [rsp+0x98]
    0x2a66115: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a6611a: mov    rdi,r15
    0x2a6611d: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2a66122: mov    rdi,QWORD PTR [rsp+0xa0]
    0x2a6612a: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2a6612f: mov    rdi,rbx
    0x2a66132: call   1e51380 <GameCore::Player::Component::IInstance::~IInstance()@plt>
    0x2a66137: mov    rdi,QWORD PTR [rsp]
    0x2a6613b: call   1f76d40 <_Unwind_Resume@plt>
    0x2a66140: mov    QWORD PTR [rsp],rax
    0x2a66144: lea    rdi,[rsp+0x10]
    0x2a66149: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a6614e: jmp    2a6607a
    0x2a66153: mov    QWORD PTR [rsp],rax
    0x2a66157: jmp    2a6607a
    0x2a6615c: mov    QWORD PTR [rsp],rax
    0x2a66160: lea    rdi,[rsp+0x10]
    0x2a66165: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a6616a: jmp    2a66082
    0x2a6616f: mov    QWORD PTR [rsp],rax
    0x2a66173: jmp    2a66082
    0x2a66178: mov    QWORD PTR [rsp],rax
    0x2a6617c: lea    rdi,[rsp+0x10]
    0x2a66181: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a66186: jmp    2a6608c
    0x2a6618b: mov    QWORD PTR [rsp],rax
    0x2a6618f: jmp    2a6608c
    0x2a66194: mov    QWORD PTR [rsp],rax
    0x2a66198: lea    rdi,[rsp+0x10]
    0x2a6619d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a661a2: jmp    2a66096
    0x2a661a7: mov    QWORD PTR [rsp],rax
    0x2a661ab: jmp    2a66096
    0x2a661b0: mov    QWORD PTR [rsp],rax
    0x2a661b4: lea    rdi,[rsp+0x10]
    0x2a661b9: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a661be: jmp    2a660a0
    0x2a661c3: mov    QWORD PTR [rsp],rax
    0x2a661c7: jmp    2a660a0
    0x2a661cc: mov    QWORD PTR [rsp],rax
    0x2a661d0: lea    rdi,[rsp+0x10]
    0x2a661d5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a661da: jmp    2a660aa
    0x2a661df: mov    QWORD PTR [rsp],rax
    0x2a661e3: jmp    2a660aa
    0x2a661e8: mov    QWORD PTR [rsp],rax
    0x2a661ec: lea    rdi,[rsp+0x10]
    0x2a661f1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a661f6: jmp    2a660b4
    0x2a661fb: mov    QWORD PTR [rsp],rax
    0x2a661ff: jmp    2a660b4
    0x2a66204: mov    QWORD PTR [rsp],rax
    0x2a66208: lea    rdi,[rsp+0x10]
    0x2a6620d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a66212: jmp    2a660be
    0x2a66217: mov    QWORD PTR [rsp],rax
    0x2a6621b: jmp    2a660be
    0x2a66220: mov    QWORD PTR [rsp],rax
    0x2a66224: lea    rdi,[rsp+0x10]
    0x2a66229: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a6622e: jmp    2a660c8
    0x2a66233: mov    QWORD PTR [rsp],rax
    0x2a66237: jmp    2a660c8
    0x2a6623c: mov    QWORD PTR [rsp],rax
    0x2a66240: lea    rdi,[rsp+0x10]
    0x2a66245: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a6624a: jmp    2a660d2
    0x2a6624f: mov    QWORD PTR [rsp],rax
    0x2a66253: jmp    2a660d2
    0x2a66258: mov    QWORD PTR [rsp],rax
    0x2a6625c: lea    rdi,[rsp+0x10]
    0x2a66261: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a66266: jmp    2a660dc
    0x2a6626b: mov    QWORD PTR [rsp],rax
    0x2a6626f: jmp    2a660dc
    0x2a66274: mov    QWORD PTR [rsp],rax
    0x2a66278: lea    rdi,[rsp+0x10]
    0x2a6627d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a66282: jmp    2a660e6
    0x2a66287: mov    QWORD PTR [rsp],rax
    0x2a6628b: jmp    2a660e6
    0x2a66290: mov    QWORD PTR [rsp],rax
    0x2a66294: lea    rdi,[rsp+0x10]
    0x2a66299: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a6629e: jmp    2a660f3
    0x2a662a3: mov    QWORD PTR [rsp],rax
    0x2a662a7: jmp    2a660f3
    0x2a662ac: mov    QWORD PTR [rsp],rax
    0x2a662b0: lea    rdi,[rsp+0x10]
    0x2a662b5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a662ba: jmp    2a66100
    0x2a662bf: mov    QWORD PTR [rsp],rax
    0x2a662c3: jmp    2a66100
    0x2a662c8: mov    QWORD PTR [rsp],rax
    0x2a662cc: lea    rdi,[rsp+0x10]
    0x2a662d1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a662d6: jmp    2a6610d
    0x2a662db: mov    QWORD PTR [rsp],rax
    0x2a662df: jmp    2a6610d
    0x2a662e4: mov    QWORD PTR [rsp],rax
    0x2a662e8: lea    rdi,[rsp+0x10]
    0x2a662ed: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a662f2: jmp    2a6611a
    0x2a662f7: mov    QWORD PTR [rsp],rax
    0x2a662fb: jmp    2a6611a
    0x2a66300: mov    QWORD PTR [rsp],rax
    0x2a66304: jmp    2a66122
    0x2a66309: mov    QWORD PTR [rsp],rax
    0x2a6630d: lea    rdi,[rsp+0x10]
    0x2a66312: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a66317: jmp    2a66122
    */
    xp2::unimplemented(0x2a65b50);
}

// XP2 pending 0x2a66320
// XP2 pending 0x2a66430
Congress::~Congress() {
    /* XP2 assembly
    0x2a66320: push   rbx
    0x2a66321: mov    rbx,rdi
    0x2a66324: mov    rax,QWORD PTR [rip+0x10b640d]        # 3b1c738 <vtable for GameCore::Player::Congress+0x46368>
    0x2a6632b: add    rax,0x10
    0x2a6632f: mov    QWORD PTR [rbx],rax
    0x2a66332: lea    rdi,[rbx+0x2b8]
    0x2a66339: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a6633e: lea    rdi,[rbx+0x2a0]
    0x2a66345: call   1ea4410 <FAutoVariable<bool, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a6634a: lea    rdi,[rbx+0x270]
    0x2a66351: call   1e87cb0 <FAutoVariable<eastl::vector<GameCore::Player::ResolutionEffectRefund, eastl::allocator>, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a66356: lea    rdi,[rbx+0x258]
    0x2a6635d: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a66362: lea    rdi,[rbx+0x240]
    0x2a66369: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a6636e: lea    rdi,[rbx+0x228]
    0x2a66375: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a6637a: lea    rdi,[rbx+0x210]
    0x2a66381: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a66386: lea    rdi,[rbx+0x1e8]
    0x2a6638d: call   1ee56d0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a66392: lea    rdi,[rbx+0x1c0]
    0x2a66399: call   1ee56d0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a6639e: lea    rdi,[rbx+0x198]
    0x2a663a5: call   1ee56d0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a663aa: lea    rdi,[rbx+0x170]
    0x2a663b1: call   1ee56d0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a663b6: lea    rdi,[rbx+0x148]
    0x2a663bd: call   1ee56d0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a663c2: lea    rdi,[rbx+0x130]
    0x2a663c9: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a663ce: lea    rdi,[rbx+0x118]
    0x2a663d5: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a663da: lea    rdi,[rbx+0x100]
    0x2a663e1: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a663e6: lea    rdi,[rbx+0xe8]
    0x2a663ed: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a663f2: lea    rdi,[rbx+0xd0]
    0x2a663f9: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a663fe: lea    rdi,[rbx+0xb8]
    0x2a66405: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a6640a: lea    rdi,[rbx+0x20]
    0x2a6640e: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2a66413: lea    rdi,[rbx+0x18]
    0x2a66417: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2a6641c: mov    rdi,rbx
    0x2a6641f: pop    rbx
    0x2a66420: jmp    1e51380 <GameCore::Player::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x2a66430: push   rbx
    0x2a66431: mov    rbx,rdi
    0x2a66434: call   1f69ce0 <GameCore::Player::Congress::~Congress()@plt>
    0x2a66439: mov    rdi,rbx
    0x2a6643c: pop    rbx
    0x2a6643d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2a66320);
}

// XP2 pending 0x2a66f70
xp2::Type<"AutoVariableString"> Congress::toString() const {
    /* XP2 assembly
    0x2a66f70: push   rbp
    0x2a66f71: push   r15
    0x2a66f73: push   r14
    0x2a66f75: push   r13
    0x2a66f77: push   r12
    0x2a66f79: push   rbx
    0x2a66f7a: sub    rsp,0x28
    0x2a66f7e: mov    r15,rsi
    0x2a66f81: mov    r14,rdi
    0x2a66f84: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a66f89: mov    esi,0x200
    0x2a66f8e: mov    rdi,r14
    0x2a66f91: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a66f96: mov    edx,DWORD PTR [r15+0xc8]
    0x2a66f9d: mov    ecx,DWORD PTR [r15+0x110]
    0x2a66fa4: mov    r8d,DWORD PTR [r15+0x128]
    0x2a66fab: mov    r9d,DWORD PTR [r15+0x220]
    0x2a66fb2: mov    r10d,DWORD PTR [r15+0x238]
    0x2a66fb9: mov    ebx,DWORD PTR [r15+0x250]
    0x2a66fc0: mov    ebp,DWORD PTR [r15+0x268]
    0x2a66fc7: sub    rsp,0x8
    0x2a66fcb: lea    rsi,[rip+0x4f0721]        # 2f576f3 <typeinfo name for GameCore::Player::Congress+0x4f3>
    0x2a66fd2: mov    eax,0x0
    0x2a66fd7: mov    rdi,r14
    0x2a66fda: push   rbp
    0x2a66fdb: push   rbx
    0x2a66fdc: push   r10
    0x2a66fde: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a66fe3: add    rsp,0x20
    0x2a66fe7: lea    rsi,[r15+0x158]
    0x2a66fee: mov    rdi,r14
    0x2a66ff1: call   1e1e620 <AutoVariableString& AutoVariable::toStringVec<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a66ff6: lea    rsi,[r15+0x180]
    0x2a66ffd: mov    rdi,r14
    0x2a67000: call   1e1e620 <AutoVariableString& AutoVariable::toStringVec<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a67005: lea    rsi,[r15+0x1a8]
    0x2a6700c: mov    rdi,r14
    0x2a6700f: call   1e1e620 <AutoVariableString& AutoVariable::toStringVec<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a67014: lea    rsi,[r15+0x1d0]
    0x2a6701b: mov    rdi,r14
    0x2a6701e: call   1e1e620 <AutoVariableString& AutoVariable::toStringVec<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a67023: lea    rsi,[r15+0x1f8]
    0x2a6702a: mov    rdi,r14
    0x2a6702d: call   1e1e620 <AutoVariableString& AutoVariable::toStringVec<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a67032: lea    rsi,[rip+0x4f0792]        # 2f577cb <typeinfo name for GameCore::Player::Congress+0x5cb>
    0x2a67039: mov    rdi,r14
    0x2a6703c: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x2a67041: add    r15,0x280
    0x2a67048: mov    rdi,r15
    0x2a6704b: call   1eedae0 <eastl::vector<GameCore::Player::ResolutionEffectRefund, eastl::allocator>::begin() const@plt>
    0x2a67050: mov    rbx,rax
    0x2a67053: mov    rdi,r15
    0x2a67056: call   1f46980 <eastl::vector<GameCore::Player::ResolutionEffectRefund, eastl::allocator>::end() const@plt>
    0x2a6705b: cmp    rbx,rax
    0x2a6705e: je     2a670d7
    0x2a67060: lea    r12,[rsp+0x8]
    0x2a67065: lea    r13,[rip+0x509042]        # 2f700ae <typeinfo name for GameCore::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)::$_6+0x2fe>
    0x2a6706c: lea    rbp,[rip+0x39d0da]        # 2e0414d <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x5ad>
    0x2a67073: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2a67080: mov    rdi,r15
    0x2a67083: call   1eedae0 <eastl::vector<GameCore::Player::ResolutionEffectRefund, eastl::allocator>::begin() const@plt>
    0x2a67088: cmp    rbx,rax
    0x2a6708b: je     2a67098
    0x2a6708d: mov    rdi,r14
    0x2a67090: mov    rsi,rbp
    0x2a67093: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x2a67098: mov    rdi,r12
    0x2a6709b: mov    rsi,rbx
    0x2a6709e: call   1fa4420 <GameCore::Player::ResolutionEffectRefund::toString() const@plt>
    0x2a670a3: mov    rdi,r12
    0x2a670a6: call   1f1d630 <eastl::basic_string<char, eastl::allocator>::c_str() const@plt>
    0x2a670ab: mov    rcx,rax
    0x2a670ae: xor    eax,eax
    0x2a670b0: mov    rdi,r14
    0x2a670b3: mov    rsi,r13
    0x2a670b6: mov    rdx,rcx
    0x2a670b9: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2a670be: mov    rdi,r12
    0x2a670c1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a670c6: add    rbx,0xc
    0x2a670ca: mov    rdi,r15
    0x2a670cd: call   1f46980 <eastl::vector<GameCore::Player::ResolutionEffectRefund, eastl::allocator>::end() const@plt>
    0x2a670d2: cmp    rbx,rax
    0x2a670d5: jne    2a67080
    0x2a670d7: lea    rsi,[rip+0x42ecdc]        # 2e95dba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x68a>
    0x2a670de: mov    rdi,r14
    0x2a670e1: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x2a670e6: mov    rax,r14
    0x2a670e9: add    rsp,0x28
    0x2a670ed: pop    rbx
    0x2a670ee: pop    r12
    0x2a670f0: pop    r13
    0x2a670f2: pop    r14
    0x2a670f4: pop    r15
    0x2a670f6: pop    rbp
    0x2a670f7: ret
    0x2a670f8: jmp    2a6710b
    0x2a670fa: jmp    2a6710b
    0x2a670fc: mov    rbx,rax
    0x2a670ff: lea    rdi,[rsp+0x8]
    0x2a67104: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a67109: jmp    2a6710e
    0x2a6710b: mov    rbx,rax
    0x2a6710e: mov    rdi,r14
    0x2a67111: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a67116: mov    rdi,rbx
    0x2a67119: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a66f70);
}

} // namespace xp2::GameCore::Player
