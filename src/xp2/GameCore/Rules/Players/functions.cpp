#include "xp2/GameCore/Rules/Players/functions.hpp"

namespace xp2::GameCore::Rules::Players {

// XP2 pending 0x2bf12f0
GameCore::Rules::IInstance * Create() {
    /* XP2 assembly
    0x2bf12f0: push   rbp
    0x2bf12f1: push   r14
    0x2bf12f3: push   rbx
    0x2bf12f4: cmp    QWORD PTR [rip+0x10154bc],0x0        # 3c067b8 <GameCore::Rules::Players::ms_pkInstance>
    0x2bf12fc: jne    2bf1338
    0x2bf12fe: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2bf1303: mov    ebp,eax
    0x2bf1305: lea    rdx,[rip+0x37d655]        # 2f6e961 <typeinfo name for std::__1::__function::__base<bool (GameCore::Rules::Placement::ExpelOptions*, GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>+0x91>
    0x2bf130c: mov    edi,0x10
    0x2bf1311: mov    ecx,0x37
    0x2bf1316: mov    r8d,0x33
    0x2bf131c: xor    r9d,r9d
    0x2bf131f: mov    esi,ebp
    0x2bf1321: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2bf1326: mov    rbx,rax
    0x2bf1329: mov    rdi,rbx
    0x2bf132c: call   1f663b0 <GameCore::Rules::Players::Instance::Instance()@plt>
    0x2bf1331: mov    QWORD PTR [rip+0x1015480],rbx        # 3c067b8 <GameCore::Rules::Players::ms_pkInstance>
    0x2bf1338: mov    rax,QWORD PTR [rip+0x1015479]        # 3c067b8 <GameCore::Rules::Players::ms_pkInstance>
    0x2bf133f: pop    rbx
    0x2bf1340: pop    r14
    0x2bf1342: pop    rbp
    0x2bf1343: ret
    0x2bf1344: mov    r14,rax
    0x2bf1347: lea    rdx,[rip+0x37d613]        # 2f6e961 <typeinfo name for std::__1::__function::__base<bool (GameCore::Rules::Placement::ExpelOptions*, GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>+0x91>
    0x2bf134e: mov    ecx,0x37
    0x2bf1353: mov    r8d,0x33
    0x2bf1359: xor    r9d,r9d
    0x2bf135c: mov    rdi,rbx
    0x2bf135f: mov    esi,ebp
    0x2bf1361: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2bf1366: mov    rdi,r14
    0x2bf1369: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2bf12f0);
}

} // namespace xp2::GameCore::Rules::Players
