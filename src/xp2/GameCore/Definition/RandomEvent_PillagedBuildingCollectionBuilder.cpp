#include "xp2/GameCore/Definition/RandomEvent_PillagedBuildingCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2209840
GameCore::Definition::RandomEvent_PillagedBuilding * RandomEvent_PillagedBuildingCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2209840: push   r14
    0x2209842: push   rbx
    0x2209843: push   rax
    0x2209844: mov    r14,rdi
    0x2209847: mov    edi,0x30
    0x220984c: call   1e72570 <operator new(unsigned long)@plt>
    0x2209851: mov    rbx,rax
    0x2209854: xorps  xmm0,xmm0
    0x2209857: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x220985b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x220985f: movaps XMMWORD PTR [rbx],xmm0
    0x2209862: mov    rdi,rbx
    0x2209865: call   1ee0a50 <GameCore::Definition::RandomEvent_PillagedBuilding::RandomEvent_PillagedBuilding()@plt>
    0x220986a: mov    rax,QWORD PTR [r14]
    0x220986d: xor    esi,esi
    0x220986f: mov    rdi,r14
    0x2209872: call   QWORD PTR [rax+0xf8]
    0x2209878: mov    rdi,rbx
    0x220987b: mov    esi,eax
    0x220987d: call   1e29b10 <GameCore::Definition::RandomEvent_PillagedBuilding::SetDatabaseRowId(int)@plt>
    0x2209882: mov    rax,QWORD PTR [r14]
    0x2209885: mov    esi,0x1
    0x220988a: mov    rdi,r14
    0x220988d: call   QWORD PTR [rax+0xe8]
    0x2209893: mov    rdi,rbx
    0x2209896: mov    rsi,rax
    0x2209899: call   1ecc980 <GameCore::Definition::RandomEvent_PillagedBuilding::SetBuildingType(char const*)@plt>
    0x220989e: mov    rax,QWORD PTR [r14]
    0x22098a1: mov    esi,0x2
    0x22098a6: mov    rdi,r14
    0x22098a9: call   QWORD PTR [rax+0xe8]
    0x22098af: mov    rdi,rbx
    0x22098b2: mov    rsi,rax
    0x22098b5: call   1f562b0 <GameCore::Definition::RandomEvent_PillagedBuilding::SetRandomEventType(char const*)@plt>
    0x22098ba: mov    rax,rbx
    0x22098bd: add    rsp,0x8
    0x22098c1: pop    rbx
    0x22098c2: pop    r14
    0x22098c4: ret
    0x22098c5: mov    r14,rax
    0x22098c8: mov    rdi,rbx
    0x22098cb: call   1e79f60 <operator delete(void*)@plt>
    0x22098d0: mov    rdi,r14
    0x22098d3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2209840);
}

// XP2 pending 0x22098e0
const char * RandomEvent_PillagedBuildingCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22098e0: lea    rax,[rip+0xc3695d]        # 2e40244 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa624>
    0x22098e7: ret
    */
    xp2::unimplemented(0x22098e0);
}

// XP2 pending 0x22098f0
const char * RandomEvent_PillagedBuildingCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22098f0: lea    rax,[rip+0xc36980]        # 2e40277 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa657>
    0x22098f7: ret
    */
    xp2::unimplemented(0x22098f0);
}

} // namespace xp2::GameCore::Definition
