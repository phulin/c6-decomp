#include "xp2/GameCore/Messages/CivicsCommand.hpp"

namespace xp2::GameCore::Messages {

// XP2 pending 0x203baa0
// XP2 pending 0x2d220f0
CivicsCommand::~CivicsCommand() {
    /* XP2 assembly
    0x203baa0: push   rbx
    0x203baa1: mov    rbx,rdi
    0x203baa4: mov    rax,QWORD PTR [rip+0x1ad4465]        # 3b0ff10 <vtable for GameCore::Messages::CivicsCommand+0x1bfb0>
    0x203baab: add    rax,0x10
    0x203baaf: mov    QWORD PTR [rbx],rax
    0x203bab2: lea    rdi,[rbx+0x40]
    0x203bab6: call   1ef0100 <Types::Vector<GameCore::PlayerCulture::Reflection::SlotValuePair, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x203babb: lea    rdi,[rbx+0x28]
    0x203babf: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x203bac4: mov    rdi,rbx
    0x203bac7: pop    rbx
    0x203bac8: jmp    1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    */
    /* XP2 assembly
    0x2d220f0: push   rbx
    0x2d220f1: mov    rbx,rdi
    0x2d220f4: call   1e4e6e0 <GameCore::Messages::CivicsCommand::~CivicsCommand()@plt>
    0x2d220f9: mov    rdi,rbx
    0x2d220fc: pop    rbx
    0x2d220fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x203baa0);
}

// XP2 pending 0x2d21f50
void CivicsCommand::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d21f50: push   rbp
    0x2d21f51: push   r15
    0x2d21f53: push   r14
    0x2d21f55: push   r12
    0x2d21f57: push   rbx
    0x2d21f58: mov    r14,rdx
    0x2d21f5b: mov    r15,rsi
    0x2d21f5e: mov    rbx,rdi
    0x2d21f61: mov    r12d,DWORD PTR [rbx+0x18]
    0x2d21f65: mov    ebp,DWORD PTR [rbx+0x1c]
    0x2d21f68: mov    edi,ebp
    0x2d21f6a: call   2d21fb0 <GameCore::Messages::GetCivicsCommandName(GameCore::Messages::CivicsCommand::CivicsCommandType)>
    0x2d21f6f: mov    r8,rax
    0x2d21f72: mov    r10d,DWORD PTR [rbx+0x20]
    0x2d21f76: mov    ebx,DWORD PTR [rbx+0x24]
    0x2d21f79: lea    rdx,[rip+0x262882]        # 2f84802 <typeinfo name for GameCore::Messages::CivicsCommand+0x32>
    0x2d21f80: mov    eax,0x0
    0x2d21f85: mov    rdi,r15
    0x2d21f88: mov    rsi,r14
    0x2d21f8b: mov    ecx,r12d
    0x2d21f8e: mov    r9d,ebp
    0x2d21f91: push   rbx
    0x2d21f92: push   r10
    0x2d21f94: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2d21f99: add    rsp,0x10
    0x2d21f9d: pop    rbx
    0x2d21f9e: pop    r12
    0x2d21fa0: pop    r14
    0x2d21fa2: pop    r15
    0x2d21fa4: pop    rbp
    0x2d21fa5: ret
    */
    xp2::unimplemented(0x2d21f50);
}

} // namespace xp2::GameCore::Messages
