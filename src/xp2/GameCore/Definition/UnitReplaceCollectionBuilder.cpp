#include "xp2/GameCore/Definition/UnitReplaceCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221ded0
GameCore::Definition::UnitReplace * UnitReplaceCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221ded0: push   r14
    0x221ded2: push   rbx
    0x221ded3: push   rax
    0x221ded4: mov    r14,rdi
    0x221ded7: mov    edi,0x40
    0x221dedc: call   1e72570 <operator new(unsigned long)@plt>
    0x221dee1: mov    rbx,rax
    0x221dee4: xorps  xmm0,xmm0
    0x221dee7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x221deeb: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221deef: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221def3: movaps XMMWORD PTR [rbx],xmm0
    0x221def6: mov    rdi,rbx
    0x221def9: call   1ec6fe0 <GameCore::Definition::UnitReplace::UnitReplace()@plt>
    0x221defe: mov    rax,QWORD PTR [r14]
    0x221df01: xor    esi,esi
    0x221df03: mov    rdi,r14
    0x221df06: call   QWORD PTR [rax+0xf8]
    0x221df0c: mov    rdi,rbx
    0x221df0f: mov    esi,eax
    0x221df11: call   1f44f60 <GameCore::Definition::UnitReplace::SetDatabaseRowId(int)@plt>
    0x221df16: mov    rax,QWORD PTR [r14]
    0x221df19: mov    esi,0x1
    0x221df1e: mov    rdi,r14
    0x221df21: call   QWORD PTR [rax+0xe8]
    0x221df27: mov    rdi,rbx
    0x221df2a: mov    rsi,rax
    0x221df2d: call   1e85490 <GameCore::Definition::UnitReplace::SetCivUniqueUnitType(char const*)@plt>
    0x221df32: mov    rax,QWORD PTR [r14]
    0x221df35: mov    esi,0x2
    0x221df3a: mov    rdi,r14
    0x221df3d: call   QWORD PTR [rax+0xe8]
    0x221df43: mov    rdi,rbx
    0x221df46: mov    rsi,rax
    0x221df49: call   1ef5300 <GameCore::Definition::UnitReplace::SetReplacesUnitType(char const*)@plt>
    0x221df4e: mov    rax,rbx
    0x221df51: add    rsp,0x8
    0x221df55: pop    rbx
    0x221df56: pop    r14
    0x221df58: ret
    0x221df59: mov    r14,rax
    0x221df5c: mov    rdi,rbx
    0x221df5f: call   1e79f60 <operator delete(void*)@plt>
    0x221df64: mov    rdi,r14
    0x221df67: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221ded0);
}

// XP2 pending 0x221df70
const char * UnitReplaceCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221df70: lea    rax,[rip+0xc25362]        # 2e432d9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd6b9>
    0x221df77: ret
    */
    xp2::unimplemented(0x221df70);
}

// XP2 pending 0x221df80
const char * UnitReplaceCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221df80: lea    rax,[rip+0xc25374]        # 2e432fb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd6db>
    0x221df87: ret
    */
    xp2::unimplemented(0x221df80);
}

} // namespace xp2::GameCore::Definition
