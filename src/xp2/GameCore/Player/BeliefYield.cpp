#include "xp2/GameCore/Player/BeliefYield.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2b62500
BeliefYield::BeliefYield() {
    /* XP2 assembly
    0x2b62500: movaps xmm0,XMMWORD PTR [rip+0x404169]        # 2f66670 <Serialization::CurrentVersion+0xc>
    0x2b62507: movups XMMWORD PTR [rdi],xmm0
    0x2b6250a: mov    DWORD PTR [rdi+0x10],0xffffffff
    0x2b62511: ret
    */
    xp2::unimplemented(0x2b62500);
}

// XP2 pending 0x2b627f0
xp2::Type<"AutoVariableString"> BeliefYield::toString() const {
    /* XP2 assembly
    0x2b627f0: push   r14
    0x2b627f2: push   rbx
    0x2b627f3: push   rax
    0x2b627f4: mov    rbx,rsi
    0x2b627f7: mov    r14,rdi
    0x2b627fa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2b627ff: mov    esi,0x100
    0x2b62804: mov    rdi,r14
    0x2b62807: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2b6280c: mov    edx,DWORD PTR [rbx]
    0x2b6280e: mov    ecx,DWORD PTR [rbx+0x4]
    0x2b62811: mov    r8d,DWORD PTR [rbx+0x8]
    0x2b62815: mov    r9d,DWORD PTR [rbx+0xc]
    0x2b62819: mov    eax,DWORD PTR [rbx+0x10]
    0x2b6281c: mov    DWORD PTR [rsp],eax
    0x2b6281f: lea    rsi,[rip+0x404420]        # 2f66c46 <Serialization::CurrentVersion+0x5e2>
    0x2b62826: xor    eax,eax
    0x2b62828: mov    rdi,r14
    0x2b6282b: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2b62830: mov    rax,r14
    0x2b62833: add    rsp,0x8
    0x2b62837: pop    rbx
    0x2b62838: pop    r14
    0x2b6283a: ret
    0x2b6283b: mov    rbx,rax
    0x2b6283e: mov    rdi,r14
    0x2b62841: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2b62846: mov    rdi,rbx
    0x2b62849: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b627f0);
}

} // namespace xp2::GameCore::Player
