#include "xp2/GameCore/Rules/Movement/functions.hpp"

namespace xp2::GameCore::Rules::Movement {

// XP2 pending 0x2becde0
GameCore::Rules::IInstance * Create() {
    /* XP2 assembly
    0x2becde0: push   rbp
    0x2becde1: push   r14
    0x2becde3: push   rbx
    0x2becde4: cmp    QWORD PTR [rip+0x10199bc],0x0        # 3c067a8 <GameCore::Rules::Movement::ms_pkInstance>
    0x2becdec: jne    2bece28
    0x2becdee: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2becdf3: mov    ebp,eax
    0x2becdf5: lea    rdx,[rip+0x381088]        # 2f6de84 <typeinfo name for GameCore::Rules::Manager+0x64>
    0x2becdfc: mov    edi,0x10
    0x2bece01: mov    ecx,0x30
    0x2bece06: mov    r8d,0x33
    0x2bece0c: xor    r9d,r9d
    0x2bece0f: mov    esi,ebp
    0x2bece11: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2bece16: mov    rbx,rax
    0x2bece19: mov    rdi,rbx
    0x2bece1c: call   1dff940 <GameCore::Rules::Movement::Instance::Instance()@plt>
    0x2bece21: mov    QWORD PTR [rip+0x1019980],rbx        # 3c067a8 <GameCore::Rules::Movement::ms_pkInstance>
    0x2bece28: mov    rax,QWORD PTR [rip+0x1019979]        # 3c067a8 <GameCore::Rules::Movement::ms_pkInstance>
    0x2bece2f: pop    rbx
    0x2bece30: pop    r14
    0x2bece32: pop    rbp
    0x2bece33: ret
    0x2bece34: mov    r14,rax
    0x2bece37: lea    rdx,[rip+0x381046]        # 2f6de84 <typeinfo name for GameCore::Rules::Manager+0x64>
    0x2bece3e: mov    ecx,0x30
    0x2bece43: mov    r8d,0x33
    0x2bece49: xor    r9d,r9d
    0x2bece4c: mov    rdi,rbx
    0x2bece4f: mov    esi,ebp
    0x2bece51: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2bece56: mov    rdi,r14
    0x2bece59: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2becde0);
}

} // namespace xp2::GameCore::Rules::Movement
