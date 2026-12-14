#include "xp2/GameCore/Definition/UnitPromotionPrereqCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221ddb0
GameCore::Definition::UnitPromotionPrereq * UnitPromotionPrereqCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221ddb0: push   r14
    0x221ddb2: push   rbx
    0x221ddb3: push   rax
    0x221ddb4: mov    r14,rdi
    0x221ddb7: mov    edi,0x38
    0x221ddbc: call   1e72570 <operator new(unsigned long)@plt>
    0x221ddc1: mov    rbx,rax
    0x221ddc4: xorps  xmm0,xmm0
    0x221ddc7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221ddcb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221ddcf: movaps XMMWORD PTR [rbx],xmm0
    0x221ddd2: mov    QWORD PTR [rbx+0x30],0x0
    0x221ddda: mov    rdi,rbx
    0x221dddd: call   1e8b100 <GameCore::Definition::UnitPromotionPrereq::UnitPromotionPrereq()@plt>
    0x221dde2: mov    rax,QWORD PTR [r14]
    0x221dde5: xor    esi,esi
    0x221dde7: mov    rdi,r14
    0x221ddea: call   QWORD PTR [rax+0xf8]
    0x221ddf0: mov    rdi,rbx
    0x221ddf3: mov    esi,eax
    0x221ddf5: call   1fa8840 <GameCore::Definition::UnitPromotionPrereq::SetDatabaseRowId(int)@plt>
    0x221ddfa: mov    rax,QWORD PTR [r14]
    0x221ddfd: mov    esi,0x1
    0x221de02: mov    rdi,r14
    0x221de05: call   QWORD PTR [rax+0xe8]
    0x221de0b: mov    rdi,rbx
    0x221de0e: mov    rsi,rax
    0x221de11: call   1f78620 <GameCore::Definition::UnitPromotionPrereq::SetPrereqUnitPromotion(char const*)@plt>
    0x221de16: mov    rax,QWORD PTR [r14]
    0x221de19: mov    esi,0x2
    0x221de1e: mov    rdi,r14
    0x221de21: call   QWORD PTR [rax+0xe8]
    0x221de27: mov    rdi,rbx
    0x221de2a: mov    rsi,rax
    0x221de2d: call   1ef9990 <GameCore::Definition::UnitPromotionPrereq::SetUnitPromotion(char const*)@plt>
    0x221de32: mov    rax,rbx
    0x221de35: add    rsp,0x8
    0x221de39: pop    rbx
    0x221de3a: pop    r14
    0x221de3c: ret
    0x221de3d: mov    r14,rax
    0x221de40: mov    rdi,rbx
    0x221de43: call   1e79f60 <operator delete(void*)@plt>
    0x221de48: mov    rdi,r14
    0x221de4b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221ddb0);
}

// XP2 pending 0x221de50
const char * UnitPromotionPrereqCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221de50: lea    rax,[rip+0xc253fe]        # 2e43255 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd635>
    0x221de57: ret
    */
    xp2::unimplemented(0x221de50);
}

// XP2 pending 0x221de60
const char * UnitPromotionPrereqCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221de60: lea    rax,[rip+0xc25418]        # 2e4327f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd65f>
    0x221de67: ret
    */
    xp2::unimplemented(0x221de60);
}

} // namespace xp2::GameCore::Definition
