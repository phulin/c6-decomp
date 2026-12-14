
#if 0 // XP2 scaffold
// GameCore::Exports::PlayerGreatPeoplePoints
// XP2 pending 0x2c8fa30
GameCore::Exports::PlayerGreatPeoplePoints::PlayerGreatPeoplePoints(GameCore::Player::GreatPeoplePoints * pkGreatPeoplePoints) {
    /* XP2 assembly
    0x2c8fa30: push   r14
    0x2c8fa32: push   rbx
    0x2c8fa33: push   rax
    0x2c8fa34: mov    r14,rsi
    0x2c8fa37: mov    rbx,rdi
    0x2c8fa3a: call   1f9b680 <GameCore::Interfaces::IPlayerGreatPeoplePoints1::IPlayerGreatPeoplePoints1()@plt>
    0x2c8fa3f: mov    rax,QWORD PTR [rip+0xe8954a]        # 3b18f90 <vtable for GameCore::Exports::PlayerGreatPeoplePoints+0x29a90>
    0x2c8fa46: add    rax,0x10
    0x2c8fa4a: mov    QWORD PTR [rbx],rax
    0x2c8fa4d: mov    QWORD PTR [rbx+0x8],r14
    0x2c8fa51: mov    QWORD PTR [rbx+0x10],0x0
    0x2c8fa59: mov    DWORD PTR [rbx+0x18],0x1
    0x2c8fa60: add    rsp,0x8
    0x2c8fa64: pop    rbx
    0x2c8fa65: pop    r14
    0x2c8fa67: ret
    */
    throw "TODO: reconstruct 0x2c8fa30";
}
// XP2 pending 0x2c8fa70
GameCore::Exports::PlayerGreatPeoplePoints::PlayerGreatPeoplePoints(const GameCore::Cache::Player::GreatPeoplePoints * pkGreatPeoplePoints) {
    /* XP2 assembly
    0x2c8fa70: push   r14
    0x2c8fa72: push   rbx
    0x2c8fa73: push   rax
    0x2c8fa74: mov    r14,rsi
    0x2c8fa77: mov    rbx,rdi
    0x2c8fa7a: call   1f9b680 <GameCore::Interfaces::IPlayerGreatPeoplePoints1::IPlayerGreatPeoplePoints1()@plt>
    0x2c8fa7f: mov    rax,QWORD PTR [rip+0xe8950a]        # 3b18f90 <vtable for GameCore::Exports::PlayerGreatPeoplePoints+0x29a90>
    0x2c8fa86: add    rax,0x10
    0x2c8fa8a: mov    QWORD PTR [rbx],rax
    0x2c8fa8d: mov    QWORD PTR [rbx+0x8],0x0
    0x2c8fa95: mov    QWORD PTR [rbx+0x10],r14
    0x2c8fa99: mov    DWORD PTR [rbx+0x18],0x1
    0x2c8faa0: add    rsp,0x8
    0x2c8faa4: pop    rbx
    0x2c8faa5: pop    r14
    0x2c8faa7: ret
    */
    throw "TODO: reconstruct 0x2c8fa70";
}
// XP2 pending 0x2c8fab0
GameCore::Exports::PlayerGreatPeoplePoints::~PlayerGreatPeoplePoints() {
    /* XP2 assembly
    0x2c8fab0: ret
    */
    throw "TODO: reconstruct 0x2c8fab0";
}
// XP2 pending 0x2c8fac0
void * GameCore::Exports::PlayerGreatPeoplePoints::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c8fac0: push   r15
    0x2c8fac2: push   r14
    0x2c8fac4: push   rbx
    0x2c8fac5: mov    r15,rdx
    0x2c8fac8: mov    rbx,rsi
    0x2c8facb: mov    r14,rdi
    0x2c8face: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c8fad3: mov    rcx,rdx
    0x2c8fad6: mov    rdi,rbx
    0x2c8fad9: mov    rsi,r15
    0x2c8fadc: mov    rdx,rax
    0x2c8fadf: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8fae4: test   al,al
    0x2c8fae6: jne    2c8fb02
    0x2c8fae8: call   1f55d30 <GameCore::Interfaces::IPlayerGreatPeoplePoints1::GetInterfaceId()@plt>
    0x2c8faed: mov    rcx,rdx
    0x2c8faf0: mov    rdi,rbx
    0x2c8faf3: mov    rsi,r15
    0x2c8faf6: mov    rdx,rax
    0x2c8faf9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8fafe: test   al,al
    0x2c8fb00: je     2c8fb0c
    0x2c8fb02: mov    rdi,r14
    0x2c8fb05: call   1f18b90 <GameCore::Exports::PlayerGreatPeoplePoints::IncrementReference()@plt>
    0x2c8fb0a: jmp    2c8fb0f
    0x2c8fb0c: xor    r14d,r14d
    0x2c8fb0f: mov    rax,r14
    0x2c8fb12: pop    rbx
    0x2c8fb13: pop    r14
    0x2c8fb15: pop    r15
    0x2c8fb17: ret
    */
    throw "TODO: reconstruct 0x2c8fac0";
}
// XP2 pending 0x2c8fb30
GameCore::FixedPoint GameCore::Exports::PlayerGreatPeoplePoints::GetPointsTotal(uint uiGreatPersonClass) {
    /* XP2 assembly
    0x2c8fb30: push   rbx
    0x2c8fb31: mov    rbx,rdi
    0x2c8fb34: mov    rax,QWORD PTR [rsi+0x8]
    0x2c8fb38: test   rax,rax
    0x2c8fb3b: je     2c8fb4a
    0x2c8fb3d: mov    rdi,rbx
    0x2c8fb40: mov    rsi,rax
    0x2c8fb43: call   1fb9618 <GameCore::Player::GreatPeoplePoints::GetPointsTotal(GameCore::GreatPersonClassTypes) const@plt>
    0x2c8fb48: jmp    2c8fb56
    0x2c8fb4a: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c8fb4e: mov    rdi,rbx
    0x2c8fb51: call   1fb8f58 <GameCore::Cache::Player::GreatPeoplePoints::GetPointsTotal(GameCore::GreatPersonClassTypes) const@plt>
    0x2c8fb56: mov    rax,rbx
    0x2c8fb59: pop    rbx
    0x2c8fb5a: ret
    */
    throw "TODO: reconstruct 0x2c8fb30";
}
// XP2 pending 0x2c8fb60
void GameCore::Exports::PlayerGreatPeoplePoints::SetPointsTotal(uint uiGreatPersonClass, GameCore::FixedPoint xValue) {
    /* XP2 assembly
    0x2c8fb60: ret
    */
    throw "TODO: reconstruct 0x2c8fb60";
}
// XP2 pending 0x2c8fb70
void GameCore::Exports::PlayerGreatPeoplePoints::ChangePointsTotal(uint uiGreatPersonClass, GameCore::FixedPoint xChange) {
    /* XP2 assembly
    0x2c8fb70: ret
    */
    throw "TODO: reconstruct 0x2c8fb70";
}
// XP2 pending 0x2c8fb80
GameCore::FixedPoint GameCore::Exports::PlayerGreatPeoplePoints::CalculatePointsPerTurn(uint uiGreatPersonClass) {
    /* XP2 assembly
    0x2c8fb80: push   rbx
    0x2c8fb81: mov    rbx,rdi
    0x2c8fb84: mov    rax,QWORD PTR [rsi+0x8]
    0x2c8fb88: test   rax,rax
    0x2c8fb8b: je     2c8fb9a
    0x2c8fb8d: mov    rdi,rbx
    0x2c8fb90: mov    rsi,rax
    0x2c8fb93: call   1fb9460 <GameCore::Player::GreatPeoplePoints::CalculatePointsPerTurn(GameCore::GreatPersonClassTypes)@plt>
    0x2c8fb98: jmp    2c8fba6
    0x2c8fb9a: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c8fb9e: mov    rdi,rbx
    0x2c8fba1: call   1fb87d0 <GameCore::Cache::Player::GreatPeoplePoints::GetPointsPerTurn(GameCore::GreatPersonClassTypes) const@plt>
    0x2c8fba6: mov    rax,rbx
    0x2c8fba9: pop    rbx
    0x2c8fbaa: ret
    */
    throw "TODO: reconstruct 0x2c8fb80";
}
// XP2 pending 0x2c8fbb0
void GameCore::Exports::PlayerGreatPeoplePoints::FillCache(GameCore::PlayerGreatPeoplePoints::Reflection::Variants1 * pkBuffer) {
    /* XP2 assembly
    0x2c8fbb0: ret
    */
    throw "TODO: reconstruct 0x2c8fbb0";
}
// XP2 pending 0x2c8fb20
void GameCore::Exports::PlayerGreatPeoplePoints::Destroy() {
    /* XP2 assembly
    0x2c8fb20: jmp    1faa240 <GameCore::Exports::PlayerGreatPeoplePoints::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c8fb20";
}
// XP2 pending 0x2c8fc00
unsigned int GameCore::Exports::PlayerGreatPeoplePoints::IncrementReference() {
    /* XP2 assembly
    0x2c8fc00: mov    eax,DWORD PTR [rdi+0x18]
    0x2c8fc03: add    eax,0x1
    0x2c8fc06: mov    DWORD PTR [rdi+0x18],eax
    0x2c8fc09: ret
    */
    throw "TODO: reconstruct 0x2c8fc00";
}
// XP2 pending 0x2c8fc10
unsigned int GameCore::Exports::PlayerGreatPeoplePoints::DecrementReference() {
    /* XP2 assembly
    0x2c8fc10: mov    eax,DWORD PTR [rdi+0x18]
    0x2c8fc13: cmp    eax,0x1
    0x2c8fc16: jne    2c8fc25
    0x2c8fc18: push   rax
    0x2c8fc19: call   1ec1850 <GameCore::Exports::PlayerGreatPeoplePoints::operator delete(void*)@plt>
    0x2c8fc1e: xor    eax,eax
    0x2c8fc20: add    rsp,0x8
    0x2c8fc24: ret
    0x2c8fc25: add    eax,0xffffffff
    0x2c8fc28: mov    DWORD PTR [rdi+0x18],eax
    0x2c8fc2b: ret
    */
    throw "TODO: reconstruct 0x2c8fc10";
}
// XP2 pending 0x2c8fa10
void GameCore::Exports::PlayerGreatPeoplePoints::operator delete(void * p) {
    /* XP2 assembly
    0x2c8fa10: push   rax
    0x2c8fa11: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c8fa16: pop    rax
    0x2c8fa17: ret
    0x2c8fa18: mov    rdi,rax
    0x2c8fa1b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c8fa10";
}
// XP2 pending 0x2c8fa20
void * GameCore::Exports::PlayerGreatPeoplePoints::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c8fa20: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c8fa20";
}
#endif // XP2 scaffold
