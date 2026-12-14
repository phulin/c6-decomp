#include "xp2/GameCore/Player/HeroDiscoveryWeightData.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x269df00
xp2::Type<"AutoVariableString"> HeroDiscoveryWeightData::toString() const {
    /* XP2 assembly
    0x269df00: push   r14
    0x269df02: push   rbx
    0x269df03: push   rax
    0x269df04: mov    r14,rsi
    0x269df07: mov    rbx,rdi
    0x269df0a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x269df0f: mov    esi,0x200
    0x269df14: mov    rdi,rbx
    0x269df17: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x269df1c: mov    edx,DWORD PTR [r14]
    0x269df1f: mov    ecx,DWORD PTR [r14+0x4]
    0x269df23: lea    rsi,[rip+0x8647ab]        # 2f026d5 <Serialization::CurrentVersion+0x329>
    0x269df2a: xor    eax,eax
    0x269df2c: mov    rdi,rbx
    0x269df2f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x269df34: mov    rax,rbx
    0x269df37: add    rsp,0x8
    0x269df3b: pop    rbx
    0x269df3c: pop    r14
    0x269df3e: ret
    0x269df3f: mov    r14,rax
    0x269df42: mov    rdi,rbx
    0x269df45: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x269df4a: mov    rdi,r14
    0x269df4d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x269df00);
}

} // namespace xp2::GameCore::Player
