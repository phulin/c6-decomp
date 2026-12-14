#include "xp2/GameCore/Definition/RandomEvent_PillagedDistrictCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2209980
GameCore::Definition::RandomEvent_PillagedDistrict * RandomEvent_PillagedDistrictCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2209980: push   r14
    0x2209982: push   rbx
    0x2209983: push   rax
    0x2209984: mov    r14,rdi
    0x2209987: mov    edi,0x30
    0x220998c: call   1e72570 <operator new(unsigned long)@plt>
    0x2209991: mov    rbx,rax
    0x2209994: xorps  xmm0,xmm0
    0x2209997: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x220999b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x220999f: movaps XMMWORD PTR [rbx],xmm0
    0x22099a2: mov    rdi,rbx
    0x22099a5: call   1ed4f70 <GameCore::Definition::RandomEvent_PillagedDistrict::RandomEvent_PillagedDistrict()@plt>
    0x22099aa: mov    rax,QWORD PTR [r14]
    0x22099ad: xor    esi,esi
    0x22099af: mov    rdi,r14
    0x22099b2: call   QWORD PTR [rax+0xf8]
    0x22099b8: mov    rdi,rbx
    0x22099bb: mov    esi,eax
    0x22099bd: call   1f43520 <GameCore::Definition::RandomEvent_PillagedDistrict::SetDatabaseRowId(int)@plt>
    0x22099c2: mov    rax,QWORD PTR [r14]
    0x22099c5: mov    esi,0x1
    0x22099ca: mov    rdi,r14
    0x22099cd: call   QWORD PTR [rax+0xe8]
    0x22099d3: mov    rdi,rbx
    0x22099d6: mov    rsi,rax
    0x22099d9: call   1f0a6f0 <GameCore::Definition::RandomEvent_PillagedDistrict::SetDistrictType(char const*)@plt>
    0x22099de: mov    rax,QWORD PTR [r14]
    0x22099e1: mov    esi,0x2
    0x22099e6: mov    rdi,r14
    0x22099e9: call   QWORD PTR [rax+0xe8]
    0x22099ef: mov    rdi,rbx
    0x22099f2: mov    rsi,rax
    0x22099f5: call   1f17ff0 <GameCore::Definition::RandomEvent_PillagedDistrict::SetRandomEventType(char const*)@plt>
    0x22099fa: mov    rax,rbx
    0x22099fd: add    rsp,0x8
    0x2209a01: pop    rbx
    0x2209a02: pop    r14
    0x2209a04: ret
    0x2209a05: mov    r14,rax
    0x2209a08: mov    rdi,rbx
    0x2209a0b: call   1e79f60 <operator delete(void*)@plt>
    0x2209a10: mov    rdi,r14
    0x2209a13: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2209980);
}

// XP2 pending 0x2209a20
const char * RandomEvent_PillagedDistrictCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2209a20: lea    rax,[rip+0xc368ae]        # 2e402d5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa6b5>
    0x2209a27: ret
    */
    xp2::unimplemented(0x2209a20);
}

// XP2 pending 0x2209a30
const char * RandomEvent_PillagedDistrictCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2209a30: lea    rax,[rip+0xc368d1]        # 2e40308 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa6e8>
    0x2209a37: ret
    */
    xp2::unimplemented(0x2209a30);
}

} // namespace xp2::GameCore::Definition
