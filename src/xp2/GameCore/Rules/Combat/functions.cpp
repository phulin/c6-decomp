#include "xp2/GameCore/Rules/Combat/functions.hpp"

namespace xp2::GameCore::Rules::Combat {

// XP2 pending 0x2bd8820
GameCore::Rules::IInstance * Create() {
    /* XP2 assembly
    0x2bd8820: push   rbp
    0x2bd8821: push   r14
    0x2bd8823: push   rbx
    0x2bd8824: cmp    QWORD PTR [rip+0x102df34],0x0        # 3c06760 <GameCore::Rules::Combat::ms_pkInstance>
    0x2bd882c: jne    2bd8868
    0x2bd882e: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2bd8833: mov    ebp,eax
    0x2bd8835: lea    rdx,[rip+0x393ea5]        # 2f6c6e1 <typeinfo name for GameCore::Rules::Civilizations::Shared::Instance+0x31>
    0x2bd883c: mov    edi,0x10
    0x2bd8841: mov    ecx,0x44
    0x2bd8846: mov    r8d,0x33
    0x2bd884c: xor    r9d,r9d
    0x2bd884f: mov    esi,ebp
    0x2bd8851: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2bd8856: mov    rbx,rax
    0x2bd8859: mov    rdi,rbx
    0x2bd885c: call   1f3ff30 <GameCore::Rules::Combat::Instance::Instance()@plt>
    0x2bd8861: mov    QWORD PTR [rip+0x102def8],rbx        # 3c06760 <GameCore::Rules::Combat::ms_pkInstance>
    0x2bd8868: mov    rax,QWORD PTR [rip+0x102def1]        # 3c06760 <GameCore::Rules::Combat::ms_pkInstance>
    0x2bd886f: pop    rbx
    0x2bd8870: pop    r14
    0x2bd8872: pop    rbp
    0x2bd8873: ret
    0x2bd8874: mov    r14,rax
    0x2bd8877: lea    rdx,[rip+0x393e63]        # 2f6c6e1 <typeinfo name for GameCore::Rules::Civilizations::Shared::Instance+0x31>
    0x2bd887e: mov    ecx,0x44
    0x2bd8883: mov    r8d,0x33
    0x2bd8889: xor    r9d,r9d
    0x2bd888c: mov    rdi,rbx
    0x2bd888f: mov    esi,ebp
    0x2bd8891: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2bd8896: mov    rdi,r14
    0x2bd8899: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2bd8820);
}

} // namespace xp2::GameCore::Rules::Combat
