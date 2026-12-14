#include "xp2/GameCore/Player/OffMapSpy.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2af4b60
OffMapSpy::~OffMapSpy() {
    /* XP2 assembly
    0x2af4b60: add    rdi,0x28
    0x2af4b64: jmp    1eb7f90 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2af4b60);
}

// XP2 pending 0x2af5340
xp2::Type<"AutoVariableString"> OffMapSpy::toString() const {
    /* XP2 assembly
    0x2af5340: push   r15
    0x2af5342: push   r14
    0x2af5344: push   r12
    0x2af5346: push   rbx
    0x2af5347: push   rax
    0x2af5348: mov    r15,rsi
    0x2af534b: mov    r14,rdi
    0x2af534e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2af5353: mov    esi,0x100
    0x2af5358: mov    rdi,r14
    0x2af535b: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2af5360: mov    edx,DWORD PTR [r15+0x4]
    0x2af5364: mov    ecx,DWORD PTR [r15+0x8]
    0x2af5368: mov    r8d,DWORD PTR [r15+0xc]
    0x2af536c: mov    r9d,DWORD PTR [r15+0x10]
    0x2af5370: mov    r10d,DWORD PTR [r15+0x14]
    0x2af5374: mov    ebx,DWORD PTR [r15+0x40]
    0x2af5378: lea    rsi,[rip+0x468df6]        # 2f5e175 <GameCore::INVALID_ID+0x191>
    0x2af537f: mov    eax,0x0
    0x2af5384: mov    rdi,r14
    0x2af5387: push   rbx
    0x2af5388: push   r10
    0x2af538a: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2af538f: add    rsp,0x10
    0x2af5393: add    r15,0x28
    0x2af5397: mov    rdi,r15
    0x2af539a: call   1fb7610 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2af539f: mov    rbx,rax
    0x2af53a2: mov    rdi,r15
    0x2af53a5: call   1f6a4e0 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2af53aa: mov    r15,rax
    0x2af53ad: cmp    rbx,r15
    0x2af53b0: je     2af53d8
    0x2af53b2: lea    r12,[rip+0x468dad]        # 2f5e166 <GameCore::INVALID_ID+0x182>
    0x2af53b9: nop    DWORD PTR [rax+0x0]
    0x2af53c0: mov    edx,DWORD PTR [rbx]
    0x2af53c2: xor    eax,eax
    0x2af53c4: mov    rdi,r14
    0x2af53c7: mov    rsi,r12
    0x2af53ca: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2af53cf: add    rbx,0x4
    0x2af53d3: cmp    r15,rbx
    0x2af53d6: jne    2af53c0
    0x2af53d8: mov    rax,r14
    0x2af53db: add    rsp,0x8
    0x2af53df: pop    rbx
    0x2af53e0: pop    r12
    0x2af53e2: pop    r14
    0x2af53e4: pop    r15
    0x2af53e6: ret
    0x2af53e7: jmp    2af53eb
    0x2af53e9: jmp    2af53eb
    0x2af53eb: mov    rbx,rax
    0x2af53ee: mov    rdi,r14
    0x2af53f1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2af53f6: mov    rdi,rbx
    0x2af53f9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2af5340);
}

// XP2 pending 0x2af8990
GameCore::Player::OffMapSpy & OffMapSpy::operator=(GameCore::Player::OffMapSpy &&) {
    /* XP2 assembly
    0x2af8990: push   r14
    0x2af8992: push   rbx
    0x2af8993: push   rax
    0x2af8994: mov    r14,rsi
    0x2af8997: mov    rbx,rdi
    0x2af899a: mov    rax,QWORD PTR [r14+0x10]
    0x2af899e: mov    QWORD PTR [rbx+0x10],rax
    0x2af89a2: movups xmm0,XMMWORD PTR [r14]
    0x2af89a6: movups XMMWORD PTR [rbx],xmm0
    0x2af89a9: mov    rax,QWORD PTR [r14+0x18]
    0x2af89ad: mov    QWORD PTR [rbx+0x18],rax
    0x2af89b1: mov    eax,DWORD PTR [r14+0x20]
    0x2af89b5: mov    DWORD PTR [rbx+0x20],eax
    0x2af89b8: lea    rdi,[rbx+0x28]
    0x2af89bc: lea    rsi,[r14+0x28]
    0x2af89c0: call   1f055d0 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2af89c5: mov    eax,DWORD PTR [r14+0x40]
    0x2af89c9: mov    DWORD PTR [rbx+0x40],eax
    0x2af89cc: mov    rax,rbx
    0x2af89cf: add    rsp,0x8
    0x2af89d3: pop    rbx
    0x2af89d4: pop    r14
    0x2af89d6: ret
    */
    xp2::unimplemented(0x2af8990);
}

// XP2 pending 0x2afe670
GameCore::Player::OffMapSpy & OffMapSpy::operator=(const GameCore::Player::OffMapSpy &) {
    /* XP2 assembly
    0x2afe670: push   r14
    0x2afe672: push   rbx
    0x2afe673: push   rax
    0x2afe674: mov    r14,rsi
    0x2afe677: mov    rbx,rdi
    0x2afe67a: mov    eax,DWORD PTR [r14+0x20]
    0x2afe67e: mov    DWORD PTR [rbx+0x20],eax
    0x2afe681: movups xmm0,XMMWORD PTR [r14]
    0x2afe685: movups xmm1,XMMWORD PTR [r14+0x10]
    0x2afe68a: movups XMMWORD PTR [rbx+0x10],xmm1
    0x2afe68e: movups XMMWORD PTR [rbx],xmm0
    0x2afe691: lea    rdi,[rbx+0x28]
    0x2afe695: lea    rsi,[r14+0x28]
    0x2afe699: call   1f4f580 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2afe69e: mov    eax,DWORD PTR [r14+0x40]
    0x2afe6a2: mov    DWORD PTR [rbx+0x40],eax
    0x2afe6a5: mov    rax,rbx
    0x2afe6a8: add    rsp,0x8
    0x2afe6ac: pop    rbx
    0x2afe6ad: pop    r14
    0x2afe6af: ret
    */
    xp2::unimplemented(0x2afe670);
}

} // namespace xp2::GameCore::Player
