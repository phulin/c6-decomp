#include "xp2/GameCore/AI/GameModifierAnalysis.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x1fccec0
GameModifierAnalysis::~GameModifierAnalysis() {
    /* XP2 assembly
    0x1fccec0: add    rdi,0x98
    0x1fccec7: jmp    1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x1fccec0);
}

// XP2 pending 0x1fcd340
GameCore::AI::GameModifierAnalysis & GameModifierAnalysis::operator=(const GameCore::AI::GameModifierAnalysis &) {
    /* XP2 assembly
    0x1fcd340: push   r14
    0x1fcd342: push   rbx
    0x1fcd343: push   rax
    0x1fcd344: mov    r14,rsi
    0x1fcd347: mov    rbx,rdi
    0x1fcd34a: mov    eax,DWORD PTR [r14+0x8]
    0x1fcd34e: mov    DWORD PTR [rbx+0x8],eax
    0x1fcd351: mov    rax,QWORD PTR [r14]
    0x1fcd354: mov    QWORD PTR [rbx],rax
    0x1fcd357: lea    rdi,[rbx+0x10]
    0x1fcd35b: lea    rsi,[r14+0x10]
    0x1fcd35f: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x1fcd364: movups xmm0,XMMWORD PTR [r14+0x18]
    0x1fcd369: movups xmm1,XMMWORD PTR [r14+0x28]
    0x1fcd36e: movups xmm2,XMMWORD PTR [r14+0x38]
    0x1fcd373: movups xmm3,XMMWORD PTR [r14+0x48]
    0x1fcd378: movups XMMWORD PTR [rbx+0x18],xmm0
    0x1fcd37c: movups XMMWORD PTR [rbx+0x28],xmm1
    0x1fcd380: movups XMMWORD PTR [rbx+0x38],xmm2
    0x1fcd384: movups XMMWORD PTR [rbx+0x48],xmm3
    0x1fcd388: movups xmm0,XMMWORD PTR [r14+0x58]
    0x1fcd38d: movups XMMWORD PTR [rbx+0x58],xmm0
    0x1fcd391: movups xmm0,XMMWORD PTR [r14+0x68]
    0x1fcd396: movups XMMWORD PTR [rbx+0x68],xmm0
    0x1fcd39a: movups xmm0,XMMWORD PTR [r14+0x78]
    0x1fcd39f: movups XMMWORD PTR [rbx+0x78],xmm0
    0x1fcd3a3: movups xmm0,XMMWORD PTR [r14+0x88]
    0x1fcd3ab: movups XMMWORD PTR [rbx+0x88],xmm0
    0x1fcd3b2: lea    rdi,[rbx+0x98]
    0x1fcd3b9: lea    rsi,[r14+0x98]
    0x1fcd3c0: call   1e8f5a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1fcd3c5: movups xmm0,XMMWORD PTR [r14+0xb0]
    0x1fcd3cd: movups xmm1,XMMWORD PTR [r14+0xc0]
    0x1fcd3d5: movups xmm2,XMMWORD PTR [r14+0xcc]
    0x1fcd3dd: movups XMMWORD PTR [rbx+0xb0],xmm0
    0x1fcd3e4: movups XMMWORD PTR [rbx+0xc0],xmm1
    0x1fcd3eb: movups XMMWORD PTR [rbx+0xcc],xmm2
    0x1fcd3f2: mov    rax,rbx
    0x1fcd3f5: add    rsp,0x8
    0x1fcd3f9: pop    rbx
    0x1fcd3fa: pop    r14
    0x1fcd3fc: ret
    */
    xp2::unimplemented(0x1fcd340);
}

