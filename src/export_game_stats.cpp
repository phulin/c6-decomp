
#if 0 // XP2 scaffold
// GameCore::Exports::GameStats
// XP2 pending 0x2c88c90
GameCore::Exports::GameStats::GameStats(const GameCore::Game::Stats & stats) {
    /* XP2 assembly
    0x2c88c90: push   r14
    0x2c88c92: push   rbx
    0x2c88c93: push   rax
    0x2c88c94: mov    r14,rsi
    0x2c88c97: mov    rbx,rdi
    0x2c88c9a: call   1ec5610 <GameCore::Interfaces::IGameStats1::IGameStats1()@plt>
    0x2c88c9f: mov    rax,QWORD PTR [rip+0xe88aa2]        # 3b11748 <vtable for GameCore::Exports::GameStats+0x23b98>
    0x2c88ca6: add    rax,0x10
    0x2c88caa: mov    QWORD PTR [rbx],rax
    0x2c88cad: mov    DWORD PTR [rbx+0x8],0x1
    0x2c88cb4: mov    QWORD PTR [rbx+0x10],r14
    0x2c88cb8: add    rsp,0x8
    0x2c88cbc: pop    rbx
    0x2c88cbd: pop    r14
    0x2c88cbf: ret
    */
    throw "TODO: reconstruct 0x2c88c90";
}
// XP2 pending 0x2c88cc0
void * GameCore::Exports::GameStats::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c88cc0: push   r15
    0x2c88cc2: push   r14
    0x2c88cc4: push   rbx
    0x2c88cc5: mov    r15,rdx
    0x2c88cc8: mov    rbx,rsi
    0x2c88ccb: mov    r14,rdi
    0x2c88cce: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c88cd3: mov    rcx,rdx
    0x2c88cd6: mov    rdi,rbx
    0x2c88cd9: mov    rsi,r15
    0x2c88cdc: mov    rdx,rax
    0x2c88cdf: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c88ce4: test   al,al
    0x2c88ce6: jne    2c88d02
    0x2c88ce8: call   1e53070 <GameCore::Interfaces::IGameStats1::GetInterfaceId()@plt>
    0x2c88ced: mov    rcx,rdx
    0x2c88cf0: mov    rdi,rbx
    0x2c88cf3: mov    rsi,r15
    0x2c88cf6: mov    rdx,rax
    0x2c88cf9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c88cfe: test   al,al
    0x2c88d00: je     2c88d0c
    0x2c88d02: mov    rdi,r14
    0x2c88d05: call   1e09c20 <GameCore::Exports::GameStats::IncrementReference()@plt>
    0x2c88d0a: jmp    2c88d0f
    0x2c88d0c: xor    r14d,r14d
    0x2c88d0f: mov    rax,r14
    0x2c88d12: pop    rbx
    0x2c88d13: pop    r14
    0x2c88d15: pop    r15
    0x2c88d17: ret
    */
    throw "TODO: reconstruct 0x2c88cc0";
}
// XP2 pending 0x2c88d30
int GameCore::Exports::GameStats::GetTotalAlliancesFormed() const {
    /* XP2 assembly
    0x2c88d30: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c88d34: jmp    1f7ffe0 <GameCore::Game::Stats::GetTotalAlliancesFormed() const@plt>
    */
    throw "TODO: reconstruct 0x2c88d30";
}
// XP2 pending 0x2c88d40
int GameCore::Exports::GameStats::GetTotalEmergencyAlliances() const {
    /* XP2 assembly
    0x2c88d40: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c88d44: jmp    1f71900 <GameCore::Game::Stats::GetTotalEmergencyAlliances() const@plt>
    */
    throw "TODO: reconstruct 0x2c88d40";
}
// XP2 pending 0x2c88d50
int GameCore::Exports::GameStats::GetTotalFreeCities() const {
    /* XP2 assembly
    0x2c88d50: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c88d54: jmp    1e7d990 <GameCore::Game::Stats::GetTotalFreeCities() const@plt>
    */
    throw "TODO: reconstruct 0x2c88d50";
}
// XP2 pending 0x2c88d60
int GameCore::Exports::GameStats::GetSmallestEmergencyAllianceSize() const {
    /* XP2 assembly
    0x2c88d60: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c88d64: jmp    1f465a0 <GameCore::Game::Stats::GetSmallestEmergencyAllianceSize() const@plt>
    */
    throw "TODO: reconstruct 0x2c88d60";
}
// XP2 pending 0x2c88d70
int GameCore::Exports::GameStats::GetLargestEmergencyAllianceSize() const {
    /* XP2 assembly
    0x2c88d70: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c88d74: jmp    1e0ae00 <GameCore::Game::Stats::GetLargestEmergencyAllianceSize() const@plt>
    */
    throw "TODO: reconstruct 0x2c88d70";
}
// XP2 pending 0x2c88d80
float GameCore::Exports::GameStats::GetAverageEmergencyAllianceSize() const {
    /* XP2 assembly
    0x2c88d80: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c88d84: jmp    1f3de70 <GameCore::Game::Stats::GetAverageEmergencyAllianceSize() const@plt>
    */
    throw "TODO: reconstruct 0x2c88d80";
}
// XP2 pending 0x2c88d20
void GameCore::Exports::GameStats::Destroy() {
    /* XP2 assembly
    0x2c88d20: jmp    1e1ec30 <GameCore::Exports::GameStats::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c88d20";
}
// XP2 pending 0x2c88db0
unsigned int GameCore::Exports::GameStats::IncrementReference() {
    /* XP2 assembly
    0x2c88db0: mov    eax,DWORD PTR [rdi+0x8]
    0x2c88db3: add    eax,0x1
    0x2c88db6: mov    DWORD PTR [rdi+0x8],eax
    0x2c88db9: ret
    */
    throw "TODO: reconstruct 0x2c88db0";
}
// XP2 pending 0x2c88dc0
unsigned int GameCore::Exports::GameStats::DecrementReference() {
    /* XP2 assembly
    0x2c88dc0: mov    eax,DWORD PTR [rdi+0x8]
    0x2c88dc3: cmp    eax,0x1
    0x2c88dc6: jne    2c88dd5
    0x2c88dc8: push   rax
    0x2c88dc9: call   1f273c0 <GameCore::Exports::GameStats::operator delete(void*)@plt>
    0x2c88dce: xor    eax,eax
    0x2c88dd0: add    rsp,0x8
    0x2c88dd4: ret
    0x2c88dd5: add    eax,0xffffffff
    0x2c88dd8: mov    DWORD PTR [rdi+0x8],eax
    0x2c88ddb: ret
    */
    throw "TODO: reconstruct 0x2c88dc0";
}
// XP2 pending 0x2c88c70
void GameCore::Exports::GameStats::operator delete(void * p) {
    /* XP2 assembly
    0x2c88c70: push   rax
    0x2c88c71: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c88c76: pop    rax
    0x2c88c77: ret
    0x2c88c78: mov    rdi,rax
    0x2c88c7b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c88c70";
}
// XP2 pending 0x2c88c80
void * GameCore::Exports::GameStats::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c88c80: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c88c80";
}
#endif // XP2 scaffold
