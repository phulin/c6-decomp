
#if 0 // XP2 scaffold
// GameCore::Exports::PlayerInfluence
// XP2 pending 0x2c8fc50
GameCore::Exports::PlayerInfluence::PlayerInfluence(GameCore::Player::Influence * pkInfluence) {
    /* XP2 assembly
    0x2c8fc50: push   r14
    0x2c8fc52: push   rbx
    0x2c8fc53: push   rax
    0x2c8fc54: mov    r14,rsi
    0x2c8fc57: mov    rbx,rdi
    0x2c8fc5a: call   1f3c210 <GameCore::Interfaces::IPlayerInfluence1::IPlayerInfluence1()@plt>
    0x2c8fc5f: mov    rax,QWORD PTR [rip+0xe7cdba]        # 3b0ca20 <vtable for GameCore::Exports::PlayerInfluence+0x1d450>
    0x2c8fc66: add    rax,0x10
    0x2c8fc6a: mov    QWORD PTR [rbx],rax
    0x2c8fc6d: mov    QWORD PTR [rbx+0x8],r14
    0x2c8fc71: mov    QWORD PTR [rbx+0x10],0x0
    0x2c8fc79: mov    DWORD PTR [rbx+0x18],0x1
    0x2c8fc80: add    rsp,0x8
    0x2c8fc84: pop    rbx
    0x2c8fc85: pop    r14
    0x2c8fc87: ret
    */
    throw "TODO: reconstruct 0x2c8fc50";
}
// XP2 pending 0x2c8fc90
GameCore::Exports::PlayerInfluence::PlayerInfluence(const GameCore::Cache::Player::Influence * pkInfluence) {
    /* XP2 assembly
    0x2c8fc90: push   r14
    0x2c8fc92: push   rbx
    0x2c8fc93: push   rax
    0x2c8fc94: mov    r14,rsi
    0x2c8fc97: mov    rbx,rdi
    0x2c8fc9a: call   1f3c210 <GameCore::Interfaces::IPlayerInfluence1::IPlayerInfluence1()@plt>
    0x2c8fc9f: mov    rax,QWORD PTR [rip+0xe7cd7a]        # 3b0ca20 <vtable for GameCore::Exports::PlayerInfluence+0x1d450>
    0x2c8fca6: add    rax,0x10
    0x2c8fcaa: mov    QWORD PTR [rbx],rax
    0x2c8fcad: mov    QWORD PTR [rbx+0x8],0x0
    0x2c8fcb5: mov    QWORD PTR [rbx+0x10],r14
    0x2c8fcb9: mov    DWORD PTR [rbx+0x18],0x1
    0x2c8fcc0: add    rsp,0x8
    0x2c8fcc4: pop    rbx
    0x2c8fcc5: pop    r14
    0x2c8fcc7: ret
    */
    throw "TODO: reconstruct 0x2c8fc90";
}
// XP2 pending 0x2c8fcd0
GameCore::Exports::PlayerInfluence::~PlayerInfluence() {
    /* XP2 assembly
    0x2c8fcd0: ret
    */
    throw "TODO: reconstruct 0x2c8fcd0";
}
// XP2 pending 0x2c8fce0
void * GameCore::Exports::PlayerInfluence::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c8fce0: push   r15
    0x2c8fce2: push   r14
    0x2c8fce4: push   rbx
    0x2c8fce5: mov    r15,rdx
    0x2c8fce8: mov    rbx,rsi
    0x2c8fceb: mov    r14,rdi
    0x2c8fcee: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c8fcf3: mov    rcx,rdx
    0x2c8fcf6: mov    rdi,rbx
    0x2c8fcf9: mov    rsi,r15
    0x2c8fcfc: mov    rdx,rax
    0x2c8fcff: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8fd04: test   al,al
    0x2c8fd06: jne    2c8fd22
    0x2c8fd08: call   1f428f0 <GameCore::Interfaces::IPlayerInfluence1::GetInterfaceId()@plt>
    0x2c8fd0d: mov    rcx,rdx
    0x2c8fd10: mov    rdi,rbx
    0x2c8fd13: mov    rsi,r15
    0x2c8fd16: mov    rdx,rax
    0x2c8fd19: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8fd1e: test   al,al
    0x2c8fd20: je     2c8fd2c
    0x2c8fd22: mov    rdi,r14
    0x2c8fd25: call   1fb4a10 <GameCore::Exports::PlayerInfluence::IncrementReference()@plt>
    0x2c8fd2a: jmp    2c8fd2f
    0x2c8fd2c: xor    r14d,r14d
    0x2c8fd2f: mov    rax,r14
    0x2c8fd32: pop    rbx
    0x2c8fd33: pop    r14
    0x2c8fd35: pop    r15
    0x2c8fd37: ret
    */
    throw "TODO: reconstruct 0x2c8fce0";
}
// XP2 pending 0x2c8fd50
bool GameCore::Exports::PlayerInfluence::CanGiveInfluence() const {
    /* XP2 assembly
    0x2c8fd50: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8fd54: test   rax,rax
    0x2c8fd57: je     2c8fd61
    0x2c8fd59: mov    rdi,rax
    0x2c8fd5c: jmp    1fb93d8 <GameCore::Player::Influence::CanGiveInfluence() const@plt>
    0x2c8fd61: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8fd65: jmp    1fb8bd0 <GameCore::Cache::Player::Influence::CanGiveInfluence() const@plt>
    */
    throw "TODO: reconstruct 0x2c8fd50";
}
// XP2 pending 0x2c8fd70
GameCore::FixedPoint GameCore::Exports::PlayerInfluence::GetPointsEarned() const {
    /* XP2 assembly
    0x2c8fd70: push   rbx
    0x2c8fd71: mov    rbx,rdi
    0x2c8fd74: mov    rax,QWORD PTR [rsi+0x8]
    0x2c8fd78: test   rax,rax
    0x2c8fd7b: je     2c8fd8a
    0x2c8fd7d: mov    rdi,rbx
    0x2c8fd80: mov    rsi,rax
    0x2c8fd83: call   1fb8a00 <GameCore::Player::Influence::GetPointsEarned() const@plt>
    0x2c8fd88: jmp    2c8fd96
    0x2c8fd8a: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c8fd8e: mov    rdi,rbx
    0x2c8fd91: call   1fb93e8 <GameCore::Cache::Player::Influence::GetPointsEarned() const@plt>
    0x2c8fd96: mov    rax,rbx
    0x2c8fd99: pop    rbx
    0x2c8fd9a: ret
    */
    throw "TODO: reconstruct 0x2c8fd70";
}
// XP2 pending 0x2c8fda0
GameCore::FixedPoint GameCore::Exports::PlayerInfluence::GetPointsPerTurn() const {
    /* XP2 assembly
    0x2c8fda0: push   rbx
    0x2c8fda1: mov    rbx,rdi
    0x2c8fda4: mov    rax,QWORD PTR [rsi+0x8]
    0x2c8fda8: test   rax,rax
    0x2c8fdab: je     2c8fdba
    0x2c8fdad: mov    rdi,rbx
    0x2c8fdb0: mov    rsi,rax
    0x2c8fdb3: call   1fb9218 <GameCore::Player::Influence::GetPointsPerTurn() const@plt>
    0x2c8fdb8: jmp    2c8fdc6
    0x2c8fdba: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c8fdbe: mov    rdi,rbx
    0x2c8fdc1: call   1fb8e10 <GameCore::Cache::Player::Influence::GetPointsPerTurn() const@plt>
    0x2c8fdc6: mov    rax,rbx
    0x2c8fdc9: pop    rbx
    0x2c8fdca: ret
    */
    throw "TODO: reconstruct 0x2c8fda0";
}
// XP2 pending 0x2c8fdd0
int GameCore::Exports::PlayerInfluence::GetPointsThreshold() const {
    /* XP2 assembly
    0x2c8fdd0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8fdd4: test   rax,rax
    0x2c8fdd7: je     2c8fde1
    0x2c8fdd9: mov    rdi,rax
    0x2c8fddc: jmp    1fb8b58 <GameCore::Player::Influence::GetPointsThreshold() const@plt>
    0x2c8fde1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8fde5: jmp    1fb9110 <GameCore::Cache::Player::Influence::GetPointsThreshold() const@plt>
    */
    throw "TODO: reconstruct 0x2c8fdd0";
}
// XP2 pending 0x2c8fdf0
int GameCore::Exports::PlayerInfluence::GetTokensPerThreshold() const {
    /* XP2 assembly
    0x2c8fdf0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8fdf4: test   rax,rax
    0x2c8fdf7: je     2c8fe01
    0x2c8fdf9: mov    rdi,rax
    0x2c8fdfc: jmp    1fb94e0 <GameCore::Player::Influence::GetTokensPerThreshold() const@plt>
    0x2c8fe01: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8fe05: jmp    1fb91d0 <GameCore::Cache::Player::Influence::GetTokensPerThreshold() const@plt>
    */
    throw "TODO: reconstruct 0x2c8fdf0";
}
// XP2 pending 0x2c8fe10
int GameCore::Exports::PlayerInfluence::GetTokensToGive() const {
    /* XP2 assembly
    0x2c8fe10: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8fe14: test   rax,rax
    0x2c8fe17: je     2c8fe21
    0x2c8fe19: mov    rdi,rax
    0x2c8fe1c: jmp    1fb9628 <GameCore::Player::Influence::GetTokensToGive() const@plt>
    0x2c8fe21: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8fe25: jmp    1fb9518 <GameCore::Cache::Player::Influence::GetTokensToGive() const@plt>
    */
    throw "TODO: reconstruct 0x2c8fe10";
}
// XP2 pending 0x2c8fe30
bool GameCore::Exports::PlayerInfluence::CanReceiveInfluence() const {
    /* XP2 assembly
    0x2c8fe30: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8fe34: test   rax,rax
    0x2c8fe37: je     2c8fe41
    0x2c8fe39: mov    rdi,rax
    0x2c8fe3c: jmp    1fb8c58 <GameCore::Player::Influence::CanReceiveInfluence() const@plt>
    0x2c8fe41: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8fe45: jmp    1fb9408 <GameCore::Cache::Player::Influence::CanReceiveInfluence() const@plt>
    */
    throw "TODO: reconstruct 0x2c8fe30";
}
// XP2 pending 0x2c8fe50
GameCore::PlayerTypes GameCore::Exports::PlayerInfluence::GetSuzerain() const {
    /* XP2 assembly
    0x2c8fe50: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8fe54: test   rax,rax
    0x2c8fe57: je     2c8fe61
    0x2c8fe59: mov    rdi,rax
    0x2c8fe5c: jmp    1fb8c08 <GameCore::Player::Influence::GetSuzerain() const@plt>
    0x2c8fe61: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8fe65: jmp    1fb90d0 <GameCore::Cache::Player::Influence::GetSuzerain() const@plt>
    */
    throw "TODO: reconstruct 0x2c8fe50";
}
// XP2 pending 0x2c8fe70
int GameCore::Exports::PlayerInfluence::GetTokensReceived(GameCore::PlayerTypes eFromPlayer) const {
    /* XP2 assembly
    0x2c8fe70: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8fe74: test   rax,rax
    0x2c8fe77: je     2c8fe81
    0x2c8fe79: mov    rdi,rax
    0x2c8fe7c: jmp    1fb9078 <GameCore::Player::Influence::GetTokensReceived(GameCore::PlayerTypes) const@plt>
    0x2c8fe81: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8fe85: jmp    1fb8b38 <GameCore::Cache::Player::Influence::GetTokensReceived(GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c8fe70";
}
// XP2 pending 0x2c8fe90
int GameCore::Exports::PlayerInfluence::GetMostTokensReceived() const {
    /* XP2 assembly
    0x2c8fe90: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8fe94: test   rax,rax
    0x2c8fe97: je     2c8fea1
    0x2c8fe99: mov    rdi,rax
    0x2c8fe9c: jmp    1fb95b0 <GameCore::Player::Influence::GetMostTokensReceived() const@plt>
    0x2c8fea1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8fea5: jmp    1fb9198 <GameCore::Cache::Player::Influence::GetMostTokensReceived() const@plt>
    */
    throw "TODO: reconstruct 0x2c8fe90";
}
// XP2 pending 0x2c8feb0
void GameCore::Exports::PlayerInfluence::FillCache(GameCore::PlayerInfluence::Reflection::Variants1 * pkBuffer) {
    /* XP2 assembly
    0x2c8feb0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c8feb4: jmp    1e5b170 <GameCore::Cache::Player::Influence::Fill(GameCore::Player::Influence const*, GameCore::PlayerInfluence::Reflection::Variants1*)@plt>
    */
    throw "TODO: reconstruct 0x2c8feb0";
}
// XP2 pending 0x2c8fd40
void GameCore::Exports::PlayerInfluence::Destroy() {
    /* XP2 assembly
    0x2c8fd40: jmp    1e79140 <GameCore::Exports::PlayerInfluence::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c8fd40";
}
// XP2 pending 0x2c8ff00
unsigned int GameCore::Exports::PlayerInfluence::IncrementReference() {
    /* XP2 assembly
    0x2c8ff00: mov    eax,DWORD PTR [rdi+0x18]
    0x2c8ff03: add    eax,0x1
    0x2c8ff06: mov    DWORD PTR [rdi+0x18],eax
    0x2c8ff09: ret
    */
    throw "TODO: reconstruct 0x2c8ff00";
}
// XP2 pending 0x2c8ff10
unsigned int GameCore::Exports::PlayerInfluence::DecrementReference() {
    /* XP2 assembly
    0x2c8ff10: mov    eax,DWORD PTR [rdi+0x18]
    0x2c8ff13: cmp    eax,0x1
    0x2c8ff16: jne    2c8ff25
    0x2c8ff18: push   rax
    0x2c8ff19: call   1e175d0 <GameCore::Exports::PlayerInfluence::operator delete(void*)@plt>
    0x2c8ff1e: xor    eax,eax
    0x2c8ff20: add    rsp,0x8
    0x2c8ff24: ret
    0x2c8ff25: add    eax,0xffffffff
    0x2c8ff28: mov    DWORD PTR [rdi+0x18],eax
    0x2c8ff2b: ret
    */
    throw "TODO: reconstruct 0x2c8ff10";
}
// XP2 pending 0x2c8fc30
void GameCore::Exports::PlayerInfluence::operator delete(void * p) {
    /* XP2 assembly
    0x2c8fc30: push   rax
    0x2c8fc31: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c8fc36: pop    rax
    0x2c8fc37: ret
    0x2c8fc38: mov    rdi,rax
    0x2c8fc3b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c8fc30";
}
// XP2 pending 0x2c8fc40
void * GameCore::Exports::PlayerInfluence::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c8fc40: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c8fc40";
}
#endif // XP2 scaffold
