#include "xp2/GameCore/AI/UnitEfficiencyInfo.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x1ff8680
UnitEfficiencyInfo::~UnitEfficiencyInfo() {
    /* XP2 assembly
    0x1ff8680: add    rdi,0x38
    0x1ff8684: jmp    1f368e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x1ff8680);
}

// XP2 pending 0x1ffb0c0
UnitEfficiencyInfo::UnitEfficiencyInfo(GameCore::AI::UnitEfficiencyInfo &&) {
    /* XP2 assembly
    0x1ffb0c0: push   r15
    0x1ffb0c2: push   r14
    0x1ffb0c4: push   rbx
    0x1ffb0c5: mov    r15,rsi
    0x1ffb0c8: mov    rbx,rdi
    0x1ffb0cb: movups xmm0,XMMWORD PTR [r15]
    0x1ffb0cf: movups xmm1,XMMWORD PTR [r15+0x10]
    0x1ffb0d4: movups xmm2,XMMWORD PTR [r15+0x1c]
    0x1ffb0d9: movups XMMWORD PTR [rbx+0x1c],xmm2
    0x1ffb0dd: movups XMMWORD PTR [rbx+0x10],xmm1
    0x1ffb0e1: movups XMMWORD PTR [rbx],xmm0
    0x1ffb0e4: lea    rdi,[rbx+0x2c]
    0x1ffb0e8: lea    rsi,[r15+0x2c]
    0x1ffb0ec: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1ffb0f1: lea    rdi,[rbx+0x30]
    0x1ffb0f5: lea    rsi,[r15+0x30]
    0x1ffb0f9: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1ffb0fe: lea    r14,[rbx+0x38]
    0x1ffb102: lea    rsi,[r15+0x38]
    0x1ffb106: mov    rdi,r14
    0x1ffb109: call   1f460d0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::Vector(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >&&)@plt>
    0x1ffb10e: add    rbx,0x160
    0x1ffb115: add    r15,0x160
    0x1ffb11c: mov    rdi,rbx
    0x1ffb11f: mov    rsi,r15
    0x1ffb122: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1ffb127: pop    rbx
    0x1ffb128: pop    r14
    0x1ffb12a: pop    r15
    0x1ffb12c: ret
    0x1ffb12d: mov    rbx,rax
    0x1ffb130: mov    rdi,r14
    0x1ffb133: call   1f368e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::~Vector()@plt>
    0x1ffb138: mov    rdi,rbx
    0x1ffb13b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x1ffb0c0);
}

// XP2 pending 0x1ffb550
UnitEfficiencyInfo::UnitEfficiencyInfo() {
    /* XP2 assembly
    0x1ffb550: push   rbx
    0x1ffb551: mov    rbx,rdi
    0x1ffb554: mov    DWORD PTR [rbx],0xffffffff
    0x1ffb55a: mov    BYTE PTR [rbx+0x8],0x0
    0x1ffb55e: movabs rax,0xffffffff00000000
    0x1ffb568: mov    QWORD PTR [rbx+0x20],rax
    0x1ffb56c: mov    DWORD PTR [rbx+0x28],0x0
    0x1ffb573: lea    rdi,[rbx+0x2c]
    0x1ffb577: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x1ffb57c: lea    rdi,[rbx+0x30]
    0x1ffb580: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x1ffb585: lea    rdi,[rbx+0x38]
    0x1ffb589: call   1e00760 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::Vector()@plt>
    0x1ffb58e: add    rbx,0x160
    0x1ffb595: mov    rdi,rbx
    0x1ffb598: pop    rbx
    0x1ffb599: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x1ffb550);
}

// XP2 pending 0x2134660
UnitEfficiencyInfo::UnitEfficiencyInfo(const GameCore::AI::UnitEfficiencyInfo &) {
    /* XP2 assembly
    0x2134660: push   r15
    0x2134662: push   r14
    0x2134664: push   rbx
    0x2134665: mov    r15,rsi
    0x2134668: mov    rbx,rdi
    0x213466b: movups xmm0,XMMWORD PTR [r15]
    0x213466f: movups xmm1,XMMWORD PTR [r15+0x10]
    0x2134674: movups xmm2,XMMWORD PTR [r15+0x1c]
    0x2134679: movups XMMWORD PTR [rbx+0x1c],xmm2
    0x213467d: movups XMMWORD PTR [rbx+0x10],xmm1
    0x2134681: movups XMMWORD PTR [rbx],xmm0
    0x2134684: lea    rdi,[rbx+0x2c]
    0x2134688: lea    rsi,[r15+0x2c]
    0x213468c: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2134691: lea    rdi,[rbx+0x30]
    0x2134695: lea    rsi,[r15+0x30]
    0x2134699: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x213469e: lea    r14,[rbx+0x38]
    0x21346a2: lea    rsi,[r15+0x38]
    0x21346a6: mov    rdi,r14
    0x21346a9: call   1fa0040 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::Vector(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> > const&)@plt>
    0x21346ae: add    rbx,0x160
    0x21346b5: add    r15,0x160
    0x21346bc: mov    rdi,rbx
    0x21346bf: mov    rsi,r15
    0x21346c2: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21346c7: pop    rbx
    0x21346c8: pop    r14
    0x21346ca: pop    r15
    0x21346cc: ret
    0x21346cd: mov    rbx,rax
    0x21346d0: mov    rdi,r14
    0x21346d3: call   1f368e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::~Vector()@plt>
    0x21346d8: mov    rdi,rbx
    0x21346db: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2134660);
}

// XP2 pending 0x21c2090
GameCore::AI::UnitEfficiencyInfo & UnitEfficiencyInfo::operator=(GameCore::AI::UnitEfficiencyInfo &&) {
    /* XP2 assembly
    0x21c2090: push   r14
    0x21c2092: push   rbx
    0x21c2093: push   rax
    0x21c2094: mov    rbx,rsi
    0x21c2097: mov    r14,rdi
    0x21c209a: movups xmm0,XMMWORD PTR [rbx]
    0x21c209d: movups xmm1,XMMWORD PTR [rbx+0x10]
    0x21c20a1: movups xmm2,XMMWORD PTR [rbx+0x1c]
    0x21c20a5: movups XMMWORD PTR [r14+0x1c],xmm2
    0x21c20aa: movups XMMWORD PTR [r14+0x10],xmm1
    0x21c20af: movups XMMWORD PTR [r14],xmm0
    0x21c20b3: lea    rdi,[r14+0x2c]
    0x21c20b7: lea    rsi,[rbx+0x2c]
    0x21c20bb: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21c20c0: lea    rdi,[r14+0x30]
    0x21c20c4: lea    rsi,[rbx+0x30]
    0x21c20c8: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21c20cd: lea    rdi,[r14+0x38]
    0x21c20d1: lea    rsi,[rbx+0x38]
    0x21c20d5: call   1e36b20 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::operator=(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >&&)@plt>
    0x21c20da: lea    rdi,[r14+0x160]
    0x21c20e1: add    rbx,0x160
    0x21c20e8: mov    rsi,rbx
    0x21c20eb: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21c20f0: mov    rax,r14
    0x21c20f3: add    rsp,0x8
    0x21c20f7: pop    rbx
    0x21c20f8: pop    r14
    0x21c20fa: ret
    */
    xp2::unimplemented(0x21c2090);
}

