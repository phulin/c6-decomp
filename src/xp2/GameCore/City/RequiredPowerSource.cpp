#include "xp2/GameCore/City/RequiredPowerSource.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x28b7570
GameCore::City::RequiredPowerSource & RequiredPowerSource::operator=(const GameCore::City::RequiredPowerSource &) {
    /* XP2 assembly
    0x28b7570: push   r14
    0x28b7572: push   rbx
    0x28b7573: push   rax
    0x28b7574: mov    r14,rsi
    0x28b7577: mov    rbx,rdi
    0x28b757a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28b757f: mov    rax,QWORD PTR [r14+0x4]
    0x28b7583: mov    QWORD PTR [rbx+0x4],rax
    0x28b7587: mov    rax,rbx
    0x28b758a: add    rsp,0x8
    0x28b758e: pop    rbx
    0x28b758f: pop    r14
    0x28b7591: ret
    */
    xp2::unimplemented(0x28b7570);
}

// XP2 pending 0x28b7690
RequiredPowerSource::RequiredPowerSource(const GameCore::City::RequiredPowerSource &) {
    /* XP2 assembly
    0x28b7690: push   r14
    0x28b7692: push   rbx
    0x28b7693: push   rax
    0x28b7694: mov    rbx,rsi
    0x28b7697: mov    r14,rdi
    0x28b769a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28b769f: mov    rax,QWORD PTR [rbx+0x4]
    0x28b76a3: mov    QWORD PTR [r14+0x4],rax
    0x28b76a7: add    rsp,0x8
    0x28b76ab: pop    rbx
    0x28b76ac: pop    r14
    0x28b76ae: ret
    */
    xp2::unimplemented(0x28b7690);
}

// XP2 pending 0x28c0600
xp2::Type<"AutoVariableString"> RequiredPowerSource::toString() const {
    /* XP2 assembly
    0x28c0600: push   r14
    0x28c0602: push   rbx
    0x28c0603: push   rax
    0x28c0604: mov    rbx,rsi
    0x28c0607: mov    r14,rdi
    0x28c060a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x28c060f: mov    esi,0x80
    0x28c0614: mov    rdi,r14
    0x28c0617: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x28c061c: mov    rdi,rbx
    0x28c061f: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x28c0624: cvtss2sd xmm0,xmm0
    0x28c0628: mov    edx,DWORD PTR [rbx+0x4]
    0x28c062b: mov    ecx,DWORD PTR [rbx+0x8]
    0x28c062e: lea    rsi,[rip+0x6642b1]        # 2f248e6 <Serialization::CurrentVersion+0x1fe>
    0x28c0635: mov    al,0x1
    0x28c0637: mov    rdi,r14
    0x28c063a: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x28c063f: mov    rax,r14
    0x28c0642: add    rsp,0x8
    0x28c0646: pop    rbx
    0x28c0647: pop    r14
    0x28c0649: ret
    0x28c064a: mov    rbx,rax
    0x28c064d: mov    rdi,r14
    0x28c0650: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28c0655: mov    rdi,rbx
    0x28c0658: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x28c0600);
}

// XP2 pending 0x28c15d0
RequiredPowerSource::RequiredPowerSource(GameCore::City::RequiredPowerSource &&) {
    /* XP2 assembly
    0x28c15d0: push   r14
    0x28c15d2: push   rbx
    0x28c15d3: push   rax
    0x28c15d4: mov    rbx,rsi
    0x28c15d7: mov    r14,rdi
    0x28c15da: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28c15df: mov    rax,QWORD PTR [rbx+0x4]
    0x28c15e3: mov    QWORD PTR [r14+0x4],rax
    0x28c15e7: add    rsp,0x8
    0x28c15eb: pop    rbx
    0x28c15ec: pop    r14
    0x28c15ee: ret
    */
    xp2::unimplemented(0x28c15d0);
}

// XP2 pending 0x28c15f0
RequiredPowerSource::RequiredPowerSource() {
    /* XP2 assembly
    0x28c15f0: push   r14
    0x28c15f2: push   rbx
    0x28c15f3: push   rax
    0x28c15f4: mov    rbx,rdi
    0x28c15f7: mov    r14,rsp
    0x28c15fa: xor    esi,esi
    0x28c15fc: mov    rdi,r14
    0x28c15ff: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x28c1604: mov    edx,0xffffffff
    0x28c1609: mov    ecx,0xffffffff
    0x28c160e: mov    rdi,rbx
    0x28c1611: mov    rsi,r14
    0x28c1614: call   1e168e0 <GameCore::City::RequiredPowerSource::RequiredPowerSource(FixedPointT<8u>, GameCore::BuildingTypes, GameCore::ProjectTypes)@plt>
    0x28c1619: add    rsp,0x8
    0x28c161d: pop    rbx
    0x28c161e: pop    r14
    0x28c1620: ret
    */
    xp2::unimplemented(0x28c15f0);
}

// XP2 pending 0x28c1760
GameCore::City::RequiredPowerSource & RequiredPowerSource::operator=(GameCore::City::RequiredPowerSource &&) {
    /* XP2 assembly
    0x28c1760: push   r14
    0x28c1762: push   rbx
    0x28c1763: push   rax
    0x28c1764: mov    r14,rsi
    0x28c1767: mov    rbx,rdi
    0x28c176a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28c176f: mov    rax,QWORD PTR [r14+0x4]
    0x28c1773: mov    QWORD PTR [rbx+0x4],rax
    0x28c1777: mov    rax,rbx
    0x28c177a: add    rsp,0x8
    0x28c177e: pop    rbx
    0x28c177f: pop    r14
    0x28c1781: ret
    */
    xp2::unimplemented(0x28c1760);
}

} // namespace xp2::GameCore::City
