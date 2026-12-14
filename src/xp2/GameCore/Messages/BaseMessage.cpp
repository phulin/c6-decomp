#include "xp2/GameCore/Messages/BaseMessage.hpp"

namespace xp2::GameCore::Messages {

// XP2 pending 0x203bd50
// XP2 pending 0x2d21450
BaseMessage::~BaseMessage() {
    /* XP2 assembly
    0x203bd50: ret
    */
    /* XP2 assembly
    0x2d21450: ud2
    */
    xp2::unimplemented(0x203bd50);
}

// XP2 pending 0x2d20f20
void BaseMessage::DebugPrint(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d20f20: push   r15
    0x2d20f22: push   r14
    0x2d20f24: push   rbx
    0x2d20f25: mov    rbx,rdx
    0x2d20f28: mov    r14,rsi
    0x2d20f2b: mov    r15,rdi
    0x2d20f2e: mov    rcx,QWORD PTR [r15+0x10]
    0x2d20f32: lea    rdx,[rip+0x2636bf]        # 2f845f8 <RecycledIDContainerVersion_Current+0x4>
    0x2d20f39: xor    eax,eax
    0x2d20f3b: mov    rdi,r14
    0x2d20f3e: mov    rsi,rbx
    0x2d20f41: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2d20f46: test   eax,eax
    0x2d20f48: jle    2d20f6d
    0x2d20f4a: cmp    eax,ebx
    0x2d20f4c: jge    2d20f6d
    0x2d20f4e: mov    rcx,QWORD PTR [r15]
    0x2d20f51: mov    rcx,QWORD PTR [rcx+0x38]
    0x2d20f55: cdqe
    0x2d20f57: add    r14,rax
    0x2d20f5a: sub    rbx,rax
    0x2d20f5d: mov    rdi,r15
    0x2d20f60: mov    rsi,r14
    0x2d20f63: mov    rdx,rbx
    0x2d20f66: pop    rbx
    0x2d20f67: pop    r14
    0x2d20f69: pop    r15
    0x2d20f6b: jmp    rcx
    0x2d20f6d: pop    rbx
    0x2d20f6e: pop    r14
    0x2d20f70: pop    r15
    0x2d20f72: ret
    */
    xp2::unimplemented(0x2d20f20);
}

} // namespace xp2::GameCore::Messages
