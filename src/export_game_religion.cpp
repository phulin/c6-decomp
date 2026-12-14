
#if 0 // XP2 scaffold
// GameCore::Exports::GameReligion
// XP2 pending 0x2c88ad0
GameCore::Exports::GameReligion::GameReligion(GameCore::Game::Religion * pkGameReligion) {
    /* XP2 assembly
    0x2c88ad0: push   r14
    0x2c88ad2: push   rbx
    0x2c88ad3: push   rax
    0x2c88ad4: mov    r14,rsi
    0x2c88ad7: mov    rbx,rdi
    0x2c88ada: call   1f7a390 <GameCore::Interfaces::IGameReligion1::IGameReligion1()@plt>
    0x2c88adf: mov    rax,QWORD PTR [rip+0xe81ac2]        # 3b0a5a8 <vtable for GameCore::Exports::GameReligion+0x1caf8>
    0x2c88ae6: add    rax,0x10
    0x2c88aea: mov    QWORD PTR [rbx],rax
    0x2c88aed: mov    QWORD PTR [rbx+0x8],r14
    0x2c88af1: mov    DWORD PTR [rbx+0x10],0x1
    0x2c88af8: add    rsp,0x8
    0x2c88afc: pop    rbx
    0x2c88afd: pop    r14
    0x2c88aff: ret
    */
    throw "TODO: reconstruct 0x2c88ad0";
}
// XP2 pending 0x2c88b00
GameCore::Exports::GameReligion::~GameReligion() {
    /* XP2 assembly
    0x2c88b00: ret
    */
    throw "TODO: reconstruct 0x2c88b00";
}
// XP2 pending 0x2c88b10
void * GameCore::Exports::GameReligion::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c88b10: push   r15
    0x2c88b12: push   r14
    0x2c88b14: push   rbx
    0x2c88b15: mov    r15,rdx
    0x2c88b18: mov    rbx,rsi
    0x2c88b1b: mov    r14,rdi
    0x2c88b1e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c88b23: mov    rcx,rdx
    0x2c88b26: mov    rdi,rbx
    0x2c88b29: mov    rsi,r15
    0x2c88b2c: mov    rdx,rax
    0x2c88b2f: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c88b34: test   al,al
    0x2c88b36: jne    2c88b52
    0x2c88b38: call   1e492e0 <GameCore::Interfaces::IGameReligion1::GetInterfaceId()@plt>
    0x2c88b3d: mov    rcx,rdx
    0x2c88b40: mov    rdi,rbx
    0x2c88b43: mov    rsi,r15
    0x2c88b46: mov    rdx,rax
    0x2c88b49: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c88b4e: test   al,al
    0x2c88b50: je     2c88b5c
    0x2c88b52: mov    rdi,r14
    0x2c88b55: call   1e32de0 <GameCore::Exports::GameReligion::IncrementReference()@plt>
    0x2c88b5a: jmp    2c88b5f
    0x2c88b5c: xor    r14d,r14d
    0x2c88b5f: mov    rax,r14
    0x2c88b62: pop    rbx
    0x2c88b63: pop    r14
    0x2c88b65: pop    r15
    0x2c88b67: ret
    */
    throw "TODO: reconstruct 0x2c88b10";
}
// XP2 pending 0x2c88b80
uint GameCore::Exports::GameReligion::GetReligionsSize() {
    /* XP2 assembly
    0x2c88b80: xor    eax,eax
    0x2c88b82: ret
    */
    throw "TODO: reconstruct 0x2c88b80";
}
// XP2 pending 0x2c88b90
void GameCore::Exports::GameReligion::GetReligions(GameCore::GameReligion::Reflection::ReligionEntry1 * pkBuffer, uint uiBufferSize) {
    /* XP2 assembly
    0x2c88b90: ret
    */
    throw "TODO: reconstruct 0x2c88b90";
}
// XP2 pending 0x2c88ba0
bool GameCore::Exports::GameReligion::HasBeenFounded(GameCore::ReligionTypes eReligion) const {
    /* XP2 assembly
    0x2c88ba0: xor    eax,eax
    0x2c88ba2: ret
    */
    throw "TODO: reconstruct 0x2c88ba0";
}
// XP2 pending 0x2c88bb0
bool GameCore::Exports::GameReligion::HasBeliefEachType(GameCore::ReligionTypes eReligion, GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2c88bb0: xor    eax,eax
    0x2c88bb2: ret
    */
    throw "TODO: reconstruct 0x2c88bb0";
}
// XP2 pending 0x2c88bc0
bool GameCore::Exports::GameReligion::IsInSomePantheon(GameCore::BeliefTypes eBelief) const {
    /* XP2 assembly
    0x2c88bc0: xor    eax,eax
    0x2c88bc2: ret
    */
    throw "TODO: reconstruct 0x2c88bc0";
}
// XP2 pending 0x2c88bd0
bool GameCore::Exports::GameReligion::IsInSomeReligion(GameCore::BeliefTypes eBelief) const {
    /* XP2 assembly
    0x2c88bd0: xor    eax,eax
    0x2c88bd2: ret
    */
    throw "TODO: reconstruct 0x2c88bd0";
}
// XP2 pending 0x2c88be0
bool GameCore::Exports::GameReligion::IsNewTypeForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const {
    /* XP2 assembly
    0x2c88be0: xor    eax,eax
    0x2c88be2: ret
    */
    throw "TODO: reconstruct 0x2c88be0";
}
// XP2 pending 0x2c88bf0
bool GameCore::Exports::GameReligion::IsTooManyForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const {
    /* XP2 assembly
    0x2c88bf0: xor    eax,eax
    0x2c88bf2: ret
    */
    throw "TODO: reconstruct 0x2c88bf0";
}
// XP2 pending 0x2c88b70
void GameCore::Exports::GameReligion::Destroy() {
    /* XP2 assembly
    0x2c88b70: jmp    1e74ab0 <GameCore::Exports::GameReligion::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c88b70";
}
// XP2 pending 0x2c88c40
unsigned int GameCore::Exports::GameReligion::IncrementReference() {
    /* XP2 assembly
    0x2c88c40: mov    eax,DWORD PTR [rdi+0x10]
    0x2c88c43: add    eax,0x1
    0x2c88c46: mov    DWORD PTR [rdi+0x10],eax
    0x2c88c49: ret
    */
    throw "TODO: reconstruct 0x2c88c40";
}
// XP2 pending 0x2c88c50
unsigned int GameCore::Exports::GameReligion::DecrementReference() {
    /* XP2 assembly
    0x2c88c50: mov    eax,DWORD PTR [rdi+0x10]
    0x2c88c53: cmp    eax,0x1
    0x2c88c56: jne    2c88c65
    0x2c88c58: push   rax
    0x2c88c59: call   1f176b0 <GameCore::Exports::GameReligion::operator delete(void*)@plt>
    0x2c88c5e: xor    eax,eax
    0x2c88c60: add    rsp,0x8
    0x2c88c64: ret
    0x2c88c65: add    eax,0xffffffff
    0x2c88c68: mov    DWORD PTR [rdi+0x10],eax
    0x2c88c6b: ret
    */
    throw "TODO: reconstruct 0x2c88c50";
}
// XP2 pending 0x2c88ab0
void GameCore::Exports::GameReligion::operator delete(void * p) {
    /* XP2 assembly
    0x2c88ab0: push   rax
    0x2c88ab1: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c88ab6: pop    rax
    0x2c88ab7: ret
    0x2c88ab8: mov    rdi,rax
    0x2c88abb: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c88ab0";
}
// XP2 pending 0x2c88ac0
void * GameCore::Exports::GameReligion::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c88ac0: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c88ac0";
}
#endif // XP2 scaffold
