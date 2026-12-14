
#if 0 // XP2 scaffold
// GameCore::Player::CityResource
// XP2 pending 0x2b6bd00
AutoVariableString GameCore::Player::CityResource::toString() const {
    /* XP2 assembly
    0x2b6bd00: push   r14
    0x2b6bd02: push   rbx
    0x2b6bd03: push   rax
    0x2b6bd04: mov    r14,rsi
    0x2b6bd07: mov    rbx,rdi
    0x2b6bd0a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2b6bd0f: lea    rsi,[rip+0x3fb4be]        # 2f671d4 <Serialization::CurrentVersion+0x4>
    0x2b6bd16: mov    rdi,rbx
    0x2b6bd19: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2b6bd1e: mov    rdi,rbx
    0x2b6bd21: mov    rsi,r14
    0x2b6bd24: call   1e40710 <operator<<(AutoVariableString&, unsigned int const&)@plt>
    0x2b6bd29: lea    rsi,[rip+0x384422]        # 2ef0152 <typeinfo name for GameCore::Game::Economic::Manager+0x632>
    0x2b6bd30: mov    rdi,rbx
    0x2b6bd33: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2b6bd38: add    r14,0x4
    0x2b6bd3c: mov    rdi,rbx
    0x2b6bd3f: mov    rsi,r14
    0x2b6bd42: call   1f2ef60 <operator<<(AutoVariableString&, GameCore::ResourceTypes const&)@plt>
    0x2b6bd47: mov    rax,rbx
    0x2b6bd4a: add    rsp,0x8
    0x2b6bd4e: pop    rbx
    0x2b6bd4f: pop    r14
    0x2b6bd51: ret
    0x2b6bd52: mov    r14,rax
    0x2b6bd55: mov    rdi,rbx
    0x2b6bd58: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2b6bd5d: mov    rdi,r14
    0x2b6bd60: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2b6bd00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::ResourceSource
// XP2 pending 0x2b74a40
GameCore::Player::ResourceSource::ResourceSource() {
    /* XP2 assembly
    0x2b74a40: mov    DWORD PTR [rdi],0xffffffff
    0x2b74a46: mov    BYTE PTR [rdi+0xc],0x0
    0x2b74a4a: mov    QWORD PTR [rdi+0x4],0x0
    0x2b74a52: ret
    */
    throw "TODO: reconstruct 0x2b74a40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::ResourceSourceSummary
// XP2 pending 0x2b74ac0
GameCore::Player::ResourceSourceSummary::ResourceSourceSummary() {
    /* XP2 assembly
    0x2b74ac0: mov    eax,0xffffffff
    0x2b74ac5: mov    QWORD PTR [rdi],rax
    0x2b74ac8: mov    BYTE PTR [rdi+0x8],0x0
    0x2b74acc: ret
    */
    throw "TODO: reconstruct 0x2b74ac0";
}
#endif // XP2 scaffold
