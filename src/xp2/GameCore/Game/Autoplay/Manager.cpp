#include "xp2/GameCore/Game/Autoplay/Manager.hpp"

namespace xp2::GameCore::Game::Autoplay {

// XP2 pending 0x28248f0
void Manager::SetDisableAssertsForAutoplay(bool bState) {
    /* XP2 assembly
    0x28248f0: mov    rax,QWORD PTR [rip+0x12f0b41]        # 3b15438 <GameCore::Game::Autoplay::Manager::m_bActive-0xee674>
    0x28248f7: cmp    BYTE PTR [rax],0x0
    0x28248fa: je     28248fd
    0x28248fc: ret
    0x28248fd: mov    rax,QWORD PTR [rip+0x12fd1bc]        # 3b21ac0 <GameCore::Game::Autoplay::Manager::m_bDisableAssertsWhileActive-0xe1fef>
    0x2824904: mov    BYTE PTR [rax],dil
    0x2824907: ret
    */
    xp2::unimplemented(0x28248f0);
}

// XP2 pending 0x2a26a20
bool Manager::IsActive() {
    /* XP2 assembly
    0x2a26a20: mov    rax,QWORD PTR [rip+0x10eea11]        # 3b15438 <GameCore::Game::Autoplay::Manager::m_bActive-0xee674>
    0x2a26a27: mov    al,BYTE PTR [rax]
    0x2a26a29: ret
    */
    xp2::unimplemented(0x2a26a20);
}

// XP2 pending 0x2ca07b0
int Manager::GetTurns() {
    /* XP2 assembly
    0x2ca07b0: mov    rax,QWORD PTR [rip+0xe6dcb1]        # 3b0e468 <GameCore::Game::Autoplay::Manager::m_iTurns-0xf5640>
    0x2ca07b7: mov    eax,DWORD PTR [rax]
    0x2ca07b9: ret
    */
    xp2::unimplemented(0x2ca07b0);
}

// XP2 pending 0x2ca07c0
GameCore::PlayerTypes Manager::GetReturnAsPlayer() {
    /* XP2 assembly
    0x2ca07c0: mov    rax,QWORD PTR [rip+0xe660d9]        # 3b068a0 <GameCore::Game::Autoplay::Manager::m_eLocalPlayerResumeAs-0xf94f0>
    0x2ca07c7: mov    eax,DWORD PTR [rax]
    0x2ca07c9: ret
    */
    xp2::unimplemented(0x2ca07c0);
}

// XP2 pending 0x2ca07d0
GameCore::PlayerTypes Manager::GetObserveAsPlayer() {
    /* XP2 assembly
    0x2ca07d0: mov    rax,QWORD PTR [rip+0xe79c51]        # 3b1a428 <GameCore::Game::Autoplay::Manager::m_eLocalObserveAs-0xe596c>
    0x2ca07d7: mov    eax,DWORD PTR [rax]
    0x2ca07d9: ret
    */
    xp2::unimplemented(0x2ca07d0);
}

// XP2 pending 0x2ca07e0
bool Manager::GetDisableAssertsForAutoplay() {
    /* XP2 assembly
    0x2ca07e0: mov    rax,QWORD PTR [rip+0xe812d9]        # 3b21ac0 <GameCore::Game::Autoplay::Manager::m_bDisableAssertsWhileActive-0xe1fef>
    0x2ca07e7: mov    al,BYTE PTR [rax]
    0x2ca07e9: ret
    */
    xp2::unimplemented(0x2ca07e0);
}

} // namespace xp2::GameCore::Game::Autoplay
