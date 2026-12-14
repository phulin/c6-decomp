#include "xp2/GameCore/GameSummary/XP1PlayerDataProvider.hpp"

namespace xp2::GameCore::GameSummary {

// XP2 pending 0x2dcb9e0
bool XP1PlayerDataProvider::Initialize(GameCore::Game::Instance & game) {
    /* XP2 assembly
    0x2dcb9e0: mov    al,0x1
    0x2dcb9e2: ret
    */
    xp2::unimplemented(0x2dcb9e0);
}

// XP2 pending 0x2dcb9f0
void XP1PlayerDataProvider::CollectPlayerTurnData(GameCore::Player::Instance & player, int turn) {
    /* XP2 assembly
    0x2dcb9f0: ret
    */
    xp2::unimplemented(0x2dcb9f0);
}

// XP2 pending 0x2dcba00
void XP1PlayerDataProvider::CollectCityTurnData(GameCore::City::Instance & city, int turn) {
    /* XP2 assembly
    0x2dcba00: ret
    */
    xp2::unimplemented(0x2dcba00);
}

// XP2 pending 0x2dcba20
XP1PlayerDataProvider::~XP1PlayerDataProvider() {
    /* XP2 assembly
    0x2dcba20: push   rbx
    0x2dcba21: mov    rbx,rdi
    0x2dcba24: call   1ed04c0 <GameCore::GameSummary::TurnDataProvider::~TurnDataProvider()@plt>
    0x2dcba29: mov    rdi,rbx
    0x2dcba2c: pop    rbx
    0x2dcba2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dcba20);
}

// XP2 pending 0x2dcbab0
XP1PlayerDataProvider::XP1PlayerDataProvider() {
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
    xp2::unimplemented(0x2dcbab0);
}

} // namespace xp2::GameCore::GameSummary
