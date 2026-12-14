#include "xp2/GameCore/Map/Feature/Ice.hpp"

namespace xp2::GameCore::Map::Feature {

// XP2 pending 0x2dd9840
Ice::Ice() {
    /* XP2 assembly
    0x2dd9840: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x2dd9847: ret
    */
    xp2::unimplemented(0x2dd9840);
}

// XP2 pending 0x2dd98e0
xp2::Type<"AutoVariableString"> Ice::toString() const {
    /* XP2 assembly
    0x2dd98e0: push   r14
    0x2dd98e2: push   rbx
    0x2dd98e3: push   rax
    0x2dd98e4: mov    r14,rsi
    0x2dd98e7: mov    rbx,rdi
    0x2dd98ea: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2dd98ef: mov    esi,0x100
    0x2dd98f4: mov    rdi,rbx
    0x2dd98f7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2dd98fc: mov    edx,DWORD PTR [r14]
    0x2dd98ff: mov    ecx,DWORD PTR [r14+0x4]
    0x2dd9903: lea    rsi,[rip+0x1c2f49]        # 2f9c853 <typeinfo name for GameCore::Map::Feature::Volcano::StoreVolcanoData()::$_0+0x503>
    0x2dd990a: xor    eax,eax
    0x2dd990c: mov    rdi,rbx
    0x2dd990f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2dd9914: mov    rax,rbx
    0x2dd9917: add    rsp,0x8
    0x2dd991b: pop    rbx
    0x2dd991c: pop    r14
    0x2dd991e: ret
    0x2dd991f: mov    r14,rax
    0x2dd9922: mov    rdi,rbx
    0x2dd9925: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2dd992a: mov    rdi,r14
    0x2dd992d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2dd98e0);
}

} // namespace xp2::GameCore::Map::Feature
