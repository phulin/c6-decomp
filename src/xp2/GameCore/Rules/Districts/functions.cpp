#include "xp2/GameCore/Rules/Districts/functions.hpp"

namespace xp2::GameCore::Rules::Districts {

// XP2 pending 0x2be2b90
GameCore::Rules::IInstance * Create() {
    /* XP2 assembly
    0x2be2b90: push   rbp
    0x2be2b91: push   r14
    0x2be2b93: push   rbx
    0x2be2b94: cmp    QWORD PTR [rip+0x1023bd4],0x0        # 3c06770 <GameCore::Rules::Districts::ms_pkInstance>
    0x2be2b9c: jne    2be2bd8
    0x2be2b9e: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2be2ba3: mov    ebp,eax
    0x2be2ba5: lea    rdx,[rip+0x38a710]        # 2f6d2bc <typeinfo name for GameCore::Rules::Diplomacy::Shared::Instance+0x2c>
    0x2be2bac: mov    edi,0x10
    0x2be2bb1: mov    ecx,0x19
    0x2be2bb6: mov    r8d,0x33
    0x2be2bbc: xor    r9d,r9d
    0x2be2bbf: mov    esi,ebp
    0x2be2bc1: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2be2bc6: mov    rbx,rax
    0x2be2bc9: mov    rdi,rbx
    0x2be2bcc: call   1f01e30 <GameCore::Rules::Districts::Instance::Instance()@plt>
    0x2be2bd1: mov    QWORD PTR [rip+0x1023b98],rbx        # 3c06770 <GameCore::Rules::Districts::ms_pkInstance>
    0x2be2bd8: mov    rax,QWORD PTR [rip+0x1023b91]        # 3c06770 <GameCore::Rules::Districts::ms_pkInstance>
    0x2be2bdf: pop    rbx
    0x2be2be0: pop    r14
    0x2be2be2: pop    rbp
    0x2be2be3: ret
    0x2be2be4: mov    r14,rax
    0x2be2be7: lea    rdx,[rip+0x38a6ce]        # 2f6d2bc <typeinfo name for GameCore::Rules::Diplomacy::Shared::Instance+0x2c>
    0x2be2bee: mov    ecx,0x19
    0x2be2bf3: mov    r8d,0x33
    0x2be2bf9: xor    r9d,r9d
    0x2be2bfc: mov    rdi,rbx
    0x2be2bff: mov    esi,ebp
    0x2be2c01: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2be2c06: mov    rdi,r14
    0x2be2c09: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2be2b90);
}

} // namespace xp2::GameCore::Rules::Districts
