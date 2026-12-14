#include "xp2/GameCore/Messages/PlayerTurnComplete.hpp"

namespace xp2::GameCore::Messages {

// XP2 pending 0x2d28060
void PlayerTurnComplete::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d28060: mov    ecx,DWORD PTR [rdi+0x18]
    0x2d28063: mov    r8d,DWORD PTR [rdi+0x1c]
    0x2d28067: lea    r9,[rip+0x25d501]        # 2f8556f <typeinfo name for GameCore::Messages::PlayerSwap+0x10f>
    0x2d2806e: xor    eax,eax
    0x2d28070: mov    rdi,rsi
    0x2d28073: mov    rsi,rdx
    0x2d28076: mov    rdx,r9
    0x2d28079: jmp    1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    */
    xp2::unimplemented(0x2d28060);
}

// XP2 pending 0x2d280d0
PlayerTurnComplete::~PlayerTurnComplete() {
    /* XP2 assembly
    0x2d280d0: push   rbx
    0x2d280d1: mov    rbx,rdi
    0x2d280d4: call   1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    0x2d280d9: mov    rdi,rbx
    0x2d280dc: pop    rbx
    0x2d280dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d280d0);
}

} // namespace xp2::GameCore::Messages
