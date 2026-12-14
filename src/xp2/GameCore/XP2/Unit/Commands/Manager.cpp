#include "xp2/GameCore/XP2/Unit/Commands/Manager.hpp"

namespace xp2::GameCore::XP2::Unit::Commands {

// XP2 pending 0x2d7be40
GameCore::XP2::Unit::Commands::Manager * Manager::CreateComponent() {
    /* XP2 assembly
    0x2d7be40: push   rbp
    0x2d7be41: push   r14
    0x2d7be43: push   rbx
    0x2d7be44: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d7be49: mov    ebp,eax
    0x2d7be4b: lea    rdx,[rip+0x2149de]        # 2f90830 <typeinfo name for GameCore::XP2::Reporting::Notification::Manager+0x30>
    0x2d7be52: mov    edi,0x68
    0x2d7be57: mov    ecx,0x39
    0x2d7be5c: mov    r8d,0x33
    0x2d7be62: xor    r9d,r9d
    0x2d7be65: mov    esi,ebp
    0x2d7be67: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d7be6c: mov    rbx,rax
    0x2d7be6f: mov    rdi,rbx
    0x2d7be72: call   1f595a0 <GameCore::XP2::Unit::Commands::Manager::Manager()@plt>
    0x2d7be77: mov    rax,rbx
    0x2d7be7a: pop    rbx
    0x2d7be7b: pop    r14
    0x2d7be7d: pop    rbp
    0x2d7be7e: ret
    0x2d7be7f: mov    r14,rax
    0x2d7be82: lea    rdx,[rip+0x2149a7]        # 2f90830 <typeinfo name for GameCore::XP2::Reporting::Notification::Manager+0x30>
    0x2d7be89: mov    ecx,0x39
    0x2d7be8e: mov    r8d,0x33
    0x2d7be94: xor    r9d,r9d
    0x2d7be97: mov    rdi,rbx
    0x2d7be9a: mov    esi,ebp
    0x2d7be9c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d7bea1: mov    rdi,r14
    0x2d7bea4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d7be40);
}

// XP2 pending 0x2d7beb0
Manager::Manager() {
    /* XP2 assembly
    0x2d7beb0: push   rbx
    0x2d7beb1: mov    rbx,rdi
    0x2d7beb4: call   1edd700 <GameCore::Unit::Commands::Manager::Manager()@plt>
    0x2d7beb9: mov    rax,QWORD PTR [rip+0xd9b188]        # 3b17048 <vtable for GameCore::XP2::Unit::Commands::Manager+0x1b898>
    0x2d7bec0: add    rax,0x10
    0x2d7bec4: mov    QWORD PTR [rbx],rax
    0x2d7bec7: pop    rbx
    0x2d7bec8: ret
    */
    xp2::unimplemented(0x2d7beb0);
}

// XP2 pending 0x2d7c030
Manager::~Manager() {
    /* XP2 assembly
    0x2d7c030: push   rbx
    0x2d7c031: mov    rbx,rdi
    0x2d7c034: call   1f1fbd0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d7c039: mov    rdi,rbx
    0x2d7c03c: pop    rbx
    0x2d7c03d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d7c030);
}

} // namespace xp2::GameCore::XP2::Unit::Commands
