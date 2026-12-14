#include "xp2/GameCore/Messages/PlayerTurnUnready.hpp"

namespace xp2::GameCore::Messages {

// XP2 pending 0x2d28490
void PlayerTurnUnready::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d28490: mov    ecx,DWORD PTR [rdi+0x18]
    0x2d28493: lea    r8,[rip+0x25c7a8]        # 2f84c42 <typeinfo name for GameCore::Messages::GamePaused+0x32>
    0x2d2849a: xor    eax,eax
    0x2d2849c: mov    rdi,rsi
    0x2d2849f: mov    rsi,rdx
    0x2d284a2: mov    rdx,r8
    0x2d284a5: jmp    1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    */
    xp2::unimplemented(0x2d28490);
}

// XP2 pending 0x2d284c0
PlayerTurnUnready::~PlayerTurnUnready() {
    /* XP2 assembly
    0x2d284c0: push   rbx
    0x2d284c1: mov    rbx,rdi
    0x2d284c4: call   1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    0x2d284c9: mov    rdi,rbx
    0x2d284cc: pop    rbx
    0x2d284cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d284c0);
}

} // namespace xp2::GameCore::Messages
