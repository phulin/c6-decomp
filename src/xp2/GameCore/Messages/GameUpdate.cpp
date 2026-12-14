#include "xp2/GameCore/Messages/GameUpdate.hpp"

namespace xp2::GameCore::Messages {

// XP2 pending 0x2d23730
void GameUpdate::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d23730: mov    ecx,DWORD PTR [rdi+0x18]
    0x2d23733: mov    r8d,DWORD PTR [rdi+0x1c]
    0x2d23737: movzx  r9d,BYTE PTR [rdi+0x20]
    0x2d2373c: lea    r10,[rip+0x26165c]        # 2f84d9f <typeinfo name for GameCore::Messages::GameTurnComplete+0xef>
    0x2d23743: xor    eax,eax
    0x2d23745: mov    rdi,rsi
    0x2d23748: mov    rsi,rdx
    0x2d2374b: mov    rdx,r10
    0x2d2374e: jmp    1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    */
    xp2::unimplemented(0x2d23730);
}

// XP2 pending 0x2d23770
GameUpdate::~GameUpdate() {
    /* XP2 assembly
    0x2d23770: push   rbx
    0x2d23771: mov    rbx,rdi
    0x2d23774: call   1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    0x2d23779: mov    rdi,rbx
    0x2d2377c: pop    rbx
    0x2d2377d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d23770);
}

} // namespace xp2::GameCore::Messages
