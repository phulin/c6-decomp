#include "xp2/GameCore/Definition/Unit_RockbandResult_XP2CollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221e7b0
GameCore::Definition::Unit_RockbandResult_XP2 * Unit_RockbandResult_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221e7b0: push   r14
    0x221e7b2: push   rbx
    0x221e7b3: push   rax
    0x221e7b4: mov    rbx,rdi
    0x221e7b7: mov    edi,0x50
    0x221e7bc: call   1e72570 <operator new(unsigned long)@plt>
    0x221e7c1: mov    r14,rax
    0x221e7c4: xorps  xmm0,xmm0
    0x221e7c7: movaps XMMWORD PTR [r14+0x40],xmm0
    0x221e7cc: movaps XMMWORD PTR [r14+0x30],xmm0
    0x221e7d1: movaps XMMWORD PTR [r14+0x20],xmm0
    0x221e7d6: movaps XMMWORD PTR [r14+0x10],xmm0
    0x221e7db: movaps XMMWORD PTR [r14],xmm0
    0x221e7df: mov    rdi,r14
    0x221e7e2: call   1ead240 <GameCore::Definition::Unit_RockbandResult_XP2::Unit_RockbandResult_XP2()@plt>
    0x221e7e7: mov    rax,QWORD PTR [rbx]
    0x221e7ea: xor    esi,esi
    0x221e7ec: mov    rdi,rbx
    0x221e7ef: call   QWORD PTR [rax+0xf8]
    0x221e7f5: mov    rdi,r14
    0x221e7f8: mov    esi,eax
    0x221e7fa: call   1ebfd40 <GameCore::Definition::Unit_RockbandResult_XP2::SetDatabaseRowId(int)@plt>
    0x221e7ff: mov    rax,QWORD PTR [rbx]
    0x221e802: mov    esi,0x1
    0x221e807: mov    rdi,rbx
    0x221e80a: call   QWORD PTR [rax+0xf8]
    0x221e810: mov    rdi,r14
    0x221e813: mov    esi,eax
    0x221e815: call   1ed27f0 <GameCore::Definition::Unit_RockbandResult_XP2::SetAlbumSales(int)@plt>
    0x221e81a: mov    rax,QWORD PTR [rbx]
    0x221e81d: mov    esi,0x2
    0x221e822: mov    rdi,rbx
    0x221e825: call   QWORD PTR [rax+0xf8]
    0x221e82b: mov    rdi,r14
    0x221e82e: mov    esi,eax
    0x221e830: call   1f88b50 <GameCore::Definition::Unit_RockbandResult_XP2::SetBaseProbability(int)@plt>
    0x221e835: mov    rax,QWORD PTR [rbx]
    0x221e838: mov    esi,0x3
    0x221e83d: mov    rdi,rbx
    0x221e840: call   QWORD PTR [rax+0xe8]
    0x221e846: mov    rdi,r14
    0x221e849: mov    rsi,rax
    0x221e84c: call   1e38470 <GameCore::Definition::Unit_RockbandResult_XP2::SetDescription(char const*)@plt>
    0x221e851: mov    rax,QWORD PTR [rbx]
    0x221e854: mov    esi,0x4
    0x221e859: mov    rdi,rbx
    0x221e85c: call   QWORD PTR [rax+0xf0]
    0x221e862: movzx  esi,al
    0x221e865: mov    rdi,r14
    0x221e868: call   1e84ca0 <GameCore::Definition::Unit_RockbandResult_XP2::SetIsDies(bool)@plt>
    0x221e86d: mov    rax,QWORD PTR [rbx]
    0x221e870: mov    esi,0x5
    0x221e875: mov    rdi,rbx
    0x221e878: call   QWORD PTR [rax+0xf0]
    0x221e87e: movzx  esi,al
    0x221e881: mov    rdi,r14
    0x221e884: call   1ea5cf0 <GameCore::Definition::Unit_RockbandResult_XP2::SetIsExtraPromotion(bool)@plt>
    0x221e889: mov    rax,QWORD PTR [rbx]
    0x221e88c: mov    esi,0x6
    0x221e891: mov    rdi,rbx
    0x221e894: call   QWORD PTR [rax+0xf0]
    0x221e89a: movzx  esi,al
    0x221e89d: mov    rdi,r14
    0x221e8a0: call   1ea68b0 <GameCore::Definition::Unit_RockbandResult_XP2::SetIsGainsLevel(bool)@plt>
    0x221e8a5: mov    rax,QWORD PTR [rbx]
    0x221e8a8: mov    esi,0x7
    0x221e8ad: mov    rdi,rbx
    0x221e8b0: call   QWORD PTR [rax+0xe8]
    0x221e8b6: mov    rdi,r14
    0x221e8b9: mov    rsi,rax
    0x221e8bc: call   1f1f0f0 <GameCore::Definition::Unit_RockbandResult_XP2::SetName(char const*)@plt>
    0x221e8c1: mov    rax,QWORD PTR [rbx]
    0x221e8c4: mov    esi,0x8
    0x221e8c9: mov    rdi,rbx
    0x221e8cc: call   QWORD PTR [rax+0xf8]
    0x221e8d2: mov    rdi,r14
    0x221e8d5: mov    esi,eax
    0x221e8d7: call   1e47c50 <GameCore::Definition::Unit_RockbandResult_XP2::SetPerformanceStars(int)@plt>
    0x221e8dc: mov    rax,QWORD PTR [rbx]
    0x221e8df: mov    esi,0x9
    0x221e8e4: mov    rdi,rbx
    0x221e8e7: call   QWORD PTR [rax+0xe8]
    0x221e8ed: mov    rdi,r14
    0x221e8f0: mov    rsi,rax
    0x221e8f3: call   1e35f80 <GameCore::Definition::Unit_RockbandResult_XP2::SetResultType(char const*)@plt>
    0x221e8f8: mov    rax,QWORD PTR [rbx]
    0x221e8fb: mov    esi,0xa
    0x221e900: mov    rdi,rbx
    0x221e903: call   QWORD PTR [rax+0xf8]
    0x221e909: mov    rdi,r14
    0x221e90c: mov    esi,eax
    0x221e90e: call   1ecb090 <GameCore::Definition::Unit_RockbandResult_XP2::SetTourismBomb(int)@plt>
    0x221e913: mov    rax,r14
    0x221e916: add    rsp,0x8
    0x221e91a: pop    rbx
    0x221e91b: pop    r14
    0x221e91d: ret
    0x221e91e: mov    rbx,rax
    0x221e921: mov    rdi,r14
    0x221e924: call   1e79f60 <operator delete(void*)@plt>
    0x221e929: mov    rdi,rbx
    0x221e92c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221e7b0);
}

// XP2 pending 0x221e940
const char * Unit_RockbandResult_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221e940: lea    rax,[rip+0xc24c70]        # 2e435b7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd997>
    0x221e947: ret
    */
    xp2::unimplemented(0x221e940);
}

// XP2 pending 0x221e950
const char * Unit_RockbandResult_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221e950: lea    rax,[rip+0xc24c8e]        # 2e435e5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd9c5>
    0x221e957: ret
    */
    xp2::unimplemented(0x221e950);
}

} // namespace xp2::GameCore::Definition
