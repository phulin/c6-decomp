#include "GameCore/City/PlayerIdentityPresence.hpp"

namespace GameCore::City {

// XP2 pending 0x28793f0
AutoVariableString PlayerIdentityPresence::toString() const {
    /* XP2 assembly
    0x28793f0: push   rbp
    0x28793f1: push   r14
    0x28793f3: push   rbx
    0x28793f4: mov    rbx,rsi
    0x28793f7: mov    r14,rdi
    0x28793fa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x28793ff: mov    esi,0x80
    0x2879404: mov    rdi,r14
    0x2879407: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x287940c: mov    ebp,DWORD PTR [rbx]
    0x287940e: lea    rdi,[rbx+0x4]
    0x2879412: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2879417: cvtss2sd xmm0,xmm0
    0x287941b: movzx  ecx,BYTE PTR [rbx+0x8]
    0x287941f: lea    rsi,[rip+0x6a8775]        # 2f21b9b <typeinfo name for GameCore::City::CulturalIdentity::GetIdentityPerTurnFromTradeRoutes() const::$_1+0x32b>
    0x2879426: mov    al,0x1
    0x2879428: mov    rdi,r14
    0x287942b: mov    edx,ebp
    0x287942d: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2879432: mov    rax,r14
    0x2879435: pop    rbx
    0x2879436: pop    r14
    0x2879438: pop    rbp
    0x2879439: ret
    0x287943a: mov    rbx,rax
    0x287943d: mov    rdi,r14
    0x2879440: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2879445: mov    rdi,rbx
    0x2879448: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x28793f0);
}

} // namespace GameCore::City
