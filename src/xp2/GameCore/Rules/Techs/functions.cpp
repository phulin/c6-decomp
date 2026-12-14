#include "xp2/GameCore/Rules/Techs/functions.hpp"

namespace xp2::GameCore::Rules::Techs {

// XP2 pending 0x2bf22c0
GameCore::Rules::IInstance * Create() {
    /* XP2 assembly
    0x2bf22c0: push   rbp
    0x2bf22c1: push   r14
    0x2bf22c3: push   rbx
    0x2bf22c4: cmp    QWORD PTR [rip+0x10144fc],0x0        # 3c067c8 <GameCore::Rules::Techs::ms_pkInstance>
    0x2bf22cc: jne    2bf2308
    0x2bf22ce: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2bf22d3: mov    ebp,eax
    0x2bf22d5: lea    rdx,[rip+0x37c830]        # 2f6eb0c <typeinfo name for GameCore::Rules::Religions::Shared::Instance+0x2c>
    0x2bf22dc: mov    edi,0x10
    0x2bf22e1: mov    ecx,0x19
    0x2bf22e6: mov    r8d,0x33
    0x2bf22ec: xor    r9d,r9d
    0x2bf22ef: mov    esi,ebp
    0x2bf22f1: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2bf22f6: mov    rbx,rax
    0x2bf22f9: mov    rdi,rbx
    0x2bf22fc: call   1f10d50 <GameCore::Rules::Techs::Instance::Instance()@plt>
    0x2bf2301: mov    QWORD PTR [rip+0x10144c0],rbx        # 3c067c8 <GameCore::Rules::Techs::ms_pkInstance>
    0x2bf2308: mov    rax,QWORD PTR [rip+0x10144b9]        # 3c067c8 <GameCore::Rules::Techs::ms_pkInstance>
    0x2bf230f: pop    rbx
    0x2bf2310: pop    r14
    0x2bf2312: pop    rbp
    0x2bf2313: ret
    0x2bf2314: mov    r14,rax
    0x2bf2317: lea    rdx,[rip+0x37c7ee]        # 2f6eb0c <typeinfo name for GameCore::Rules::Religions::Shared::Instance+0x2c>
    0x2bf231e: mov    ecx,0x19
    0x2bf2323: mov    r8d,0x33
    0x2bf2329: xor    r9d,r9d
    0x2bf232c: mov    rdi,rbx
    0x2bf232f: mov    esi,ebp
    0x2bf2331: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2bf2336: mov    rdi,r14
    0x2bf2339: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2bf22c0);
}

// XP2 pending 0x2bf2340
GameCore::Rules::Techs::Instance & Get() {
    /* XP2 assembly
    0x2bf2340: mov    rax,QWORD PTR [rip+0x1014481]        # 3c067c8 <GameCore::Rules::Techs::ms_pkInstance>
    0x2bf2347: ret
    */
    xp2::unimplemented(0x2bf2340);
}

} // namespace xp2::GameCore::Rules::Techs
