#include "xp2/GameCore/Definition/CivilizationCitizenNameCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21efcd0
GameCore::Definition::CivilizationCitizenName * CivilizationCitizenNameCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21efcd0: push   r14
    0x21efcd2: push   rbx
    0x21efcd3: push   rax
    0x21efcd4: mov    rbx,rdi
    0x21efcd7: mov    edi,0x30
    0x21efcdc: call   1e72570 <operator new(unsigned long)@plt>
    0x21efce1: mov    r14,rax
    0x21efce4: xorps  xmm0,xmm0
    0x21efce7: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21efcec: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21efcf1: movaps XMMWORD PTR [r14],xmm0
    0x21efcf5: mov    rdi,r14
    0x21efcf8: call   1fb6790 <GameCore::Definition::CivilizationCitizenName::CivilizationCitizenName()@plt>
    0x21efcfd: mov    rax,QWORD PTR [rbx]
    0x21efd00: xor    esi,esi
    0x21efd02: mov    rdi,rbx
    0x21efd05: call   QWORD PTR [rax+0xf8]
    0x21efd0b: mov    rdi,r14
    0x21efd0e: mov    esi,eax
    0x21efd10: call   1f3a720 <GameCore::Definition::CivilizationCitizenName::SetDatabaseRowId(int)@plt>
    0x21efd15: mov    rax,QWORD PTR [rbx]
    0x21efd18: mov    esi,0x1
    0x21efd1d: mov    rdi,rbx
    0x21efd20: call   QWORD PTR [rax+0xe8]
    0x21efd26: mov    rdi,r14
    0x21efd29: mov    rsi,rax
    0x21efd2c: call   1ef5bb0 <GameCore::Definition::CivilizationCitizenName::SetCitizenName(char const*)@plt>
    0x21efd31: mov    rax,QWORD PTR [rbx]
    0x21efd34: mov    esi,0x2
    0x21efd39: mov    rdi,rbx
    0x21efd3c: call   QWORD PTR [rax+0xe8]
    0x21efd42: mov    rdi,r14
    0x21efd45: mov    rsi,rax
    0x21efd48: call   1ec2d50 <GameCore::Definition::CivilizationCitizenName::SetCivilizationType(char const*)@plt>
    0x21efd4d: mov    rax,QWORD PTR [rbx]
    0x21efd50: mov    esi,0x3
    0x21efd55: mov    rdi,rbx
    0x21efd58: call   QWORD PTR [rax+0xf0]
    0x21efd5e: movzx  esi,al
    0x21efd61: mov    rdi,r14
    0x21efd64: call   1e17750 <GameCore::Definition::CivilizationCitizenName::SetIsFemale(bool)@plt>
    0x21efd69: mov    rax,QWORD PTR [rbx]
    0x21efd6c: mov    esi,0x4
    0x21efd71: mov    rdi,rbx
    0x21efd74: call   QWORD PTR [rax+0xf0]
    0x21efd7a: movzx  esi,al
    0x21efd7d: mov    rdi,r14
    0x21efd80: call   1f47e70 <GameCore::Definition::CivilizationCitizenName::SetIsModern(bool)@plt>
    0x21efd85: mov    rax,r14
    0x21efd88: add    rsp,0x8
    0x21efd8c: pop    rbx
    0x21efd8d: pop    r14
    0x21efd8f: ret
    0x21efd90: mov    rbx,rax
    0x21efd93: mov    rdi,r14
    0x21efd96: call   1e79f60 <operator delete(void*)@plt>
    0x21efd9b: mov    rdi,rbx
    0x21efd9e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21efcd0);
}

// XP2 pending 0x21efdb0
const char * CivilizationCitizenNameCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21efdb0: lea    rax,[rip+0xc48398]        # 2e3814f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x252f>
    0x21efdb7: ret
    */
    xp2::unimplemented(0x21efdb0);
}

// XP2 pending 0x21efdc0
const char * CivilizationCitizenNameCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21efdc0: lea    rax,[rip+0xc483b6]        # 2e3817d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x255d>
    0x21efdc7: ret
    */
    xp2::unimplemented(0x21efdc0);
}

} // namespace xp2::GameCore::Definition
