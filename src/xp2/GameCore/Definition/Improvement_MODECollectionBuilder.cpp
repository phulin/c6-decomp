#include "xp2/GameCore/Definition/Improvement_MODECollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2200190
GameCore::Definition::Improvement_MODE * Improvement_MODECollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2200190: push   r14
    0x2200192: push   rbx
    0x2200193: push   rax
    0x2200194: mov    r14,rdi
    0x2200197: mov    edi,0x30
    0x220019c: call   1e72570 <operator new(unsigned long)@plt>
    0x22001a1: mov    rbx,rax
    0x22001a4: xorps  xmm0,xmm0
    0x22001a7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22001ab: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22001af: movaps XMMWORD PTR [rbx],xmm0
    0x22001b2: mov    rdi,rbx
    0x22001b5: call   1e821b0 <GameCore::Definition::Improvement_MODE::Improvement_MODE()@plt>
    0x22001ba: mov    rax,QWORD PTR [r14]
    0x22001bd: xor    esi,esi
    0x22001bf: mov    rdi,r14
    0x22001c2: call   QWORD PTR [rax+0xf8]
    0x22001c8: mov    rdi,rbx
    0x22001cb: mov    esi,eax
    0x22001cd: call   1e81640 <GameCore::Definition::Improvement_MODE::SetDatabaseRowId(int)@plt>
    0x22001d2: mov    rax,QWORD PTR [r14]
    0x22001d5: mov    esi,0x1
    0x22001da: mov    rdi,r14
    0x22001dd: call   QWORD PTR [rax+0xf0]
    0x22001e3: movzx  esi,al
    0x22001e6: mov    rdi,rbx
    0x22001e9: call   1e713c0 <GameCore::Definition::Improvement_MODE::SetIsCorporation(bool)@plt>
    0x22001ee: mov    rax,QWORD PTR [r14]
    0x22001f1: mov    esi,0x2
    0x22001f6: mov    rdi,r14
    0x22001f9: call   QWORD PTR [rax+0xe8]
    0x22001ff: mov    rdi,rbx
    0x2200202: mov    rsi,rax
    0x2200205: call   1f0a9a0 <GameCore::Definition::Improvement_MODE::SetImprovementType(char const*)@plt>
    0x220020a: mov    rax,QWORD PTR [r14]
    0x220020d: mov    esi,0x3
    0x2200212: mov    rdi,r14
    0x2200215: call   QWORD PTR [rax+0xf0]
    0x220021b: movzx  esi,al
    0x220021e: mov    rdi,rbx
    0x2200221: call   1f9c430 <GameCore::Definition::Improvement_MODE::SetIsIndustry(bool)@plt>
    0x2200226: mov    rax,rbx
    0x2200229: add    rsp,0x8
    0x220022d: pop    rbx
    0x220022e: pop    r14
    0x2200230: ret
    0x2200231: mov    r14,rax
    0x2200234: mov    rdi,rbx
    0x2200237: call   1e79f60 <operator delete(void*)@plt>
    0x220023c: mov    rdi,r14
    0x220023f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2200190);
}

// XP2 pending 0x2200250
const char * Improvement_MODECollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2200250: lea    rax,[rip+0xc3d030]        # 2e3d287 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7667>
    0x2200257: ret
    */
    xp2::unimplemented(0x2200250);
}

// XP2 pending 0x2200260
const char * Improvement_MODECollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2200260: lea    rax,[rip+0xc3d047]        # 2e3d2ae <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x768e>
    0x2200267: ret
    */
    xp2::unimplemented(0x2200260);
}

} // namespace xp2::GameCore::Definition
