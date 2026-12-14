#include "xp2/GameCore/City/FeatureAppealModifier.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x288a120
xp2::Type<"AutoVariableString"> FeatureAppealModifier::toString() const {
    /* XP2 assembly
    0x288a120: push   r14
    0x288a122: push   rbx
    0x288a123: push   rax
    0x288a124: mov    r14,rsi
    0x288a127: mov    rbx,rdi
    0x288a12a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x288a12f: mov    esi,0x20
    0x288a134: mov    rdi,rbx
    0x288a137: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x288a13c: mov    edx,DWORD PTR [r14]
    0x288a13f: mov    ecx,DWORD PTR [r14+0x4]
    0x288a143: lea    rsi,[rip+0x698720]        # 2f2286a <typeinfo name for GameCore::City::Growth::GetAmenitiesFromLuxuries() const::$_0+0x3a>
    0x288a14a: xor    eax,eax
    0x288a14c: mov    rdi,rbx
    0x288a14f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x288a154: mov    rax,rbx
    0x288a157: add    rsp,0x8
    0x288a15b: pop    rbx
    0x288a15c: pop    r14
    0x288a15e: ret
    0x288a15f: mov    r14,rax
    0x288a162: mov    rdi,rbx
    0x288a165: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x288a16a: mov    rdi,r14
    0x288a16d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x288a120);
}

} // namespace xp2::GameCore::City
