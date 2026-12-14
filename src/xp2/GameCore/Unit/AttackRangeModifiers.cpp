#include "xp2/GameCore/Unit/AttackRangeModifiers.hpp"

namespace xp2::GameCore::Unit {

// XP2 pending 0x2c2cbc0
xp2::Type<"AutoVariableString"> AttackRangeModifiers::toString() const {
    /* XP2 assembly
    0x2c2cbc0: push   r14
    0x2c2cbc2: push   rbx
    0x2c2cbc3: push   rax
    0x2c2cbc4: mov    r14,rsi
    0x2c2cbc7: mov    rbx,rdi
    0x2c2cbca: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2c2cbcf: mov    esi,0x20
    0x2c2cbd4: mov    rdi,rbx
    0x2c2cbd7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c2cbdc: mov    edx,DWORD PTR [r14]
    0x2c2cbdf: lea    rsi,[rip+0x345d3d]        # 2f72923 <typeinfo name for GameCore::Unit::Instance+0xb33>
    0x2c2cbe6: xor    eax,eax
    0x2c2cbe8: mov    rdi,rbx
    0x2c2cbeb: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2c2cbf0: mov    rax,rbx
    0x2c2cbf3: add    rsp,0x8
    0x2c2cbf7: pop    rbx
    0x2c2cbf8: pop    r14
    0x2c2cbfa: ret
    0x2c2cbfb: mov    r14,rax
    0x2c2cbfe: mov    rdi,rbx
    0x2c2cc01: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2c2cc06: mov    rdi,r14
    0x2c2cc09: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c2cbc0);
}

} // namespace xp2::GameCore::Unit
