#include "xp2/GameCore/City/PlayerIdentityPresence.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x28791d0
PlayerIdentityPresence::PlayerIdentityPresence() {
    /* XP2 assembly
    0x28791d0: add    rdi,0x4
    0x28791d4: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x28791d0);
}

// XP2 pending 0x28793f0
xp2::Type<"AutoVariableString"> PlayerIdentityPresence::toString() const {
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

// XP2 pending 0x287bec0
PlayerIdentityPresence::PlayerIdentityPresence(GameCore::City::PlayerIdentityPresence &&) {
    /* XP2 assembly
    0x287bec0: push   r14
    0x287bec2: push   rbx
    0x287bec3: push   rax
    0x287bec4: mov    rbx,rsi
    0x287bec7: mov    r14,rdi
    0x287beca: mov    eax,DWORD PTR [rbx]
    0x287becc: mov    DWORD PTR [r14],eax
    0x287becf: lea    rdi,[r14+0x4]
    0x287bed3: lea    rsi,[rbx+0x4]
    0x287bed7: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x287bedc: mov    al,BYTE PTR [rbx+0x8]
    0x287bedf: mov    BYTE PTR [r14+0x8],al
    0x287bee3: add    rsp,0x8
    0x287bee7: pop    rbx
    0x287bee8: pop    r14
    0x287beea: ret
    */
    xp2::unimplemented(0x287bec0);
}

// XP2 pending 0x287c030
GameCore::City::PlayerIdentityPresence & PlayerIdentityPresence::operator=(GameCore::City::PlayerIdentityPresence &&) {
    /* XP2 assembly
    0x287c030: push   r14
    0x287c032: push   rbx
    0x287c033: push   rax
    0x287c034: mov    r14,rsi
    0x287c037: mov    rbx,rdi
    0x287c03a: mov    eax,DWORD PTR [r14]
    0x287c03d: mov    DWORD PTR [rbx],eax
    0x287c03f: lea    rdi,[rbx+0x4]
    0x287c043: lea    rsi,[r14+0x4]
    0x287c047: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x287c04c: mov    al,BYTE PTR [r14+0x8]
    0x287c050: mov    BYTE PTR [rbx+0x8],al
    0x287c053: mov    rax,rbx
    0x287c056: add    rsp,0x8
    0x287c05a: pop    rbx
    0x287c05b: pop    r14
    0x287c05d: ret
    */
    xp2::unimplemented(0x287c030);
}

// XP2 pending 0x287e720
GameCore::City::PlayerIdentityPresence & PlayerIdentityPresence::operator=(const GameCore::City::PlayerIdentityPresence &) {
    /* XP2 assembly
    0x287e720: push   r14
    0x287e722: push   rbx
    0x287e723: push   rax
    0x287e724: mov    r14,rsi
    0x287e727: mov    rbx,rdi
    0x287e72a: mov    eax,DWORD PTR [r14]
    0x287e72d: mov    DWORD PTR [rbx],eax
    0x287e72f: lea    rdi,[rbx+0x4]
    0x287e733: lea    rsi,[r14+0x4]
    0x287e737: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x287e73c: mov    al,BYTE PTR [r14+0x8]
    0x287e740: mov    BYTE PTR [rbx+0x8],al
    0x287e743: mov    rax,rbx
    0x287e746: add    rsp,0x8
    0x287e74a: pop    rbx
    0x287e74b: pop    r14
    0x287e74d: ret
    */
    xp2::unimplemented(0x287e720);
}

// XP2 pending 0x287e7e0
PlayerIdentityPresence::PlayerIdentityPresence(const GameCore::City::PlayerIdentityPresence &) {
    /* XP2 assembly
    0x287e7e0: push   r14
    0x287e7e2: push   rbx
    0x287e7e3: push   rax
    0x287e7e4: mov    rbx,rsi
    0x287e7e7: mov    r14,rdi
    0x287e7ea: mov    eax,DWORD PTR [rbx]
    0x287e7ec: mov    DWORD PTR [r14],eax
    0x287e7ef: lea    rdi,[r14+0x4]
    0x287e7f3: lea    rsi,[rbx+0x4]
    0x287e7f7: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x287e7fc: mov    al,BYTE PTR [rbx+0x8]
    0x287e7ff: mov    BYTE PTR [r14+0x8],al
    0x287e803: add    rsp,0x8
    0x287e807: pop    rbx
    0x287e808: pop    r14
    0x287e80a: ret
    */
    xp2::unimplemented(0x287e7e0);
}

} // namespace xp2::GameCore::City