// XP2 pending 0x21c2b10
GameCore::AI::UnitEfficiencyInfo & UnitEfficiencyInfo::operator=(const GameCore::AI::UnitEfficiencyInfo &) {
    /* XP2 assembly
    0x21c2b10: push   r14
    0x21c2b12: push   rbx
    0x21c2b13: push   rax
    0x21c2b14: mov    rbx,rsi
    0x21c2b17: mov    r14,rdi
    0x21c2b1a: movups xmm0,XMMWORD PTR [rbx]
    0x21c2b1d: movups xmm1,XMMWORD PTR [rbx+0x10]
    0x21c2b21: movups xmm2,XMMWORD PTR [rbx+0x1c]
    0x21c2b25: movups XMMWORD PTR [r14+0x1c],xmm2
    0x21c2b2a: movups XMMWORD PTR [r14+0x10],xmm1
    0x21c2b2f: movups XMMWORD PTR [r14],xmm0
    0x21c2b33: lea    rdi,[r14+0x2c]
    0x21c2b37: lea    rsi,[rbx+0x2c]
    0x21c2b3b: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21c2b40: lea    rdi,[r14+0x30]
    0x21c2b44: lea    rsi,[rbx+0x30]
    0x21c2b48: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21c2b4d: lea    rdi,[r14+0x38]
    0x21c2b51: lea    rsi,[rbx+0x38]
    0x21c2b55: call   1e74980 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> >::operator=(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::DefaultInline<FixedPointT<8u>, 64u, 1u, 0u> > const&)@plt>
    0x21c2b5a: lea    rdi,[r14+0x160]
    0x21c2b61: add    rbx,0x160
    0x21c2b68: mov    rsi,rbx
    0x21c2b6b: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21c2b70: mov    rax,r14
    0x21c2b73: add    rsp,0x8
    0x21c2b77: pop    rbx
    0x21c2b78: pop    r14
    0x21c2b7a: ret
    */
    xp2::unimplemented(0x21c2b10);
}

} // namespace xp2::GameCore::AI
