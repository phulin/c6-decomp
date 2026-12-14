#include "xp2/GameCore/Barbarian/UniqueUnitClaimData.hpp"

namespace xp2::GameCore::Barbarian {

// XP2 pending 0x263c800
xp2::Type<"AutoVariableString"> UniqueUnitClaimData::toString() const {
    /* XP2 assembly
    0x263c800: push   r14
    0x263c802: push   rbx
    0x263c803: push   rax
    0x263c804: mov    rbx,rsi
    0x263c807: mov    r14,rdi
    0x263c80a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x263c80f: mov    esi,0x200
    0x263c814: mov    rdi,r14
    0x263c817: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x263c81c: mov    edx,DWORD PTR [rbx]
    0x263c81e: mov    ecx,DWORD PTR [rbx+0x4]
    0x263c821: mov    r8d,DWORD PTR [rbx+0x8]
    0x263c825: lea    rsi,[rip+0x8b06a4]        # 2eeced0 <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x670>
    0x263c82c: xor    eax,eax
    0x263c82e: mov    rdi,r14
    0x263c831: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x263c836: mov    rax,r14
    0x263c839: add    rsp,0x8
    0x263c83d: pop    rbx
    0x263c83e: pop    r14
    0x263c840: ret
    0x263c841: mov    rbx,rax
    0x263c844: mov    rdi,r14
    0x263c847: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x263c84c: mov    rdi,rbx
    0x263c84f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x263c800);
}

// XP2 pending 0x263d6b0
UniqueUnitClaimData::UniqueUnitClaimData() {
    /* XP2 assembly
    0x263d6b0: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x263d6b7: mov    DWORD PTR [rdi+0x8],0xffffffff
    0x263d6be: ret
    */
    xp2::unimplemented(0x263d6b0);
}

} // namespace xp2::GameCore::Barbarian
