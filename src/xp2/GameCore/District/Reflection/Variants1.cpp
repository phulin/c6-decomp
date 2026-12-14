#include "xp2/GameCore/District/Reflection/Variants1.hpp"

namespace xp2::GameCore::District::Reflection {

// XP2 pending 0x2726780
Variants1::Variants1() {
    /* XP2 assembly
    0x2726780: add    rdi,0x28
    0x2726784: jmp    1f33080 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2726780);
}

// XP2 pending 0x27267c0
Variants1::~Variants1() {
    /* XP2 assembly
    0x27267c0: add    rdi,0x28
    0x27267c4: jmp    1f312c0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x27267c0);
}

// XP2 pending 0x2726ba0
Variants1::Variants1(GameCore::District::Reflection::Variants1 &&) {
    /* XP2 assembly
    0x2726ba0: mov    eax,DWORD PTR [rsi+0x20]
    0x2726ba3: mov    DWORD PTR [rdi+0x20],eax
    0x2726ba6: movups xmm0,XMMWORD PTR [rsi]
    0x2726ba9: movups xmm1,XMMWORD PTR [rsi+0x10]
    0x2726bad: movups XMMWORD PTR [rdi+0x10],xmm1
    0x2726bb1: movups XMMWORD PTR [rdi],xmm0
    0x2726bb4: add    rdi,0x28
    0x2726bb8: add    rsi,0x28
    0x2726bbc: jmp    1f48140 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    */
    xp2::unimplemented(0x2726ba0);
}

// XP2 pending 0x2727530
Variants1::Variants1(const GameCore::District::Reflection::Variants1 &) {
    /* XP2 assembly
    0x2727530: mov    eax,DWORD PTR [rsi+0x20]
    0x2727533: mov    DWORD PTR [rdi+0x20],eax
    0x2727536: movups xmm0,XMMWORD PTR [rsi]
    0x2727539: movups xmm1,XMMWORD PTR [rsi+0x10]
    0x272753d: movups XMMWORD PTR [rdi+0x10],xmm1
    0x2727541: movups XMMWORD PTR [rdi],xmm0
    0x2727544: add    rdi,0x28
    0x2727548: add    rsi,0x28
    0x272754c: jmp    1f42210 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    */
    xp2::unimplemented(0x2727530);
}

// XP2 pending 0x2728720
GameCore::District::Reflection::Variants1 & Variants1::operator=(const GameCore::District::Reflection::Variants1 &) {
    /* XP2 assembly
    0x2728720: push   rbx
    0x2728721: mov    rbx,rdi
    0x2728724: mov    eax,DWORD PTR [rsi+0x20]
    0x2728727: mov    DWORD PTR [rbx+0x20],eax
    0x272872a: movups xmm0,XMMWORD PTR [rsi]
    0x272872d: movups xmm1,XMMWORD PTR [rsi+0x10]
    0x2728731: movups XMMWORD PTR [rbx+0x10],xmm1
    0x2728735: movups XMMWORD PTR [rbx],xmm0
    0x2728738: lea    rdi,[rbx+0x28]
    0x272873c: add    rsi,0x28
    0x2728740: call   1e8f0f0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2728745: mov    rax,rbx
    0x2728748: pop    rbx
    0x2728749: ret
    */
    xp2::unimplemented(0x2728720);
}

} // namespace xp2::GameCore::District::Reflection
