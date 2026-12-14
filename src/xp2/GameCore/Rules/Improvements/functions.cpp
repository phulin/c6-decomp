#include "xp2/GameCore/Rules/Improvements/functions.hpp"

namespace xp2::GameCore::Rules::Improvements {

// XP2 pending 0x2bea830
GameCore::Rules::IInstance * Create() {
    /* XP2 assembly
    0x2bea830: push   rbp
    0x2bea831: push   r14
    0x2bea833: push   rbx
    0x2bea834: cmp    QWORD PTR [rip+0x101bf5c],0x0        # 3c06798 <GameCore::Rules::Improvements::ms_pkInstance>
    0x2bea83c: jne    2bea878
    0x2bea83e: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2bea843: mov    ebp,eax
    0x2bea845: lea    rdx,[rip+0x3833a3]        # 2f6dbef <typeinfo name for GameCore::Rules::Governments::Shared::Instance+0x2f>
    0x2bea84c: mov    edi,0x10
    0x2bea851: mov    ecx,0x37
    0x2bea856: mov    r8d,0x33
    0x2bea85c: xor    r9d,r9d
    0x2bea85f: mov    esi,ebp
    0x2bea861: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2bea866: mov    rbx,rax
    0x2bea869: mov    rdi,rbx
    0x2bea86c: call   1e7b6b0 <GameCore::Rules::Improvements::Instance::Instance()@plt>
    0x2bea871: mov    QWORD PTR [rip+0x101bf20],rbx        # 3c06798 <GameCore::Rules::Improvements::ms_pkInstance>
    0x2bea878: mov    rax,QWORD PTR [rip+0x101bf19]        # 3c06798 <GameCore::Rules::Improvements::ms_pkInstance>
    0x2bea87f: pop    rbx
    0x2bea880: pop    r14
    0x2bea882: pop    rbp
    0x2bea883: ret
    0x2bea884: mov    r14,rax
    0x2bea887: lea    rdx,[rip+0x383361]        # 2f6dbef <typeinfo name for GameCore::Rules::Governments::Shared::Instance+0x2f>
    0x2bea88e: mov    ecx,0x37
    0x2bea893: mov    r8d,0x33
    0x2bea899: xor    r9d,r9d
    0x2bea89c: mov    rdi,rbx
    0x2bea89f: mov    esi,ebp
    0x2bea8a1: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2bea8a6: mov    rdi,r14
    0x2bea8a9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2bea830);
}

} // namespace xp2::GameCore::Rules::Improvements
