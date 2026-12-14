#include "xp2/GameCore/Definition/StartEra_XP2CollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2218460
GameCore::Definition::StartEra_XP2 * StartEra_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2218460: push   r14
    0x2218462: push   rbx
    0x2218463: push   rax
    0x2218464: mov    rbx,rdi
    0x2218467: mov    edi,0x30
    0x221846c: call   1e72570 <operator new(unsigned long)@plt>
    0x2218471: mov    r14,rax
    0x2218474: xorps  xmm0,xmm0
    0x2218477: movaps XMMWORD PTR [r14+0x20],xmm0
    0x221847c: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2218481: movaps XMMWORD PTR [r14],xmm0
    0x2218485: mov    rdi,r14
    0x2218488: call   1f915a0 <GameCore::Definition::StartEra_XP2::StartEra_XP2()@plt>
    0x221848d: mov    rax,QWORD PTR [rbx]
    0x2218490: xor    esi,esi
    0x2218492: mov    rdi,rbx
    0x2218495: call   QWORD PTR [rax+0xf8]
    0x221849b: mov    rdi,r14
    0x221849e: mov    esi,eax
    0x22184a0: call   1e3e200 <GameCore::Definition::StartEra_XP2::SetDatabaseRowId(int)@plt>
    0x22184a5: mov    rax,QWORD PTR [rbx]
    0x22184a8: mov    esi,0x1
    0x22184ad: mov    rdi,rbx
    0x22184b0: call   QWORD PTR [rax+0xf8]
    0x22184b6: mov    rdi,r14
    0x22184b9: mov    esi,eax
    0x22184bb: call   1e331a0 <GameCore::Definition::StartEra_XP2::SetDiploVP(int)@plt>
    0x22184c0: mov    rax,QWORD PTR [rbx]
    0x22184c3: mov    esi,0x2
    0x22184c8: mov    rdi,rbx
    0x22184cb: call   QWORD PTR [rax+0xd0]
    0x22184d1: cmp    eax,0x5
    0x22184d4: jne    22184dd
    0x22184d6: xor    esi,esi
    0x22184d8: mov    rdi,r14
    0x22184db: jmp    22184f4
    0x22184dd: mov    rax,QWORD PTR [rbx]
    0x22184e0: mov    esi,0x2
    0x22184e5: mov    rdi,rbx
    0x22184e8: call   QWORD PTR [rax+0xe8]
    0x22184ee: mov    rdi,r14
    0x22184f1: mov    rsi,rax
    0x22184f4: call   1f68e80 <GameCore::Definition::StartEra_XP2::SetEraType(char const*)@plt>
    0x22184f9: mov    rax,r14
    0x22184fc: add    rsp,0x8
    0x2218500: pop    rbx
    0x2218501: pop    r14
    0x2218503: ret
    0x2218504: mov    rbx,rax
    0x2218507: mov    rdi,r14
    0x221850a: call   1e79f60 <operator delete(void*)@plt>
    0x221850f: mov    rdi,rbx
    0x2218512: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2218460);
}

// XP2 pending 0x2218520
const char * StartEra_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2218520: lea    rax,[rip+0xc29556]        # 2e41a7d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xbe5d>
    0x2218527: ret
    */
    xp2::unimplemented(0x2218520);
}

// XP2 pending 0x2218530
const char * StartEra_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2218530: lea    rax,[rip+0xc29569]        # 2e41aa0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xbe80>
    0x2218537: ret
    */
    xp2::unimplemented(0x2218530);
}

} // namespace xp2::GameCore::Definition
