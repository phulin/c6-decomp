#include "xp2/GameCore/Messages/PlayerSwap.hpp"

namespace xp2::GameCore::Messages {

// XP2 pending 0x2d279e0
void PlayerSwap::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d279e0: mov    ecx,DWORD PTR [rdi+0x18]
    0x2d279e3: mov    r8d,DWORD PTR [rdi+0x1c]
    0x2d279e7: lea    r9,[rip+0x25d9e8]        # 2f853d6 <typeinfo name for GameCore::Messages::PlayerSnapshotStatus+0x36>
    0x2d279ee: xor    eax,eax
    0x2d279f0: mov    rdi,rsi
    0x2d279f3: mov    rsi,rdx
    0x2d279f6: mov    rdx,r9
    0x2d279f9: jmp    1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    */
    xp2::unimplemented(0x2d279e0);
}

// XP2 pending 0x2d27a10
PlayerSwap::~PlayerSwap() {
    /* XP2 assembly
    0x2d27a10: push   rbx
    0x2d27a11: mov    rbx,rdi
    0x2d27a14: call   1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    0x2d27a19: mov    rdi,rbx
    0x2d27a1c: pop    rbx
    0x2d27a1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d27a10);
}

} // namespace xp2::GameCore::Messages
