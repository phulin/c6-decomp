#include "xp2/GameCore/City/ImprovementValidTerrain.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x289ce80
xp2::Type<"AutoVariableString"> ImprovementValidTerrain::toString() const {
    /* XP2 assembly
    0x289ce80: push   r14
    0x289ce82: push   rbx
    0x289ce83: push   rax
    0x289ce84: mov    r14,rsi
    0x289ce87: mov    rbx,rdi
    0x289ce8a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x289ce8f: mov    esi,0x100
    0x289ce94: mov    rdi,rbx
    0x289ce97: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x289ce9c: mov    edx,DWORD PTR [r14]
    0x289ce9f: mov    ecx,DWORD PTR [r14+0x4]
    0x289cea3: lea    rsi,[rip+0x686bb0]        # 2f23a5a <typeinfo name for GameCore::City::Instance::SubscribeToSignals()::$_5+0xc4a>
    0x289ceaa: xor    eax,eax
    0x289ceac: mov    rdi,rbx
    0x289ceaf: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x289ceb4: mov    rax,rbx
    0x289ceb7: add    rsp,0x8
    0x289cebb: pop    rbx
    0x289cebc: pop    r14
    0x289cebe: ret
    0x289cebf: mov    r14,rax
    0x289cec2: mov    rdi,rbx
    0x289cec5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x289ceca: mov    rdi,r14
    0x289cecd: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x289ce80);
}

} // namespace xp2::GameCore::City
