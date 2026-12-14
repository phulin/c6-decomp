
#if 0 // XP2 scaffold
// GameCore::Game::Gossip::Occurrence
// XP2 pending 0x29c8030
GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes eType) {
    /* XP2 assembly
    0x29c8030: mov    rax,QWORD PTR [rip+0x1143849]        # 3b0b880 <vtable for GameCore::Game::Gossip::Occurrence+0x408a8>
    0x29c8037: add    rax,0x10
    0x29c803b: mov    QWORD PTR [rdi],rax
    0x29c803e: mov    DWORD PTR [rdi+0x8],esi
    0x29c8041: mov    QWORD PTR [rdi+0xc],0xffffffffffffffff
    0x29c8049: ret
    */
    throw "TODO: reconstruct 0x29c8030";
}
// XP2 pending 0x29c7e20
GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes eType, GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c7e20: mov    rax,QWORD PTR [rip+0x1143a59]        # 3b0b880 <vtable for GameCore::Game::Gossip::Occurrence+0x408a8>
    0x29c7e27: add    rax,0x10
    0x29c7e2b: mov    QWORD PTR [rdi],rax
    0x29c7e2e: mov    DWORD PTR [rdi+0x8],esi
    0x29c7e31: mov    DWORD PTR [rdi+0xc],0xffffffff
    0x29c7e38: mov    DWORD PTR [rdi+0x10],edx
    0x29c7e3b: ret
    */
    throw "TODO: reconstruct 0x29c7e20";
}
// XP2 pending 0x29c3a80
GameCore::GossipTypes GameCore::Game::Gossip::Occurrence::GetType() const {
    /* XP2 assembly
    0x29c3a80: mov    eax,DWORD PTR [rdi+0x8]
    0x29c3a83: ret
    */
    throw "TODO: reconstruct 0x29c3a80";
}
// XP2 pending 0x29b6df0
void GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29b6df0: push   r14
    0x29b6df2: push   rbx
    0x29b6df3: push   rax
    0x29b6df4: mov    r14,rsi
    0x29b6df7: mov    rbx,rdi
    0x29b6dfa: lea    rsi,[rbx+0x8]
    0x29b6dfe: mov    rdi,r14
    0x29b6e01: call   1f90a00 <Serialization::operator>>(Serialization::IStream&, GameCore::GossipTypes&)@plt>
    0x29b6e06: lea    rsi,[rbx+0xc]
    0x29b6e0a: mov    rdi,r14
    0x29b6e0d: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x29b6e12: lea    rsi,[rbx+0x10]
    0x29b6e16: mov    rdi,r14
    0x29b6e19: add    rsp,0x8
    0x29b6e1d: pop    rbx
    0x29b6e1e: pop    r14
    0x29b6e20: jmp    1faa940 <Serialization::operator>>(Serialization::IStream&, GameCore::PlayerTypes&)@plt>
    */
    throw "TODO: reconstruct 0x29b6df0";
}
// XP2 pending 0x29b6e30
void GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29b6e30: push   r14
    0x29b6e32: push   rbx
    0x29b6e33: push   rax
    0x29b6e34: mov    r14,rsi
    0x29b6e37: mov    rbx,rdi
    0x29b6e3a: lea    rsi,[rbx+0x8]
    0x29b6e3e: mov    rdi,r14
    0x29b6e41: call   1f674e0 <Serialization::operator<<(Serialization::OStream&, GameCore::GossipTypes const&)@plt>
    0x29b6e46: lea    rsi,[rbx+0xc]
    0x29b6e4a: mov    rdi,r14
    0x29b6e4d: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x29b6e52: lea    rsi,[rbx+0x10]
    0x29b6e56: mov    rdi,r14
    0x29b6e59: add    rsp,0x8
    0x29b6e5d: pop    rbx
    0x29b6e5e: pop    r14
    0x29b6e60: jmp    1e8d360 <Serialization::operator<<(Serialization::OStream&, GameCore::PlayerTypes const&)@plt>
    */
    throw "TODO: reconstruct 0x29b6e30";
}
// XP2 pending 0x29b3850
AutoVariableString GameCore::Game::Gossip::Occurrence::toString() const {
    /* XP2 assembly
    0x29b3850: push   r14
    0x29b3852: push   rbx
    0x29b3853: push   rax
    0x29b3854: mov    rbx,rsi
    0x29b3857: mov    r14,rdi
    0x29b385a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x29b385f: mov    esi,0x100
    0x29b3864: mov    rdi,r14
    0x29b3867: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x29b386c: mov    edx,DWORD PTR [rbx+0x8]
    0x29b386f: mov    ecx,DWORD PTR [rbx+0xc]
    0x29b3872: mov    r8d,DWORD PTR [rbx+0x10]
    0x29b3876: lea    rsi,[rip+0x58bc3e]        # 2f3f4bb <typeinfo name for GameCore::Game::Gossip::Manager::SubscribeToSignals()::$_1+0xcb>
    0x29b387d: xor    eax,eax
    0x29b387f: mov    rdi,r14
    0x29b3882: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x29b3887: mov    rax,r14
    0x29b388a: add    rsp,0x8
    0x29b388e: pop    rbx
    0x29b388f: pop    r14
    0x29b3891: ret
    0x29b3892: mov    rbx,rax
    0x29b3895: mov    rdi,r14
    0x29b3898: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29b389d: mov    rdi,rbx
    0x29b38a0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29b3850";
}
#endif // XP2 scaffold
