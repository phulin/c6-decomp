#include "xp2/GameCore/Definition/PseudoYieldCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2207900
GameCore::Definition::PseudoYield * PseudoYieldCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2207900: push   r14
    0x2207902: push   rbx
    0x2207903: push   rax
    0x2207904: mov    r14,rdi
    0x2207907: mov    edi,0x28
    0x220790c: call   1e72570 <operator new(unsigned long)@plt>
    0x2207911: mov    rbx,rax
    0x2207914: xorps  xmm0,xmm0
    0x2207917: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x220791b: movaps XMMWORD PTR [rbx],xmm0
    0x220791e: mov    QWORD PTR [rbx+0x20],0x0
    0x2207926: mov    rdi,rbx
    0x2207929: call   1fb0f10 <GameCore::Definition::PseudoYield::PseudoYield()@plt>
    0x220792e: mov    rax,QWORD PTR [r14]
    0x2207931: xor    esi,esi
    0x2207933: mov    rdi,r14
    0x2207936: call   QWORD PTR [rax+0xf8]
    0x220793c: mov    rdi,rbx
    0x220793f: mov    esi,eax
    0x2207941: call   1edb710 <GameCore::Definition::PseudoYield::SetDatabaseRowId(int)@plt>
    0x2207946: mov    rax,QWORD PTR [r14]
    0x2207949: mov    esi,0x1
    0x220794e: mov    rdi,r14
    0x2207951: call   QWORD PTR [rax+0x118]
    0x2207957: mov    rdi,rbx
    0x220795a: call   1f309b0 <GameCore::Definition::PseudoYield::SetDefaultValue(float)@plt>
    0x220795f: mov    rax,QWORD PTR [r14]
    0x2207962: mov    esi,0x2
    0x2207967: mov    rdi,r14
    0x220796a: call   QWORD PTR [rax+0xe8]
    0x2207970: mov    rdi,rbx
    0x2207973: mov    rsi,rax
    0x2207976: call   1f472d0 <GameCore::Definition::PseudoYield::SetPseudoYieldType(char const*)@plt>
    0x220797b: mov    rax,rbx
    0x220797e: add    rsp,0x8
    0x2207982: pop    rbx
    0x2207983: pop    r14
    0x2207985: ret
    0x2207986: mov    r14,rax
    0x2207989: mov    rdi,rbx
    0x220798c: call   1e79f60 <operator delete(void*)@plt>
    0x2207991: mov    rdi,r14
    0x2207994: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2207900);
}

// XP2 pending 0x22079a0
const char * PseudoYieldCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22079a0: lea    rax,[rip+0xc37eed]        # 2e3f894 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9c74>
    0x22079a7: ret
    */
    xp2::unimplemented(0x22079a0);
}

// XP2 pending 0x22079b0
const char * PseudoYieldCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22079b0: lea    rax,[rip+0xc37eff]        # 2e3f8b6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9c96>
    0x22079b7: ret
    */
    xp2::unimplemented(0x22079b0);
}

} // namespace xp2::GameCore::Definition
