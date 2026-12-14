
#if 0 // XP2 scaffold
// GameCore::Exports::GameAsynch
// XP2 pending 0x2c86bd0
GameCore::Exports::GameAsynch::GameAsynch(GameCore::Game::Instance * pkGame) {
    /* XP2 assembly
    0x2c86bd0: push   r14
    0x2c86bd2: push   rbx
    0x2c86bd3: push   rax
    0x2c86bd4: mov    r14,rsi
    0x2c86bd7: mov    rbx,rdi
    0x2c86bda: call   1e55dd0 <GameCore::Interfaces::IGameAsynch1::IGameAsynch1()@plt>
    0x2c86bdf: mov    rax,QWORD PTR [rip+0xe8484a]        # 3b0b430 <vtable for GameCore::Exports::GameAsynch+0x1e1f0>
    0x2c86be6: add    rax,0x10
    0x2c86bea: mov    QWORD PTR [rbx],rax
    0x2c86bed: mov    QWORD PTR [rbx+0x8],r14
    0x2c86bf1: mov    QWORD PTR [rbx+0x10],0x0
    0x2c86bf9: mov    DWORD PTR [rbx+0x18],0x1
    0x2c86c00: add    rsp,0x8
    0x2c86c04: pop    rbx
    0x2c86c05: pop    r14
    0x2c86c07: ret
    */
    throw "TODO: reconstruct 0x2c86bd0";
}
// XP2 pending 0x2c86c10
GameCore::Exports::GameAsynch::GameAsynch(const GameCore::Cache::Game::Instance * pkGame) {
    /* XP2 assembly
    0x2c86c10: push   r14
    0x2c86c12: push   rbx
    0x2c86c13: push   rax
    0x2c86c14: mov    r14,rsi
    0x2c86c17: mov    rbx,rdi
    0x2c86c1a: call   1e55dd0 <GameCore::Interfaces::IGameAsynch1::IGameAsynch1()@plt>
    0x2c86c1f: mov    rax,QWORD PTR [rip+0xe8480a]        # 3b0b430 <vtable for GameCore::Exports::GameAsynch+0x1e1f0>
    0x2c86c26: add    rax,0x10
    0x2c86c2a: mov    QWORD PTR [rbx],rax
    0x2c86c2d: mov    QWORD PTR [rbx+0x8],0x0
    0x2c86c35: mov    QWORD PTR [rbx+0x10],r14
    0x2c86c39: mov    DWORD PTR [rbx+0x18],0x1
    0x2c86c40: add    rsp,0x8
    0x2c86c44: pop    rbx
    0x2c86c45: pop    r14
    0x2c86c47: ret
    */
    throw "TODO: reconstruct 0x2c86c10";
}
// XP2 pending 0x2c86c50
GameCore::Exports::GameAsynch::~GameAsynch() {
    /* XP2 assembly
    0x2c86c50: ret
    */
    throw "TODO: reconstruct 0x2c86c50";
}
// XP2 pending 0x2c86c60
void * GameCore::Exports::GameAsynch::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c86c60: push   r15
    0x2c86c62: push   r14
    0x2c86c64: push   rbx
    0x2c86c65: mov    r15,rdx
    0x2c86c68: mov    rbx,rsi
    0x2c86c6b: mov    r14,rdi
    0x2c86c6e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c86c73: mov    rcx,rdx
    0x2c86c76: mov    rdi,rbx
    0x2c86c79: mov    rsi,r15
    0x2c86c7c: mov    rdx,rax
    0x2c86c7f: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c86c84: test   al,al
    0x2c86c86: jne    2c86ca2
    0x2c86c88: call   1f379d0 <GameCore::Interfaces::IGameAsynch1::GetInterfaceId()@plt>
    0x2c86c8d: mov    rcx,rdx
    0x2c86c90: mov    rdi,rbx
    0x2c86c93: mov    rsi,r15
    0x2c86c96: mov    rdx,rax
    0x2c86c99: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c86c9e: test   al,al
    0x2c86ca0: je     2c86cac
    0x2c86ca2: mov    rdi,r14
    0x2c86ca5: call   1e469c0 <GameCore::Exports::GameAsynch::IncrementReference()@plt>
    0x2c86caa: jmp    2c86caf
    0x2c86cac: xor    r14d,r14d
    0x2c86caf: mov    rax,r14
    0x2c86cb2: pop    rbx
    0x2c86cb3: pop    r14
    0x2c86cb5: pop    r15
    0x2c86cb7: ret
    */
    throw "TODO: reconstruct 0x2c86c60";
}
// XP2 pending 0x2c86cf0
bool GameCore::Exports::GameAsynch::IsAiProcessing() const {
    /* XP2 assembly
    0x2c86cf0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c86cf4: test   rdi,rdi
    0x2c86cf7: je     2c86cfe
    0x2c86cf9: jmp    1e4e460 <GameCore::Game::Instance::IsAiProcessing() const@plt>
    0x2c86cfe: xor    eax,eax
    0x2c86d00: ret
    */
    throw "TODO: reconstruct 0x2c86cf0";
}
// XP2 pending 0x2c86d10
bool GameCore::Exports::GameAsynch::IsTurnProcessing() const {
    /* XP2 assembly
    0x2c86d10: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c86d14: test   rdi,rdi
    0x2c86d17: je     2c86d1e
    0x2c86d19: jmp    1e4cfd0 <GameCore::Game::Instance::IsTurnProcessing() const@plt>
    0x2c86d1e: xor    eax,eax
    0x2c86d20: ret
    */
    throw "TODO: reconstruct 0x2c86d10";
}
// XP2 pending 0x2c86d30
bool GameCore::Exports::GameAsynch::NeedsTurnAdvance() const {
    /* XP2 assembly
    0x2c86d30: jmp    1f9bf70 <GameCore::Game::Processor::NeedsTurnAdvance()@plt>
    */
    throw "TODO: reconstruct 0x2c86d30";
}
// XP2 pending 0x2c86d40
bool GameCore::Exports::GameAsynch::IsHumanFirstActivated() const {
    /* XP2 assembly
    0x2c86d40: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c86d44: test   rdi,rdi
    0x2c86d47: je     2c86d4e
    0x2c86d49: jmp    1e0e450 <GameCore::Game::Instance::IsHumanFirstActivated() const@plt>
    0x2c86d4e: xor    eax,eax
    0x2c86d50: ret
    */
    throw "TODO: reconstruct 0x2c86d40";
}
// XP2 pending 0x2c86dc0
GameCore::PlayerTypes GameCore::Exports::GameAsynch::GetFirstTurnActiveHuman() const {
    /* XP2 assembly
    0x2c86dc0: push   rax
    0x2c86dc1: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c86dc5: test   rdi,rdi
    0x2c86dc8: je     2c86dd8
    0x2c86dca: call   1f0a5d0 <GameCore::Game::Instance::GetPlayerManager()@plt>
    0x2c86dcf: mov    rdi,rax
    0x2c86dd2: pop    rax
    0x2c86dd3: jmp    1ef1040 <GameCore::Player::Manager::GetFirstTurnActiveHuman() const@plt>
    0x2c86dd8: mov    eax,0xffffffff
    0x2c86ddd: pop    rcx
    0x2c86dde: ret
    */
    throw "TODO: reconstruct 0x2c86dc0";
}
// XP2 pending 0x2c86de0
GameCore::PlayerTypes GameCore::Exports::GameAsynch::GetPlayerProcessingAutomation() const {
    /* XP2 assembly
    0x2c86de0: jmp    1f6dae0 <GameCore::Player::Processor::GetPlayerProcessingAutomation()@plt>
    */
    throw "TODO: reconstruct 0x2c86de0";
}
// XP2 pending 0x2c86d60
int GameCore::Exports::GameAsynch::GetCurrentPhase() const {
    /* XP2 assembly
    0x2c86d60: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c86d64: test   rdi,rdi
    0x2c86d67: je     2c86d6e
    0x2c86d69: jmp    1fb90c0 <GameCore::Game::Instance::GetCurrentTurnPhase() const@plt>
    0x2c86d6e: xor    eax,eax
    0x2c86d70: ret
    */
    throw "TODO: reconstruct 0x2c86d60";
}
// XP2 pending 0x2c86d80
bool GameCore::Exports::GameAsynch::IsAllowStrategicCommands(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2c86d80: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c86d84: test   rdi,rdi
    0x2c86d87: je     2c86d8e
    0x2c86d89: jmp    1fb9050 <GameCore::Game::Instance::IsAllowStrategicCommands(GameCore::PlayerTypes)@plt>
    0x2c86d8e: xor    eax,eax
    0x2c86d90: ret
    */
    throw "TODO: reconstruct 0x2c86d80";
}
// XP2 pending 0x2c86da0
bool GameCore::Exports::GameAsynch::IsAllowTacticalCommands(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2c86da0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c86da4: test   rdi,rdi
    0x2c86da7: je     2c86dae
    0x2c86da9: jmp    1fb9528 <GameCore::Game::Instance::IsAllowTacticalCommands(GameCore::PlayerTypes)@plt>
    0x2c86dae: xor    eax,eax
    0x2c86db0: ret
    */
    throw "TODO: reconstruct 0x2c86da0";
}
// XP2 pending 0x2c86df0
int GameCore::Exports::GameAsynch::GetCurrentTurn() const {
    /* XP2 assembly
    0x2c86df0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c86df4: test   rax,rax
    0x2c86df7: je     2c86e01
    0x2c86df9: mov    rdi,rax
    0x2c86dfc: jmp    1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2c86e01: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c86e05: jmp    1fb8fb0 <GameCore::Cache::Game::Instance::GetCurrentGameTurn() const@plt>
    */
    throw "TODO: reconstruct 0x2c86df0";
}
// XP2 pending 0x2c86e10
uint32 GameCore::Exports::GameAsynch::GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes playerID, bool scaleOffTurn) const {
    /* XP2 assembly
    0x2c86e10: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c86e14: test   rdi,rdi
    0x2c86e17: je     2c86e21
    0x2c86e19: movzx  edx,dl
    0x2c86e1c: jmp    1e619b0 <GameCore::Game::Instance::GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes, bool)@plt>
    0x2c86e21: xor    eax,eax
    0x2c86e23: ret
    */
    throw "TODO: reconstruct 0x2c86e10";
}
// XP2 pending 0x2c86e30
uint32 GameCore::Exports::GameAsynch::CountSeqHumanTurnsUntilPlayerTurn(GameCore::PlayerTypes playerID, bool onlyCountFinishedPlayers) const {
    /* XP2 assembly
    0x2c86e30: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c86e34: test   rdi,rdi
    0x2c86e37: je     2c86e41
    0x2c86e39: movzx  edx,dl
    0x2c86e3c: jmp    1f362a0 <GameCore::Game::Instance::CountSeqHumanTurnsUntilPlayerTurn(GameCore::PlayerTypes, bool)@plt>
    0x2c86e41: xor    eax,eax
    0x2c86e43: ret
    */
    throw "TODO: reconstruct 0x2c86e30";
}
// XP2 pending 0x2c86e50
uint32 GameCore::Exports::GameAsynch::GetBasePhaseTimeLimit() const {
    /* XP2 assembly
    0x2c86e50: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c86e54: test   rdi,rdi
    0x2c86e57: je     2c86e5e
    0x2c86e59: jmp    1f638b0 <GameCore::Game::Instance::GetBasePhaseTimeLimit()@plt>
    0x2c86e5e: xor    eax,eax
    0x2c86e60: ret
    */
    throw "TODO: reconstruct 0x2c86e50";
}
// XP2 pending 0x2c86cd0
GameCore::PlayerTypes GameCore::Exports::GameAsynch::GetLocalPlayer() const {
    /* XP2 assembly
    0x2c86cd0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c86cd4: test   rax,rax
    0x2c86cd7: je     2c86ce1
    0x2c86cd9: mov    rdi,rax
    0x2c86cdc: jmp    1fb93a0 <GameCore::Game::Instance::GetLocalPlayer() const@plt>
    0x2c86ce1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c86ce5: jmp    1fb8998 <GameCore::Cache::Game::Instance::GetLocalPlayer() const@plt>
    */
    throw "TODO: reconstruct 0x2c86cd0";
}
// XP2 pending 0x2c86cc0
void GameCore::Exports::GameAsynch::Destroy() {
    /* XP2 assembly
    0x2c86cc0: jmp    1f76ce0 <GameCore::Exports::GameAsynch::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c86cc0";
}
// XP2 pending 0x2c86eb0
unsigned int GameCore::Exports::GameAsynch::IncrementReference() {
    /* XP2 assembly
    0x2c86eb0: mov    eax,DWORD PTR [rdi+0x18]
    0x2c86eb3: add    eax,0x1
    0x2c86eb6: mov    DWORD PTR [rdi+0x18],eax
    0x2c86eb9: ret
    */
    throw "TODO: reconstruct 0x2c86eb0";
}
// XP2 pending 0x2c86ec0
unsigned int GameCore::Exports::GameAsynch::DecrementReference() {
    /* XP2 assembly
    0x2c86ec0: mov    eax,DWORD PTR [rdi+0x18]
    0x2c86ec3: cmp    eax,0x1
    0x2c86ec6: jne    2c86ed5
    0x2c86ec8: push   rax
    0x2c86ec9: call   1e4ca00 <GameCore::Exports::GameAsynch::operator delete(void*)@plt>
    0x2c86ece: xor    eax,eax
    0x2c86ed0: add    rsp,0x8
    0x2c86ed4: ret
    0x2c86ed5: add    eax,0xffffffff
    0x2c86ed8: mov    DWORD PTR [rdi+0x18],eax
    0x2c86edb: ret
    */
    throw "TODO: reconstruct 0x2c86ec0";
}
// XP2 pending 0x2c86bb0
void GameCore::Exports::GameAsynch::operator delete(void * p) {
    /* XP2 assembly
    0x2c86bb0: push   rax
    0x2c86bb1: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c86bb6: pop    rax
    0x2c86bb7: ret
    0x2c86bb8: mov    rdi,rax
    0x2c86bbb: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c86bb0";
}
// XP2 pending 0x2c86bc0
void * GameCore::Exports::GameAsynch::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c86bc0: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c86bc0";
}
#endif // XP2 scaffold
