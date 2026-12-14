#include "xp2/GameCore/Rules/Civics/functions.hpp"

namespace xp2::GameCore::Rules::Civics {

// XP2 pending 0x2bd8500
GameCore::Rules::IInstance * Create() {
    /* XP2 assembly
    0x2bd8500: push   rbp
    0x2bd8501: push   r14
    0x2bd8503: push   rbx
    0x2bd8504: cmp    QWORD PTR [rip+0x102e244],0x0        # 3c06750 <GameCore::Rules::Civics::ms_pkInstance>
    0x2bd850c: jne    2bd8548
    0x2bd850e: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2bd8513: mov    ebp,eax
    0x2bd8515: lea    rdx,[rip+0x394069]        # 2f6c585 <typeinfo name for std::__1::binary_function<GameCore::PlotCoord const&, bool, void>+0x35>
    0x2bd851c: mov    edi,0x10
    0x2bd8521: mov    ecx,0x19
    0x2bd8526: mov    r8d,0x33
    0x2bd852c: xor    r9d,r9d
    0x2bd852f: mov    esi,ebp
    0x2bd8531: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2bd8536: mov    rbx,rax
    0x2bd8539: mov    rdi,rbx
    0x2bd853c: call   1f1ec90 <GameCore::Rules::Civics::Instance::Instance()@plt>
    0x2bd8541: mov    QWORD PTR [rip+0x102e208],rbx        # 3c06750 <GameCore::Rules::Civics::ms_pkInstance>
    0x2bd8548: mov    rax,QWORD PTR [rip+0x102e201]        # 3c06750 <GameCore::Rules::Civics::ms_pkInstance>
    0x2bd854f: pop    rbx
    0x2bd8550: pop    r14
    0x2bd8552: pop    rbp
    0x2bd8553: ret
    0x2bd8554: mov    r14,rax
    0x2bd8557: lea    rdx,[rip+0x394027]        # 2f6c585 <typeinfo name for std::__1::binary_function<GameCore::PlotCoord const&, bool, void>+0x35>
    0x2bd855e: mov    ecx,0x19
    0x2bd8563: mov    r8d,0x33
    0x2bd8569: xor    r9d,r9d
    0x2bd856c: mov    rdi,rbx
    0x2bd856f: mov    esi,ebp
    0x2bd8571: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2bd8576: mov    rdi,r14
    0x2bd8579: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2bd8500);
}

// XP2 pending 0x2bd8580
GameCore::Rules::Civics::Instance & Get() {
    /* XP2 assembly
    0x2bd8580: mov    rax,QWORD PTR [rip+0x102e1c9]        # 3c06750 <GameCore::Rules::Civics::ms_pkInstance>
    0x2bd8587: ret
    */
    xp2::unimplemented(0x2bd8580);
}

} // namespace xp2::GameCore::Rules::Civics
