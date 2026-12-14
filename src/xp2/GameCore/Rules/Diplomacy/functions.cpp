#include "xp2/GameCore/Rules/Diplomacy/functions.hpp"

namespace xp2::GameCore::Rules::Diplomacy {

// XP2 pending 0x2be25f0
GameCore::Rules::IInstance * Create() {
    /* XP2 assembly
    0x2be25f0: push   rbp
    0x2be25f1: push   r14
    0x2be25f3: push   rbx
    0x2be25f4: cmp    QWORD PTR [rip+0x102416c],0x0        # 3c06768 <GameCore::Rules::Diplomacy::ms_pkInstance>
    0x2be25fc: jne    2be2638
    0x2be25fe: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2be2603: mov    ebp,eax
    0x2be2605: lea    rdx,[rip+0x38ac00]        # 2f6d20c <typeinfo name for std::__1::__function::__base<bool (GameCore::Unit::Instance const*)>+0x3c>
    0x2be260c: mov    edi,0x10
    0x2be2611: mov    ecx,0x21
    0x2be2616: mov    r8d,0x33
    0x2be261c: xor    r9d,r9d
    0x2be261f: mov    esi,ebp
    0x2be2621: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2be2626: mov    rbx,rax
    0x2be2629: mov    rdi,rbx
    0x2be262c: call   1e560e0 <GameCore::Rules::Diplomacy::Instance::Instance()@plt>
    0x2be2631: mov    QWORD PTR [rip+0x1024130],rbx        # 3c06768 <GameCore::Rules::Diplomacy::ms_pkInstance>
    0x2be2638: mov    rax,QWORD PTR [rip+0x1024129]        # 3c06768 <GameCore::Rules::Diplomacy::ms_pkInstance>
    0x2be263f: pop    rbx
    0x2be2640: pop    r14
    0x2be2642: pop    rbp
    0x2be2643: ret
    0x2be2644: mov    r14,rax
    0x2be2647: lea    rdx,[rip+0x38abbe]        # 2f6d20c <typeinfo name for std::__1::__function::__base<bool (GameCore::Unit::Instance const*)>+0x3c>
    0x2be264e: mov    ecx,0x21
    0x2be2653: mov    r8d,0x33
    0x2be2659: xor    r9d,r9d
    0x2be265c: mov    rdi,rbx
    0x2be265f: mov    esi,ebp
    0x2be2661: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2be2666: mov    rdi,r14
    0x2be2669: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2be25f0);
}

} // namespace xp2::GameCore::Rules::Diplomacy
