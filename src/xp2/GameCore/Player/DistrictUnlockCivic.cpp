#include "xp2/GameCore/Player/DistrictUnlockCivic.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2ae45d0
DistrictUnlockCivic::DistrictUnlockCivic() {
    /* XP2 assembly
    0x2ae45d0: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x2ae45d7: ret
    */
    xp2::unimplemented(0x2ae45d0);
}

// XP2 pending 0x2ae49d0
xp2::Type<"AutoVariableString"> DistrictUnlockCivic::toString() const {
    /* XP2 assembly
    0x2ae49d0: push   r14
    0x2ae49d2: push   rbx
    0x2ae49d3: push   rax
    0x2ae49d4: mov    r14,rsi
    0x2ae49d7: mov    rbx,rdi
    0x2ae49da: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ae49df: mov    esi,0x100
    0x2ae49e4: mov    rdi,rbx
    0x2ae49e7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2ae49ec: mov    edx,DWORD PTR [r14]
    0x2ae49ef: mov    ecx,DWORD PTR [r14+0x4]
    0x2ae49f3: lea    rsi,[rip+0x4790cb]        # 2f5dac5 <RecycledIDContainerVersion_Current+0x33d>
    0x2ae49fa: xor    eax,eax
    0x2ae49fc: mov    rdi,rbx
    0x2ae49ff: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2ae4a04: mov    rax,rbx
    0x2ae4a07: add    rsp,0x8
    0x2ae4a0b: pop    rbx
    0x2ae4a0c: pop    r14
    0x2ae4a0e: ret
    0x2ae4a0f: mov    r14,rax
    0x2ae4a12: mov    rdi,rbx
    0x2ae4a15: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ae4a1a: mov    rdi,r14
    0x2ae4a1d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ae49d0);
}

} // namespace xp2::GameCore::Player
