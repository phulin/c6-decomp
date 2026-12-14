#include "xp2/GameCore/Player/YieldChangePerEarnedGreatPersonClassOnResourceType.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2b14890
YieldChangePerEarnedGreatPersonClassOnResourceType::YieldChangePerEarnedGreatPersonClassOnResourceType() {
    /* XP2 assembly
    0x2b14890: movaps xmm0,XMMWORD PTR [rip+0x41a929]        # 2f2f1c0 <typeinfo name for GameCore::Context::Instance+0x100>
    0x2b14897: movups XMMWORD PTR [rdi],xmm0
    0x2b1489a: ret
    */
    xp2::unimplemented(0x2b14890);
}

// XP2 pending 0x2b14a30
xp2::Type<"AutoVariableString"> YieldChangePerEarnedGreatPersonClassOnResourceType::toString() const {
    /* XP2 assembly
    0x2b14a30: push   r14
    0x2b14a32: push   rbx
    0x2b14a33: push   rax
    0x2b14a34: mov    rbx,rsi
    0x2b14a37: mov    r14,rdi
    0x2b14a3a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2b14a3f: mov    esi,0x100
    0x2b14a44: mov    rdi,r14
    0x2b14a47: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2b14a4c: mov    edx,DWORD PTR [rbx]
    0x2b14a4e: mov    ecx,DWORD PTR [rbx+0x4]
    0x2b14a51: mov    r8d,DWORD PTR [rbx+0x8]
    0x2b14a55: mov    r9d,DWORD PTR [rbx+0xc]
    0x2b14a59: lea    rsi,[rip+0x44cebc]        # 2f6191c <Serialization::CurrentVersion+0x158>
    0x2b14a60: xor    eax,eax
    0x2b14a62: mov    rdi,r14
    0x2b14a65: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2b14a6a: mov    rax,r14
    0x2b14a6d: add    rsp,0x8
    0x2b14a71: pop    rbx
    0x2b14a72: pop    r14
    0x2b14a74: ret
    0x2b14a75: mov    rbx,rax
    0x2b14a78: mov    rdi,r14
    0x2b14a7b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2b14a80: mov    rdi,rbx
    0x2b14a83: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b14a30);
}

} // namespace xp2::GameCore::Player
