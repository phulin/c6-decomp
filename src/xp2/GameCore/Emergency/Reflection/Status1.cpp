#include "xp2/GameCore/Emergency/Reflection/Status1.hpp"

namespace xp2::GameCore::Emergency::Reflection {

// XP2 pending 0x2729790
Status1::~Status1() {
    /* XP2 assembly
    0x2729790: push   rbx
    0x2729791: mov    rbx,rdi
    0x2729794: lea    rdi,[rbx+0x30]
    0x2729798: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272979d: lea    rdi,[rbx+0x18]
    0x27297a1: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27297a6: mov    rdi,rbx
    0x27297a9: pop    rbx
    0x27297aa: jmp    1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2729790);
}

// XP2 pending 0x272abb0
Status1::Status1(GameCore::Emergency::Reflection::Status1 &&) {
    /* XP2 assembly
    0x272abb0: push   r15
    0x272abb2: push   r14
    0x272abb4: push   rbx
    0x272abb5: mov    rbx,rsi
    0x272abb8: mov    r14,rdi
    0x272abbb: call   1fb1700 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x272abc0: lea    r15,[r14+0x18]
    0x272abc4: lea    rsi,[rbx+0x18]
    0x272abc8: mov    rdi,r15
    0x272abcb: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x272abd0: lea    rdi,[r14+0x30]
    0x272abd4: lea    rsi,[rbx+0x30]
    0x272abd8: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x272abdd: mov    rax,QWORD PTR [rbx+0x48]
    0x272abe1: mov    QWORD PTR [r14+0x48],rax
    0x272abe5: pop    rbx
    0x272abe6: pop    r14
    0x272abe8: pop    r15
    0x272abea: ret
    0x272abeb: mov    rbx,rax
    0x272abee: mov    rdi,r15
    0x272abf1: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272abf6: jmp    272abfb
    0x272abf8: mov    rbx,rax
    0x272abfb: mov    rdi,r14
    0x272abfe: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272ac03: mov    rdi,rbx
    0x272ac06: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x272abb0);
}

// XP2 pending 0x272b710
Status1::Status1(const GameCore::Emergency::Reflection::Status1 &) {
    /* XP2 assembly
    0x272b710: push   r15
    0x272b712: push   r14
    0x272b714: push   rbx
    0x272b715: mov    rbx,rsi
    0x272b718: mov    r14,rdi
    0x272b71b: call   1f1a6b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x272b720: lea    r15,[r14+0x18]
    0x272b724: lea    rsi,[rbx+0x18]
    0x272b728: mov    rdi,r15
    0x272b72b: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x272b730: lea    rdi,[r14+0x30]
    0x272b734: lea    rsi,[rbx+0x30]
    0x272b738: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x272b73d: mov    rax,QWORD PTR [rbx+0x48]
    0x272b741: mov    QWORD PTR [r14+0x48],rax
    0x272b745: pop    rbx
    0x272b746: pop    r14
    0x272b748: pop    r15
    0x272b74a: ret
    0x272b74b: mov    rbx,rax
    0x272b74e: mov    rdi,r15
    0x272b751: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272b756: jmp    272b75b
    0x272b758: mov    rbx,rax
    0x272b75b: mov    rdi,r14
    0x272b75e: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272b763: mov    rdi,rbx
    0x272b766: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x272b710);
}

// XP2 pending 0x272f0e0
Status1::Status1() {
    /* XP2 assembly
    0x272f0e0: push   r15
    0x272f0e2: push   r14
    0x272f0e4: push   rbx
    0x272f0e5: mov    rbx,rdi
    0x272f0e8: call   1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x272f0ed: lea    r14,[rbx+0x18]
    0x272f0f1: mov    rdi,r14
    0x272f0f4: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x272f0f9: lea    rdi,[rbx+0x30]
    0x272f0fd: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x272f102: pop    rbx
    0x272f103: pop    r14
    0x272f105: pop    r15
    0x272f107: ret
    0x272f108: mov    r15,rax
    0x272f10b: mov    rdi,r14
    0x272f10e: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272f113: jmp    272f118
    0x272f115: mov    r15,rax
    0x272f118: mov    rdi,rbx
    0x272f11b: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x272f120: mov    rdi,r15
    0x272f123: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x272f0e0);
}

// XP2 pending 0x2786150
GameCore::Emergency::Reflection::Status1 & Status1::operator=(const GameCore::Emergency::Reflection::Status1 &) {
    /* XP2 assembly
    0x2786150: push   r14
    0x2786152: push   rbx
    0x2786153: push   rax
    0x2786154: mov    r14,rsi
    0x2786157: mov    rbx,rdi
    0x278615a: call   1ef5aa0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x278615f: lea    rdi,[rbx+0x18]
    0x2786163: lea    rsi,[r14+0x18]
    0x2786167: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x278616c: lea    rdi,[rbx+0x30]
    0x2786170: lea    rsi,[r14+0x30]
    0x2786174: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2786179: mov    rax,QWORD PTR [r14+0x48]
    0x278617d: mov    QWORD PTR [rbx+0x48],rax
    0x2786181: mov    rax,rbx
    0x2786184: add    rsp,0x8
    0x2786188: pop    rbx
    0x2786189: pop    r14
    0x278618b: ret
    */
    xp2::unimplemented(0x2786150);
}

} // namespace xp2::GameCore::Emergency::Reflection
