#include "xp2/GameCore/Rules/Placement/functions.hpp"

namespace xp2::GameCore::Rules::Placement {

// XP2 pending 0x2889810
GameCore::Rules::Placement::Instance & GetInstance() {
    /* XP2 assembly
    0x2889810: jmp    1eb3290 <GameCore::Rules::Placement::Get()@plt>
    */
    xp2::unimplemented(0x2889810);
}

// XP2 pending 0x2bef060
GameCore::Rules::IInstance * Create() {
    /* XP2 assembly
    0x2bef060: push   rbp
    0x2bef061: push   r14
    0x2bef063: push   rbx
    0x2bef064: cmp    QWORD PTR [rip+0x1017744],0x0        # 3c067b0 <GameCore::Rules::Placement::ms_pkInstance>
    0x2bef06c: jne    2bef0a8
    0x2bef06e: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2bef073: mov    ebp,eax
    0x2bef075: lea    rdx,[rip+0x37f18f]        # 2f6e20b <typeinfo name for GameCore::Rules::Movement::Shared::Instance+0x2b>
    0x2bef07c: mov    edi,0x10
    0x2bef081: mov    ecx,0x37
    0x2bef086: mov    r8d,0x33
    0x2bef08c: xor    r9d,r9d
    0x2bef08f: mov    esi,ebp
    0x2bef091: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2bef096: mov    rbx,rax
    0x2bef099: mov    rdi,rbx
    0x2bef09c: call   1f5d190 <GameCore::Rules::Placement::Instance::Instance()@plt>
    0x2bef0a1: mov    QWORD PTR [rip+0x1017708],rbx        # 3c067b0 <GameCore::Rules::Placement::ms_pkInstance>
    0x2bef0a8: mov    rax,QWORD PTR [rip+0x1017701]        # 3c067b0 <GameCore::Rules::Placement::ms_pkInstance>
    0x2bef0af: pop    rbx
    0x2bef0b0: pop    r14
    0x2bef0b2: pop    rbp
    0x2bef0b3: ret
    0x2bef0b4: mov    r14,rax
    0x2bef0b7: lea    rdx,[rip+0x37f14d]        # 2f6e20b <typeinfo name for GameCore::Rules::Movement::Shared::Instance+0x2b>
    0x2bef0be: mov    ecx,0x37
    0x2bef0c3: mov    r8d,0x33
    0x2bef0c9: xor    r9d,r9d
    0x2bef0cc: mov    rdi,rbx
    0x2bef0cf: mov    esi,ebp
    0x2bef0d1: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2bef0d6: mov    rdi,r14
    0x2bef0d9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2bef060);
}

} // namespace xp2::GameCore::Rules::Placement
