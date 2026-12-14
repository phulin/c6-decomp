#include "xp2/GameCore/Messages/DiplomacySession.hpp"

namespace xp2::GameCore::Messages {

// XP2 pending 0x2917d60
// XP2 pending 0x2d22cd0
DiplomacySession::~DiplomacySession() {
    /* XP2 assembly
    0x2917d60: push   rbx
    0x2917d61: mov    rbx,rdi
    0x2917d64: mov    rax,QWORD PTR [rip+0x11ef3b5]        # 3b07120 <vtable for GameCore::Messages::DiplomacySession+0x13050>
    0x2917d6b: add    rax,0x10
    0x2917d6f: mov    QWORD PTR [rbx],rax
    0x2917d72: lea    rdi,[rbx+0x70]
    0x2917d76: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x2917d7b: lea    rdi,[rbx+0x28]
    0x2917d7f: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x2917d84: mov    rdi,rbx
    0x2917d87: pop    rbx
    0x2917d88: jmp    1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    */
    /* XP2 assembly
    0x2d22cd0: push   rbx
    0x2d22cd1: mov    rbx,rdi
    0x2d22cd4: call   1e47880 <GameCore::Messages::DiplomacySession::~DiplomacySession()@plt>
    0x2d22cd9: mov    rdi,rbx
    0x2d22cdc: pop    rbx
    0x2d22cdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2917d60);
}

// XP2 pending 0x2d22c30
void DiplomacySession::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d22c30: push   r15
    0x2d22c32: push   r14
    0x2d22c34: push   rbx
    0x2d22c35: mov    r14,rdx
    0x2d22c38: mov    r15,rsi
    0x2d22c3b: mov    rbx,rdi
    0x2d22c3e: mov    edi,DWORD PTR [rbx+0x1c]
    0x2d22c41: call   1f0d8a0 <GameCore::Diplomacy::Manager::GetKeyName(unsigned int)@plt>
    0x2d22c46: test   rax,rax
    0x2d22c49: lea    rcx,[rip+0xdb321]        # 2dfdf71 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x441>
    0x2d22c50: cmovne rcx,rax
    0x2d22c54: mov    r8d,DWORD PTR [rbx+0x1c]
    0x2d22c58: mov    r9d,DWORD PTR [rbx+0x20]
    0x2d22c5c: lea    rdx,[rip+0x261df2]        # 2f84a55 <typeinfo name for GameCore::Messages::DiplomacyDeal+0x35>
    0x2d22c63: xor    eax,eax
    0x2d22c65: mov    rdi,r15
    0x2d22c68: mov    rsi,r14
    0x2d22c6b: pop    rbx
    0x2d22c6c: pop    r14
    0x2d22c6e: pop    r15
    0x2d22c70: jmp    1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    */
    xp2::unimplemented(0x2d22c30);
}

} // namespace xp2::GameCore::Messages
