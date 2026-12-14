#include "xp2/GameCore/Definition/Leader_XP2CollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2201850
GameCore::Definition::Leader_XP2 * Leader_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2201850: push   r14
    0x2201852: push   rbx
    0x2201853: push   rax
    0x2201854: mov    r14,rdi
    0x2201857: mov    edi,0x40
    0x220185c: call   1e72570 <operator new(unsigned long)@plt>
    0x2201861: mov    rbx,rax
    0x2201864: xorps  xmm0,xmm0
    0x2201867: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x220186b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x220186f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2201873: movaps XMMWORD PTR [rbx],xmm0
    0x2201876: mov    rdi,rbx
    0x2201879: call   1f782f0 <GameCore::Definition::Leader_XP2::Leader_XP2()@plt>
    0x220187e: mov    rax,QWORD PTR [r14]
    0x2201881: xor    esi,esi
    0x2201883: mov    rdi,r14
    0x2201886: call   QWORD PTR [rax+0xf8]
    0x220188c: mov    rdi,rbx
    0x220188f: mov    esi,eax
    0x2201891: call   1f412e0 <GameCore::Definition::Leader_XP2::SetDatabaseRowId(int)@plt>
    0x2201896: mov    rax,QWORD PTR [r14]
    0x2201899: mov    esi,0x1
    0x220189e: mov    rdi,r14
    0x22018a1: call   QWORD PTR [rax+0xe8]
    0x22018a7: mov    rdi,rbx
    0x22018aa: mov    rsi,rax
    0x22018ad: call   1f972b0 <GameCore::Definition::Leader_XP2::SetLeaderType(char const*)@plt>
    0x22018b2: mov    rax,QWORD PTR [r14]
    0x22018b5: mov    esi,0x2
    0x22018ba: mov    rdi,r14
    0x22018bd: call   QWORD PTR [rax+0xd0]
    0x22018c3: cmp    eax,0x5
    0x22018c6: jne    22018cf
    0x22018c8: xor    esi,esi
    0x22018ca: mov    rdi,rbx
    0x22018cd: jmp    22018e6
    0x22018cf: mov    rax,QWORD PTR [r14]
    0x22018d2: mov    esi,0x2
    0x22018d7: mov    rdi,r14
    0x22018da: call   QWORD PTR [rax+0xe8]
    0x22018e0: mov    rdi,rbx
    0x22018e3: mov    rsi,rax
    0x22018e6: call   1e69950 <GameCore::Definition::Leader_XP2::SetMinorCivBonusType(char const*)@plt>
    0x22018eb: mov    rax,QWORD PTR [r14]
    0x22018ee: mov    esi,0x3
    0x22018f3: mov    rdi,r14
    0x22018f6: call   QWORD PTR [rax+0xf0]
    0x22018fc: movzx  esi,al
    0x22018ff: mov    rdi,rbx
    0x2201902: call   1e65fb0 <GameCore::Definition::Leader_XP2::SetIsOceanStart(bool)@plt>
    0x2201907: mov    rax,rbx
    0x220190a: add    rsp,0x8
    0x220190e: pop    rbx
    0x220190f: pop    r14
    0x2201911: ret
    0x2201912: mov    r14,rax
    0x2201915: mov    rdi,rbx
    0x2201918: call   1e79f60 <operator delete(void*)@plt>
    0x220191d: mov    rdi,r14
    0x2201920: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2201850);
}

// XP2 pending 0x2201930
const char * Leader_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2201930: lea    rax,[rip+0xc3c173]        # 2e3daaa <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7e8a>
    0x2201937: ret
    */
    xp2::unimplemented(0x2201930);
}

// XP2 pending 0x2201940
const char * Leader_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2201940: lea    rax,[rip+0xc3c184]        # 2e3dacb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7eab>
    0x2201947: ret
    */
    xp2::unimplemented(0x2201940);
}

} // namespace xp2::GameCore::Definition
