#include "xp2/GameCore/Definition/NamedSeaCivilizationCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2204450
GameCore::Definition::NamedSeaCivilization * NamedSeaCivilizationCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2204450: push   r14
    0x2204452: push   rbx
    0x2204453: push   rax
    0x2204454: mov    r14,rdi
    0x2204457: mov    edi,0x30
    0x220445c: call   1e72570 <operator new(unsigned long)@plt>
    0x2204461: mov    rbx,rax
    0x2204464: xorps  xmm0,xmm0
    0x2204467: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x220446b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x220446f: movaps XMMWORD PTR [rbx],xmm0
    0x2204472: mov    rdi,rbx
    0x2204475: call   1f9c450 <GameCore::Definition::NamedSeaCivilization::NamedSeaCivilization()@plt>
    0x220447a: mov    rax,QWORD PTR [r14]
    0x220447d: xor    esi,esi
    0x220447f: mov    rdi,r14
    0x2204482: call   QWORD PTR [rax+0xf8]
    0x2204488: mov    rdi,rbx
    0x220448b: mov    esi,eax
    0x220448d: call   1ecfda0 <GameCore::Definition::NamedSeaCivilization::SetDatabaseRowId(int)@plt>
    0x2204492: mov    rax,QWORD PTR [r14]
    0x2204495: mov    esi,0x1
    0x220449a: mov    rdi,r14
    0x220449d: call   QWORD PTR [rax+0xe8]
    0x22044a3: mov    rdi,rbx
    0x22044a6: mov    rsi,rax
    0x22044a9: call   1f3cde0 <GameCore::Definition::NamedSeaCivilization::SetCivilizationType(char const*)@plt>
    0x22044ae: mov    rax,QWORD PTR [r14]
    0x22044b1: mov    esi,0x2
    0x22044b6: mov    rdi,r14
    0x22044b9: call   QWORD PTR [rax+0xe8]
    0x22044bf: mov    rdi,rbx
    0x22044c2: mov    rsi,rax
    0x22044c5: call   1fa9470 <GameCore::Definition::NamedSeaCivilization::SetNamedSeaType(char const*)@plt>
    0x22044ca: mov    rax,rbx
    0x22044cd: add    rsp,0x8
    0x22044d1: pop    rbx
    0x22044d2: pop    r14
    0x22044d4: ret
    0x22044d5: mov    r14,rax
    0x22044d8: mov    rdi,rbx
    0x22044db: call   1e79f60 <operator delete(void*)@plt>
    0x22044e0: mov    rdi,r14
    0x22044e3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2204450);
}

// XP2 pending 0x22044f0
const char * NamedSeaCivilizationCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22044f0: lea    rax,[rip+0xc3a4e7]        # 2e3e9de <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8dbe>
    0x22044f7: ret
    */
    xp2::unimplemented(0x22044f0);
}

// XP2 pending 0x2204500
const char * NamedSeaCivilizationCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2204500: lea    rax,[rip+0xc3a502]        # 2e3ea09 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8de9>
    0x2204507: ret
    */
    xp2::unimplemented(0x2204500);
}

} // namespace xp2::GameCore::Definition
