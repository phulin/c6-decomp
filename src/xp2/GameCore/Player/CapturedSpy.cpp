#include "xp2/GameCore/Player/CapturedSpy.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2af4c80
CapturedSpy::CapturedSpy() {
    /* XP2 assembly
    0x2af4c80: movaps xmm0,XMMWORD PTR [rip+0x469349]        # 2f5dfd0 <typeinfo name for FAutoVariable<GameCore::EraTypes, GameCore::Player::Eras>+0x50>
    0x2af4c87: movups XMMWORD PTR [rdi],xmm0
    0x2af4c8a: mov    DWORD PTR [rdi+0x10],0xffffffff
    0x2af4c91: add    rdi,0x18
    0x2af4c95: jmp    1eef2a0 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2af4c80);
}

// XP2 pending 0x2af4cd0
CapturedSpy::~CapturedSpy() {
    /* XP2 assembly
    0x2af4cd0: add    rdi,0x18
    0x2af4cd4: jmp    1eb7f90 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2af4cd0);
}

// XP2 pending 0x2af5290
xp2::Type<"AutoVariableString"> CapturedSpy::toString() const {
    /* XP2 assembly
    0x2af5290: push   r15
    0x2af5292: push   r14
    0x2af5294: push   r12
    0x2af5296: push   rbx
    0x2af5297: push   rax
    0x2af5298: mov    r15,rsi
    0x2af529b: mov    r14,rdi
    0x2af529e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2af52a3: mov    esi,0x100
    0x2af52a8: mov    rdi,r14
    0x2af52ab: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2af52b0: mov    edx,DWORD PTR [r15]
    0x2af52b3: mov    ecx,DWORD PTR [r15+0x4]
    0x2af52b7: mov    r8d,DWORD PTR [r15+0x8]
    0x2af52bb: mov    r9d,DWORD PTR [r15+0xc]
    0x2af52bf: lea    rsi,[rip+0x468e5c]        # 2f5e122 <GameCore::INVALID_ID+0x13e>
    0x2af52c6: xor    eax,eax
    0x2af52c8: mov    rdi,r14
    0x2af52cb: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2af52d0: add    r15,0x18
    0x2af52d4: mov    rdi,r15
    0x2af52d7: call   1fb7610 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2af52dc: mov    rbx,rax
    0x2af52df: mov    rdi,r15
    0x2af52e2: call   1f6a4e0 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2af52e7: mov    r15,rax
    0x2af52ea: cmp    rbx,r15
    0x2af52ed: je     2af5318
    0x2af52ef: lea    r12,[rip+0x468e70]        # 2f5e166 <GameCore::INVALID_ID+0x182>
    0x2af52f6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2af5300: mov    edx,DWORD PTR [rbx]
    0x2af5302: xor    eax,eax
    0x2af5304: mov    rdi,r14
    0x2af5307: mov    rsi,r12
    0x2af530a: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2af530f: add    rbx,0x4
    0x2af5313: cmp    r15,rbx
    0x2af5316: jne    2af5300
    0x2af5318: mov    rax,r14
    0x2af531b: add    rsp,0x8
    0x2af531f: pop    rbx
    0x2af5320: pop    r12
    0x2af5322: pop    r14
    0x2af5324: pop    r15
    0x2af5326: ret
    0x2af5327: jmp    2af532b
    0x2af5329: jmp    2af532b
    0x2af532b: mov    rbx,rax
    0x2af532e: mov    rdi,r14
    0x2af5331: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2af5336: mov    rdi,rbx
    0x2af5339: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2af5290);
}

// XP2 pending 0x2af72e0
CapturedSpy::CapturedSpy(GameCore::Player::CapturedSpy &&) {
    /* XP2 assembly
    0x2af72e0: mov    eax,DWORD PTR [rsi+0x10]
    0x2af72e3: mov    DWORD PTR [rdi+0x10],eax
    0x2af72e6: movups xmm0,XMMWORD PTR [rsi]
    0x2af72e9: movups XMMWORD PTR [rdi],xmm0
    0x2af72ec: add    rdi,0x18
    0x2af72f0: add    rsi,0x18
    0x2af72f4: jmp    1e6e2e0 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    */
    xp2::unimplemented(0x2af72e0);
}

// XP2 pending 0x2af7490
GameCore::Player::CapturedSpy & CapturedSpy::operator=(GameCore::Player::CapturedSpy &&) {
    /* XP2 assembly
    0x2af7490: push   rbx
    0x2af7491: mov    rbx,rdi
    0x2af7494: mov    eax,DWORD PTR [rsi+0x10]
    0x2af7497: mov    DWORD PTR [rbx+0x10],eax
    0x2af749a: movups xmm0,XMMWORD PTR [rsi]
    0x2af749d: movups XMMWORD PTR [rbx],xmm0
    0x2af74a0: lea    rdi,[rbx+0x18]
    0x2af74a4: add    rsi,0x18
    0x2af74a8: call   1f055d0 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2af74ad: mov    rax,rbx
    0x2af74b0: pop    rbx
    0x2af74b1: ret
    */
    xp2::unimplemented(0x2af7490);
}

// XP2 pending 0x2afe230
GameCore::Player::CapturedSpy & CapturedSpy::operator=(const GameCore::Player::CapturedSpy &) {
    /* XP2 assembly
    0x2afe230: push   rbx
    0x2afe231: mov    rbx,rdi
    0x2afe234: mov    eax,DWORD PTR [rsi+0x10]
    0x2afe237: mov    DWORD PTR [rbx+0x10],eax
    0x2afe23a: movups xmm0,XMMWORD PTR [rsi]
    0x2afe23d: movups XMMWORD PTR [rbx],xmm0
    0x2afe240: lea    rdi,[rbx+0x18]
    0x2afe244: add    rsi,0x18
    0x2afe248: call   1f4f580 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2afe24d: mov    rax,rbx
    0x2afe250: pop    rbx
    0x2afe251: ret
    */
    xp2::unimplemented(0x2afe230);
}

// XP2 pending 0x2afe2f0
CapturedSpy::CapturedSpy(const GameCore::Player::CapturedSpy &) {
    /* XP2 assembly
    0x2afe2f0: mov    eax,DWORD PTR [rsi+0x10]
    0x2afe2f3: mov    DWORD PTR [rdi+0x10],eax
    0x2afe2f6: movups xmm0,XMMWORD PTR [rsi]
    0x2afe2f9: movups XMMWORD PTR [rdi],xmm0
    0x2afe2fc: add    rdi,0x18
    0x2afe300: add    rsi,0x18
    0x2afe304: jmp    1f93310 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    */
    xp2::unimplemented(0x2afe2f0);
}

} // namespace xp2::GameCore::Player
