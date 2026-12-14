
#if 0 // XP2 scaffold
// GameCore::City::GovernorIdentityPressure
// XP2 pending 0x2879450
GameCore::City::GovernorIdentityPressure::GovernorIdentityPressure() {
    /* XP2 assembly
    0x2879450: push   rbx
    0x2879451: mov    rbx,rdi
    0x2879454: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2879459: add    rbx,0xc
    0x287945d: mov    rdi,rbx
    0x2879460: pop    rbx
    0x2879461: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x2879450";
}
// XP2 pending 0x28794e0
GameCore::City::GovernorIdentityPressure::GovernorIdentityPressure(const GameCore::City::GovernorIdentityPressure &) {
    /* XP2 assembly
    0x28794e0: push   r14
    0x28794e2: push   rbx
    0x28794e3: push   rax
    0x28794e4: mov    r14,rsi
    0x28794e7: mov    rbx,rdi
    0x28794ea: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x28794ef: mov    eax,DWORD PTR [r14+0x8]
    0x28794f3: mov    DWORD PTR [rbx+0x8],eax
    0x28794f6: add    rbx,0xc
    0x28794fa: add    r14,0xc
    0x28794fe: mov    rdi,rbx
    0x2879501: mov    rsi,r14
    0x2879504: add    rsp,0x8
    0x2879508: pop    rbx
    0x2879509: pop    r14
    0x287950b: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x28794e0";
}
// XP2 pending 0x2879620
GameCore::City::GovernorIdentityPressure::GovernorIdentityPressure(GameCore::City::GovernorIdentityPressure &&) {
    /* XP2 assembly
    0x2879620: push   r14
    0x2879622: push   rbx
    0x2879623: push   rax
    0x2879624: mov    r14,rsi
    0x2879627: mov    rbx,rdi
    0x287962a: call   1edb740 <GameCore::Player::CityID::CityID(GameCore::Player::CityID&&)@plt>
    0x287962f: mov    eax,DWORD PTR [r14+0x8]
    0x2879633: mov    DWORD PTR [rbx+0x8],eax
    0x2879636: add    rbx,0xc
    0x287963a: add    r14,0xc
    0x287963e: mov    rdi,rbx
    0x2879641: mov    rsi,r14
    0x2879644: add    rsp,0x8
    0x2879648: pop    rbx
    0x2879649: pop    r14
    0x287964b: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x2879620";
}
// XP2 pending 0x2879660
GameCore::City::GovernorIdentityPressure & GameCore::City::GovernorIdentityPressure::operator=(const GameCore::City::GovernorIdentityPressure &) {
    /* XP2 assembly
    0x2879660: push   r14
    0x2879662: push   rbx
    0x2879663: push   rax
    0x2879664: mov    rbx,rsi
    0x2879667: mov    r14,rdi
    0x287966a: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x287966f: mov    eax,DWORD PTR [rbx+0x8]
    0x2879672: mov    DWORD PTR [r14+0x8],eax
    0x2879676: lea    rdi,[r14+0xc]
    0x287967a: add    rbx,0xc
    0x287967e: mov    rsi,rbx
    0x2879681: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2879686: mov    rax,r14
    0x2879689: add    rsp,0x8
    0x287968d: pop    rbx
    0x287968e: pop    r14
    0x2879690: ret
    */
    throw "TODO: reconstruct 0x2879660";
}
// XP2 pending 0x28797e0
GameCore::City::GovernorIdentityPressure & GameCore::City::GovernorIdentityPressure::operator=(GameCore::City::GovernorIdentityPressure &&) {
    /* XP2 assembly
    0x28797e0: push   r14
    0x28797e2: push   rbx
    0x28797e3: push   rax
    0x28797e4: mov    rbx,rsi
    0x28797e7: mov    r14,rdi
    0x28797ea: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x28797ef: mov    eax,DWORD PTR [rbx+0x8]
    0x28797f2: mov    DWORD PTR [r14+0x8],eax
    0x28797f6: lea    rdi,[r14+0xc]
    0x28797fa: add    rbx,0xc
    0x28797fe: mov    rsi,rbx
    0x2879801: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2879806: mov    rax,r14
    0x2879809: add    rsp,0x8
    0x287980d: pop    rbx
    0x287980e: pop    r14
    0x2879810: ret
    */
    throw "TODO: reconstruct 0x28797e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::GreatWorkIdentityPressure
// XP2 pending 0x2879980
GameCore::City::GreatWorkIdentityPressure::GreatWorkIdentityPressure() {
    /* XP2 assembly
    0x2879980: push   rbx
    0x2879981: mov    rbx,rdi
    0x2879984: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2879989: add    rbx,0xc
    0x287998d: mov    rdi,rbx
    0x2879990: pop    rbx
    0x2879991: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x2879980";
}
// XP2 pending 0x28799d0
GameCore::City::GreatWorkIdentityPressure::GreatWorkIdentityPressure(const GameCore::City::GreatWorkIdentityPressure &) {
    /* XP2 assembly
    0x28799d0: push   r14
    0x28799d2: push   rbx
    0x28799d3: push   rax
    0x28799d4: mov    r14,rsi
    0x28799d7: mov    rbx,rdi
    0x28799da: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x28799df: mov    eax,DWORD PTR [r14+0x8]
    0x28799e3: mov    DWORD PTR [rbx+0x8],eax
    0x28799e6: add    rbx,0xc
    0x28799ea: add    r14,0xc
    0x28799ee: mov    rdi,rbx
    0x28799f1: mov    rsi,r14
    0x28799f4: add    rsp,0x8
    0x28799f8: pop    rbx
    0x28799f9: pop    r14
    0x28799fb: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x28799d0";
}
// XP2 pending 0x2879b10
GameCore::City::GreatWorkIdentityPressure::GreatWorkIdentityPressure(GameCore::City::GreatWorkIdentityPressure &&) {
    /* XP2 assembly
    0x2879b10: push   r14
    0x2879b12: push   rbx
    0x2879b13: push   rax
    0x2879b14: mov    r14,rsi
    0x2879b17: mov    rbx,rdi
    0x2879b1a: call   1edb740 <GameCore::Player::CityID::CityID(GameCore::Player::CityID&&)@plt>
    0x2879b1f: mov    eax,DWORD PTR [r14+0x8]
    0x2879b23: mov    DWORD PTR [rbx+0x8],eax
    0x2879b26: add    rbx,0xc
    0x2879b2a: add    r14,0xc
    0x2879b2e: mov    rdi,rbx
    0x2879b31: mov    rsi,r14
    0x2879b34: add    rsp,0x8
    0x2879b38: pop    rbx
    0x2879b39: pop    r14
    0x2879b3b: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x2879b10";
}
// XP2 pending 0x2879b50
GameCore::City::GreatWorkIdentityPressure & GameCore::City::GreatWorkIdentityPressure::operator=(const GameCore::City::GreatWorkIdentityPressure &) {
    /* XP2 assembly
    0x2879b50: push   r14
    0x2879b52: push   rbx
    0x2879b53: push   rax
    0x2879b54: mov    rbx,rsi
    0x2879b57: mov    r14,rdi
    0x2879b5a: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x2879b5f: mov    eax,DWORD PTR [rbx+0x8]
    0x2879b62: mov    DWORD PTR [r14+0x8],eax
    0x2879b66: lea    rdi,[r14+0xc]
    0x2879b6a: add    rbx,0xc
    0x2879b6e: mov    rsi,rbx
    0x2879b71: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2879b76: mov    rax,r14
    0x2879b79: add    rsp,0x8
    0x2879b7d: pop    rbx
    0x2879b7e: pop    r14
    0x2879b80: ret
    */
    throw "TODO: reconstruct 0x2879b50";
}
// XP2 pending 0x2879cd0
GameCore::City::GreatWorkIdentityPressure & GameCore::City::GreatWorkIdentityPressure::operator=(GameCore::City::GreatWorkIdentityPressure &&) {
    /* XP2 assembly
    0x2879cd0: push   r14
    0x2879cd2: push   rbx
    0x2879cd3: push   rax
    0x2879cd4: mov    rbx,rsi
    0x2879cd7: mov    r14,rdi
    0x2879cda: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x2879cdf: mov    eax,DWORD PTR [rbx+0x8]
    0x2879ce2: mov    DWORD PTR [r14+0x8],eax
    0x2879ce6: lea    rdi,[r14+0xc]
    0x2879cea: add    rbx,0xc
    0x2879cee: mov    rsi,rbx
    0x2879cf1: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2879cf6: mov    rax,r14
    0x2879cf9: add    rsp,0x8
    0x2879cfd: pop    rbx
    0x2879cfe: pop    r14
    0x2879d00: ret
    */
    throw "TODO: reconstruct 0x2879cd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::PlayerIdentityPresence
// XP2 pending 0x28791d0
GameCore::City::PlayerIdentityPresence::PlayerIdentityPresence() {
    /* XP2 assembly
    0x28791d0: add    rdi,0x4
    0x28791d4: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x28791d0";
}
// XP2 pending 0x287bec0
GameCore::City::PlayerIdentityPresence::PlayerIdentityPresence(GameCore::City::PlayerIdentityPresence &&) {
    /* XP2 assembly
    0x287bec0: push   r14
    0x287bec2: push   rbx
    0x287bec3: push   rax
    0x287bec4: mov    rbx,rsi
    0x287bec7: mov    r14,rdi
    0x287beca: mov    eax,DWORD PTR [rbx]
    0x287becc: mov    DWORD PTR [r14],eax
    0x287becf: lea    rdi,[r14+0x4]
    0x287bed3: lea    rsi,[rbx+0x4]
    0x287bed7: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x287bedc: mov    al,BYTE PTR [rbx+0x8]
    0x287bedf: mov    BYTE PTR [r14+0x8],al
    0x287bee3: add    rsp,0x8
    0x287bee7: pop    rbx
    0x287bee8: pop    r14
    0x287beea: ret
    */
    throw "TODO: reconstruct 0x287bec0";
}
// XP2 pending 0x287c030
GameCore::City::PlayerIdentityPresence & GameCore::City::PlayerIdentityPresence::operator=(GameCore::City::PlayerIdentityPresence &&) {
    /* XP2 assembly
    0x287c030: push   r14
    0x287c032: push   rbx
    0x287c033: push   rax
    0x287c034: mov    r14,rsi
    0x287c037: mov    rbx,rdi
    0x287c03a: mov    eax,DWORD PTR [r14]
    0x287c03d: mov    DWORD PTR [rbx],eax
    0x287c03f: lea    rdi,[rbx+0x4]
    0x287c043: lea    rsi,[r14+0x4]
    0x287c047: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x287c04c: mov    al,BYTE PTR [r14+0x8]
    0x287c050: mov    BYTE PTR [rbx+0x8],al
    0x287c053: mov    rax,rbx
    0x287c056: add    rsp,0x8
    0x287c05a: pop    rbx
    0x287c05b: pop    r14
    0x287c05d: ret
    */
    throw "TODO: reconstruct 0x287c030";
}
// XP2 pending 0x287e720
GameCore::City::PlayerIdentityPresence & GameCore::City::PlayerIdentityPresence::operator=(const GameCore::City::PlayerIdentityPresence &) {
    /* XP2 assembly
    0x287e720: push   r14
    0x287e722: push   rbx
    0x287e723: push   rax
    0x287e724: mov    r14,rsi
    0x287e727: mov    rbx,rdi
    0x287e72a: mov    eax,DWORD PTR [r14]
    0x287e72d: mov    DWORD PTR [rbx],eax
    0x287e72f: lea    rdi,[rbx+0x4]
    0x287e733: lea    rsi,[r14+0x4]
    0x287e737: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x287e73c: mov    al,BYTE PTR [r14+0x8]
    0x287e740: mov    BYTE PTR [rbx+0x8],al
    0x287e743: mov    rax,rbx
    0x287e746: add    rsp,0x8
    0x287e74a: pop    rbx
    0x287e74b: pop    r14
    0x287e74d: ret
    */
    throw "TODO: reconstruct 0x287e720";
}
// XP2 pending 0x287e7e0
GameCore::City::PlayerIdentityPresence::PlayerIdentityPresence(const GameCore::City::PlayerIdentityPresence &) {
    /* XP2 assembly
    0x287e7e0: push   r14
    0x287e7e2: push   rbx
    0x287e7e3: push   rax
    0x287e7e4: mov    rbx,rsi
    0x287e7e7: mov    r14,rdi
    0x287e7ea: mov    eax,DWORD PTR [rbx]
    0x287e7ec: mov    DWORD PTR [r14],eax
    0x287e7ef: lea    rdi,[r14+0x4]
    0x287e7f3: lea    rsi,[rbx+0x4]
    0x287e7f7: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x287e7fc: mov    al,BYTE PTR [rbx+0x8]
    0x287e7ff: mov    BYTE PTR [r14+0x8],al
    0x287e803: add    rsp,0x8
    0x287e807: pop    rbx
    0x287e808: pop    r14
    0x287e80a: ret
    */
    throw "TODO: reconstruct 0x287e7e0";
}
// XP2 pending 0x28793f0
AutoVariableString GameCore::City::PlayerIdentityPresence::toString() const {
    /* XP2 assembly
    0x28793f0: push   rbp
    0x28793f1: push   r14
    0x28793f3: push   rbx
    0x28793f4: mov    rbx,rsi
    0x28793f7: mov    r14,rdi
    0x28793fa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x28793ff: mov    esi,0x80
    0x2879404: mov    rdi,r14
    0x2879407: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x287940c: mov    ebp,DWORD PTR [rbx]
    0x287940e: lea    rdi,[rbx+0x4]
    0x2879412: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2879417: cvtss2sd xmm0,xmm0
    0x287941b: movzx  ecx,BYTE PTR [rbx+0x8]
    0x287941f: lea    rsi,[rip+0x6a8775]        # 2f21b9b <typeinfo name for GameCore::City::CulturalIdentity::GetIdentityPerTurnFromTradeRoutes() const::$_1+0x32b>
    0x2879426: mov    al,0x1
    0x2879428: mov    rdi,r14
    0x287942b: mov    edx,ebp
    0x287942d: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2879432: mov    rax,r14
    0x2879435: pop    rbx
    0x2879436: pop    r14
    0x2879438: pop    rbp
    0x2879439: ret
    0x287943a: mov    rbx,rax
    0x287943d: mov    rdi,r14
    0x2879440: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2879445: mov    rdi,rbx
    0x2879448: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x28793f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::PlayerTotalIdentityPressure
// XP2 pending 0x28792a0
GameCore::City::PlayerTotalIdentityPressure::PlayerTotalIdentityPressure() {
    /* XP2 assembly
    0x28792a0: add    rdi,0x4
    0x28792a4: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x28792a0";
}
// XP2 pending 0x287f550
GameCore::City::PlayerTotalIdentityPressure::PlayerTotalIdentityPressure(GameCore::City::PlayerTotalIdentityPressure &&) {
    /* XP2 assembly
    0x287f550: mov    eax,DWORD PTR [rsi]
    0x287f552: mov    DWORD PTR [rdi],eax
    0x287f554: add    rdi,0x4
    0x287f558: add    rsi,0x4
    0x287f55c: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x287f550";
}
// XP2 pending 0x287f580
GameCore::City::PlayerTotalIdentityPressure::PlayerTotalIdentityPressure(const GameCore::City::PlayerTotalIdentityPressure &) {
    /* XP2 assembly
    0x287f580: mov    eax,DWORD PTR [rsi]
    0x287f582: mov    DWORD PTR [rdi],eax
    0x287f584: add    rdi,0x4
    0x287f588: add    rsi,0x4
    0x287f58c: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x287f580";
}
// XP2 pending 0x287f6c0
GameCore::City::PlayerTotalIdentityPressure & GameCore::City::PlayerTotalIdentityPressure::operator=(const GameCore::City::PlayerTotalIdentityPressure &) {
    /* XP2 assembly
    0x287f6c0: push   rbx
    0x287f6c1: mov    rbx,rdi
    0x287f6c4: mov    eax,DWORD PTR [rsi]
    0x287f6c6: mov    DWORD PTR [rbx],eax
    0x287f6c8: lea    rdi,[rbx+0x4]
    0x287f6cc: add    rsi,0x4
    0x287f6d0: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x287f6d5: mov    rax,rbx
    0x287f6d8: pop    rbx
    0x287f6d9: ret
    */
    throw "TODO: reconstruct 0x287f6c0";
}
// XP2 pending 0x287f760
GameCore::City::PlayerTotalIdentityPressure & GameCore::City::PlayerTotalIdentityPressure::operator=(GameCore::City::PlayerTotalIdentityPressure &&) {
    /* XP2 assembly
    0x287f760: push   rbx
    0x287f761: mov    rbx,rdi
    0x287f764: mov    eax,DWORD PTR [rsi]
    0x287f766: mov    DWORD PTR [rbx],eax
    0x287f768: lea    rdi,[rbx+0x4]
    0x287f76c: add    rsi,0x4
    0x287f770: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x287f775: mov    rax,rbx
    0x287f778: pop    rbx
    0x287f779: ret
    */
    throw "TODO: reconstruct 0x287f760";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::WonderIdentityPressure
// XP2 pending 0x2879e70
GameCore::City::WonderIdentityPressure::WonderIdentityPressure() {
    /* XP2 assembly
    0x2879e70: push   rbx
    0x2879e71: mov    rbx,rdi
    0x2879e74: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2879e79: add    rbx,0xc
    0x2879e7d: mov    rdi,rbx
    0x2879e80: pop    rbx
    0x2879e81: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x2879e70";
}
// XP2 pending 0x2879ec0
GameCore::City::WonderIdentityPressure::WonderIdentityPressure(const GameCore::City::WonderIdentityPressure &) {
    /* XP2 assembly
    0x2879ec0: push   r14
    0x2879ec2: push   rbx
    0x2879ec3: push   rax
    0x2879ec4: mov    r14,rsi
    0x2879ec7: mov    rbx,rdi
    0x2879eca: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2879ecf: mov    eax,DWORD PTR [r14+0x8]
    0x2879ed3: mov    DWORD PTR [rbx+0x8],eax
    0x2879ed6: add    rbx,0xc
    0x2879eda: add    r14,0xc
    0x2879ede: mov    rdi,rbx
    0x2879ee1: mov    rsi,r14
    0x2879ee4: add    rsp,0x8
    0x2879ee8: pop    rbx
    0x2879ee9: pop    r14
    0x2879eeb: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x2879ec0";
}
// XP2 pending 0x287a000
GameCore::City::WonderIdentityPressure::WonderIdentityPressure(GameCore::City::WonderIdentityPressure &&) {
    /* XP2 assembly
    0x287a000: push   r14
    0x287a002: push   rbx
    0x287a003: push   rax
    0x287a004: mov    r14,rsi
    0x287a007: mov    rbx,rdi
    0x287a00a: call   1edb740 <GameCore::Player::CityID::CityID(GameCore::Player::CityID&&)@plt>
    0x287a00f: mov    eax,DWORD PTR [r14+0x8]
    0x287a013: mov    DWORD PTR [rbx+0x8],eax
    0x287a016: add    rbx,0xc
    0x287a01a: add    r14,0xc
    0x287a01e: mov    rdi,rbx
    0x287a021: mov    rsi,r14
    0x287a024: add    rsp,0x8
    0x287a028: pop    rbx
    0x287a029: pop    r14
    0x287a02b: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x287a000";
}
// XP2 pending 0x287a040
GameCore::City::WonderIdentityPressure & GameCore::City::WonderIdentityPressure::operator=(const GameCore::City::WonderIdentityPressure &) {
    /* XP2 assembly
    0x287a040: push   r14
    0x287a042: push   rbx
    0x287a043: push   rax
    0x287a044: mov    rbx,rsi
    0x287a047: mov    r14,rdi
    0x287a04a: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x287a04f: mov    eax,DWORD PTR [rbx+0x8]
    0x287a052: mov    DWORD PTR [r14+0x8],eax
    0x287a056: lea    rdi,[r14+0xc]
    0x287a05a: add    rbx,0xc
    0x287a05e: mov    rsi,rbx
    0x287a061: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x287a066: mov    rax,r14
    0x287a069: add    rsp,0x8
    0x287a06d: pop    rbx
    0x287a06e: pop    r14
    0x287a070: ret
    */
    throw "TODO: reconstruct 0x287a040";
}
// XP2 pending 0x287a1d0
GameCore::City::WonderIdentityPressure & GameCore::City::WonderIdentityPressure::operator=(GameCore::City::WonderIdentityPressure &&) {
    /* XP2 assembly
    0x287a1d0: push   r14
    0x287a1d2: push   rbx
    0x287a1d3: push   rax
    0x287a1d4: mov    rbx,rsi
    0x287a1d7: mov    r14,rdi
    0x287a1da: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x287a1df: mov    eax,DWORD PTR [rbx+0x8]
    0x287a1e2: mov    DWORD PTR [r14+0x8],eax
    0x287a1e6: lea    rdi,[r14+0xc]
    0x287a1ea: add    rbx,0xc
    0x287a1ee: mov    rsi,rbx
    0x287a1f1: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x287a1f6: mov    rax,r14
    0x287a1f9: add    rsp,0x8
    0x287a1fd: pop    rbx
    0x287a1fe: pop    r14
    0x287a200: ret
    */
    throw "TODO: reconstruct 0x287a1d0";
}
#endif // XP2 scaffold
