#include "xp2/GameCore/Messages/CityOperation.hpp"

namespace xp2::GameCore::Messages {

// XP2 pending 0x271c970
// XP2 pending 0x2d21880
CityOperation::~CityOperation() {
    /* XP2 assembly
    0x271c970: push   rbx
    0x271c971: mov    rbx,rdi
    0x271c974: mov    rax,QWORD PTR [rip+0x13f28ad]        # 3b0f228 <vtable for GameCore::Messages::CityOperation+0x1b338>
    0x271c97b: add    rax,0x10
    0x271c97f: mov    QWORD PTR [rbx],rax
    0x271c982: lea    rdi,[rbx+0x20]
    0x271c986: call   1e3d100 <GameCore::City::Operations::Operation::~Operation()@plt>
    0x271c98b: mov    rdi,rbx
    0x271c98e: pop    rbx
    0x271c98f: jmp    1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    */
    /* XP2 assembly
    0x2d21880: push   rbx
    0x2d21881: mov    rbx,rdi
    0x2d21884: call   1e102a0 <GameCore::Messages::CityOperation::~CityOperation()@plt>
    0x2d21889: mov    rdi,rbx
    0x2d2188c: pop    rbx
    0x2d2188d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x271c970);
}

// XP2 pending 0x2d217b0
void CityOperation::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d217b0: push   rbp
    0x2d217b1: push   r15
    0x2d217b3: push   r14
    0x2d217b5: push   r12
    0x2d217b7: push   rbx
    0x2d217b8: mov    r14,rdx
    0x2d217bb: mov    r15,rsi
    0x2d217be: mov    r12,rdi
    0x2d217c1: lea    rbx,[r12+0x18]
    0x2d217c6: mov    rdi,rbx
    0x2d217c9: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2d217ce: mov    ebp,eax
    0x2d217d0: mov    rdi,rbx
    0x2d217d3: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2d217d8: mov    ebx,eax
    0x2d217da: mov    r9d,DWORD PTR [r12+0x20]
    0x2d217df: lea    rdx,[rip+0x262f2a]        # 2f84710 <typeinfo name for GameCore::Messages::BaseMessage+0x30>
    0x2d217e6: xor    eax,eax
    0x2d217e8: mov    rdi,r15
    0x2d217eb: mov    rsi,r14
    0x2d217ee: mov    ecx,ebp
    0x2d217f0: mov    r8d,ebx
    0x2d217f3: pop    rbx
    0x2d217f4: pop    r12
    0x2d217f6: pop    r14
    0x2d217f8: pop    r15
    0x2d217fa: pop    rbp
    0x2d217fb: jmp    1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    */
    xp2::unimplemented(0x2d217b0);
}

} // namespace xp2::GameCore::Messages
