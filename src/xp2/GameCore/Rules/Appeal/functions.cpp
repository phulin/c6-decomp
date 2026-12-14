#include "xp2/GameCore/Rules/Appeal/functions.hpp"

namespace xp2::GameCore::Rules::Appeal {

// XP2 pending 0x2bd3460
GameCore::Rules::IInstance * Create() {
    /* XP2 assembly
    0x2bd3460: push   rbp
    0x2bd3461: push   r14
    0x2bd3463: push   rbx
    0x2bd3464: cmp    QWORD PTR [rip+0x10332cc],0x0        # 3c06738 <GameCore::Rules::Appeal::ms_pkInstance>
    0x2bd346c: jne    2bd34a8
    0x2bd346e: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2bd3473: mov    ebp,eax
    0x2bd3475: lea    rdx,[rip+0x398285]        # 2f6b701 <typeinfo name for GameCore::Map::Route::Portal::AreaInstance::Read(Serialization::IStream&, unsigned int)::$_0+0x51>
    0x2bd347c: mov    edi,0x10
    0x2bd3481: mov    ecx,0x2a
    0x2bd3486: mov    r8d,0x33
    0x2bd348c: xor    r9d,r9d
    0x2bd348f: mov    esi,ebp
    0x2bd3491: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2bd3496: mov    rbx,rax
    0x2bd3499: mov    rdi,rbx
    0x2bd349c: call   1e9d9e0 <GameCore::Rules::Appeal::Instance::Instance()@plt>
    0x2bd34a1: mov    QWORD PTR [rip+0x1033290],rbx        # 3c06738 <GameCore::Rules::Appeal::ms_pkInstance>
    0x2bd34a8: mov    rax,QWORD PTR [rip+0x1033289]        # 3c06738 <GameCore::Rules::Appeal::ms_pkInstance>
    0x2bd34af: pop    rbx
    0x2bd34b0: pop    r14
    0x2bd34b2: pop    rbp
    0x2bd34b3: ret
    0x2bd34b4: mov    r14,rax
    0x2bd34b7: lea    rdx,[rip+0x398243]        # 2f6b701 <typeinfo name for GameCore::Map::Route::Portal::AreaInstance::Read(Serialization::IStream&, unsigned int)::$_0+0x51>
    0x2bd34be: mov    ecx,0x2a
    0x2bd34c3: mov    r8d,0x33
    0x2bd34c9: xor    r9d,r9d
    0x2bd34cc: mov    rdi,rbx
    0x2bd34cf: mov    esi,ebp
    0x2bd34d1: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2bd34d6: mov    rdi,r14
    0x2bd34d9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2bd3460);
}

} // namespace xp2::GameCore::Rules::Appeal
