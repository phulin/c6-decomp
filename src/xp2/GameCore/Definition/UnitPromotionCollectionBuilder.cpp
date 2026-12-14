#include "xp2/GameCore/Definition/UnitPromotionCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221daa0
GameCore::Definition::UnitPromotion * UnitPromotionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221daa0: push   r14
    0x221daa2: push   rbx
    0x221daa3: push   rax
    0x221daa4: mov    rbx,rdi
    0x221daa7: mov    edi,0x80
    0x221daac: call   1e72570 <operator new(unsigned long)@plt>
    0x221dab1: mov    r14,rax
    0x221dab4: xorps  xmm0,xmm0
    0x221dab7: movaps XMMWORD PTR [r14+0x70],xmm0
    0x221dabc: movaps XMMWORD PTR [r14+0x60],xmm0
    0x221dac1: movaps XMMWORD PTR [r14+0x50],xmm0
    0x221dac6: movaps XMMWORD PTR [r14+0x40],xmm0
    0x221dacb: movaps XMMWORD PTR [r14+0x30],xmm0
    0x221dad0: movaps XMMWORD PTR [r14+0x20],xmm0
    0x221dad5: movaps XMMWORD PTR [r14+0x10],xmm0
    0x221dada: movaps XMMWORD PTR [r14],xmm0
    0x221dade: mov    rdi,r14
    0x221dae1: call   1dfeeb0 <GameCore::Definition::UnitPromotion::UnitPromotion()@plt>
    0x221dae6: mov    rax,QWORD PTR [rbx]
    0x221dae9: xor    esi,esi
    0x221daeb: mov    rdi,rbx
    0x221daee: call   QWORD PTR [rax+0xf8]
    0x221daf4: mov    rdi,r14
    0x221daf7: mov    esi,eax
    0x221daf9: call   1ed1f50 <GameCore::Definition::UnitPromotion::SetDatabaseRowId(int)@plt>
    0x221dafe: mov    rax,QWORD PTR [rbx]
    0x221db01: mov    esi,0x1
    0x221db06: mov    rdi,rbx
    0x221db09: call   QWORD PTR [rax+0xf8]
    0x221db0f: mov    rdi,r14
    0x221db12: mov    esi,eax
    0x221db14: call   1e58220 <GameCore::Definition::UnitPromotion::SetColumn(int)@plt>
    0x221db19: mov    rax,QWORD PTR [rbx]
    0x221db1c: mov    esi,0x2
    0x221db21: mov    rdi,rbx
    0x221db24: call   QWORD PTR [rax+0xe8]
    0x221db2a: mov    rdi,r14
    0x221db2d: mov    rsi,rax
    0x221db30: call   1e6fc60 <GameCore::Definition::UnitPromotion::SetDescription(char const*)@plt>
    0x221db35: mov    rax,QWORD PTR [rbx]
    0x221db38: mov    esi,0x3
    0x221db3d: mov    rdi,rbx
    0x221db40: call   QWORD PTR [rax+0xf8]
    0x221db46: mov    rdi,r14
    0x221db49: mov    esi,eax
    0x221db4b: call   1f1b590 <GameCore::Definition::UnitPromotion::SetLevel(int)@plt>
    0x221db50: mov    rax,QWORD PTR [rbx]
    0x221db53: mov    esi,0x4
    0x221db58: mov    rdi,rbx
    0x221db5b: call   QWORD PTR [rax+0xe8]
    0x221db61: mov    rdi,r14
    0x221db64: mov    rsi,rax
    0x221db67: call   1f66480 <GameCore::Definition::UnitPromotion::SetName(char const*)@plt>
    0x221db6c: mov    rax,QWORD PTR [rbx]
    0x221db6f: mov    esi,0x5
    0x221db74: mov    rdi,rbx
    0x221db77: call   QWORD PTR [rax+0xd0]
    0x221db7d: cmp    eax,0x5
    0x221db80: jne    221db89
    0x221db82: xor    esi,esi
    0x221db84: mov    rdi,r14
    0x221db87: jmp    221dba0
    0x221db89: mov    rax,QWORD PTR [rbx]
    0x221db8c: mov    esi,0x5
    0x221db91: mov    rdi,rbx
    0x221db94: call   QWORD PTR [rax+0xe8]
    0x221db9a: mov    rdi,r14
    0x221db9d: mov    rsi,rax
    0x221dba0: call   1e49880 <GameCore::Definition::UnitPromotion::SetPromotionClass(char const*)@plt>
    0x221dba5: mov    rax,QWORD PTR [rbx]
    0x221dba8: mov    esi,0x6
    0x221dbad: mov    rdi,rbx
    0x221dbb0: call   QWORD PTR [rax+0xd0]
    0x221dbb6: cmp    eax,0x5
    0x221dbb9: jne    221dbc2
    0x221dbbb: xor    esi,esi
    0x221dbbd: mov    rdi,r14
    0x221dbc0: jmp    221dbd9
    0x221dbc2: mov    rax,QWORD PTR [rbx]
    0x221dbc5: mov    esi,0x6
    0x221dbca: mov    rdi,rbx
    0x221dbcd: call   QWORD PTR [rax+0xe8]
    0x221dbd3: mov    rdi,r14
    0x221dbd6: mov    rsi,rax
    0x221dbd9: call   1e410d0 <GameCore::Definition::UnitPromotion::SetSpecialization(char const*)@plt>
    0x221dbde: mov    rax,QWORD PTR [rbx]
    0x221dbe1: mov    esi,0x7
    0x221dbe6: mov    rdi,rbx
    0x221dbe9: call   QWORD PTR [rax+0xe8]
    0x221dbef: mov    rdi,r14
    0x221dbf2: mov    rsi,rax
    0x221dbf5: call   1e5c590 <GameCore::Definition::UnitPromotion::SetUnitPromotionType(char const*)@plt>
    0x221dbfa: mov    rax,r14
    0x221dbfd: add    rsp,0x8
    0x221dc01: pop    rbx
    0x221dc02: pop    r14
    0x221dc04: ret
    0x221dc05: mov    rbx,rax
    0x221dc08: mov    rdi,r14
    0x221dc0b: call   1e79f60 <operator delete(void*)@plt>
    0x221dc10: mov    rdi,rbx
    0x221dc13: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221daa0);
}

// XP2 pending 0x221dc20
const char * UnitPromotionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221dc20: lea    rax,[rip+0xc2550b]        # 2e43132 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd512>
    0x221dc27: ret
    */
    xp2::unimplemented(0x221dc20);
}

// XP2 pending 0x221dc30
const char * UnitPromotionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221dc30: lea    rax,[rip+0xc2551f]        # 2e43156 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd536>
    0x221dc37: ret
    */
    xp2::unimplemented(0x221dc30);
}

} // namespace xp2::GameCore::Definition
