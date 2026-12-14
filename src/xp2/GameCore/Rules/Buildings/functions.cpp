#include "xp2/GameCore/Rules/Buildings/functions.hpp"

namespace xp2::GameCore::Rules::Buildings {

// XP2 pending 0x2bd3ec0
GameCore::Rules::IInstance * Create() {
    /* XP2 assembly
    0x2bd3ec0: push   rbp
    0x2bd3ec1: push   r14
    0x2bd3ec3: push   rbx
    0x2bd3ec4: cmp    QWORD PTR [rip+0x1032874],0x0        # 3c06740 <GameCore::Rules::Buildings::ms_pkInstance>
    0x2bd3ecc: jne    2bd3f08
    0x2bd3ece: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2bd3ed3: mov    ebp,eax
    0x2bd3ed5: lea    rdx,[rip+0x3979d0]        # 2f6b8ac <typeinfo name for GameCore::Rules::IInstance+0x1c>
    0x2bd3edc: mov    edi,0x10
    0x2bd3ee1: mov    ecx,0x19
    0x2bd3ee6: mov    r8d,0x33
    0x2bd3eec: xor    r9d,r9d
    0x2bd3eef: mov    esi,ebp
    0x2bd3ef1: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2bd3ef6: mov    rbx,rax
    0x2bd3ef9: mov    rdi,rbx
    0x2bd3efc: call   1fa5fc0 <GameCore::Rules::Buildings::Instance::Instance()@plt>
    0x2bd3f01: mov    QWORD PTR [rip+0x1032838],rbx        # 3c06740 <GameCore::Rules::Buildings::ms_pkInstance>
    0x2bd3f08: mov    rax,QWORD PTR [rip+0x1032831]        # 3c06740 <GameCore::Rules::Buildings::ms_pkInstance>
    0x2bd3f0f: pop    rbx
    0x2bd3f10: pop    r14
    0x2bd3f12: pop    rbp
    0x2bd3f13: ret
    0x2bd3f14: mov    r14,rax
    0x2bd3f17: lea    rdx,[rip+0x39798e]        # 2f6b8ac <typeinfo name for GameCore::Rules::IInstance+0x1c>
    0x2bd3f1e: mov    ecx,0x19
    0x2bd3f23: mov    r8d,0x33
    0x2bd3f29: xor    r9d,r9d
    0x2bd3f2c: mov    rdi,rbx
    0x2bd3f2f: mov    esi,ebp
    0x2bd3f31: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2bd3f36: mov    rdi,r14
    0x2bd3f39: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2bd3ec0);
}

} // namespace xp2::GameCore::Rules::Buildings
