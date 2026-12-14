#include "xp2/GameCore/Player/DistrictUnlockTech.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2ae4630
DistrictUnlockTech::DistrictUnlockTech() {
    /* XP2 assembly
    0x2ae4630: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x2ae4637: ret
    */
    xp2::unimplemented(0x2ae4630);
}

// XP2 pending 0x2ae4970
xp2::Type<"AutoVariableString"> DistrictUnlockTech::toString() const {
    /* XP2 assembly
    0x2ae4970: push   r14
    0x2ae4972: push   rbx
    0x2ae4973: push   rax
    0x2ae4974: mov    r14,rsi
    0x2ae4977: mov    rbx,rdi
    0x2ae497a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ae497f: mov    esi,0x100
    0x2ae4984: mov    rdi,rbx
    0x2ae4987: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2ae498c: mov    edx,DWORD PTR [r14]
    0x2ae498f: mov    ecx,DWORD PTR [r14+0x4]
    0x2ae4993: lea    rsi,[rip+0x47910a]        # 2f5daa4 <RecycledIDContainerVersion_Current+0x31c>
    0x2ae499a: xor    eax,eax
    0x2ae499c: mov    rdi,rbx
    0x2ae499f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2ae49a4: mov    rax,rbx
    0x2ae49a7: add    rsp,0x8
    0x2ae49ab: pop    rbx
    0x2ae49ac: pop    r14
    0x2ae49ae: ret
    0x2ae49af: mov    r14,rax
    0x2ae49b2: mov    rdi,rbx
    0x2ae49b5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ae49ba: mov    rdi,r14
    0x2ae49bd: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ae4970);
}

} // namespace xp2::GameCore::Player
