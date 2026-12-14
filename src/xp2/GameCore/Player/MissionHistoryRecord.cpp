#include "xp2/GameCore/Player/MissionHistoryRecord.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2af5460
xp2::Type<"AutoVariableString"> MissionHistoryRecord::toString() const {
    /* XP2 assembly
    0x2af5460: push   r15
    0x2af5462: push   r14
    0x2af5464: push   r13
    0x2af5466: push   r12
    0x2af5468: push   rbx
    0x2af5469: mov    rbx,rsi
    0x2af546c: mov    r14,rdi
    0x2af546f: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2af5474: mov    esi,0x100
    0x2af5479: mov    rdi,r14
    0x2af547c: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2af5481: mov    edx,DWORD PTR [rbx]
    0x2af5483: mov    ecx,DWORD PTR [rbx+0x4]
    0x2af5486: mov    r8d,DWORD PTR [rbx+0x8]
    0x2af548a: mov    r9d,DWORD PTR [rbx+0xc]
    0x2af548e: mov    r10d,DWORD PTR [rbx+0x10]
    0x2af5492: mov    r11d,DWORD PTR [rbx+0x14]
    0x2af5496: mov    r15d,DWORD PTR [rbx+0x18]
    0x2af549a: mov    r12d,DWORD PTR [rbx+0x1c]
    0x2af549e: mov    r13d,DWORD PTR [rbx+0x20]
    0x2af54a2: mov    ebx,DWORD PTR [rbx+0x24]
    0x2af54a5: lea    rsi,[rip+0x468d5e]        # 2f5e20a <GameCore::INVALID_ID+0x226>
    0x2af54ac: mov    eax,0x0
    0x2af54b1: mov    rdi,r14
    0x2af54b4: push   rbx
    0x2af54b5: push   r13
    0x2af54b7: push   r12
    0x2af54b9: push   r15
    0x2af54bb: push   r11
    0x2af54bd: push   r10
    0x2af54bf: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2af54c4: add    rsp,0x30
    0x2af54c8: mov    rax,r14
    0x2af54cb: pop    rbx
    0x2af54cc: pop    r12
    0x2af54ce: pop    r13
    0x2af54d0: pop    r14
    0x2af54d2: pop    r15
    0x2af54d4: ret
    0x2af54d5: mov    rbx,rax
    0x2af54d8: mov    rdi,r14
    0x2af54db: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2af54e0: mov    rdi,rbx
    0x2af54e3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2af5460);
}

} // namespace xp2::GameCore::Player
