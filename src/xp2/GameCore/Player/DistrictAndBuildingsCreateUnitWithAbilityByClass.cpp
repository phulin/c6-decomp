#include "xp2/GameCore/Player/DistrictAndBuildingsCreateUnitWithAbilityByClass.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2ae44b0
DistrictAndBuildingsCreateUnitWithAbilityByClass::DistrictAndBuildingsCreateUnitWithAbilityByClass() {
    /* XP2 assembly
    0x2ae44b0: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x2ae44b7: mov    DWORD PTR [rdi+0x8],0xffffffff
    0x2ae44be: ret
    */
    xp2::unimplemented(0x2ae44b0);
}

// XP2 pending 0x2ae4910
xp2::Type<"AutoVariableString"> DistrictAndBuildingsCreateUnitWithAbilityByClass::toString() const {
    /* XP2 assembly
    0x2ae4910: push   r14
    0x2ae4912: push   rbx
    0x2ae4913: push   rax
    0x2ae4914: mov    rbx,rsi
    0x2ae4917: mov    r14,rdi
    0x2ae491a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ae491f: mov    esi,0x100
    0x2ae4924: mov    rdi,r14
    0x2ae4927: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2ae492c: mov    edx,DWORD PTR [rbx]
    0x2ae492e: mov    ecx,DWORD PTR [rbx+0x4]
    0x2ae4931: mov    r8d,DWORD PTR [rbx+0x8]
    0x2ae4935: lea    rsi,[rip+0x479134]        # 2f5da70 <RecycledIDContainerVersion_Current+0x2e8>
    0x2ae493c: xor    eax,eax
    0x2ae493e: mov    rdi,r14
    0x2ae4941: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2ae4946: mov    rax,r14
    0x2ae4949: add    rsp,0x8
    0x2ae494d: pop    rbx
    0x2ae494e: pop    r14
    0x2ae4950: ret
    0x2ae4951: mov    rbx,rax
    0x2ae4954: mov    rdi,r14
    0x2ae4957: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ae495c: mov    rdi,rbx
    0x2ae495f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ae4910);
}

} // namespace xp2::GameCore::Player
