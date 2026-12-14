#include "xp2/GameCore/Rules/Religions/functions.hpp"

namespace xp2::GameCore::Rules::Religions {

// XP2 pending 0x2bf2130
GameCore::Rules::IInstance * Create() {
    /* XP2 assembly
    0x2bf2130: push   rbp
    0x2bf2131: push   r14
    0x2bf2133: push   rbx
    0x2bf2134: cmp    QWORD PTR [rip+0x1014684],0x0        # 3c067c0 <GameCore::Rules::Religions::ms_pkInstance>
    0x2bf213c: jne    2bf2178
    0x2bf213e: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2bf2143: mov    ebp,eax
    0x2bf2145: lea    rdx,[rip+0x37c90e]        # 2f6ea5a <typeinfo name for GameCore::Rules::Players::Shared::Instance+0x2a>
    0x2bf214c: mov    edi,0x10
    0x2bf2151: mov    ecx,0x19
    0x2bf2156: mov    r8d,0x33
    0x2bf215c: xor    r9d,r9d
    0x2bf215f: mov    esi,ebp
    0x2bf2161: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2bf2166: mov    rbx,rax
    0x2bf2169: mov    rdi,rbx
    0x2bf216c: call   1e47c10 <GameCore::Rules::Religions::Instance::Instance()@plt>
    0x2bf2171: mov    QWORD PTR [rip+0x1014648],rbx        # 3c067c0 <GameCore::Rules::Religions::ms_pkInstance>
    0x2bf2178: mov    rax,QWORD PTR [rip+0x1014641]        # 3c067c0 <GameCore::Rules::Religions::ms_pkInstance>
    0x2bf217f: pop    rbx
    0x2bf2180: pop    r14
    0x2bf2182: pop    rbp
    0x2bf2183: ret
    0x2bf2184: mov    r14,rax
    0x2bf2187: lea    rdx,[rip+0x37c8cc]        # 2f6ea5a <typeinfo name for GameCore::Rules::Players::Shared::Instance+0x2a>
    0x2bf218e: mov    ecx,0x19
    0x2bf2193: mov    r8d,0x33
    0x2bf2199: xor    r9d,r9d
    0x2bf219c: mov    rdi,rbx
    0x2bf219f: mov    esi,ebp
    0x2bf21a1: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2bf21a6: mov    rdi,r14
    0x2bf21a9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2bf2130);
}

// XP2 pending 0x2bf21b0
GameCore::Rules::Religions::Instance & Get() {
    /* XP2 assembly
    0x2bf21b0: mov    rax,QWORD PTR [rip+0x1014609]        # 3c067c0 <GameCore::Rules::Religions::ms_pkInstance>
    0x2bf21b7: ret
    */
    xp2::unimplemented(0x2bf21b0);
}

} // namespace xp2::GameCore::Rules::Religions
