#include "xp2/GameCore/Rules/Yields/functions.hpp"

namespace xp2::GameCore::Rules::Yields {

// XP2 pending 0x2bf5970
GameCore::Rules::IInstance * Create() {
    /* XP2 assembly
    0x2bf5970: push   rbp
    0x2bf5971: push   r14
    0x2bf5973: push   rbx
    0x2bf5974: cmp    QWORD PTR [rip+0x1010e5c],0x0        # 3c067d8 <GameCore::Rules::Yields::ms_pkInstance>
    0x2bf597c: jne    2bf59b8
    0x2bf597e: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2bf5983: mov    ebp,eax
    0x2bf5985: lea    rdx,[rip+0x37944c]        # 2f6edd8 <typeinfo name for GameCore::Rules::Units::Shared::Instance+0x28>
    0x2bf598c: mov    edi,0x10
    0x2bf5991: mov    ecx,0x3d
    0x2bf5996: mov    r8d,0x33
    0x2bf599c: xor    r9d,r9d
    0x2bf599f: mov    esi,ebp
    0x2bf59a1: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2bf59a6: mov    rbx,rax
    0x2bf59a9: mov    rdi,rbx
    0x2bf59ac: call   1e411f0 <GameCore::Rules::Yields::Instance::Instance()@plt>
    0x2bf59b1: mov    QWORD PTR [rip+0x1010e20],rbx        # 3c067d8 <GameCore::Rules::Yields::ms_pkInstance>
    0x2bf59b8: mov    rax,QWORD PTR [rip+0x1010e19]        # 3c067d8 <GameCore::Rules::Yields::ms_pkInstance>
    0x2bf59bf: pop    rbx
    0x2bf59c0: pop    r14
    0x2bf59c2: pop    rbp
    0x2bf59c3: ret
    0x2bf59c4: mov    r14,rax
    0x2bf59c7: lea    rdx,[rip+0x37940a]        # 2f6edd8 <typeinfo name for GameCore::Rules::Units::Shared::Instance+0x28>
    0x2bf59ce: mov    ecx,0x3d
    0x2bf59d3: mov    r8d,0x33
    0x2bf59d9: xor    r9d,r9d
    0x2bf59dc: mov    rdi,rbx
    0x2bf59df: mov    esi,ebp
    0x2bf59e1: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2bf59e6: mov    rdi,r14
    0x2bf59e9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2bf5970);
}

} // namespace xp2::GameCore::Rules::Yields
