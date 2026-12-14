#include "xp2/GameCore/Definition/Improvement_ValidAdjacentResourceCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2200580
GameCore::Definition::Improvement_ValidAdjacentResource * Improvement_ValidAdjacentResourceCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2200580: push   r14
    0x2200582: push   rbx
    0x2200583: push   rax
    0x2200584: mov    r14,rdi
    0x2200587: mov    edi,0x38
    0x220058c: call   1e72570 <operator new(unsigned long)@plt>
    0x2200591: mov    rbx,rax
    0x2200594: xorps  xmm0,xmm0
    0x2200597: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x220059b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x220059f: movaps XMMWORD PTR [rbx],xmm0
    0x22005a2: mov    QWORD PTR [rbx+0x30],0x0
    0x22005aa: mov    rdi,rbx
    0x22005ad: call   1f456c0 <GameCore::Definition::Improvement_ValidAdjacentResource::Improvement_ValidAdjacentResource()@plt>
    0x22005b2: mov    rax,QWORD PTR [r14]
    0x22005b5: xor    esi,esi
    0x22005b7: mov    rdi,r14
    0x22005ba: call   QWORD PTR [rax+0xf8]
    0x22005c0: mov    rdi,rbx
    0x22005c3: mov    esi,eax
    0x22005c5: call   1e5f350 <GameCore::Definition::Improvement_ValidAdjacentResource::SetDatabaseRowId(int)@plt>
    0x22005ca: mov    rax,QWORD PTR [r14]
    0x22005cd: mov    esi,0x1
    0x22005d2: mov    rdi,r14
    0x22005d5: call   QWORD PTR [rax+0xe8]
    0x22005db: mov    rdi,rbx
    0x22005de: mov    rsi,rax
    0x22005e1: call   1e2b630 <GameCore::Definition::Improvement_ValidAdjacentResource::SetImprovementType(char const*)@plt>
    0x22005e6: mov    rax,QWORD PTR [r14]
    0x22005e9: mov    esi,0x2
    0x22005ee: mov    rdi,r14
    0x22005f1: call   QWORD PTR [rax+0xe8]
    0x22005f7: mov    rdi,rbx
    0x22005fa: mov    rsi,rax
    0x22005fd: call   1e06270 <GameCore::Definition::Improvement_ValidAdjacentResource::SetResourceType(char const*)@plt>
    0x2200602: mov    rax,rbx
    0x2200605: add    rsp,0x8
    0x2200609: pop    rbx
    0x220060a: pop    r14
    0x220060c: ret
    0x220060d: mov    r14,rax
    0x2200610: mov    rdi,rbx
    0x2200613: call   1e79f60 <operator delete(void*)@plt>
    0x2200618: mov    rdi,r14
    0x220061b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2200580);
}

// XP2 pending 0x2200620
const char * Improvement_ValidAdjacentResourceCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2200620: lea    rax,[rip+0xc3cd88]        # 2e3d3af <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x778f>
    0x2200627: ret
    */
    xp2::unimplemented(0x2200620);
}

// XP2 pending 0x2200630
const char * Improvement_ValidAdjacentResourceCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2200630: lea    rax,[rip+0xc3cdb0]        # 2e3d3e7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x77c7>
    0x2200637: ret
    */
    xp2::unimplemented(0x2200630);
}

} // namespace xp2::GameCore::Definition
