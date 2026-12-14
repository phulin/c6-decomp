#include "xp2/GameCore/Player/DistrictCreateYield.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2ae4340
DistrictCreateYield::DistrictCreateYield() {
    /* XP2 assembly
    0x2ae4340: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x2ae4347: mov    DWORD PTR [rdi+0x8],0x0
    0x2ae434e: mov    WORD PTR [rdi+0xc],0x0
    0x2ae4354: mov    DWORD PTR [rdi+0x10],0xffffffff
    0x2ae435b: ret
    */
    xp2::unimplemented(0x2ae4340);
}

// XP2 pending 0x2ae4850
xp2::Type<"AutoVariableString"> DistrictCreateYield::toString() const {
    /* XP2 assembly
    0x2ae4850: push   r14
    0x2ae4852: push   rbx
    0x2ae4853: push   rax
    0x2ae4854: mov    rbx,rsi
    0x2ae4857: mov    r14,rdi
    0x2ae485a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ae485f: mov    esi,0x100
    0x2ae4864: mov    rdi,r14
    0x2ae4867: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2ae486c: mov    edx,DWORD PTR [rbx]
    0x2ae486e: mov    ecx,DWORD PTR [rbx+0x4]
    0x2ae4871: mov    r8d,DWORD PTR [rbx+0x8]
    0x2ae4875: mov    r9d,DWORD PTR [rbx+0x10]
    0x2ae4879: lea    rsi,[rip+0x479183]        # 2f5da03 <RecycledIDContainerVersion_Current+0x27b>
    0x2ae4880: xor    eax,eax
    0x2ae4882: mov    rdi,r14
    0x2ae4885: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2ae488a: mov    rax,r14
    0x2ae488d: add    rsp,0x8
    0x2ae4891: pop    rbx
    0x2ae4892: pop    r14
    0x2ae4894: ret
    0x2ae4895: mov    rbx,rax
    0x2ae4898: mov    rdi,r14
    0x2ae489b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ae48a0: mov    rdi,rbx
    0x2ae48a3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ae4850);
}

} // namespace xp2::GameCore::Player
