
#if 0 // XP2 scaffold
// GameCore::GameSummary::XP1PlayerDataProvider
// XP2 pending 0x2dcba20
GameCore::GameSummary::XP1PlayerDataProvider::~XP1PlayerDataProvider() {
    /* XP2 assembly
    0x2dcba20: push   rbx
    0x2dcba21: mov    rbx,rdi
    0x2dcba24: call   1ed04c0 <GameCore::GameSummary::TurnDataProvider::~TurnDataProvider()@plt>
    0x2dcba29: mov    rdi,rbx
    0x2dcba2c: pop    rbx
    0x2dcba2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2dcba20";
}
// XP2 pending 0x2dcbab0
GameCore::GameSummary::XP1PlayerDataProvider::XP1PlayerDataProvider() {
    /* XP2 assembly
    0x2dcbab0: push   rbx
    0x2dcbab1: mov    rbx,rdi
    0x2dcbab4: call   1f6e210 <GameCore::GameSummary::TurnDataProvider::TurnDataProvider()@plt>
    0x2dcbab9: mov    rax,QWORD PTR [rip+0xd42d70]        # 3b0e830 <vtable for GameCore::GameSummary::XP1PlayerDataProvider+0xa550>
    0x2dcbac0: add    rax,0x10
    0x2dcbac4: mov    QWORD PTR [rbx],rax
    0x2dcbac7: pop    rbx
    0x2dcbac8: ret
    */
    throw "TODO: reconstruct 0x2dcbab0";
}
// XP2 pending 0x2dcb9e0
bool GameCore::GameSummary::XP1PlayerDataProvider::Initialize(GameCore::Game::Instance & game) {
    /* XP2 assembly
    0x2dcb9e0: mov    al,0x1
    0x2dcb9e2: ret
    */
    throw "TODO: reconstruct 0x2dcb9e0";
}
// XP2 pending 0x2dcb9f0
void GameCore::GameSummary::XP1PlayerDataProvider::CollectPlayerTurnData(GameCore::Player::Instance & player, int turn) {
    /* XP2 assembly
    0x2dcb9f0: ret
    */
    throw "TODO: reconstruct 0x2dcb9f0";
}
// XP2 pending 0x2dcba00
void GameCore::GameSummary::XP1PlayerDataProvider::CollectCityTurnData(GameCore::City::Instance & city, int turn) {
    /* XP2 assembly
    0x2dcba00: ret
    */
    throw "TODO: reconstruct 0x2dcba00";
}
#endif // XP2 scaffold
