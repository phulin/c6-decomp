#include "xp2/GameCore/Messages/DiplomacyDeal.hpp"

namespace xp2::GameCore::Messages {

// XP2 pending 0x2c76110
// XP2 pending 0x2d227b0
DiplomacyDeal::~DiplomacyDeal() {
    /* XP2 assembly
    0x2c76110: push   rbx
    0x2c76111: mov    rbx,rdi
    0x2c76114: mov    rax,QWORD PTR [rip+0xe98985]        # 3b0eaa0 <vtable for GameCore::Messages::DiplomacyDeal+0x1aa40>
    0x2c7611b: add    rax,0x10
    0x2c7611f: mov    QWORD PTR [rbx],rax
    0x2c76122: lea    rdi,[rbx+0x28]
    0x2c76126: call   1fb3a30 <GameCore::Diplomacy::Deal::Instance::~Instance()@plt>
    0x2c7612b: mov    rdi,rbx
    0x2c7612e: pop    rbx
    0x2c7612f: jmp    1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    */
    /* XP2 assembly
    0x2d227b0: push   rbx
    0x2d227b1: mov    rbx,rdi
    0x2d227b4: call   1f38c50 <GameCore::Messages::DiplomacyDeal::~DiplomacyDeal()@plt>
    0x2d227b9: mov    rdi,rbx
    0x2d227bc: pop    rbx
    0x2d227bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2c76110);
}

// XP2 pending 0x2d22730
void DiplomacyDeal::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d22730: mov    ecx,DWORD PTR [rdi+0x18]
    0x2d22733: mov    r8d,DWORD PTR [rdi+0x1c]
    0x2d22737: mov    r9d,DWORD PTR [rdi+0x20]
    0x2d2273b: lea    r10,[rip+0x262254]        # 2f84996 <typeinfo name for GameCore::Messages::DiplomacyAction+0x26>
    0x2d22742: xor    eax,eax
    0x2d22744: mov    rdi,rsi
    0x2d22747: mov    rsi,rdx
    0x2d2274a: mov    rdx,r10
    0x2d2274d: jmp    1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    */
    xp2::unimplemented(0x2d22730);
}

} // namespace xp2::GameCore::Messages
