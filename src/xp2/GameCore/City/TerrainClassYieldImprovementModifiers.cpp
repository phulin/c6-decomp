#include "xp2/GameCore/City/TerrainClassYieldImprovementModifiers.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x289cee0
xp2::Type<"AutoVariableString"> TerrainClassYieldImprovementModifiers::toString() const {
    /* XP2 assembly
    0x289cee0: push   r14
    0x289cee2: push   rbx
    0x289cee3: push   rax
    0x289cee4: mov    rbx,rsi
    0x289cee7: mov    r14,rdi
    0x289ceea: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x289ceef: mov    esi,0x100
    0x289cef4: mov    rdi,r14
    0x289cef7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x289cefc: mov    edx,DWORD PTR [rbx]
    0x289cefe: mov    ecx,DWORD PTR [rbx+0x4]
    0x289cf01: mov    r8d,DWORD PTR [rbx+0x8]
    0x289cf05: lea    rsi,[rip+0x686b77]        # 2f23a83 <typeinfo name for GameCore::City::Instance::SubscribeToSignals()::$_5+0xc73>
    0x289cf0c: xor    eax,eax
    0x289cf0e: mov    rdi,r14
    0x289cf11: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x289cf16: mov    rax,r14
    0x289cf19: add    rsp,0x8
    0x289cf1d: pop    rbx
    0x289cf1e: pop    r14
    0x289cf20: ret
    0x289cf21: mov    rbx,rax
    0x289cf24: mov    rdi,r14
    0x289cf27: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x289cf2c: mov    rdi,rbx
    0x289cf2f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x289cee0);
}

} // namespace xp2::GameCore::City
