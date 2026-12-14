#include "xp2/GameCore/Messages/PlayerRetire.hpp"

namespace xp2::GameCore::Messages {

// XP2 pending 0x2d27080
void PlayerRetire::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d27080: mov    ecx,DWORD PTR [rdi+0x18]
    0x2d27083: lea    r8,[rip+0x25dbb8]        # 2f84c42 <typeinfo name for GameCore::Messages::GamePaused+0x32>
    0x2d2708a: xor    eax,eax
    0x2d2708c: mov    rdi,rsi
    0x2d2708f: mov    rsi,rdx
    0x2d27092: mov    rdx,r8
    0x2d27095: jmp    1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    */
    xp2::unimplemented(0x2d27080);
}

// XP2 pending 0x2d270b0
PlayerRetire::~PlayerRetire() {
    /* XP2 assembly
    0x2d270b0: push   rbx
    0x2d270b1: mov    rbx,rdi
    0x2d270b4: call   1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    0x2d270b9: mov    rdi,rbx
    0x2d270bc: pop    rbx
    0x2d270bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d270b0);
}

} // namespace xp2::GameCore::Messages
