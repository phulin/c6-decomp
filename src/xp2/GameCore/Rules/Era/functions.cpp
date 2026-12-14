#include "xp2/GameCore/Rules/Era/functions.hpp"

namespace xp2::GameCore::Rules::Era {

// XP2 pending 0x2be6060
GameCore::Rules::IInstance * Create() {
    /* XP2 assembly
    0x2be6060: push   rbp
    0x2be6061: push   r14
    0x2be6063: push   rbx
    0x2be6064: cmp    QWORD PTR [rip+0x1020714],0x0        # 3c06780 <GameCore::Rules::Era::ms_pkInstance>
    0x2be606c: jne    2be60a8
    0x2be606e: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2be6073: mov    ebp,eax
    0x2be6075: lea    rdx,[rip+0x38741f]        # 2f6d49b <typeinfo name for GameCore::Rules::Economic::Shared::Instance+0x2b>
    0x2be607c: mov    edi,0x10
    0x2be6081: mov    ecx,0x19
    0x2be6086: mov    r8d,0x33
    0x2be608c: xor    r9d,r9d
    0x2be608f: mov    esi,ebp
    0x2be6091: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2be6096: mov    rbx,rax
    0x2be6099: mov    rdi,rbx
    0x2be609c: call   1f3a820 <GameCore::Rules::Era::Instance::Instance()@plt>
    0x2be60a1: mov    QWORD PTR [rip+0x10206d8],rbx        # 3c06780 <GameCore::Rules::Era::ms_pkInstance>
    0x2be60a8: mov    rax,QWORD PTR [rip+0x10206d1]        # 3c06780 <GameCore::Rules::Era::ms_pkInstance>
    0x2be60af: pop    rbx
    0x2be60b0: pop    r14
    0x2be60b2: pop    rbp
    0x2be60b3: ret
    0x2be60b4: mov    r14,rax
    0x2be60b7: lea    rdx,[rip+0x3873dd]        # 2f6d49b <typeinfo name for GameCore::Rules::Economic::Shared::Instance+0x2b>
    0x2be60be: mov    ecx,0x19
    0x2be60c3: mov    r8d,0x33
    0x2be60c9: xor    r9d,r9d
    0x2be60cc: mov    rdi,rbx
    0x2be60cf: mov    esi,ebp
    0x2be60d1: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2be60d6: mov    rdi,r14
    0x2be60d9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2be6060);
}

} // namespace xp2::GameCore::Rules::Era
