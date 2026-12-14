#include "xp2/GameCore/Rules/Governments/functions.hpp"

namespace xp2::GameCore::Rules::Governments {

// XP2 pending 0x2bea6a0
GameCore::Rules::IInstance * Create() {
    /* XP2 assembly
    0x2bea6a0: push   rbp
    0x2bea6a1: push   r14
    0x2bea6a3: push   rbx
    0x2bea6a4: cmp    QWORD PTR [rip+0x101c0e4],0x0        # 3c06790 <GameCore::Rules::Governments::ms_pkInstance>
    0x2bea6ac: jne    2bea6e8
    0x2bea6ae: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2bea6b3: mov    ebp,eax
    0x2bea6b5: lea    rdx,[rip+0x383480]        # 2f6db3c <typeinfo name for GameCore::Rules::Espionage::Shared::Instance+0x2c>
    0x2bea6bc: mov    edi,0x10
    0x2bea6c1: mov    ecx,0x19
    0x2bea6c6: mov    r8d,0x33
    0x2bea6cc: xor    r9d,r9d
    0x2bea6cf: mov    esi,ebp
    0x2bea6d1: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2bea6d6: mov    rbx,rax
    0x2bea6d9: mov    rdi,rbx
    0x2bea6dc: call   1fa75a0 <GameCore::Rules::Governments::Instance::Instance()@plt>
    0x2bea6e1: mov    QWORD PTR [rip+0x101c0a8],rbx        # 3c06790 <GameCore::Rules::Governments::ms_pkInstance>
    0x2bea6e8: mov    rax,QWORD PTR [rip+0x101c0a1]        # 3c06790 <GameCore::Rules::Governments::ms_pkInstance>
    0x2bea6ef: pop    rbx
    0x2bea6f0: pop    r14
    0x2bea6f2: pop    rbp
    0x2bea6f3: ret
    0x2bea6f4: mov    r14,rax
    0x2bea6f7: lea    rdx,[rip+0x38343e]        # 2f6db3c <typeinfo name for GameCore::Rules::Espionage::Shared::Instance+0x2c>
    0x2bea6fe: mov    ecx,0x19
    0x2bea703: mov    r8d,0x33
    0x2bea709: xor    r9d,r9d
    0x2bea70c: mov    rdi,rbx
    0x2bea70f: mov    esi,ebp
    0x2bea711: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2bea716: mov    rdi,r14
    0x2bea719: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2bea6a0);
}

// XP2 pending 0x2bea720
GameCore::Rules::Governments::Instance & Get() {
    /* XP2 assembly
    0x2bea720: mov    rax,QWORD PTR [rip+0x101c069]        # 3c06790 <GameCore::Rules::Governments::ms_pkInstance>
    0x2bea727: ret
    */
    xp2::unimplemented(0x2bea720);
}

} // namespace xp2::GameCore::Rules::Governments
