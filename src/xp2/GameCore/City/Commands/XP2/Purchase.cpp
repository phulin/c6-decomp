#include "xp2/GameCore/City/Commands/XP2/Purchase.hpp"

namespace xp2::GameCore::City::Commands::XP2 {

// XP2 pending 0x2704f60
GameCore::City::Commands::XP2::Purchase * Purchase::Create() {
    /* XP2 assembly
    0x2704f60: push   rbp
    0x2704f61: push   r14
    0x2704f63: push   rbx
    0x2704f64: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2704f69: mov    ebp,eax
    0x2704f6b: lea    rdx,[rip+0x802755]        # 2f076c7 <typeinfo name for GameCore::City::Commands::XP2::Purchase+0x27>
    0x2704f72: mov    edi,0x10
    0x2704f77: mov    ecx,0x2f
    0x2704f7c: mov    r8d,0x33
    0x2704f82: xor    r9d,r9d
    0x2704f85: mov    esi,ebp
    0x2704f87: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2704f8c: mov    rbx,rax
    0x2704f8f: mov    rdi,rbx
    0x2704f92: call   1e864b0 <GameCore::City::Commands::XP2::Purchase::Purchase()@plt>
    0x2704f97: mov    rax,rbx
    0x2704f9a: pop    rbx
    0x2704f9b: pop    r14
    0x2704f9d: pop    rbp
    0x2704f9e: ret
    0x2704f9f: mov    r14,rax
    0x2704fa2: lea    rdx,[rip+0x80271e]        # 2f076c7 <typeinfo name for GameCore::City::Commands::XP2::Purchase+0x27>
    0x2704fa9: mov    ecx,0x2f
    0x2704fae: mov    r8d,0x33
    0x2704fb4: xor    r9d,r9d
    0x2704fb7: mov    rdi,rbx
    0x2704fba: mov    esi,ebp
    0x2704fbc: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2704fc1: mov    rdi,r14
    0x2704fc4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2704f60);
}

// XP2 pending 0x2704fd0
Purchase::Purchase() {
    /* XP2 assembly
    0x2704fd0: push   rbx
    0x2704fd1: mov    rbx,rdi
    0x2704fd4: call   1f07e10 <GameCore::City::Commands::XP1::Purchase::Purchase()@plt>
    0x2704fd9: mov    rax,QWORD PTR [rip+0x1418d38]        # 3b1dd18 <vtable for GameCore::City::Commands::XP2::Purchase+0x69558>
    0x2704fe0: add    rax,0x10
    0x2704fe4: mov    QWORD PTR [rbx],rax
    0x2704fe7: pop    rbx
    0x2704fe8: ret
    */
    xp2::unimplemented(0x2704fd0);
}

// XP2 pending 0x2705d10
Purchase::~Purchase() {
    /* XP2 assembly
    0x2705d10: push   rbx
    0x2705d11: mov    rbx,rdi
    0x2705d14: call   1f764e0 <GameCore::City::Commands::BaseHandler::~BaseHandler()@plt>
    0x2705d19: mov    rdi,rbx
    0x2705d1c: pop    rbx
    0x2705d1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2705d10);
}

} // namespace xp2::GameCore::City::Commands::XP2
