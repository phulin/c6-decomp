#include "xp2/GameCore/Rules/Civilizations/functions.hpp"

namespace xp2::GameCore::Rules::Civilizations {

// XP2 pending 0x2bd8690
GameCore::Rules::IInstance * Create() {
    /* XP2 assembly
    0x2bd8690: push   rbp
    0x2bd8691: push   r14
    0x2bd8693: push   rbx
    0x2bd8694: cmp    QWORD PTR [rip+0x102e0bc],0x0        # 3c06758 <GameCore::Rules::Civilizations::ms_pkInstance>
    0x2bd869c: jne    2bd86d8
    0x2bd869e: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2bd86a3: mov    ebp,eax
    0x2bd86a5: lea    rdx,[rip+0x393f7d]        # 2f6c629 <typeinfo name for GameCore::Rules::Civics::Shared::Instance+0x29>
    0x2bd86ac: mov    edi,0x10
    0x2bd86b1: mov    ecx,0x16
    0x2bd86b6: mov    r8d,0x33
    0x2bd86bc: xor    r9d,r9d
    0x2bd86bf: mov    esi,ebp
    0x2bd86c1: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2bd86c6: mov    rbx,rax
    0x2bd86c9: mov    rdi,rbx
    0x2bd86cc: call   1fa2230 <GameCore::Rules::Civilizations::Instance::Instance()@plt>
    0x2bd86d1: mov    QWORD PTR [rip+0x102e080],rbx        # 3c06758 <GameCore::Rules::Civilizations::ms_pkInstance>
    0x2bd86d8: mov    rax,QWORD PTR [rip+0x102e079]        # 3c06758 <GameCore::Rules::Civilizations::ms_pkInstance>
    0x2bd86df: pop    rbx
    0x2bd86e0: pop    r14
    0x2bd86e2: pop    rbp
    0x2bd86e3: ret
    0x2bd86e4: mov    r14,rax
    0x2bd86e7: lea    rdx,[rip+0x393f3b]        # 2f6c629 <typeinfo name for GameCore::Rules::Civics::Shared::Instance+0x29>
    0x2bd86ee: mov    ecx,0x16
    0x2bd86f3: mov    r8d,0x33
    0x2bd86f9: xor    r9d,r9d
    0x2bd86fc: mov    rdi,rbx
    0x2bd86ff: mov    esi,ebp
    0x2bd8701: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2bd8706: mov    rdi,r14
    0x2bd8709: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2bd8690);
}

// XP2 pending 0x2bd8710
GameCore::Rules::Civilizations::Instance & Get() {
    /* XP2 assembly
    0x2bd8710: mov    rax,QWORD PTR [rip+0x102e041]        # 3c06758 <GameCore::Rules::Civilizations::ms_pkInstance>
    0x2bd8717: ret
    */
    xp2::unimplemented(0x2bd8710);
}

} // namespace xp2::GameCore::Rules::Civilizations
