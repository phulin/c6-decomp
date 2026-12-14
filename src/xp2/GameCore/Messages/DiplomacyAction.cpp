#include "xp2/GameCore/Messages/DiplomacyAction.hpp"

namespace xp2::GameCore::Messages {

// XP2 pending 0x29155b0
// XP2 pending 0x2d224c0
DiplomacyAction::~DiplomacyAction() {
    /* XP2 assembly
    0x29155b0: push   rbx
    0x29155b1: mov    rbx,rdi
    0x29155b4: mov    rax,QWORD PTR [rip+0x11f726d]        # 3b0c828 <vtable for GameCore::Messages::DiplomacyAction+0x18838>
    0x29155bb: add    rax,0x10
    0x29155bf: mov    QWORD PTR [rbx],rax
    0x29155c2: lea    rdi,[rbx+0x20]
    0x29155c6: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x29155cb: mov    rdi,rbx
    0x29155ce: pop    rbx
    0x29155cf: jmp    1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    */
    /* XP2 assembly
    0x2d224c0: push   rbx
    0x2d224c1: mov    rbx,rdi
    0x2d224c4: call   1e4db90 <GameCore::Messages::DiplomacyAction::~DiplomacyAction()@plt>
    0x2d224c9: mov    rdi,rbx
    0x2d224cc: pop    rbx
    0x2d224cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29155b0);
}

// XP2 pending 0x2d22440
void DiplomacyAction::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d22440: push   rbp
    0x2d22441: push   r15
    0x2d22443: push   r14
    0x2d22445: push   rbx
    0x2d22446: push   rax
    0x2d22447: mov    r14,rdx
    0x2d2244a: mov    r15,rsi
    0x2d2244d: mov    rbx,rdi
    0x2d22450: lea    rdi,[rbx+0x20]
    0x2d22454: mov    esi,0xecdf8382
    0x2d22459: call   1e81e60 <Data::TypedVariantMap::GetVariant(unsigned int) const@plt>
    0x2d2245e: mov    rdi,rax
    0x2d22461: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x2d22466: mov    ebp,eax
    0x2d22468: mov    edi,ebp
    0x2d2246a: call   1f0d8a0 <GameCore::Diplomacy::Manager::GetKeyName(unsigned int)@plt>
    0x2d2246f: mov    ecx,DWORD PTR [rbx+0x18]
    0x2d22472: mov    r8d,DWORD PTR [rbx+0x1c]
    0x2d22476: test   rax,rax
    0x2d22479: lea    r9,[rip+0xdbaf1]        # 2dfdf71 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x441>
    0x2d22480: cmovne r9,rax
    0x2d22484: mov    DWORD PTR [rsp],ebp
    0x2d22487: lea    rdx,[rip+0x26244d]        # 2f848db <typeinfo name for GameCore::Messages::CivicsCommand+0x10b>
    0x2d2248e: xor    eax,eax
    0x2d22490: mov    rdi,r15
    0x2d22493: mov    rsi,r14
    0x2d22496: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2d2249b: add    rsp,0x8
    0x2d2249f: pop    rbx
    0x2d224a0: pop    r14
    0x2d224a2: pop    r15
    0x2d224a4: pop    rbp
    0x2d224a5: ret
    */
    xp2::unimplemented(0x2d22440);
}

} // namespace xp2::GameCore::Messages