// XP2 pending 0x20dd370
GameModifierAnalysis::GameModifierAnalysis(const GameCore::AI::GameModifierAnalysis &) {
    /* XP2 assembly
    0x20dd370: push   r14
    0x20dd372: push   rbx
    0x20dd373: push   rax
    0x20dd374: mov    rbx,rsi
    0x20dd377: mov    r14,rdi
    0x20dd37a: mov    eax,DWORD PTR [rbx+0x8]
    0x20dd37d: mov    DWORD PTR [r14+0x8],eax
    0x20dd381: mov    rax,QWORD PTR [rbx]
    0x20dd384: mov    QWORD PTR [r14],rax
    0x20dd387: lea    rdi,[r14+0x10]
    0x20dd38b: lea    rsi,[rbx+0x10]
    0x20dd38f: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x20dd394: movups xmm0,XMMWORD PTR [rbx+0x88]
    0x20dd39b: movups XMMWORD PTR [r14+0x88],xmm0
    0x20dd3a3: movups xmm0,XMMWORD PTR [rbx+0x78]
    0x20dd3a7: movups XMMWORD PTR [r14+0x78],xmm0
    0x20dd3ac: movups xmm0,XMMWORD PTR [rbx+0x68]
    0x20dd3b0: movups XMMWORD PTR [r14+0x68],xmm0
    0x20dd3b5: movups xmm0,XMMWORD PTR [rbx+0x58]
    0x20dd3b9: movups XMMWORD PTR [r14+0x58],xmm0
    0x20dd3be: movups xmm0,XMMWORD PTR [rbx+0x18]
    0x20dd3c2: movups xmm1,XMMWORD PTR [rbx+0x28]
    0x20dd3c6: movups xmm2,XMMWORD PTR [rbx+0x38]
    0x20dd3ca: movups xmm3,XMMWORD PTR [rbx+0x48]
    0x20dd3ce: movups XMMWORD PTR [r14+0x48],xmm3
    0x20dd3d3: movups XMMWORD PTR [r14+0x38],xmm2
    0x20dd3d8: movups XMMWORD PTR [r14+0x28],xmm1
    0x20dd3dd: movups XMMWORD PTR [r14+0x18],xmm0
    0x20dd3e2: lea    rdi,[r14+0x98]
    0x20dd3e9: lea    rsi,[rbx+0x98]
    0x20dd3f0: call   1e357a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x20dd3f5: movups xmm0,XMMWORD PTR [rbx+0xb0]
    0x20dd3fc: movups xmm1,XMMWORD PTR [rbx+0xc0]
    0x20dd403: movups xmm2,XMMWORD PTR [rbx+0xcc]
    0x20dd40a: movups XMMWORD PTR [r14+0xcc],xmm2
    0x20dd412: movups XMMWORD PTR [r14+0xc0],xmm1
    0x20dd41a: movups XMMWORD PTR [r14+0xb0],xmm0
    0x20dd422: add    rsp,0x8
    0x20dd426: pop    rbx
    0x20dd427: pop    r14
    0x20dd429: ret
    */
    xp2::unimplemented(0x20dd370);
}

// XP2 pending 0x20e7cc0
GameModifierAnalysis::GameModifierAnalysis() {
    /* XP2 assembly
    0x20e7cc0: push   rbx
    0x20e7cc1: mov    rbx,rdi
    0x20e7cc4: mov    QWORD PTR [rbx],0xffffffffffffffff
    0x20e7ccb: mov    DWORD PTR [rbx+0x8],0x0
    0x20e7cd2: lea    rdi,[rbx+0x10]
    0x20e7cd6: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x20e7cdb: pcmpeqd xmm0,xmm0
    0x20e7cdf: movdqu XMMWORD PTR [rbx+0x58],xmm0
    0x20e7ce4: movdqu XMMWORD PTR [rbx+0x48],xmm0
    0x20e7ce9: movdqu XMMWORD PTR [rbx+0x38],xmm0
    0x20e7cee: movdqu XMMWORD PTR [rbx+0x28],xmm0
    0x20e7cf3: movdqu XMMWORD PTR [rbx+0x18],xmm0
    0x20e7cf8: mov    QWORD PTR [rbx+0x68],0xffffffffffffffff
    0x20e7d00: pxor   xmm0,xmm0
    0x20e7d04: movdqu XMMWORD PTR [rbx+0x80],xmm0
    0x20e7d0c: lea    rdi,[rbx+0x98]
    0x20e7d13: movdqu XMMWORD PTR [rbx+0x70],xmm0
    0x20e7d18: mov    QWORD PTR [rbx+0x90],0x0
    0x20e7d23: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20e7d28: mov    BYTE PTR [rbx+0xb0],0x0
    0x20e7d2f: movabs rax,0x100000000
    0x20e7d39: mov    QWORD PTR [rbx+0xb4],rax
    0x20e7d40: pxor   xmm0,xmm0
    0x20e7d44: movdqu XMMWORD PTR [rbx+0xbc],xmm0
    0x20e7d4c: add    rbx,0xcc
    0x20e7d53: mov    rdi,rbx
    0x20e7d56: pop    rbx
    0x20e7d57: jmp    1f53b20 <GameCore::AI::CollectionIndexData::CollectionIndexData()@plt>
    */
    xp2::unimplemented(0x20e7cc0);
}

