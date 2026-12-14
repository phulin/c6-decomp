
#if 0 // XP2 scaffold
// GameCore::Exports::GameEras
// XP2 pending 0x2c881e0
GameCore::Exports::GameEras::GameEras(const GameCore::Game::Eras & eras) {
    /* XP2 assembly
    0x2c881e0: push   r14
    0x2c881e2: push   rbx
    0x2c881e3: push   rax
    0x2c881e4: mov    r14,rsi
    0x2c881e7: mov    rbx,rdi
    0x2c881ea: call   1eb3da0 <GameCore::Interfaces::IGameEras1::IGameEras1()@plt>
    0x2c881ef: mov    rax,QWORD PTR [rip+0xe89392]        # 3b11588 <vtable for GameCore::Exports::GameEras+0x23df8>
    0x2c881f6: add    rax,0x10
    0x2c881fa: mov    QWORD PTR [rbx],rax
    0x2c881fd: mov    DWORD PTR [rbx+0x8],0x1
    0x2c88204: mov    QWORD PTR [rbx+0x10],r14
    0x2c88208: add    rsp,0x8
    0x2c8820c: pop    rbx
    0x2c8820d: pop    r14
    0x2c8820f: ret
    */
    throw "TODO: reconstruct 0x2c881e0";
}
// XP2 pending 0x2c88210
void * GameCore::Exports::GameEras::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c88210: push   r15
    0x2c88212: push   r14
    0x2c88214: push   rbx
    0x2c88215: mov    r15,rdx
    0x2c88218: mov    rbx,rsi
    0x2c8821b: mov    r14,rdi
    0x2c8821e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c88223: mov    rcx,rdx
    0x2c88226: mov    rdi,rbx
    0x2c88229: mov    rsi,r15
    0x2c8822c: mov    rdx,rax
    0x2c8822f: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c88234: test   al,al
    0x2c88236: jne    2c88252
    0x2c88238: call   1f10c20 <GameCore::Interfaces::IGameEras1::GetInterfaceId()@plt>
    0x2c8823d: mov    rcx,rdx
    0x2c88240: mov    rdi,rbx
    0x2c88243: mov    rsi,r15
    0x2c88246: mov    rdx,rax
    0x2c88249: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8824e: test   al,al
    0x2c88250: je     2c8825c
    0x2c88252: mov    rdi,r14
    0x2c88255: call   1e10670 <GameCore::Exports::GameEras::IncrementReference()@plt>
    0x2c8825a: jmp    2c8825f
    0x2c8825c: xor    r14d,r14d
    0x2c8825f: mov    rax,r14
    0x2c88262: pop    rbx
    0x2c88263: pop    r14
    0x2c88265: pop    r15
    0x2c88267: ret
    */
    throw "TODO: reconstruct 0x2c88210";
}
// XP2 pending 0x2c88280
int GameCore::Exports::GameEras::GetPlayerCurrentScore(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2c88280: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c88284: jmp    1eac0c0 <GameCore::Game::Eras::GetPlayerCurrentScore(GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c88280";
}
// XP2 pending 0x2c88290
bool GameCore::Exports::GameEras::HasGoldenAge(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2c88290: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c88294: jmp    1f608b0 <GameCore::Game::Eras::HasGoldenAge(GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c88290";
}
// XP2 pending 0x2c882a0
bool GameCore::Exports::GameEras::HasDarkAge(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2c882a0: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c882a4: jmp    1efa460 <GameCore::Game::Eras::HasDarkAge(GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c882a0";
}
// XP2 pending 0x2c88270
void GameCore::Exports::GameEras::Destroy() {
    /* XP2 assembly
    0x2c88270: jmp    1f71750 <GameCore::Exports::GameEras::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c88270";
}
// XP2 pending 0x2c882d0
unsigned int GameCore::Exports::GameEras::IncrementReference() {
    /* XP2 assembly
    0x2c882d0: mov    eax,DWORD PTR [rdi+0x8]
    0x2c882d3: add    eax,0x1
    0x2c882d6: mov    DWORD PTR [rdi+0x8],eax
    0x2c882d9: ret
    */
    throw "TODO: reconstruct 0x2c882d0";
}
// XP2 pending 0x2c882e0
unsigned int GameCore::Exports::GameEras::DecrementReference() {
    /* XP2 assembly
    0x2c882e0: mov    eax,DWORD PTR [rdi+0x8]
    0x2c882e3: cmp    eax,0x1
    0x2c882e6: jne    2c882f5
    0x2c882e8: push   rax
    0x2c882e9: call   1f6e5d0 <GameCore::Exports::GameEras::operator delete(void*)@plt>
    0x2c882ee: xor    eax,eax
    0x2c882f0: add    rsp,0x8
    0x2c882f4: ret
    0x2c882f5: add    eax,0xffffffff
    0x2c882f8: mov    DWORD PTR [rdi+0x8],eax
    0x2c882fb: ret
    */
    throw "TODO: reconstruct 0x2c882e0";
}
// XP2 pending 0x2c881c0
void GameCore::Exports::GameEras::operator delete(void * p) {
    /* XP2 assembly
    0x2c881c0: push   rax
    0x2c881c1: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c881c6: pop    rax
    0x2c881c7: ret
    0x2c881c8: mov    rdi,rax
    0x2c881cb: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c881c0";
}
// XP2 pending 0x2c881d0
void * GameCore::Exports::GameEras::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c881d0: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c881d0";
}
#endif // XP2 scaffold
