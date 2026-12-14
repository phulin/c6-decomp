#include "xp2/GameCore/City/FeatureOverride.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x2860840
xp2::Type<"AutoVariableString"> FeatureOverride::toString() const {
    /* XP2 assembly
    0x2860840: push   r14
    0x2860842: push   rbx
    0x2860843: push   rax
    0x2860844: mov    r14,rsi
    0x2860847: mov    rbx,rdi
    0x286084a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x286084f: mov    esi,0x20
    0x2860854: mov    rdi,rbx
    0x2860857: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x286085c: mov    edx,DWORD PTR [r14]
    0x286085f: mov    ecx,DWORD PTR [r14+0x4]
    0x2860863: lea    rsi,[rip+0x6c08d7]        # 2f21141 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0xbd1>
    0x286086a: xor    eax,eax
    0x286086c: mov    rdi,rbx
    0x286086f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2860874: mov    rax,rbx
    0x2860877: add    rsp,0x8
    0x286087b: pop    rbx
    0x286087c: pop    r14
    0x286087e: ret
    0x286087f: mov    r14,rax
    0x2860882: mov    rdi,rbx
    0x2860885: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x286088a: mov    rdi,r14
    0x286088d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2860840);
}

} // namespace xp2::GameCore::City
