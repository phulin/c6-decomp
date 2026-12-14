
#if 0 // XP2 scaffold
// GameCore::City::CityReligiousPressure
// XP2 pending 0x28c53a0
GameCore::City::CityReligiousPressure::CityReligiousPressure() {
    /* XP2 assembly
    0x28c53a0: push   rbx
    0x28c53a1: mov    rbx,rdi
    0x28c53a4: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x28c53a9: lea    rdi,[rbx+0xc]
    0x28c53ad: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x28c53b2: add    rbx,0x10
    0x28c53b6: mov    rdi,rbx
    0x28c53b9: pop    rbx
    0x28c53ba: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x28c53a0";
}
// XP2 pending 0x28c5ab0
GameCore::City::CityReligiousPressure::CityReligiousPressure(const GameCore::City::CityReligiousPressure &) {
    /* XP2 assembly
    0x28c5ab0: push   r14
    0x28c5ab2: push   rbx
    0x28c5ab3: push   rax
    0x28c5ab4: mov    r14,rsi
    0x28c5ab7: mov    rbx,rdi
    0x28c5aba: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x28c5abf: mov    eax,DWORD PTR [r14+0x8]
    0x28c5ac3: mov    DWORD PTR [rbx+0x8],eax
    0x28c5ac6: lea    rdi,[rbx+0xc]
    0x28c5aca: lea    rsi,[r14+0xc]
    0x28c5ace: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28c5ad3: add    rbx,0x10
    0x28c5ad7: add    r14,0x10
    0x28c5adb: mov    rdi,rbx
    0x28c5ade: mov    rsi,r14
    0x28c5ae1: add    rsp,0x8
    0x28c5ae5: pop    rbx
    0x28c5ae6: pop    r14
    0x28c5ae8: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x28c5ab0";
}
// XP2 pending 0x28c5c10
GameCore::City::CityReligiousPressure::CityReligiousPressure(GameCore::City::CityReligiousPressure &&) {
    /* XP2 assembly
    0x28c5c10: push   r14
    0x28c5c12: push   rbx
    0x28c5c13: push   rax
    0x28c5c14: mov    r14,rsi
    0x28c5c17: mov    rbx,rdi
    0x28c5c1a: call   1edb740 <GameCore::Player::CityID::CityID(GameCore::Player::CityID&&)@plt>
    0x28c5c1f: mov    eax,DWORD PTR [r14+0x8]
    0x28c5c23: mov    DWORD PTR [rbx+0x8],eax
    0x28c5c26: lea    rdi,[rbx+0xc]
    0x28c5c2a: lea    rsi,[r14+0xc]
    0x28c5c2e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28c5c33: add    rbx,0x10
    0x28c5c37: add    r14,0x10
    0x28c5c3b: mov    rdi,rbx
    0x28c5c3e: mov    rsi,r14
    0x28c5c41: add    rsp,0x8
    0x28c5c45: pop    rbx
    0x28c5c46: pop    r14
    0x28c5c48: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x28c5c10";
}
// XP2 pending 0x28c5c60
GameCore::City::CityReligiousPressure & GameCore::City::CityReligiousPressure::operator=(const GameCore::City::CityReligiousPressure &) {
    /* XP2 assembly
    0x28c5c60: push   r14
    0x28c5c62: push   rbx
    0x28c5c63: push   rax
    0x28c5c64: mov    rbx,rsi
    0x28c5c67: mov    r14,rdi
    0x28c5c6a: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x28c5c6f: mov    eax,DWORD PTR [rbx+0x8]
    0x28c5c72: mov    DWORD PTR [r14+0x8],eax
    0x28c5c76: lea    rdi,[r14+0xc]
    0x28c5c7a: lea    rsi,[rbx+0xc]
    0x28c5c7e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28c5c83: lea    rdi,[r14+0x10]
    0x28c5c87: add    rbx,0x10
    0x28c5c8b: mov    rsi,rbx
    0x28c5c8e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28c5c93: mov    rax,r14
    0x28c5c96: add    rsp,0x8
    0x28c5c9a: pop    rbx
    0x28c5c9b: pop    r14
    0x28c5c9d: ret
    */
    throw "TODO: reconstruct 0x28c5c60";
}
// XP2 pending 0x28c5df0
GameCore::City::CityReligiousPressure & GameCore::City::CityReligiousPressure::operator=(GameCore::City::CityReligiousPressure &&) {
    /* XP2 assembly
    0x28c5df0: push   r14
    0x28c5df2: push   rbx
    0x28c5df3: push   rax
    0x28c5df4: mov    rbx,rsi
    0x28c5df7: mov    r14,rdi
    0x28c5dfa: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x28c5dff: mov    eax,DWORD PTR [rbx+0x8]
    0x28c5e02: mov    DWORD PTR [r14+0x8],eax
    0x28c5e06: lea    rdi,[r14+0xc]
    0x28c5e0a: lea    rsi,[rbx+0xc]
    0x28c5e0e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28c5e13: lea    rdi,[r14+0x10]
    0x28c5e17: add    rbx,0x10
    0x28c5e1b: mov    rsi,rbx
    0x28c5e1e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28c5e23: mov    rax,r14
    0x28c5e26: add    rsp,0x8
    0x28c5e2a: pop    rbx
    0x28c5e2b: pop    r14
    0x28c5e2d: ret
    */
    throw "TODO: reconstruct 0x28c5df0";
}
// XP2 pending 0x271fbf0
GameCore::FixedPoint GameCore::City::CityReligiousPressure::GetReligiousPressureTotal() const {
    /* XP2 assembly
    0x271fbf0: push   rbx
    0x271fbf1: mov    rbx,rdi
    0x271fbf4: lea    rax,[rsi+0xc]
    0x271fbf8: lea    rdx,[rsi+0x10]
    0x271fbfc: mov    rsi,rax
    0x271fbff: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x271fc04: mov    rax,rbx
    0x271fc07: pop    rbx
    0x271fc08: ret
    */
    throw "TODO: reconstruct 0x271fbf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::ReligionInCity
// XP2 pending 0x28af4d0
GameCore::City::ReligionInCity::ReligionInCity(const GameCore::City::ReligionInCity &) {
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
    throw "TODO: reconstruct 0x28af4d0";
}
// XP2 pending 0x28af5c0
GameCore::City::ReligionInCity::ReligionInCity(GameCore::City::ReligionInCity &&) {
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
    throw "TODO: reconstruct 0x28af5c0";
}
// XP2 pending 0x28c2b80
GameCore::City::ReligionInCity::ReligionInCity() {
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
    throw "TODO: reconstruct 0x28c2b80";
}
// XP2 pending 0x28c2bc0
GameCore::City::ReligionInCity::ReligionInCity(GameCore::ReligionTypes eReligion, int iFollowers, GameCore::FixedPoint xPressure, bool bInitiationBonusPaid) {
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
    throw "TODO: reconstruct 0x28c2bc0";
}
#endif // XP2 scaffold
