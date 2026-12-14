#include "xp2/GameCore/Messages/CityCommand.hpp"

namespace xp2::GameCore::Messages {

// XP2 pending 0x271c9a0
// XP2 pending 0x2d213b0
CityCommand::~CityCommand() {
    /* XP2 assembly
    0x271c9a0: push   rbx
    0x271c9a1: mov    rbx,rdi
    0x271c9a4: mov    rax,QWORD PTR [rip+0x13f6675]        # 3b13020 <vtable for GameCore::Messages::CityCommand+0x1f200>
    0x271c9ab: add    rax,0x10
    0x271c9af: mov    QWORD PTR [rbx],rax
    0x271c9b2: lea    rdi,[rbx+0x20]
    0x271c9b6: call   1e6e6c0 <GameCore::City::Commands::Command::~Command()@plt>
    0x271c9bb: mov    rdi,rbx
    0x271c9be: pop    rbx
    0x271c9bf: jmp    1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    */
    /* XP2 assembly
    0x2d213b0: push   rbx
    0x2d213b1: mov    rbx,rdi
    0x2d213b4: call   1f78720 <GameCore::Messages::CityCommand::~CityCommand()@plt>
    0x2d213b9: mov    rdi,rbx
    0x2d213bc: pop    rbx
    0x2d213bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x271c9a0);
}

// XP2 pending 0x2d21290
void CityCommand::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d21290: push   rbp
    0x2d21291: push   r15
    0x2d21293: push   r14
    0x2d21295: push   r13
    0x2d21297: push   r12
    0x2d21299: push   rbx
    0x2d2129a: push   rax
    0x2d2129b: mov    r14,rdx
    0x2d2129e: mov    r15,rsi
    0x2d212a1: mov    rbp,rdi
    0x2d212a4: lea    rbx,[rbp+0x18]
    0x2d212a8: mov    rdi,rbx
    0x2d212ab: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x2d212b0: mov    r13d,eax
    0x2d212b3: mov    rdi,rbx
    0x2d212b6: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2d212bb: mov    r12d,eax
    0x2d212be: mov    rdi,rbx
    0x2d212c1: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2d212c6: mov    ebx,eax
    0x2d212c8: mov    r9d,DWORD PTR [rbp+0x20]
    0x2d212cc: cmp    r13d,0x3
    0x2d212d0: jne    2d212db
    0x2d212d2: lea    rdx,[rip+0x263330]        # 2f84609 <RecycledIDContainerVersion_Current+0x15>
    0x2d212d9: jmp    2d212e2
    0x2d212db: lea    rdx,[rip+0x26334d]        # 2f8462f <RecycledIDContainerVersion_Current+0x3b>
    0x2d212e2: xor    eax,eax
    0x2d212e4: mov    rdi,r15
    0x2d212e7: mov    rsi,r14
    0x2d212ea: mov    ecx,r12d
    0x2d212ed: mov    r8d,ebx
    0x2d212f0: add    rsp,0x8
    0x2d212f4: pop    rbx
    0x2d212f5: pop    r12
    0x2d212f7: pop    r13
    0x2d212f9: pop    r14
    0x2d212fb: pop    r15
    0x2d212fd: pop    rbp
    0x2d212fe: jmp    1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    */
    xp2::unimplemented(0x2d21290);
}

// XP2 pending 0x2d21350
const char * CityCommand::GetInstanceName() {
    /* XP2 assembly
    0x2d21350: mov    rax,QWORD PTR [rip+0xde6189]        # 3b074e0 <GameCore::Messages::CityCommand::ms_szIntanceName-0xf90c0>
    0x2d21357: mov    rax,QWORD PTR [rax]
    0x2d2135a: ret
    */
    xp2::unimplemented(0x2d21350);
}

} // namespace xp2::GameCore::Messages
