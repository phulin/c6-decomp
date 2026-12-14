
#if 0 // XP2 scaffold
// GameCore::Exports::GameCapabilities
// XP2 pending 0x293b1e0
GameCore::Exports::GameCapabilities::GameCapabilities(const GameCore::Game::Capabilities::Manager * pkGameCapabilities) {
    /* XP2 assembly
    0x293b1e0: push   r14
    0x293b1e2: push   rbx
    0x293b1e3: push   rax
    0x293b1e4: mov    r14,rsi
    0x293b1e7: mov    rbx,rdi
    0x293b1ea: call   1e3d0d0 <GameCore::Interfaces::IGameCapabilities1::IGameCapabilities1()@plt>
    0x293b1ef: mov    rax,QWORD PTR [rip+0x11d65ea]        # 3b117e0 <vtable for GameCore::Exports::GameCapabilities+0x4a7b0>
    0x293b1f6: add    rax,0x10
    0x293b1fa: mov    QWORD PTR [rbx],rax
    0x293b1fd: mov    QWORD PTR [rbx+0x8],r14
    0x293b201: mov    DWORD PTR [rbx+0x10],0x1
    0x293b208: add    rsp,0x8
    0x293b20c: pop    rbx
    0x293b20d: pop    r14
    0x293b20f: ret
    */
    throw "TODO: reconstruct 0x293b1e0";
}
// XP2 pending 0x293b210
GameCore::Exports::GameCapabilities::~GameCapabilities() {
    /* XP2 assembly
    0x293b210: ret
    */
    throw "TODO: reconstruct 0x293b210";
}
// XP2 pending 0x293b220
void * GameCore::Exports::GameCapabilities::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x293b220: push   r15
    0x293b222: push   r14
    0x293b224: push   rbx
    0x293b225: mov    r15,rdx
    0x293b228: mov    rbx,rsi
    0x293b22b: mov    r14,rdi
    0x293b22e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x293b233: mov    rcx,rdx
    0x293b236: mov    rdi,rbx
    0x293b239: mov    rsi,r15
    0x293b23c: mov    rdx,rax
    0x293b23f: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x293b244: test   al,al
    0x293b246: jne    293b262
    0x293b248: call   1f74090 <GameCore::Interfaces::IGameCapabilities1::GetInterfaceId()@plt>
    0x293b24d: mov    rcx,rdx
    0x293b250: mov    rdi,rbx
    0x293b253: mov    rsi,r15
    0x293b256: mov    rdx,rax
    0x293b259: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x293b25e: test   al,al
    0x293b260: je     293b26c
    0x293b262: mov    rdi,r14
    0x293b265: call   1f24e10 <GameCore::Exports::GameCapabilities::IncrementReference()@plt>
    0x293b26a: jmp    293b26f
    0x293b26c: xor    r14d,r14d
    0x293b26f: mov    rax,r14
    0x293b272: pop    rbx
    0x293b273: pop    r14
    0x293b275: pop    r15
    0x293b277: ret
    */
    throw "TODO: reconstruct 0x293b220";
}
// XP2 pending 0x293b290
bool GameCore::Exports::GameCapabilities::HasCapability(const char * pszCapability) const {
    /* XP2 assembly
    0x293b290: mov    rdi,QWORD PTR [rdi+0x8]
    0x293b294: test   rdi,rdi
    0x293b297: je     293b29e
    0x293b299: jmp    1eb7780 <GameCore::Game::Capabilities::Manager::HasCapability(char const*) const@plt>
    0x293b29e: xor    eax,eax
    0x293b2a0: ret
    */
    throw "TODO: reconstruct 0x293b290";
}
// XP2 pending 0x293b2b0
bool GameCore::Exports::GameCapabilities::HasCapability(GameCore::Game::CapabilityTypes::Types eType) const {
    /* XP2 assembly
    0x293b2b0: mov    rdi,QWORD PTR [rdi+0x8]
    0x293b2b4: test   rdi,rdi
    0x293b2b7: je     293b2be
    0x293b2b9: jmp    1f2d3b0 <GameCore::Game::Capabilities::Manager::HasCapability(unsigned int) const@plt>
    0x293b2be: xor    eax,eax
    0x293b2c0: ret
    */
    throw "TODO: reconstruct 0x293b2b0";
}
// XP2 pending 0x293b280
void GameCore::Exports::GameCapabilities::Destroy() {
    /* XP2 assembly
    0x293b280: jmp    1ed5ff0 <GameCore::Exports::GameCapabilities::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x293b280";
}
// XP2 pending 0x293b330
unsigned int GameCore::Exports::GameCapabilities::IncrementReference() {
    /* XP2 assembly
    0x293b330: mov    eax,DWORD PTR [rdi+0x10]
    0x293b333: add    eax,0x1
    0x293b336: mov    DWORD PTR [rdi+0x10],eax
    0x293b339: ret
    */
    throw "TODO: reconstruct 0x293b330";
}
// XP2 pending 0x293b340
unsigned int GameCore::Exports::GameCapabilities::DecrementReference() {
    /* XP2 assembly
    0x293b340: mov    eax,DWORD PTR [rdi+0x10]
    0x293b343: cmp    eax,0x1
    0x293b346: jne    293b355
    0x293b348: push   rax
    0x293b349: call   1f157d0 <GameCore::Exports::GameCapabilities::operator delete(void*)@plt>
    0x293b34e: xor    eax,eax
    0x293b350: add    rsp,0x8
    0x293b354: ret
    0x293b355: add    eax,0xffffffff
    0x293b358: mov    DWORD PTR [rdi+0x10],eax
    0x293b35b: ret
    */
    throw "TODO: reconstruct 0x293b340";
}
// XP2 pending 0x293b1c0
void GameCore::Exports::GameCapabilities::operator delete(void * p) {
    /* XP2 assembly
    0x293b1c0: push   rax
    0x293b1c1: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x293b1c6: pop    rax
    0x293b1c7: ret
    0x293b1c8: mov    rdi,rax
    0x293b1cb: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x293b1c0";
}
// XP2 pending 0x293b1d0
void * GameCore::Exports::GameCapabilities::operator new(size_t bytes) {
    /* XP2 assembly
    0x293b1d0: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x293b1d0";
}
#endif // XP2 scaffold
