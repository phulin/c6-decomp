#include "GameCore/AI/DealItemEval.hpp"

namespace GameCore::AI {

// XP2 pending 0x2065540
GameCore::AI::DealItemEval DealItemEval::operator+(const GameCore::AI::DealItemEval & rhs) const {
    /* XP2 assembly
    0x2065540: push   rbp
    0x2065541: push   r15
    0x2065543: push   r14
    0x2065545: push   r13
    0x2065547: push   r12
    0x2065549: push   rbx
    0x206554a: sub    rsp,0x18
    0x206554e: mov    rbp,rdx
    0x2065551: mov    r15,rsi
    0x2065554: mov    r12,rdi
    0x2065557: call   1e6cfb0 <GameCore::AI::DealItemEval::DealItemEval()@plt>
    0x206555c: lea    rbx,[r15+0x4]
    0x2065560: lea    r13,[rbp+0x4]
    0x2065564: mov    rdi,rsp
    0x2065567: mov    rsi,rbx
    0x206556a: mov    rdx,r13
    0x206556d: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2065572: lea    r14,[rsp+0x10]
    0x2065577: mov    esi,0x64
    0x206557c: mov    rdi,r14
    0x206557f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2065584: mov    rdi,rsp
    0x2065587: mov    rsi,r14
    0x206558a: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x206558f: test   al,al
    0x2065591: je     20655bc
    0x2065593: lea    r14,[rsp+0x8]
    0x2065598: mov    rdi,r14
    0x206559b: mov    rsi,rbx
    0x206559e: mov    rdx,r13
    0x20655a1: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x20655a6: lea    rdi,[r12+0x4]
    0x20655ab: mov    rsi,r14
    0x20655ae: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20655b3: mov    eax,DWORD PTR [rbp+0x8]
    0x20655b6: add    eax,DWORD PTR [r15+0x8]
    0x20655ba: jmp    20655e9
    0x20655bc: mov    rdi,rbx
    0x20655bf: mov    rsi,r13
    0x20655c2: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20655c7: lea    rdi,[r12+0x4]
    0x20655cc: test   al,al
    0x20655ce: je     20655de
    0x20655d0: mov    rsi,rbx
    0x20655d3: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20655d8: mov    eax,DWORD PTR [r15+0x8]
    0x20655dc: jmp    20655e9
    0x20655de: mov    rsi,r13
    0x20655e1: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20655e6: mov    eax,DWORD PTR [rbp+0x8]
    0x20655e9: mov    DWORD PTR [r12+0x8],eax
    0x20655ee: mov    rax,r12
    0x20655f1: add    rsp,0x18
    0x20655f5: pop    rbx
    0x20655f6: pop    r12
    0x20655f8: pop    r13
    0x20655fa: pop    r14
    0x20655fc: pop    r15
    0x20655fe: pop    rbp
    0x20655ff: ret
    */
    xp2::unimplemented(0x2065540);
}

// XP2 pending 0x2065600
bool DealItemEval::operator>(const GameCore::AI::DealItemEval & rhs) const {
    /* XP2 assembly
    0x2065600: cmp    DWORD PTR [rdi+0x8],0x3
    0x2065604: mov    ecx,DWORD PTR [rsi+0x8]
    0x2065607: jb     2065611
    0x2065609: cmp    ecx,0x3
    0x206560c: jae    2065619
    0x206560e: xor    eax,eax
    0x2065610: ret
    0x2065611: mov    al,0x1
    0x2065613: cmp    ecx,0x2
    0x2065616: jbe    2065619
    0x2065618: ret
    0x2065619: add    rdi,0x4
    0x206561d: add    rsi,0x4
    0x2065621: jmp    1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    */
    xp2::unimplemented(0x2065600);
}

} // namespace GameCore::AI
