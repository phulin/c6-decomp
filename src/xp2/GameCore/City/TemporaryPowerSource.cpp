#include "xp2/GameCore/City/TemporaryPowerSource.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x28b7250
GameCore::City::TemporaryPowerSource & TemporaryPowerSource::operator=(const GameCore::City::TemporaryPowerSource &) {
    /* XP2 assembly
    0x28b7250: push   r14
    0x28b7252: push   rbx
    0x28b7253: push   rax
    0x28b7254: mov    rbx,rsi
    0x28b7257: mov    r14,rdi
    0x28b725a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28b725f: mov    eax,DWORD PTR [rbx+0x4]
    0x28b7262: mov    DWORD PTR [r14+0x4],eax
    0x28b7266: lea    rdi,[r14+0x8]
    0x28b726a: add    rbx,0x8
    0x28b726e: mov    rsi,rbx
    0x28b7271: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x28b7276: mov    rax,r14
    0x28b7279: add    rsp,0x8
    0x28b727d: pop    rbx
    0x28b727e: pop    r14
    0x28b7280: ret
    */
    xp2::unimplemented(0x28b7250);
}

// XP2 pending 0x28b7380
TemporaryPowerSource::TemporaryPowerSource(const GameCore::City::TemporaryPowerSource &) {
    /* XP2 assembly
    0x28b7380: push   r14
    0x28b7382: push   rbx
    0x28b7383: push   rax
    0x28b7384: mov    r14,rsi
    0x28b7387: mov    rbx,rdi
    0x28b738a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28b738f: mov    eax,DWORD PTR [r14+0x4]
    0x28b7393: mov    DWORD PTR [rbx+0x4],eax
    0x28b7396: add    rbx,0x8
    0x28b739a: add    r14,0x8
    0x28b739e: mov    rdi,rbx
    0x28b73a1: mov    rsi,r14
    0x28b73a4: add    rsp,0x8
    0x28b73a8: pop    rbx
    0x28b73a9: pop    r14
    0x28b73ab: jmp    1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    */
    xp2::unimplemented(0x28b7380);
}

// XP2 pending 0x28c0570
xp2::Type<"AutoVariableString"> TemporaryPowerSource::toString() const {
    /* XP2 assembly
    0x28c0570: push   rbp
    0x28c0571: push   r15
    0x28c0573: push   r14
    0x28c0575: push   rbx
    0x28c0576: push   rax
    0x28c0577: mov    rbx,rsi
    0x28c057a: mov    r14,rdi
    0x28c057d: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x28c0582: mov    esi,0x80
    0x28c0587: mov    rdi,r14
    0x28c058a: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x28c058f: mov    rdi,rbx
    0x28c0592: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x28c0597: cvtss2sd xmm0,xmm0
    0x28c059b: movsd  QWORD PTR [rsp],xmm0
    0x28c05a0: mov    r15d,DWORD PTR [rbx+0x4]
    0x28c05a4: add    rbx,0x8
    0x28c05a8: mov    rdi,rbx
    0x28c05ab: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x28c05b0: mov    ebp,eax
    0x28c05b2: mov    rdi,rbx
    0x28c05b5: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x28c05ba: mov    ebx,eax
    0x28c05bc: lea    rsi,[rip+0x6642d4]        # 2f24897 <Serialization::CurrentVersion+0x1af>
    0x28c05c3: mov    al,0x1
    0x28c05c5: mov    rdi,r14
    0x28c05c8: movsd  xmm0,QWORD PTR [rsp]
    0x28c05cd: mov    edx,r15d
    0x28c05d0: mov    ecx,ebp
    0x28c05d2: mov    r8d,ebx
    0x28c05d5: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x28c05da: mov    rax,r14
    0x28c05dd: add    rsp,0x8
    0x28c05e1: pop    rbx
    0x28c05e2: pop    r14
    0x28c05e4: pop    r15
    0x28c05e6: pop    rbp
    0x28c05e7: ret
    0x28c05e8: mov    rbx,rax
    0x28c05eb: mov    rdi,r14
    0x28c05ee: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28c05f3: mov    rdi,rbx
    0x28c05f6: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x28c0570);
}

// XP2 pending 0x28c10a0
TemporaryPowerSource::TemporaryPowerSource(GameCore::City::TemporaryPowerSource &&) {
    /* XP2 assembly
    0x28c10a0: push   r14
    0x28c10a2: push   rbx
    0x28c10a3: push   rax
    0x28c10a4: mov    r14,rsi
    0x28c10a7: mov    rbx,rdi
    0x28c10aa: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28c10af: mov    eax,DWORD PTR [r14+0x4]
    0x28c10b3: mov    DWORD PTR [rbx+0x4],eax
    0x28c10b6: add    rbx,0x8
    0x28c10ba: add    r14,0x8
    0x28c10be: mov    rdi,rbx
    0x28c10c1: mov    rsi,r14
    0x28c10c4: add    rsp,0x8
    0x28c10c8: pop    rbx
    0x28c10c9: pop    r14
    0x28c10cb: jmp    1edb740 <GameCore::Player::CityID::CityID(GameCore::Player::CityID&&)@plt>
    */
    xp2::unimplemented(0x28c10a0);
}

// XP2 pending 0x28c1240
GameCore::City::TemporaryPowerSource & TemporaryPowerSource::operator=(GameCore::City::TemporaryPowerSource &&) {
    /* XP2 assembly
    0x28c1240: push   r14
    0x28c1242: push   rbx
    0x28c1243: push   rax
    0x28c1244: mov    rbx,rsi
    0x28c1247: mov    r14,rdi
    0x28c124a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28c124f: mov    eax,DWORD PTR [rbx+0x4]
    0x28c1252: mov    DWORD PTR [r14+0x4],eax
    0x28c1256: lea    rdi,[r14+0x8]
    0x28c125a: add    rbx,0x8
    0x28c125e: mov    rsi,rbx
    0x28c1261: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x28c1266: mov    rax,r14
    0x28c1269: add    rsp,0x8
    0x28c126d: pop    rbx
    0x28c126e: pop    r14
    0x28c1270: ret
    */
    xp2::unimplemented(0x28c1240);
}

} // namespace xp2::GameCore::City
