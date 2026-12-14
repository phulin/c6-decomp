#include "xp2/GameCore/Messages/PlayerConnectionChange.hpp"

namespace xp2::GameCore::Messages {

// XP2 pending 0x2d26b60
void PlayerConnectionChange::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d26b60: mov    ecx,DWORD PTR [rdi+0x18]
    0x2d26b63: movzx  r8d,BYTE PTR [rdi+0x1c]
    0x2d26b68: movzx  r9d,BYTE PTR [rdi+0x1d]
    0x2d26b6d: lea    r10,[rip+0x25e4b6]        # 2f8502a <GameCore::Messages::RECORD_STREAM_VERSION+0xee>
    0x2d26b74: xor    eax,eax
    0x2d26b76: mov    rdi,rsi
    0x2d26b79: mov    rsi,rdx
    0x2d26b7c: mov    rdx,r10
    0x2d26b7f: jmp    1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    */
    xp2::unimplemented(0x2d26b60);
}

// XP2 pending 0x2d26ba0
PlayerConnectionChange::~PlayerConnectionChange() {
    /* XP2 assembly
    0x2d26ba0: push   rbx
    0x2d26ba1: mov    rbx,rdi
    0x2d26ba4: call   1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    0x2d26ba9: mov    rdi,rbx
    0x2d26bac: pop    rbx
    0x2d26bad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d26ba0);
}

} // namespace xp2::GameCore::Messages
