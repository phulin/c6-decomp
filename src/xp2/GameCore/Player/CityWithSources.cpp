#include "xp2/GameCore/Player/CityWithSources.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2af4de0
CityWithSources::CityWithSources() {
    /* XP2 assembly
    0x2af4de0: mov    eax,0xffffffff
    0x2af4de5: mov    QWORD PTR [rdi],rax
    0x2af4de8: mov    DWORD PTR [rdi+0x8],0x0
    0x2af4def: ret
    */
    xp2::unimplemented(0x2af4de0);
}

// XP2 pending 0x2af5400
xp2::Type<"AutoVariableString"> CityWithSources::toString() const {
    /* XP2 assembly
    0x2af5400: push   r14
    0x2af5402: push   rbx
    0x2af5403: push   rax
    0x2af5404: mov    rbx,rsi
    0x2af5407: mov    r14,rdi
    0x2af540a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2af540f: mov    esi,0x100
    0x2af5414: mov    rdi,r14
    0x2af5417: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2af541c: mov    edx,DWORD PTR [rbx]
    0x2af541e: mov    ecx,DWORD PTR [rbx+0x4]
    0x2af5421: mov    r8d,DWORD PTR [rbx+0x8]
    0x2af5425: lea    rsi,[rip+0x468db4]        # 2f5e1e0 <GameCore::INVALID_ID+0x1fc>
    0x2af542c: xor    eax,eax
    0x2af542e: mov    rdi,r14
    0x2af5431: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2af5436: mov    rax,r14
    0x2af5439: add    rsp,0x8
    0x2af543d: pop    rbx
    0x2af543e: pop    r14
    0x2af5440: ret
    0x2af5441: mov    rbx,rax
    0x2af5444: mov    rdi,r14
    0x2af5447: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2af544c: mov    rdi,rbx
    0x2af544f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2af5400);
}

} // namespace xp2::GameCore::Player
