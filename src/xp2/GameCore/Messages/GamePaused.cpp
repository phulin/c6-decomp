#include "xp2/GameCore/Messages/GamePaused.hpp"

namespace xp2::GameCore::Messages {

// XP2 pending 0x2d23190
void GamePaused::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d23190: movzx  ecx,BYTE PTR [rdi+0x18]
    0x2d23194: lea    r8,[rip+0x261a09]        # 2f84ba4 <typeinfo name for GameCore::Messages::DiplomacyStatement+0x34>
    0x2d2319b: xor    eax,eax
    0x2d2319d: mov    rdi,rsi
    0x2d231a0: mov    rsi,rdx
    0x2d231a3: mov    rdx,r8
    0x2d231a6: jmp    1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    */
    xp2::unimplemented(0x2d23190);
}

// XP2 pending 0x2d231c0
GamePaused::~GamePaused() {
    /* XP2 assembly
    0x2d231c0: push   rbx
    0x2d231c1: mov    rbx,rdi
    0x2d231c4: call   1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    0x2d231c9: mov    rdi,rbx
    0x2d231cc: pop    rbx
    0x2d231cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d231c0);
}

} // namespace xp2::GameCore::Messages
