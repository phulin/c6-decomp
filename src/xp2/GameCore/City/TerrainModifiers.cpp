#include "xp2/GameCore/City/TerrainModifiers.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x289ce20
xp2::Type<"AutoVariableString"> TerrainModifiers::toString() const {
    /* XP2 assembly
    0x289ce20: push   r14
    0x289ce22: push   rbx
    0x289ce23: push   rax
    0x289ce24: mov    rbx,rsi
    0x289ce27: mov    r14,rdi
    0x289ce2a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x289ce2f: mov    esi,0x100
    0x289ce34: mov    rdi,r14
    0x289ce37: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x289ce3c: mov    edx,DWORD PTR [rbx]
    0x289ce3e: mov    ecx,DWORD PTR [rbx+0x4]
    0x289ce41: mov    r8d,DWORD PTR [rbx+0x8]
    0x289ce45: mov    r9d,DWORD PTR [rbx+0xc]
    0x289ce49: lea    rsi,[rip+0x686ba6]        # 2f239f6 <typeinfo name for GameCore::City::Instance::SubscribeToSignals()::$_5+0xbe6>
    0x289ce50: xor    eax,eax
    0x289ce52: mov    rdi,r14
    0x289ce55: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x289ce5a: mov    rax,r14
    0x289ce5d: add    rsp,0x8
    0x289ce61: pop    rbx
    0x289ce62: pop    r14
    0x289ce64: ret
    0x289ce65: mov    rbx,rax
    0x289ce68: mov    rdi,r14
    0x289ce6b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x289ce70: mov    rdi,rbx
    0x289ce73: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x289ce20);
}

} // namespace xp2::GameCore::City
