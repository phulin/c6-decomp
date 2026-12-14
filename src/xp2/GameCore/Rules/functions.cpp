#include "xp2/GameCore/Rules/functions.hpp"

namespace xp2::GameCore::Rules {

// XP2 pending 0x2bf5810
void Add(GameCore::FixedPointBufferVector * paOut, const GameCore::FixedPointBufferVector & aAdd1, const GameCore::FixedPointBufferVector & aAdd2) {
    /* XP2 assembly
    0x2bf5810: push   rbp
    0x2bf5811: push   r15
    0x2bf5813: push   r14
    0x2bf5815: push   r13
    0x2bf5817: push   r12
    0x2bf5819: push   rbx
    0x2bf581a: push   rax
    0x2bf581b: mov    r15,rdx
    0x2bf581e: mov    rbx,rsi
    0x2bf5821: mov    r14,rdi
    0x2bf5824: mov    rdi,rbx
    0x2bf5827: call   1e65870 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::size() const@plt>
    0x2bf582c: mov    ebp,eax
    0x2bf582e: mov    rdi,r15
    0x2bf5831: call   1e65870 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::size() const@plt>
    0x2bf5836: cmp    ebp,eax
    0x2bf5838: mov    rdi,r15
    0x2bf583b: cmovb  rdi,rbx
    0x2bf583f: call   1e65870 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::size() const@plt>
    0x2bf5844: mov    r12d,eax
    0x2bf5847: test   r12d,r12d
    0x2bf584a: je     2bf58bb
    0x2bf584c: mov    rdi,r14
    0x2bf584f: call   1e65870 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::size() const@plt>
    0x2bf5854: cmp    eax,r12d
    0x2bf5857: jae    2bf5864
    0x2bf5859: mov    esi,r12d
    0x2bf585c: mov    rdi,r14
    0x2bf585f: call   1efb370 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::resize(unsigned long)@plt>
    0x2bf5864: mov    rdi,rbx
    0x2bf5867: call   1f9f100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::begin() const@plt>
    0x2bf586c: mov    r13,rax
    0x2bf586f: mov    rdi,r15
    0x2bf5872: call   1f9f100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::begin() const@plt>
    0x2bf5877: mov    rbp,rax
    0x2bf587a: mov    rdi,r14
    0x2bf587d: call   1f12690 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::begin()@plt>
    0x2bf5882: mov    rbx,rax
    0x2bf5885: mov    r14,rsp
    0x2bf5888: nop    DWORD PTR [rax+rax*1+0x0]
    0x2bf5890: mov    rdi,r14
    0x2bf5893: mov    rsi,r13
    0x2bf5896: mov    rdx,rbp
    0x2bf5899: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2bf589e: mov    rdi,rbx
    0x2bf58a1: mov    rsi,r14
    0x2bf58a4: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2bf58a9: add    rbx,0x4
    0x2bf58ad: add    r13,0x4
    0x2bf58b1: add    rbp,0x4
    0x2bf58b5: add    r12d,0xffffffff
    0x2bf58b9: jne    2bf5890
    0x2bf58bb: add    rsp,0x8
    0x2bf58bf: pop    rbx
    0x2bf58c0: pop    r12
    0x2bf58c2: pop    r13
    0x2bf58c4: pop    r14
    0x2bf58c6: pop    r15
    0x2bf58c8: pop    rbp
    0x2bf58c9: ret
    */
    xp2::unimplemented(0x2bf5810);
}

} // namespace xp2::GameCore::Rules