// XP2 pending 0x26c0880
GameCore::AI::GameModifierAnalysis & GameModifierAnalysis::operator=(GameCore::AI::GameModifierAnalysis &&) {
    /* XP2 assembly
    0x26c0880: push   r14
    0x26c0882: push   rbx
    0x26c0883: push   rax
    0x26c0884: mov    r14,rsi
    0x26c0887: mov    rbx,rdi
    0x26c088a: mov    eax,DWORD PTR [r14+0x8]
    0x26c088e: mov    DWORD PTR [rbx+0x8],eax
    0x26c0891: mov    rax,QWORD PTR [r14]
    0x26c0894: mov    QWORD PTR [rbx],rax
    0x26c0897: lea    rdi,[rbx+0x10]
    0x26c089b: lea    rsi,[r14+0x10]
    0x26c089f: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x26c08a4: movups xmm0,XMMWORD PTR [r14+0x18]
    0x26c08a9: movups xmm1,XMMWORD PTR [r14+0x28]
    0x26c08ae: movups xmm2,XMMWORD PTR [r14+0x38]
    0x26c08b3: movups xmm3,XMMWORD PTR [r14+0x48]
    0x26c08b8: movups XMMWORD PTR [rbx+0x18],xmm0
    0x26c08bc: movups XMMWORD PTR [rbx+0x28],xmm1
    0x26c08c0: movups XMMWORD PTR [rbx+0x38],xmm2
    0x26c08c4: movups XMMWORD PTR [rbx+0x48],xmm3
    0x26c08c8: movups xmm0,XMMWORD PTR [r14+0x58]
    0x26c08cd: movups XMMWORD PTR [rbx+0x58],xmm0
    0x26c08d1: movups xmm0,XMMWORD PTR [r14+0x68]
    0x26c08d6: movups XMMWORD PTR [rbx+0x68],xmm0
    0x26c08da: movups xmm0,XMMWORD PTR [r14+0x78]
    0x26c08df: movups XMMWORD PTR [rbx+0x78],xmm0
    0x26c08e3: movups xmm0,XMMWORD PTR [r14+0x88]
    0x26c08eb: movups XMMWORD PTR [rbx+0x88],xmm0
    0x26c08f2: lea    rdi,[rbx+0x98]
    0x26c08f9: lea    rsi,[r14+0x98]
    0x26c0900: call   1e97d60 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x26c0905: movups xmm0,XMMWORD PTR [r14+0xb0]
    0x26c090d: movups xmm1,XMMWORD PTR [r14+0xc0]
    0x26c0915: movups xmm2,XMMWORD PTR [r14+0xcc]
    0x26c091d: movups XMMWORD PTR [rbx+0xb0],xmm0
    0x26c0924: movups XMMWORD PTR [rbx+0xc0],xmm1
    0x26c092b: movups XMMWORD PTR [rbx+0xcc],xmm2
    0x26c0932: mov    rax,rbx
    0x26c0935: add    rsp,0x8
    0x26c0939: pop    rbx
    0x26c093a: pop    r14
    0x26c093c: ret
    */
    xp2::unimplemented(0x26c0880);
}

} // namespace xp2::GameCore::AI
