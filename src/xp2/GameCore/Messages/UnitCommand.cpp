#include "xp2/GameCore/Messages/UnitCommand.hpp"

namespace xp2::GameCore::Messages {

// XP2 pending 0x2807a00
// XP2 pending 0x2d287e0
UnitCommand::~UnitCommand() {
    /* XP2 assembly
    0x2807a00: push   rbx
    0x2807a01: mov    rbx,rdi
    0x2807a04: mov    rax,QWORD PTR [rip+0x130c8cd]        # 3b142d8 <vtable for GameCore::Messages::UnitCommand+0x1fc58>
    0x2807a0b: add    rax,0x10
    0x2807a0f: mov    QWORD PTR [rbx],rax
    0x2807a12: lea    rdi,[rbx+0x20]
    0x2807a16: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x2807a1b: mov    rdi,rbx
    0x2807a1e: pop    rbx
    0x2807a1f: jmp    1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    */
    /* XP2 assembly
    0x2d287e0: push   rbx
    0x2d287e1: mov    rbx,rdi
    0x2d287e4: call   1f167a0 <GameCore::Messages::UnitCommand::~UnitCommand()@plt>
    0x2d287e9: mov    rdi,rbx
    0x2d287ec: pop    rbx
    0x2d287ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2807a00);
}

// XP2 pending 0x2d28770
void UnitCommand::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d28770: mov    ecx,DWORD PTR [rdi+0x20]
    0x2d28773: lea    r8,[rip+0x25bea9]        # 2f84623 <RecycledIDContainerVersion_Current+0x2f>
    0x2d2877a: xor    eax,eax
    0x2d2877c: mov    rdi,rsi
    0x2d2877f: mov    rsi,rdx
    0x2d28782: mov    rdx,r8
    0x2d28785: jmp    1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    */
    xp2::unimplemented(0x2d28770);
}

} // namespace xp2::GameCore::Messages
