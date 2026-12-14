
#if 0 // XP2 scaffold
// GameCore::Exports::PlayerTrade
// XP2 pending 0x2c90bf0
GameCore::Exports::PlayerTrade::PlayerTrade(GameCore::Player::Trade * pkTrade) {
    /* XP2 assembly
    0x2c90bf0: push   r14
    0x2c90bf2: push   rbx
    0x2c90bf3: push   rax
    0x2c90bf4: mov    r14,rsi
    0x2c90bf7: mov    rbx,rdi
    0x2c90bfa: call   1f59950 <GameCore::Interfaces::IPlayerTrade1::IPlayerTrade1()@plt>
    0x2c90bff: mov    rax,QWORD PTR [rip+0xe7bc6a]        # 3b0c870 <vtable for GameCore::Exports::PlayerTrade+0x1cd70>
    0x2c90c06: add    rax,0x10
    0x2c90c0a: mov    QWORD PTR [rbx],rax
    0x2c90c0d: mov    QWORD PTR [rbx+0x8],r14
    0x2c90c11: mov    QWORD PTR [rbx+0x10],0x0
    0x2c90c19: mov    DWORD PTR [rbx+0x18],0x1
    0x2c90c20: add    rsp,0x8
    0x2c90c24: pop    rbx
    0x2c90c25: pop    r14
    0x2c90c27: ret
    */
    throw "TODO: reconstruct 0x2c90bf0";
}
// XP2 pending 0x2c90c30
GameCore::Exports::PlayerTrade::PlayerTrade(const GameCore::Cache::Player::Trade * pkTrade) {
    /* XP2 assembly
    0x2c90c30: push   r14
    0x2c90c32: push   rbx
    0x2c90c33: push   rax
    0x2c90c34: mov    r14,rsi
    0x2c90c37: mov    rbx,rdi
    0x2c90c3a: call   1f59950 <GameCore::Interfaces::IPlayerTrade1::IPlayerTrade1()@plt>
    0x2c90c3f: mov    rax,QWORD PTR [rip+0xe7bc2a]        # 3b0c870 <vtable for GameCore::Exports::PlayerTrade+0x1cd70>
    0x2c90c46: add    rax,0x10
    0x2c90c4a: mov    QWORD PTR [rbx],rax
    0x2c90c4d: mov    QWORD PTR [rbx+0x8],0x0
    0x2c90c55: mov    QWORD PTR [rbx+0x10],r14
    0x2c90c59: mov    DWORD PTR [rbx+0x18],0x1
    0x2c90c60: add    rsp,0x8
    0x2c90c64: pop    rbx
    0x2c90c65: pop    r14
    0x2c90c67: ret
    */
    throw "TODO: reconstruct 0x2c90c30";
}
// XP2 pending 0x2c90c70
GameCore::Exports::PlayerTrade::~PlayerTrade() {
    /* XP2 assembly
    0x2c90c70: ret
    */
    throw "TODO: reconstruct 0x2c90c70";
}
// XP2 pending 0x2c90c80
void * GameCore::Exports::PlayerTrade::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c90c80: push   r15
    0x2c90c82: push   r14
    0x2c90c84: push   rbx
    0x2c90c85: mov    r15,rdx
    0x2c90c88: mov    rbx,rsi
    0x2c90c8b: mov    r14,rdi
    0x2c90c8e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c90c93: mov    rcx,rdx
    0x2c90c96: mov    rdi,rbx
    0x2c90c99: mov    rsi,r15
    0x2c90c9c: mov    rdx,rax
    0x2c90c9f: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c90ca4: test   al,al
    0x2c90ca6: jne    2c90cc2
    0x2c90ca8: call   1ece180 <GameCore::Interfaces::IPlayerTrade1::GetInterfaceId()@plt>
    0x2c90cad: mov    rcx,rdx
    0x2c90cb0: mov    rdi,rbx
    0x2c90cb3: mov    rsi,r15
    0x2c90cb6: mov    rdx,rax
    0x2c90cb9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c90cbe: test   al,al
    0x2c90cc0: je     2c90ccc
    0x2c90cc2: mov    rdi,r14
    0x2c90cc5: call   1f28ee0 <GameCore::Exports::PlayerTrade::IncrementReference()@plt>
    0x2c90cca: jmp    2c90ccf
    0x2c90ccc: xor    r14d,r14d
    0x2c90ccf: mov    rax,r14
    0x2c90cd2: pop    rbx
    0x2c90cd3: pop    r14
    0x2c90cd5: pop    r15
    0x2c90cd7: ret
    */
    throw "TODO: reconstruct 0x2c90c80";
}
// XP2 pending 0x2c90cf0
int GameCore::Exports::PlayerTrade::GetNumOutgoingRoutes() {
    /* XP2 assembly
    0x2c90cf0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c90cf4: test   rax,rax
    0x2c90cf7: je     2c90d01
    0x2c90cf9: mov    rdi,rax
    0x2c90cfc: jmp    1fb8fe8 <GameCore::Player::Trade::CountOutgoingRoutes() const@plt>
    0x2c90d01: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c90d05: jmp    1fb8a48 <GameCore::Cache::Player::Trade::GetNumOutgoingRoutes() const@plt>
    */
    throw "TODO: reconstruct 0x2c90cf0";
}
// XP2 pending 0x2c90d10
int GameCore::Exports::PlayerTrade::GetOutgoingRouteCapacity() {
    /* XP2 assembly
    0x2c90d10: mov    rax,QWORD PTR [rdi+0x8]
    0x2c90d14: test   rax,rax
    0x2c90d17: je     2c90d21
    0x2c90d19: mov    rdi,rax
    0x2c90d1c: jmp    1fb9048 <GameCore::Player::Trade::GetOutgoingRouteCapacity() const@plt>
    0x2c90d21: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c90d25: jmp    1fb8cf0 <GameCore::Cache::Player::Trade::GetOutgoingRouteCapacity() const@plt>
    */
    throw "TODO: reconstruct 0x2c90d10";
}
// XP2 pending 0x2c90d30
void GameCore::Exports::PlayerTrade::FillCache(GameCore::PlayerTrade::Reflection::Variants1 * pkBuffer) {
    /* XP2 assembly
    0x2c90d30: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c90d34: jmp    1e73160 <GameCore::Cache::Player::Trade::Fill(GameCore::Player::Trade const*, GameCore::PlayerTrade::Reflection::Variants1*)@plt>
    */
    throw "TODO: reconstruct 0x2c90d30";
}
// XP2 pending 0x2c90ce0
void GameCore::Exports::PlayerTrade::Destroy() {
    /* XP2 assembly
    0x2c90ce0: jmp    1e248f0 <GameCore::Exports::PlayerTrade::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c90ce0";
}
// XP2 pending 0x2c90d80
unsigned int GameCore::Exports::PlayerTrade::IncrementReference() {
    /* XP2 assembly
    0x2c90d80: mov    eax,DWORD PTR [rdi+0x18]
    0x2c90d83: add    eax,0x1
    0x2c90d86: mov    DWORD PTR [rdi+0x18],eax
    0x2c90d89: ret
    */
    throw "TODO: reconstruct 0x2c90d80";
}
// XP2 pending 0x2c90d90
unsigned int GameCore::Exports::PlayerTrade::DecrementReference() {
    /* XP2 assembly
    0x2c90d90: mov    eax,DWORD PTR [rdi+0x18]
    0x2c90d93: cmp    eax,0x1
    0x2c90d96: jne    2c90da5
    0x2c90d98: push   rax
    0x2c90d99: call   1eda570 <GameCore::Exports::PlayerTrade::operator delete(void*)@plt>
    0x2c90d9e: xor    eax,eax
    0x2c90da0: add    rsp,0x8
    0x2c90da4: ret
    0x2c90da5: add    eax,0xffffffff
    0x2c90da8: mov    DWORD PTR [rdi+0x18],eax
    0x2c90dab: ret
    */
    throw "TODO: reconstruct 0x2c90d90";
}
// XP2 pending 0x2c90bd0
void GameCore::Exports::PlayerTrade::operator delete(void * p) {
    /* XP2 assembly
    0x2c90bd0: push   rax
    0x2c90bd1: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c90bd6: pop    rax
    0x2c90bd7: ret
    0x2c90bd8: mov    rdi,rax
    0x2c90bdb: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c90bd0";
}
// XP2 pending 0x2c90be0
void * GameCore::Exports::PlayerTrade::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c90be0: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c90be0";
}
#endif // XP2 scaffold
