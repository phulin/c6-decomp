#include "xp2/GameCore/Definition/Project_YieldConversionCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2207440
GameCore::Definition::Project_YieldConversion * Project_YieldConversionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2207440: push   r14
    0x2207442: push   rbx
    0x2207443: push   rax
    0x2207444: mov    r14,rdi
    0x2207447: mov    edi,0x40
    0x220744c: call   1e72570 <operator new(unsigned long)@plt>
    0x2207451: mov    rbx,rax
    0x2207454: xorps  xmm0,xmm0
    0x2207457: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x220745b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x220745f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2207463: movaps XMMWORD PTR [rbx],xmm0
    0x2207466: mov    rdi,rbx
    0x2207469: call   1e5bbf0 <GameCore::Definition::Project_YieldConversion::Project_YieldConversion()@plt>
    0x220746e: mov    rax,QWORD PTR [r14]
    0x2207471: xor    esi,esi
    0x2207473: mov    rdi,r14
    0x2207476: call   QWORD PTR [rax+0xf8]
    0x220747c: mov    rdi,rbx
    0x220747f: mov    esi,eax
    0x2207481: call   1ea4270 <GameCore::Definition::Project_YieldConversion::SetDatabaseRowId(int)@plt>
    0x2207486: mov    rax,QWORD PTR [r14]
    0x2207489: mov    esi,0x1
    0x220748e: mov    rdi,r14
    0x2207491: call   QWORD PTR [rax+0xf8]
    0x2207497: mov    rdi,rbx
    0x220749a: mov    esi,eax
    0x220749c: call   1e187b0 <GameCore::Definition::Project_YieldConversion::SetPercentOfProductionRate(int)@plt>
    0x22074a1: mov    rax,QWORD PTR [r14]
    0x22074a4: mov    esi,0x2
    0x22074a9: mov    rdi,r14
    0x22074ac: call   QWORD PTR [rax+0xe8]
    0x22074b2: mov    rdi,rbx
    0x22074b5: mov    rsi,rax
    0x22074b8: call   1e28c60 <GameCore::Definition::Project_YieldConversion::SetProjectType(char const*)@plt>
    0x22074bd: mov    rax,QWORD PTR [r14]
    0x22074c0: mov    esi,0x3
    0x22074c5: mov    rdi,r14
    0x22074c8: call   QWORD PTR [rax+0xe8]
    0x22074ce: mov    rdi,rbx
    0x22074d1: mov    rsi,rax
    0x22074d4: call   1e52a90 <GameCore::Definition::Project_YieldConversion::SetYieldType(char const*)@plt>
    0x22074d9: mov    rax,rbx
    0x22074dc: add    rsp,0x8
    0x22074e0: pop    rbx
    0x22074e1: pop    r14
    0x22074e3: ret
    0x22074e4: mov    r14,rax
    0x22074e7: mov    rdi,rbx
    0x22074ea: call   1e79f60 <operator delete(void*)@plt>
    0x22074ef: mov    rdi,r14
    0x22074f2: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2207440);
}

// XP2 pending 0x2207500
const char * Project_YieldConversionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2207500: lea    rax,[rip+0xc381ef]        # 2e3f6f6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9ad6>
    0x2207507: ret
    */
    xp2::unimplemented(0x2207500);
}

// XP2 pending 0x2207510
const char * Project_YieldConversionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2207510: lea    rax,[rip+0xc3820d]        # 2e3f724 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9b04>
    0x2207517: ret
    */
    xp2::unimplemented(0x2207510);
}

} // namespace xp2::GameCore::Definition
