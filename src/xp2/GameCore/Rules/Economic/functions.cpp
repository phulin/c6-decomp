#include "xp2/GameCore/Rules/Economic/functions.hpp"

namespace xp2::GameCore::Rules::Economic {

// XP2 pending 0x2be2d80
GameCore::Rules::IInstance * Create() {
    /* XP2 assembly
    0x2be2d80: push   rbx
    0x2be2d81: cmp    QWORD PTR [rip+0x10239ef],0x0        # 3c06778 <GameCore::Rules::Economic::ms_pkInstance>
    0x2be2d89: jne    2be2dc3
    0x2be2d8b: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2be2d90: lea    rdx,[rip+0x38a62d]        # 2f6d3c4 <typeinfo name for GameCore::Rules::Economic::Instance+0x24>
    0x2be2d97: mov    edi,0x10
    0x2be2d9c: mov    ecx,0x3a
    0x2be2da1: mov    r8d,0x33
    0x2be2da7: xor    r9d,r9d
    0x2be2daa: mov    esi,eax
    0x2be2dac: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2be2db1: mov    rbx,rax
    0x2be2db4: mov    rdi,rbx
    0x2be2db7: call   1f34640 <GameCore::Rules::Economic::Instance::Instance()@plt>
    0x2be2dbc: mov    QWORD PTR [rip+0x10239b5],rbx        # 3c06778 <GameCore::Rules::Economic::ms_pkInstance>
    0x2be2dc3: mov    rax,QWORD PTR [rip+0x10239ae]        # 3c06778 <GameCore::Rules::Economic::ms_pkInstance>
    0x2be2dca: pop    rbx
    0x2be2dcb: ret
    */
    xp2::unimplemented(0x2be2d80);
}

} // namespace xp2::GameCore::Rules::Economic
