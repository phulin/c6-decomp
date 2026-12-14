#include "xp2/GameCore/City/BuildingYieldModifier.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x2863320
xp2::Type<"AutoVariableString"> BuildingYieldModifier::toString() const {
    /* XP2 assembly
    0x2863320: push   r14
    0x2863322: push   rbx
    0x2863323: push   rax
    0x2863324: mov    rbx,rsi
    0x2863327: mov    r14,rdi
    0x286332a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x286332f: mov    esi,0x20
    0x2863334: mov    rdi,r14
    0x2863337: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x286333c: mov    edx,DWORD PTR [rbx]
    0x286333e: mov    ecx,DWORD PTR [rbx+0x4]
    0x2863341: mov    r8d,DWORD PTR [rbx+0x8]
    0x2863345: lea    rsi,[rip+0x6bdea8]        # 2f211f4 <Serialization::CurrentVersion+0x4>
    0x286334c: xor    eax,eax
    0x286334e: mov    rdi,r14
    0x2863351: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2863356: mov    rax,r14
    0x2863359: add    rsp,0x8
    0x286335d: pop    rbx
    0x286335e: pop    r14
    0x2863360: ret
    0x2863361: mov    rbx,rax
    0x2863364: mov    rdi,r14
    0x2863367: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x286336c: mov    rdi,rbx
    0x286336f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2863320);
}

} // namespace xp2::GameCore::City
