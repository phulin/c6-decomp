#include "xp2/GameCore/Definition/Improvement_TourismCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22003b0
GameCore::Definition::Improvement_Tourism * Improvement_TourismCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22003b0: push   r14
    0x22003b2: push   rbx
    0x22003b3: push   rax
    0x22003b4: mov    r14,rdi
    0x22003b7: mov    edi,0x70
    0x22003bc: call   1e72570 <operator new(unsigned long)@plt>
    0x22003c1: mov    rbx,rax
    0x22003c4: xorps  xmm0,xmm0
    0x22003c7: movaps XMMWORD PTR [rbx+0x60],xmm0
    0x22003cb: movaps XMMWORD PTR [rbx+0x50],xmm0
    0x22003cf: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x22003d3: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x22003d7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22003db: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22003df: movaps XMMWORD PTR [rbx],xmm0
    0x22003e2: mov    rdi,rbx
    0x22003e5: call   1fb30b0 <GameCore::Definition::Improvement_Tourism::Improvement_Tourism()@plt>
    0x22003ea: mov    rax,QWORD PTR [r14]
    0x22003ed: xor    esi,esi
    0x22003ef: mov    rdi,r14
    0x22003f2: call   QWORD PTR [rax+0xf8]
    0x22003f8: mov    rdi,rbx
    0x22003fb: mov    esi,eax
    0x22003fd: call   1eeb610 <GameCore::Definition::Improvement_Tourism::SetDatabaseRowId(int)@plt>
    0x2200402: mov    rax,QWORD PTR [r14]
    0x2200405: mov    esi,0x1
    0x220040a: mov    rdi,r14
    0x220040d: call   QWORD PTR [rax+0xe8]
    0x2200413: mov    rdi,rbx
    0x2200416: mov    rsi,rax
    0x2200419: call   1e72aa0 <GameCore::Definition::Improvement_Tourism::SetImprovementType(char const*)@plt>
    0x220041e: mov    rax,QWORD PTR [r14]
    0x2200421: mov    esi,0x2
    0x2200426: mov    rdi,r14
    0x2200429: call   QWORD PTR [rax+0xd0]
    0x220042f: cmp    eax,0x5
    0x2200432: jne    220043b
    0x2200434: xor    esi,esi
    0x2200436: mov    rdi,rbx
    0x2200439: jmp    2200452
    0x220043b: mov    rax,QWORD PTR [r14]
    0x220043e: mov    esi,0x2
    0x2200443: mov    rdi,r14
    0x2200446: call   QWORD PTR [rax+0xe8]
    0x220044c: mov    rdi,rbx
    0x220044f: mov    rsi,rax
    0x2200452: call   1e121d0 <GameCore::Definition::Improvement_Tourism::SetPrereqCivic(char const*)@plt>
    0x2200457: mov    rax,QWORD PTR [r14]
    0x220045a: mov    esi,0x3
    0x220045f: mov    rdi,r14
    0x2200462: call   QWORD PTR [rax+0xd0]
    0x2200468: cmp    eax,0x5
    0x220046b: jne    2200474
    0x220046d: xor    esi,esi
    0x220046f: mov    rdi,rbx
    0x2200472: jmp    220048b
    0x2200474: mov    rax,QWORD PTR [r14]
    0x2200477: mov    esi,0x3
    0x220047c: mov    rdi,r14
    0x220047f: call   QWORD PTR [rax+0xe8]
    0x2200485: mov    rdi,rbx
    0x2200488: mov    rsi,rax
    0x220048b: call   1ef2df0 <GameCore::Definition::Improvement_Tourism::SetPrereqTech(char const*)@plt>
    0x2200490: mov    rax,QWORD PTR [r14]
    0x2200493: mov    esi,0x4
    0x2200498: mov    rdi,r14
    0x220049b: call   QWORD PTR [rax+0xf8]
    0x22004a1: mov    rdi,rbx
    0x22004a4: mov    esi,eax
    0x22004a6: call   1eae920 <GameCore::Definition::Improvement_Tourism::SetScalingFactor(int)@plt>
    0x22004ab: mov    rax,QWORD PTR [r14]
    0x22004ae: mov    esi,0x5
    0x22004b3: mov    rdi,r14
    0x22004b6: call   QWORD PTR [rax+0xe8]
    0x22004bc: mov    rdi,rbx
    0x22004bf: mov    rsi,rax
    0x22004c2: call   1ea6520 <GameCore::Definition::Improvement_Tourism::SetTourismSource(char const*)@plt>
    0x22004c7: mov    rax,rbx
    0x22004ca: add    rsp,0x8
    0x22004ce: pop    rbx
    0x22004cf: pop    r14
    0x22004d1: ret
    0x22004d2: mov    r14,rax
    0x22004d5: mov    rdi,rbx
    0x22004d8: call   1e79f60 <operator delete(void*)@plt>
    0x22004dd: mov    rdi,r14
    0x22004e0: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22003b0);
}

// XP2 pending 0x22004f0
const char * Improvement_TourismCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22004f0: lea    rax,[rip+0xc3ce12]        # 2e3d309 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x76e9>
    0x22004f7: ret
    */
    xp2::unimplemented(0x22004f0);
}

// XP2 pending 0x2200500
const char * Improvement_TourismCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2200500: lea    rax,[rip+0xc3ce2b]        # 2e3d332 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7712>
    0x2200507: ret
    */
    xp2::unimplemented(0x2200500);
}

} // namespace xp2::GameCore::Definition
