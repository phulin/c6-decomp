#include "xp2/GameCore/Definition/LeaderCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2201490
GameCore::Definition::Leader * LeaderCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2201490: push   r14
    0x2201492: push   rbx
    0x2201493: push   rax
    0x2201494: mov    r14,rdi
    0x2201497: mov    edi,0xd0
    0x220149c: call   1e72570 <operator new(unsigned long)@plt>
    0x22014a1: mov    rbx,rax
    0x22014a4: xorps  xmm0,xmm0
    0x22014a7: movaps XMMWORD PTR [rbx+0xc0],xmm0
    0x22014ae: movaps XMMWORD PTR [rbx+0xb0],xmm0
    0x22014b5: movaps XMMWORD PTR [rbx+0xa0],xmm0
    0x22014bc: movaps XMMWORD PTR [rbx+0x90],xmm0
    0x22014c3: movaps XMMWORD PTR [rbx+0x80],xmm0
    0x22014ca: movaps XMMWORD PTR [rbx+0x70],xmm0
    0x22014ce: movaps XMMWORD PTR [rbx+0x60],xmm0
    0x22014d2: movaps XMMWORD PTR [rbx+0x50],xmm0
    0x22014d6: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x22014da: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x22014de: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22014e2: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22014e6: movaps XMMWORD PTR [rbx],xmm0
    0x22014e9: mov    rdi,rbx
    0x22014ec: call   1e6ef80 <GameCore::Definition::Leader::Leader()@plt>
    0x22014f1: mov    rax,QWORD PTR [r14]
    0x22014f4: xor    esi,esi
    0x22014f6: mov    rdi,r14
    0x22014f9: call   QWORD PTR [rax+0xf8]
    0x22014ff: mov    rdi,rbx
    0x2201502: mov    esi,eax
    0x2201504: call   1e9d310 <GameCore::Definition::Leader::SetDatabaseRowId(int)@plt>
    0x2201509: mov    rax,QWORD PTR [r14]
    0x220150c: mov    esi,0x1
    0x2201511: mov    rdi,r14
    0x2201514: call   QWORD PTR [rax+0xd0]
    0x220151a: cmp    eax,0x5
    0x220151d: jne    2201526
    0x220151f: xor    esi,esi
    0x2201521: mov    rdi,rbx
    0x2201524: jmp    220153d
    0x2201526: mov    rax,QWORD PTR [r14]
    0x2201529: mov    esi,0x1
    0x220152e: mov    rdi,r14
    0x2201531: call   QWORD PTR [rax+0xe8]
    0x2201537: mov    rdi,rbx
    0x220153a: mov    rsi,rax
    0x220153d: call   1f12790 <GameCore::Definition::Leader::SetInheritFrom(char const*)@plt>
    0x2201542: mov    rax,QWORD PTR [r14]
    0x2201545: mov    esi,0x2
    0x220154a: mov    rdi,r14
    0x220154d: call   QWORD PTR [rax+0xf0]
    0x2201553: movzx  esi,al
    0x2201556: mov    rdi,rbx
    0x2201559: call   1f9f510 <GameCore::Definition::Leader::SetIsIsBarbarianLeader(bool)@plt>
    0x220155e: mov    rax,QWORD PTR [r14]
    0x2201561: mov    esi,0x3
    0x2201566: mov    rdi,r14
    0x2201569: call   QWORD PTR [rax+0xe8]
    0x220156f: mov    rdi,rbx
    0x2201572: mov    rsi,rax
    0x2201575: call   1fa8010 <GameCore::Definition::Leader::SetLeaderType(char const*)@plt>
    0x220157a: mov    rax,QWORD PTR [r14]
    0x220157d: mov    esi,0x4
    0x2201582: mov    rdi,r14
    0x2201585: call   QWORD PTR [rax+0xe8]
    0x220158b: mov    rdi,rbx
    0x220158e: mov    rsi,rax
    0x2201591: call   1e95650 <GameCore::Definition::Leader::SetName(char const*)@plt>
    0x2201596: mov    rax,QWORD PTR [r14]
    0x2201599: mov    esi,0x5
    0x220159e: mov    rdi,r14
    0x22015a1: call   QWORD PTR [rax+0xd0]
    0x22015a7: cmp    eax,0x5
    0x22015aa: jne    22015b3
    0x22015ac: xor    esi,esi
    0x22015ae: mov    rdi,rbx
    0x22015b1: jmp    22015ca
    0x22015b3: mov    rax,QWORD PTR [r14]
    0x22015b6: mov    esi,0x5
    0x22015bb: mov    rdi,r14
    0x22015be: call   QWORD PTR [rax+0xe8]
    0x22015c4: mov    rdi,rbx
    0x22015c7: mov    rsi,rax
    0x22015ca: call   1f9f240 <GameCore::Definition::Leader::SetOperationList(char const*)@plt>
    0x22015cf: mov    rax,QWORD PTR [r14]
    0x22015d2: mov    esi,0x6
    0x22015d7: mov    rdi,r14
    0x22015da: call   QWORD PTR [rax+0xf8]
    0x22015e0: mov    rdi,rbx
    0x22015e3: mov    esi,eax
    0x22015e5: call   1eec840 <GameCore::Definition::Leader::SetSameSexPercentage(int)@plt>
    0x22015ea: mov    rax,QWORD PTR [r14]
    0x22015ed: mov    esi,0x7
    0x22015f2: mov    rdi,r14
    0x22015f5: call   QWORD PTR [rax+0xf8]
    0x22015fb: mov    rdi,rbx
    0x22015fe: mov    esi,eax
    0x2201600: call   1e772e0 <GameCore::Definition::Leader::SetSceneLayers(int)@plt>
    0x2201605: mov    rax,QWORD PTR [r14]
    0x2201608: mov    esi,0x8
    0x220160d: mov    rdi,r14
    0x2201610: call   QWORD PTR [rax+0xe8]
    0x2201616: mov    rdi,rbx
    0x2201619: mov    rsi,rax
    0x220161c: call   1fb2810 <GameCore::Definition::Leader::SetSex(char const*)@plt>
    0x2201621: mov    rax,rbx
    0x2201624: add    rsp,0x8
    0x2201628: pop    rbx
    0x2201629: pop    r14
    0x220162b: ret
    0x220162c: mov    r14,rax
    0x220162f: mov    rdi,rbx
    0x2201632: call   1e79f60 <operator delete(void*)@plt>
    0x2201637: mov    rdi,r14
    0x220163a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2201490);
}

// XP2 pending 0x2201640
const char * LeaderCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2201640: lea    rax,[rip+0xc3c350]        # 2e3d997 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7d77>
    0x2201647: ret
    */
    xp2::unimplemented(0x2201640);
}

// XP2 pending 0x2201650
const char * LeaderCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2201650: lea    rax,[rip+0xc3c35d]        # 2e3d9b4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7d94>
    0x2201657: ret
    */
    xp2::unimplemented(0x2201650);
}

} // namespace xp2::GameCore::Definition
