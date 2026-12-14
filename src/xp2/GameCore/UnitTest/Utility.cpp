#include "xp2/GameCore/UnitTest/Utility.hpp"

namespace xp2::GameCore::UnitTest {

// XP2 pending 0x2dcb650
void Utility::TestFixedPointMath() {
    /* XP2 assembly
    0x2dcb650: push   r15
    0x2dcb652: push   r14
    0x2dcb654: push   r13
    0x2dcb656: push   r12
    0x2dcb658: push   rbx
    0x2dcb659: sub    rsp,0x20
    0x2dcb65d: lea    r13,[rsp+0x18]
    0x2dcb662: mov    esi,0x1
    0x2dcb667: mov    rdi,r13
    0x2dcb66a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2dcb66f: lea    r14,[rsp+0x10]
    0x2dcb674: movss  xmm0,DWORD PTR [rip+0x2f5f0]        # 2dfac6c <_fini+0xc98>
    0x2dcb67c: mov    rdi,r14
    0x2dcb67f: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2dcb684: mov    esi,0x2
    0x2dcb689: mov    rdi,r13
    0x2dcb68c: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2dcb691: movss  xmm0,DWORD PTR [rip+0x5fb7f]        # 2e2b218 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x58>
    0x2dcb699: mov    rdi,r14
    0x2dcb69c: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x2dcb6a1: lea    rbx,[rsp+0x8]
    0x2dcb6a6: mov    esi,0x2
    0x2dcb6ab: mov    rdi,rbx
    0x2dcb6ae: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2dcb6b3: mov    rdi,r13
    0x2dcb6b6: mov    rsi,rbx
    0x2dcb6b9: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x2dcb6be: lea    rbx,[rsp+0x8]
    0x2dcb6c3: mov    esi,0x7
    0x2dcb6c8: mov    rdi,rbx
    0x2dcb6cb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2dcb6d0: mov    rdi,r13
    0x2dcb6d3: mov    rsi,rbx
    0x2dcb6d6: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x2dcb6db: lea    rbx,[rsp+0x8]
    0x2dcb6e0: mov    esi,0x2
    0x2dcb6e5: mov    rdi,rbx
    0x2dcb6e8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2dcb6ed: mov    rdi,r13
    0x2dcb6f0: mov    rsi,rbx
    0x2dcb6f3: call   1eeff40 <FixedPointT<8u>::operator/=(FixedPointT<8u> const&)@plt>
    0x2dcb6f8: lea    rbx,[rsp+0x8]
    0x2dcb6fd: movss  xmm0,DWORD PTR [rip+0x1cf9a3]        # 2f9b0a8 <typeinfo name for GameCore::UnitTest::TestUnitMessage+0x28>
    0x2dcb705: mov    rdi,rbx
    0x2dcb708: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2dcb70d: mov    rdi,r13
    0x2dcb710: mov    rsi,rbx
    0x2dcb713: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x2dcb718: movss  xmm0,DWORD PTR [rip+0x1cf98c]        # 2f9b0ac <typeinfo name for GameCore::UnitTest::TestUnitMessage+0x2c>
    0x2dcb720: mov    rdi,r14
    0x2dcb723: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x2dcb728: lea    r15,[rsp+0x8]
    0x2dcb72d: mov    rdi,r15
    0x2dcb730: mov    rsi,r13
    0x2dcb733: mov    rdx,r14
    0x2dcb736: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x2dcb73b: mov    rbx,rsp
    0x2dcb73e: mov    esi,0xfffffffe
    0x2dcb743: mov    rdi,rbx
    0x2dcb746: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2dcb74b: mov    rdi,r14
    0x2dcb74e: mov    rsi,rbx
    0x2dcb751: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x2dcb756: mov    rbx,rsp
    0x2dcb759: mov    rdi,rbx
    0x2dcb75c: mov    rsi,r13
    0x2dcb75f: mov    rdx,r14
    0x2dcb762: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2dcb767: mov    rdi,r15
    0x2dcb76a: mov    rsi,rbx
    0x2dcb76d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2dcb772: mov    esi,0xa
    0x2dcb777: mov    rdi,r13
    0x2dcb77a: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2dcb77f: mov    esi,0xfffffff6
    0x2dcb784: mov    rdi,r14
    0x2dcb787: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2dcb78c: mov    rdi,r13
    0x2dcb78f: mov    rsi,r14
    0x2dcb792: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2dcb797: mov    rbx,rsp
    0x2dcb79a: mov    esi,0xa
    0x2dcb79f: mov    rdi,rbx
    0x2dcb7a2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2dcb7a7: mov    rdi,r13
    0x2dcb7aa: mov    rsi,rbx
    0x2dcb7ad: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2dcb7b2: mov    esi,0xffffffd8
    0x2dcb7b7: mov    rdi,r14
    0x2dcb7ba: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2dcb7bf: mov    rdi,r13
    0x2dcb7c2: mov    rsi,r14
    0x2dcb7c5: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2dcb7ca: mov    esi,0x1f4
    0x2dcb7cf: mov    rdi,r13
    0x2dcb7d2: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2dcb7d7: mov    rbx,rsp
    0x2dcb7da: movss  xmm0,DWORD PTR [rip+0x1cf8ce]        # 2f9b0b0 <typeinfo name for GameCore::UnitTest::TestUnitMessage+0x30>
    0x2dcb7e2: mov    rdi,rbx
    0x2dcb7e5: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2dcb7ea: mov    rdi,r13
    0x2dcb7ed: mov    rsi,rbx
    0x2dcb7f0: call   1eeff40 <FixedPointT<8u>::operator/=(FixedPointT<8u> const&)@plt>
    0x2dcb7f5: mov    rbx,rsp
    0x2dcb7f8: mov    esi,0xffffffff
    0x2dcb7fd: mov    rdi,rbx
    0x2dcb800: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2dcb805: mov    rdi,r13
    0x2dcb808: mov    rsi,rbx
    0x2dcb80b: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x2dcb810: mov    esi,0x7fffff
    0x2dcb815: mov    rdi,r13
    0x2dcb818: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2dcb81d: mov    BYTE PTR [rsp+0x7],0x0
    0x2dcb822: mov    esi,0x3e8
    0x2dcb827: mov    rdi,r14
    0x2dcb82a: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2dcb82f: mov    rdi,rsp
    0x2dcb832: lea    r12,[rsp+0x7]
    0x2dcb837: mov    rsi,r13
    0x2dcb83a: mov    rdx,r14
    0x2dcb83d: mov    rcx,r12
    0x2dcb840: call   1ed99d0 <FixedPointT<8u>::AddClamped(FixedPointT<8u> const&, bool*) const@plt>
    0x2dcb845: mov    esi,0x7fffff
    0x2dcb84a: mov    rdi,r13
    0x2dcb84d: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2dcb852: mov    esi,0xfffffc18
    0x2dcb857: mov    rdi,r14
    0x2dcb85a: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2dcb85f: mov    rdi,rsp
    0x2dcb862: mov    rsi,r13
    0x2dcb865: mov    rdx,r14
    0x2dcb868: mov    rcx,r12
    0x2dcb86b: call   1ed99d0 <FixedPointT<8u>::AddClamped(FixedPointT<8u> const&, bool*) const@plt>
    0x2dcb870: mov    esi,0xff800001
    0x2dcb875: mov    rdi,r13
    0x2dcb878: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2dcb87d: mov    esi,0x3e8
    0x2dcb882: mov    rdi,r14
    0x2dcb885: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2dcb88a: mov    rdi,rsp
    0x2dcb88d: mov    rsi,r13
    0x2dcb890: mov    rdx,r14
    0x2dcb893: mov    rcx,r12
    0x2dcb896: call   1ed99d0 <FixedPointT<8u>::AddClamped(FixedPointT<8u> const&, bool*) const@plt>
    0x2dcb89b: mov    esi,0xff800001
    0x2dcb8a0: mov    rdi,r13
    0x2dcb8a3: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2dcb8a8: mov    esi,0xfffffc18
    0x2dcb8ad: mov    rdi,r14
    0x2dcb8b0: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2dcb8b5: mov    rdi,rsp
    0x2dcb8b8: mov    rsi,r13
    0x2dcb8bb: mov    rdx,r14
    0x2dcb8be: mov    rcx,r12
    0x2dcb8c1: call   1ed99d0 <FixedPointT<8u>::AddClamped(FixedPointT<8u> const&, bool*) const@plt>
    0x2dcb8c6: mov    esi,0x7fffff
    0x2dcb8cb: mov    rdi,r13
    0x2dcb8ce: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2dcb8d3: mov    esi,0x32
    0x2dcb8d8: mov    rdi,r14
    0x2dcb8db: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2dcb8e0: mov    rdi,rsp
    0x2dcb8e3: mov    rsi,r13
    0x2dcb8e6: mov    rdx,r14
    0x2dcb8e9: mov    rcx,r12
    0x2dcb8ec: call   1ea5a00 <FixedPointT<8u>::ScaleByPercentageClamped(FixedPointT<8u> const&, bool*) const@plt>
    0x2dcb8f1: mov    esi,0x7fffff
    0x2dcb8f6: mov    rdi,r13
    0x2dcb8f9: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2dcb8fe: mov    esi,0x96
    0x2dcb903: mov    rdi,r14
    0x2dcb906: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2dcb90b: mov    rbx,rsp
    0x2dcb90e: mov    rdi,rbx
    0x2dcb911: mov    rsi,r13
    0x2dcb914: mov    rdx,r14
    0x2dcb917: mov    rcx,r12
    0x2dcb91a: call   1ea5a00 <FixedPointT<8u>::ScaleByPercentageClamped(FixedPointT<8u> const&, bool*) const@plt>
    0x2dcb91f: mov    rdi,r15
    0x2dcb922: mov    rsi,rbx
    0x2dcb925: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2dcb92a: mov    esi,0x7fffff
    0x2dcb92f: mov    rdi,r13
    0x2dcb932: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2dcb937: mov    esi,0xffffff6a
    0x2dcb93c: mov    rdi,r14
    0x2dcb93f: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2dcb944: mov    rbx,rsp
    0x2dcb947: mov    rdi,rbx
    0x2dcb94a: mov    rsi,r13
    0x2dcb94d: mov    rdx,r14
    0x2dcb950: mov    rcx,r12
    0x2dcb953: call   1ea5a00 <FixedPointT<8u>::ScaleByPercentageClamped(FixedPointT<8u> const&, bool*) const@plt>
    0x2dcb958: mov    rdi,r15
    0x2dcb95b: mov    rsi,rbx
    0x2dcb95e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2dcb963: mov    esi,0x7fffff
    0x2dcb968: mov    rdi,r13
    0x2dcb96b: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2dcb970: add    rsp,0x20
    0x2dcb974: pop    rbx
    0x2dcb975: pop    r12
    0x2dcb977: pop    r13
    0x2dcb979: pop    r14
    0x2dcb97b: pop    r15
    0x2dcb97d: ret
    */
    xp2::unimplemented(0x2dcb650);
}

} // namespace xp2::GameCore::UnitTest
