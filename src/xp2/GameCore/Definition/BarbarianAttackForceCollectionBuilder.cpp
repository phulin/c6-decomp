#include "xp2/GameCore/Definition/BarbarianAttackForceCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21e96a0
GameCore::Definition::BarbarianAttackForce * BarbarianAttackForceCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21e96a0: push   r14
    0x21e96a2: push   rbx
    0x21e96a3: push   rax
    0x21e96a4: mov    rbx,rdi
    0x21e96a7: mov    edi,0xb0
    0x21e96ac: call   1e72570 <operator new(unsigned long)@plt>
    0x21e96b1: mov    r14,rax
    0x21e96b4: xorps  xmm0,xmm0
    0x21e96b7: movaps XMMWORD PTR [r14+0xa0],xmm0
    0x21e96bf: movaps XMMWORD PTR [r14+0x90],xmm0
    0x21e96c7: movaps XMMWORD PTR [r14+0x80],xmm0
    0x21e96cf: movaps XMMWORD PTR [r14+0x70],xmm0
    0x21e96d4: movaps XMMWORD PTR [r14+0x60],xmm0
    0x21e96d9: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21e96de: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21e96e3: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21e96e8: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21e96ed: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21e96f2: movaps XMMWORD PTR [r14],xmm0
    0x21e96f6: mov    rdi,r14
    0x21e96f9: call   1e8f550 <GameCore::Definition::BarbarianAttackForce::BarbarianAttackForce()@plt>
    0x21e96fe: mov    rax,QWORD PTR [rbx]
    0x21e9701: xor    esi,esi
    0x21e9703: mov    rdi,rbx
    0x21e9706: call   QWORD PTR [rax+0xf8]
    0x21e970c: mov    rdi,r14
    0x21e970f: mov    esi,eax
    0x21e9711: call   1f4d5c0 <GameCore::Definition::BarbarianAttackForce::SetDatabaseRowId(int)@plt>
    0x21e9716: mov    rax,QWORD PTR [rbx]
    0x21e9719: mov    esi,0x1
    0x21e971e: mov    rdi,rbx
    0x21e9721: call   QWORD PTR [rax+0xe8]
    0x21e9727: mov    rdi,r14
    0x21e972a: mov    rsi,rax
    0x21e972d: call   1f774a0 <GameCore::Definition::BarbarianAttackForce::SetAttackForceType(char const*)@plt>
    0x21e9732: mov    rax,QWORD PTR [rbx]
    0x21e9735: mov    esi,0x2
    0x21e973a: mov    rdi,rbx
    0x21e973d: call   QWORD PTR [rax+0xd0]
    0x21e9743: cmp    eax,0x5
    0x21e9746: jne    21e974f
    0x21e9748: xor    esi,esi
    0x21e974a: mov    rdi,r14
    0x21e974d: jmp    21e9766
    0x21e974f: mov    rax,QWORD PTR [rbx]
    0x21e9752: mov    esi,0x2
    0x21e9757: mov    rdi,rbx
    0x21e975a: call   QWORD PTR [rax+0xe8]
    0x21e9760: mov    rdi,r14
    0x21e9763: mov    rsi,rax
    0x21e9766: call   1f7ec00 <GameCore::Definition::BarbarianAttackForce::SetMaxTargetDifficulty(char const*)@plt>
    0x21e976b: mov    rax,QWORD PTR [rbx]
    0x21e976e: mov    esi,0x3
    0x21e9773: mov    rdi,rbx
    0x21e9776: call   QWORD PTR [rax+0xd0]
    0x21e977c: cmp    eax,0x5
    0x21e977f: jne    21e9788
    0x21e9781: xor    esi,esi
    0x21e9783: mov    rdi,r14
    0x21e9786: jmp    21e979f
    0x21e9788: mov    rax,QWORD PTR [rbx]
    0x21e978b: mov    esi,0x3
    0x21e9790: mov    rdi,rbx
    0x21e9793: call   QWORD PTR [rax+0xe8]
    0x21e9799: mov    rdi,r14
    0x21e979c: mov    rsi,rax
    0x21e979f: call   1e033a0 <GameCore::Definition::BarbarianAttackForce::SetMeleeTag(char const*)@plt>
    0x21e97a4: mov    rax,QWORD PTR [rbx]
    0x21e97a7: mov    esi,0x4
    0x21e97ac: mov    rdi,rbx
    0x21e97af: call   QWORD PTR [rax+0xd0]
    0x21e97b5: cmp    eax,0x5
    0x21e97b8: jne    21e97c1
    0x21e97ba: xor    esi,esi
    0x21e97bc: mov    rdi,r14
    0x21e97bf: jmp    21e97d8
    0x21e97c1: mov    rax,QWORD PTR [rbx]
    0x21e97c4: mov    esi,0x4
    0x21e97c9: mov    rdi,rbx
    0x21e97cc: call   QWORD PTR [rax+0xe8]
    0x21e97d2: mov    rdi,r14
    0x21e97d5: mov    rsi,rax
    0x21e97d8: call   1e93090 <GameCore::Definition::BarbarianAttackForce::SetMinTargetDifficulty(char const*)@plt>
    0x21e97dd: mov    rax,QWORD PTR [rbx]
    0x21e97e0: mov    esi,0x5
    0x21e97e5: mov    rdi,rbx
    0x21e97e8: call   QWORD PTR [rax+0xf8]
    0x21e97ee: mov    rdi,r14
    0x21e97f1: mov    esi,eax
    0x21e97f3: call   1fb2a90 <GameCore::Definition::BarbarianAttackForce::SetNumMeleeUnits(int)@plt>
    0x21e97f8: mov    rax,QWORD PTR [rbx]
    0x21e97fb: mov    esi,0x6
    0x21e9800: mov    rdi,rbx
    0x21e9803: call   QWORD PTR [rax+0xf8]
    0x21e9809: mov    rdi,r14
    0x21e980c: mov    esi,eax
    0x21e980e: call   1e7af40 <GameCore::Definition::BarbarianAttackForce::SetNumRangeUnits(int)@plt>
    0x21e9813: mov    rax,QWORD PTR [rbx]
    0x21e9816: mov    esi,0x7
    0x21e981b: mov    rdi,rbx
    0x21e981e: call   QWORD PTR [rax+0xf8]
    0x21e9824: mov    rdi,r14
    0x21e9827: mov    esi,eax
    0x21e9829: call   1f675a0 <GameCore::Definition::BarbarianAttackForce::SetNumSiegeUnits(int)@plt>
    0x21e982e: mov    rax,QWORD PTR [rbx]
    0x21e9831: mov    esi,0x8
    0x21e9836: mov    rdi,rbx
    0x21e9839: call   QWORD PTR [rax+0xf8]
    0x21e983f: mov    rdi,r14
    0x21e9842: mov    esi,eax
    0x21e9844: call   1f582d0 <GameCore::Definition::BarbarianAttackForce::SetNumSupportUnits(int)@plt>
    0x21e9849: mov    rax,QWORD PTR [rbx]
    0x21e984c: mov    esi,0x9
    0x21e9851: mov    rdi,rbx
    0x21e9854: call   QWORD PTR [rax+0xf0]
    0x21e985a: movzx  esi,al
    0x21e985d: mov    rdi,r14
    0x21e9860: call   1f96150 <GameCore::Definition::BarbarianAttackForce::SetIsRaidingForce(bool)@plt>
    0x21e9865: mov    rax,QWORD PTR [rbx]
    0x21e9868: mov    esi,0xa
    0x21e986d: mov    rdi,rbx
    0x21e9870: call   QWORD PTR [rax+0xd0]
    0x21e9876: cmp    eax,0x5
    0x21e9879: jne    21e9882
    0x21e987b: xor    esi,esi
    0x21e987d: mov    rdi,r14
    0x21e9880: jmp    21e9899
    0x21e9882: mov    rax,QWORD PTR [rbx]
    0x21e9885: mov    esi,0xa
    0x21e988a: mov    rdi,rbx
    0x21e988d: call   QWORD PTR [rax+0xe8]
    0x21e9893: mov    rdi,r14
    0x21e9896: mov    rsi,rax
    0x21e9899: call   1f91740 <GameCore::Definition::BarbarianAttackForce::SetRangeTag(char const*)@plt>
    0x21e989e: mov    rax,QWORD PTR [rbx]
    0x21e98a1: mov    esi,0xb
    0x21e98a6: mov    rdi,rbx
    0x21e98a9: call   QWORD PTR [rax+0xd0]
    0x21e98af: cmp    eax,0x5
    0x21e98b2: jne    21e98bb
    0x21e98b4: xor    esi,esi
    0x21e98b6: mov    rdi,r14
    0x21e98b9: jmp    21e98d2
    0x21e98bb: mov    rax,QWORD PTR [rbx]
    0x21e98be: mov    esi,0xb
    0x21e98c3: mov    rdi,rbx
    0x21e98c6: call   QWORD PTR [rax+0xe8]
    0x21e98cc: mov    rdi,r14
    0x21e98cf: mov    rsi,rax
    0x21e98d2: call   1e43e90 <GameCore::Definition::BarbarianAttackForce::SetSiegeTag(char const*)@plt>
    0x21e98d7: mov    rax,QWORD PTR [rbx]
    0x21e98da: mov    esi,0xc
    0x21e98df: mov    rdi,rbx
    0x21e98e2: call   QWORD PTR [rax+0xf8]
    0x21e98e8: mov    rdi,r14
    0x21e98eb: mov    esi,eax
    0x21e98ed: call   1efeb40 <GameCore::Definition::BarbarianAttackForce::SetSpawnRate(int)@plt>
    0x21e98f2: mov    rax,QWORD PTR [rbx]
    0x21e98f5: mov    esi,0xd
    0x21e98fa: mov    rdi,rbx
    0x21e98fd: call   QWORD PTR [rax+0xd0]
    0x21e9903: cmp    eax,0x5
    0x21e9906: jne    21e990f
    0x21e9908: xor    esi,esi
    0x21e990a: mov    rdi,r14
    0x21e990d: jmp    21e9926
    0x21e990f: mov    rax,QWORD PTR [rbx]
    0x21e9912: mov    esi,0xd
    0x21e9917: mov    rdi,rbx
    0x21e991a: call   QWORD PTR [rax+0xe8]
    0x21e9920: mov    rdi,r14
    0x21e9923: mov    rsi,rax
    0x21e9926: call   1e41fb0 <GameCore::Definition::BarbarianAttackForce::SetSupportTag(char const*)@plt>
    0x21e992b: mov    rax,r14
    0x21e992e: add    rsp,0x8
    0x21e9932: pop    rbx
    0x21e9933: pop    r14
    0x21e9935: ret
    0x21e9936: mov    rbx,rax
    0x21e9939: mov    rdi,r14
    0x21e993c: call   1e79f60 <operator delete(void*)@plt>
    0x21e9941: mov    rdi,rbx
    0x21e9944: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21e96a0);
}

// XP2 pending 0x21e9950
const char * BarbarianAttackForceCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21e9950: lea    rax,[rip+0xc4cc13]        # 2e3656a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x94a>
    0x21e9957: ret
    */
    xp2::unimplemented(0x21e9950);
}

// XP2 pending 0x21e9960
const char * BarbarianAttackForceCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21e9960: lea    rax,[rip+0xc4cc2e]        # 2e36595 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x975>
    0x21e9967: ret
    */
    xp2::unimplemented(0x21e9960);
}

} // namespace xp2::GameCore::Definition
