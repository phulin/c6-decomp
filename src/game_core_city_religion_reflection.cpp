
#if 0 // XP2 scaffold
// GameCore::CityReligion::Reflection::CityReligiousPressure
// XP2 pending 0x271fbc0
GameCore::CityReligion::Reflection::CityReligiousPressure::CityReligiousPressure() {
    /* XP2 assembly
    0x271fbc0: push   rbx
    0x271fbc1: mov    rbx,rdi
    0x271fbc4: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x271fbc9: lea    rdi,[rbx+0xc]
    0x271fbcd: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x271fbd2: lea    rdi,[rbx+0x10]
    0x271fbd6: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x271fbdb: add    rbx,0x14
    0x271fbdf: mov    rdi,rbx
    0x271fbe2: pop    rbx
    0x271fbe3: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x271fbc0";
}
// XP2 pending 0x2720070
GameCore::CityReligion::Reflection::CityReligiousPressure & GameCore::CityReligion::Reflection::CityReligiousPressure::operator=(const GameCore::CityReligion::Reflection::CityReligiousPressure &) {
    /* XP2 assembly
    0x2720070: push   r14
    0x2720072: push   rbx
    0x2720073: push   rax
    0x2720074: mov    rbx,rsi
    0x2720077: mov    r14,rdi
    0x272007a: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x272007f: mov    eax,DWORD PTR [rbx+0x8]
    0x2720082: mov    DWORD PTR [r14+0x8],eax
    0x2720086: lea    rdi,[r14+0xc]
    0x272008a: lea    rsi,[rbx+0xc]
    0x272008e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2720093: lea    rdi,[r14+0x10]
    0x2720097: lea    rsi,[rbx+0x10]
    0x272009b: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x27200a0: lea    rdi,[r14+0x14]
    0x27200a4: add    rbx,0x14
    0x27200a8: mov    rsi,rbx
    0x27200ab: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x27200b0: mov    rax,r14
    0x27200b3: add    rsp,0x8
    0x27200b7: pop    rbx
    0x27200b8: pop    r14
    0x27200ba: ret
    */
    throw "TODO: reconstruct 0x2720070";
}
// XP2 pending 0x27201b0
GameCore::CityReligion::Reflection::CityReligiousPressure::CityReligiousPressure(const GameCore::CityReligion::Reflection::CityReligiousPressure &) {
    /* XP2 assembly
    0x27201b0: push   r14
    0x27201b2: push   rbx
    0x27201b3: push   rax
    0x27201b4: mov    r14,rsi
    0x27201b7: mov    rbx,rdi
    0x27201ba: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x27201bf: mov    eax,DWORD PTR [r14+0x8]
    0x27201c3: mov    DWORD PTR [rbx+0x8],eax
    0x27201c6: lea    rdi,[rbx+0xc]
    0x27201ca: lea    rsi,[r14+0xc]
    0x27201ce: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x27201d3: lea    rdi,[rbx+0x10]
    0x27201d7: lea    rsi,[r14+0x10]
    0x27201db: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x27201e0: add    rbx,0x14
    0x27201e4: add    r14,0x14
    0x27201e8: mov    rdi,rbx
    0x27201eb: mov    rsi,r14
    0x27201ee: add    rsp,0x8
    0x27201f2: pop    rbx
    0x27201f3: pop    r14
    0x27201f5: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x27201b0";
}
// XP2 pending 0x2720980
GameCore::CityReligion::Reflection::CityReligiousPressure::CityReligiousPressure(GameCore::CityReligion::Reflection::CityReligiousPressure &&) {
    /* XP2 assembly
    0x2720980: push   r14
    0x2720982: push   rbx
    0x2720983: push   rax
    0x2720984: mov    r14,rsi
    0x2720987: mov    rbx,rdi
    0x272098a: call   1edb740 <GameCore::Player::CityID::CityID(GameCore::Player::CityID&&)@plt>
    0x272098f: mov    eax,DWORD PTR [r14+0x8]
    0x2720993: mov    DWORD PTR [rbx+0x8],eax
    0x2720996: lea    rdi,[rbx+0xc]
    0x272099a: lea    rsi,[r14+0xc]
    0x272099e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x27209a3: lea    rdi,[rbx+0x10]
    0x27209a7: lea    rsi,[r14+0x10]
    0x27209ab: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x27209b0: add    rbx,0x14
    0x27209b4: add    r14,0x14
    0x27209b8: mov    rdi,rbx
    0x27209bb: mov    rsi,r14
    0x27209be: add    rsp,0x8
    0x27209c2: pop    rbx
    0x27209c3: pop    r14
    0x27209c5: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x2720980";
}
// XP2 pending 0x2720ad0
GameCore::CityReligion::Reflection::CityReligiousPressure & GameCore::CityReligion::Reflection::CityReligiousPressure::operator=(GameCore::CityReligion::Reflection::CityReligiousPressure &&) {
    /* XP2 assembly
    0x2720ad0: push   r14
    0x2720ad2: push   rbx
    0x2720ad3: push   rax
    0x2720ad4: mov    rbx,rsi
    0x2720ad7: mov    r14,rdi
    0x2720ada: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x2720adf: mov    eax,DWORD PTR [rbx+0x8]
    0x2720ae2: mov    DWORD PTR [r14+0x8],eax
    0x2720ae6: lea    rdi,[r14+0xc]
    0x2720aea: lea    rsi,[rbx+0xc]
    0x2720aee: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2720af3: lea    rdi,[r14+0x10]
    0x2720af7: lea    rsi,[rbx+0x10]
    0x2720afb: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2720b00: lea    rdi,[r14+0x14]
    0x2720b04: add    rbx,0x14
    0x2720b08: mov    rsi,rbx
    0x2720b0b: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2720b10: mov    rax,r14
    0x2720b13: add    rsp,0x8
    0x2720b17: pop    rbx
    0x2720b18: pop    r14
    0x2720b1a: ret
    */
    throw "TODO: reconstruct 0x2720ad0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::CityReligion::Reflection::ReligionInCity1
// XP2 pending 0x271fb30
GameCore::CityReligion::Reflection::ReligionInCity1::ReligionInCity1() {
    /* XP2 assembly
    0x271fb30: add    rdi,0x8
    0x271fb34: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x271fb30";
}
// XP2 pending 0x27203b0
GameCore::CityReligion::Reflection::ReligionInCity1 & GameCore::CityReligion::Reflection::ReligionInCity1::operator=(const GameCore::CityReligion::Reflection::ReligionInCity1 &) {
    /* XP2 assembly
    0x27203b0: push   rbx
    0x27203b1: mov    rbx,rdi
    0x27203b4: mov    rax,QWORD PTR [rsi]
    0x27203b7: mov    QWORD PTR [rbx],rax
    0x27203ba: lea    rdi,[rbx+0x8]
    0x27203be: add    rsi,0x8
    0x27203c2: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x27203c7: mov    rax,rbx
    0x27203ca: pop    rbx
    0x27203cb: ret
    */
    throw "TODO: reconstruct 0x27203b0";
}
// XP2 pending 0x27204c0
GameCore::CityReligion::Reflection::ReligionInCity1::ReligionInCity1(const GameCore::CityReligion::Reflection::ReligionInCity1 &) {
    /* XP2 assembly
    0x27204c0: mov    rax,QWORD PTR [rsi]
    0x27204c3: mov    QWORD PTR [rdi],rax
    0x27204c6: add    rdi,0x8
    0x27204ca: add    rsi,0x8
    0x27204ce: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x27204c0";
}
// XP2 pending 0x2720620
GameCore::CityReligion::Reflection::ReligionInCity1::ReligionInCity1(GameCore::CityReligion::Reflection::ReligionInCity1 &&) {
    /* XP2 assembly
    0x2720620: mov    rax,QWORD PTR [rsi]
    0x2720623: mov    QWORD PTR [rdi],rax
    0x2720626: add    rdi,0x8
    0x272062a: add    rsi,0x8
    0x272062e: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x2720620";
}
// XP2 pending 0x2720740
GameCore::CityReligion::Reflection::ReligionInCity1 & GameCore::CityReligion::Reflection::ReligionInCity1::operator=(GameCore::CityReligion::Reflection::ReligionInCity1 &&) {
    /* XP2 assembly
    0x2720740: push   rbx
    0x2720741: mov    rbx,rdi
    0x2720744: mov    rax,QWORD PTR [rsi]
    0x2720747: mov    QWORD PTR [rbx],rax
    0x272074a: lea    rdi,[rbx+0x8]
    0x272074e: add    rsi,0x8
    0x2720752: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2720757: mov    rax,rbx
    0x272075a: pop    rbx
    0x272075b: ret
    */
    throw "TODO: reconstruct 0x2720740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::CityReligion::Reflection::Variants1
// XP2 pending 0x2718120
GameCore::CityReligion::Reflection::Variants1::Variants1() {
    /* XP2 assembly
    0x2718120: add    rdi,0x8
    0x2718124: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x2718120";
}
// XP2 pending 0x271fd90
GameCore::CityReligion::Reflection::Variants1 & GameCore::CityReligion::Reflection::Variants1::operator=(const GameCore::CityReligion::Reflection::Variants1 &) {
    /* XP2 assembly
    0x271fd90: push   r14
    0x271fd92: push   rbx
    0x271fd93: push   rax
    0x271fd94: mov    r14,rsi
    0x271fd97: mov    rbx,rdi
    0x271fd9a: mov    rax,QWORD PTR [r14]
    0x271fd9d: mov    QWORD PTR [rbx],rax
    0x271fda0: lea    rdi,[rbx+0x8]
    0x271fda4: lea    rsi,[r14+0x8]
    0x271fda8: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271fdad: mov    rax,QWORD PTR [r14+0xc]
    0x271fdb1: mov    QWORD PTR [rbx+0xc],rax
    0x271fdb5: mov    rax,rbx
    0x271fdb8: add    rsp,0x8
    0x271fdbc: pop    rbx
    0x271fdbd: pop    r14
    0x271fdbf: ret
    */
    throw "TODO: reconstruct 0x271fd90";
}
#endif // XP2 scaffold
