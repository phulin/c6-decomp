#include "xp2/GameCore/Messages/PlayerSnapshotStatus.hpp"

namespace xp2::GameCore::Messages {

// XP2 pending 0x2d27680
void PlayerSnapshotStatus::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d27680: movzx  r8d,BYTE PTR [rdi+0x1c]
    0x2d27685: mov    ecx,DWORD PTR [rdi+0x18]
    0x2d27688: mov    r9d,DWORD PTR [rdi+0x20]
    0x2d2768c: lea    r10,[rip+0x25dc74]        # 2f85307 <typeinfo name for GameCore::Messages::PlayerRetire+0x117>
    0x2d27693: xor    eax,eax
    0x2d27695: mov    rdi,rsi
    0x2d27698: mov    rsi,rdx
    0x2d2769b: mov    rdx,r10
    0x2d2769e: jmp    1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    */
    xp2::unimplemented(0x2d27680);
}

// XP2 pending 0x2d27700
PlayerSnapshotStatus::~PlayerSnapshotStatus() {
    /* XP2 assembly
    0x2d27700: push   rbx
    0x2d27701: mov    rbx,rdi
    0x2d27704: call   1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    0x2d27709: mov    rdi,rbx
    0x2d2770c: pop    rbx
    0x2d2770d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d27700);
}

} // namespace xp2::GameCore::Messages
