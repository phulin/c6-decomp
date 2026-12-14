#include "xp2/GameCore/Rules/Units/functions.hpp"

namespace xp2::GameCore::Rules::Units {

// XP2 pending 0x2bf3f20
GameCore::Rules::IInstance * Create() {
    /* XP2 assembly
    0x2bf3f20: push   rbp
    0x2bf3f21: push   r14
    0x2bf3f23: push   rbx
    0x2bf3f24: cmp    QWORD PTR [rip+0x10128a4],0x0        # 3c067d0 <GameCore::Rules::Units::ms_pkInstance>
    0x2bf3f2c: jne    2bf3f68
    0x2bf3f2e: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2bf3f33: mov    ebp,eax
    0x2bf3f35: lea    rdx,[rip+0x37ace0]        # 2f6ec1c <GameCore::Rules::iThreeDieSixProb+0x4c>
    0x2bf3f3c: mov    edi,0x10
    0x2bf3f41: mov    ecx,0x35
    0x2bf3f46: mov    r8d,0x33
    0x2bf3f4c: xor    r9d,r9d
    0x2bf3f4f: mov    esi,ebp
    0x2bf3f51: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2bf3f56: mov    rbx,rax
    0x2bf3f59: mov    rdi,rbx
    0x2bf3f5c: call   1e0c490 <GameCore::Rules::Units::Instance::Instance()@plt>
    0x2bf3f61: mov    QWORD PTR [rip+0x1012868],rbx        # 3c067d0 <GameCore::Rules::Units::ms_pkInstance>
    0x2bf3f68: mov    rax,QWORD PTR [rip+0x1012861]        # 3c067d0 <GameCore::Rules::Units::ms_pkInstance>
    0x2bf3f6f: pop    rbx
    0x2bf3f70: pop    r14
    0x2bf3f72: pop    rbp
    0x2bf3f73: ret
    0x2bf3f74: mov    r14,rax
    0x2bf3f77: lea    rdx,[rip+0x37ac9e]        # 2f6ec1c <GameCore::Rules::iThreeDieSixProb+0x4c>
    0x2bf3f7e: mov    ecx,0x35
    0x2bf3f83: mov    r8d,0x33
    0x2bf3f89: xor    r9d,r9d
    0x2bf3f8c: mov    rdi,rbx
    0x2bf3f8f: mov    esi,ebp
    0x2bf3f91: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2bf3f96: mov    rdi,r14
    0x2bf3f99: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2bf3f20);
}

} // namespace xp2::GameCore::Rules::Units
