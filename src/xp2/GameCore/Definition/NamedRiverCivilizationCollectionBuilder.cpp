#include "xp2/GameCore/Definition/NamedRiverCivilizationCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2204200
GameCore::Definition::NamedRiverCivilization * NamedRiverCivilizationCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2204200: push   r14
    0x2204202: push   rbx
    0x2204203: push   rax
    0x2204204: mov    r14,rdi
    0x2204207: mov    edi,0x30
    0x220420c: call   1e72570 <operator new(unsigned long)@plt>
    0x2204211: mov    rbx,rax
    0x2204214: xorps  xmm0,xmm0
    0x2204217: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x220421b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x220421f: movaps XMMWORD PTR [rbx],xmm0
    0x2204222: mov    rdi,rbx
    0x2204225: call   1ed1d00 <GameCore::Definition::NamedRiverCivilization::NamedRiverCivilization()@plt>
    0x220422a: mov    rax,QWORD PTR [r14]
    0x220422d: xor    esi,esi
    0x220422f: mov    rdi,r14
    0x2204232: call   QWORD PTR [rax+0xf8]
    0x2204238: mov    rdi,rbx
    0x220423b: mov    esi,eax
    0x220423d: call   1e4d2f0 <GameCore::Definition::NamedRiverCivilization::SetDatabaseRowId(int)@plt>
    0x2204242: mov    rax,QWORD PTR [r14]
    0x2204245: mov    esi,0x1
    0x220424a: mov    rdi,r14
    0x220424d: call   QWORD PTR [rax+0xe8]
    0x2204253: mov    rdi,rbx
    0x2204256: mov    rsi,rax
    0x2204259: call   1e00e20 <GameCore::Definition::NamedRiverCivilization::SetCivilizationType(char const*)@plt>
    0x220425e: mov    rax,QWORD PTR [r14]
    0x2204261: mov    esi,0x2
    0x2204266: mov    rdi,r14
    0x2204269: call   QWORD PTR [rax+0xe8]
    0x220426f: mov    rdi,rbx
    0x2204272: mov    rsi,rax
    0x2204275: call   1e38b10 <GameCore::Definition::NamedRiverCivilization::SetNamedRiverType(char const*)@plt>
    0x220427a: mov    rax,rbx
    0x220427d: add    rsp,0x8
    0x2204281: pop    rbx
    0x2204282: pop    r14
    0x2204284: ret
    0x2204285: mov    r14,rax
    0x2204288: mov    rdi,rbx
    0x220428b: call   1e79f60 <operator delete(void*)@plt>
    0x2204290: mov    rdi,r14
    0x2204293: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2204200);
}

// XP2 pending 0x22042a0
const char * NamedRiverCivilizationCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22042a0: lea    rax,[rip+0xc3a651]        # 2e3e8f8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8cd8>
    0x22042a7: ret
    */
    xp2::unimplemented(0x22042a0);
}

// XP2 pending 0x22042b0
const char * NamedRiverCivilizationCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22042b0: lea    rax,[rip+0xc3a66e]        # 2e3e925 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8d05>
    0x22042b7: ret
    */
    xp2::unimplemented(0x22042b0);
}

} // namespace xp2::GameCore::Definition
