#include "xp2/GameCore/City/ReligionInCity.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x28af4d0
ReligionInCity::ReligionInCity(const GameCore::City::ReligionInCity &) {
    /* XP2 assembly
    0x28af4d0: push   r14
    0x28af4d2: push   rbx
    0x28af4d3: push   rax
    0x28af4d4: mov    rbx,rsi
    0x28af4d7: mov    r14,rdi
    0x28af4da: mov    rax,QWORD PTR [rbx]
    0x28af4dd: mov    QWORD PTR [r14],rax
    0x28af4e0: lea    rdi,[r14+0x8]
    0x28af4e4: lea    rsi,[rbx+0x8]
    0x28af4e8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28af4ed: lea    rdi,[r14+0xc]
    0x28af4f1: lea    rsi,[rbx+0xc]
    0x28af4f5: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28af4fa: mov    al,BYTE PTR [rbx+0x10]
    0x28af4fd: mov    BYTE PTR [r14+0x10],al
    0x28af501: add    rsp,0x8
    0x28af505: pop    rbx
    0x28af506: pop    r14
    0x28af508: ret
    */
    xp2::unimplemented(0x28af4d0);
}

// XP2 pending 0x28af5c0
ReligionInCity::ReligionInCity(GameCore::City::ReligionInCity &&) {
    /* XP2 assembly
    0x28af5c0: push   r14
    0x28af5c2: push   rbx
    0x28af5c3: push   rax
    0x28af5c4: mov    rbx,rsi
    0x28af5c7: mov    r14,rdi
    0x28af5ca: mov    rax,QWORD PTR [rbx]
    0x28af5cd: mov    QWORD PTR [r14],rax
    0x28af5d0: lea    rdi,[r14+0x8]
    0x28af5d4: lea    rsi,[rbx+0x8]
    0x28af5d8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28af5dd: lea    rdi,[r14+0xc]
    0x28af5e1: lea    rsi,[rbx+0xc]
    0x28af5e5: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28af5ea: mov    al,BYTE PTR [rbx+0x10]
    0x28af5ed: mov    BYTE PTR [r14+0x10],al
    0x28af5f1: add    rsp,0x8
    0x28af5f5: pop    rbx
    0x28af5f6: pop    r14
    0x28af5f8: ret
    */
    xp2::unimplemented(0x28af5c0);
}

// XP2 pending 0x28c2b80
ReligionInCity::ReligionInCity() {
    /* XP2 assembly
    0x28c2b80: push   r14
    0x28c2b82: push   rbx
    0x28c2b83: push   rax
    0x28c2b84: mov    rbx,rdi
    0x28c2b87: lea    r14,[rbx+0x8]
    0x28c2b8b: mov    rdi,r14
    0x28c2b8e: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x28c2b93: lea    rdi,[rbx+0xc]
    0x28c2b97: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x28c2b9c: mov    eax,0xffffffff
    0x28c2ba1: mov    QWORD PTR [rbx],rax
    0x28c2ba4: xor    esi,esi
    0x28c2ba6: mov    rdi,r14
    0x28c2ba9: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x28c2bae: mov    BYTE PTR [rbx+0x10],0x0
    0x28c2bb2: add    rsp,0x8
    0x28c2bb6: pop    rbx
    0x28c2bb7: pop    r14
    0x28c2bb9: ret
    */
    xp2::unimplemented(0x28c2b80);
}

// XP2 pending 0x28c2bc0
ReligionInCity::ReligionInCity(GameCore::ReligionTypes eReligion, int iFollowers, GameCore::FixedPoint xPressure, bool bInitiationBonusPaid) {
    /* XP2 assembly
    0x28c2bc0: push   rbp
    0x28c2bc1: push   rbx
    0x28c2bc2: push   rax
    0x28c2bc3: mov    rbx,rdi
    0x28c2bc6: mov    DWORD PTR [rbx],esi
    0x28c2bc8: mov    ebp,r8d
    0x28c2bcb: mov    DWORD PTR [rbx+0x4],edx
    0x28c2bce: lea    rdi,[rbx+0x8]
    0x28c2bd2: mov    rsi,rcx
    0x28c2bd5: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28c2bda: lea    rdi,[rbx+0xc]
    0x28c2bde: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x28c2be3: mov    BYTE PTR [rbx+0x10],bpl
    0x28c2be7: add    rsp,0x8
    0x28c2beb: pop    rbx
    0x28c2bec: pop    rbp
    0x28c2bed: ret
    */
    xp2::unimplemented(0x28c2bc0);
}

} // namespace xp2::GameCore::City
