#include "xp2/GameCore/Definition/District_GreatPersonPointCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f5970
GameCore::Definition::District_GreatPersonPoint * District_GreatPersonPointCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f5970: push   r14
    0x21f5972: push   rbx
    0x21f5973: push   rax
    0x21f5974: mov    r14,rdi
    0x21f5977: mov    edi,0x40
    0x21f597c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f5981: mov    rbx,rax
    0x21f5984: xorps  xmm0,xmm0
    0x21f5987: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21f598b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f598f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f5993: movaps XMMWORD PTR [rbx],xmm0
    0x21f5996: mov    rdi,rbx
    0x21f5999: call   1f67680 <GameCore::Definition::District_GreatPersonPoint::District_GreatPersonPoint()@plt>
    0x21f599e: mov    rax,QWORD PTR [r14]
    0x21f59a1: xor    esi,esi
    0x21f59a3: mov    rdi,r14
    0x21f59a6: call   QWORD PTR [rax+0xf8]
    0x21f59ac: mov    rdi,rbx
    0x21f59af: mov    esi,eax
    0x21f59b1: call   1f18970 <GameCore::Definition::District_GreatPersonPoint::SetDatabaseRowId(int)@plt>
    0x21f59b6: mov    rax,QWORD PTR [r14]
    0x21f59b9: mov    esi,0x1
    0x21f59be: mov    rdi,r14
    0x21f59c1: call   QWORD PTR [rax+0xe8]
    0x21f59c7: mov    rdi,rbx
    0x21f59ca: mov    rsi,rax
    0x21f59cd: call   1e12180 <GameCore::Definition::District_GreatPersonPoint::SetDistrictType(char const*)@plt>
    0x21f59d2: mov    rax,QWORD PTR [r14]
    0x21f59d5: mov    esi,0x2
    0x21f59da: mov    rdi,r14
    0x21f59dd: call   QWORD PTR [rax+0xe8]
    0x21f59e3: mov    rdi,rbx
    0x21f59e6: mov    rsi,rax
    0x21f59e9: call   1fb6190 <GameCore::Definition::District_GreatPersonPoint::SetGreatPersonClassType(char const*)@plt>
    0x21f59ee: mov    rax,QWORD PTR [r14]
    0x21f59f1: mov    esi,0x3
    0x21f59f6: mov    rdi,r14
    0x21f59f9: call   QWORD PTR [rax+0xf8]
    0x21f59ff: mov    rdi,rbx
    0x21f5a02: mov    esi,eax
    0x21f5a04: call   1e0bfd0 <GameCore::Definition::District_GreatPersonPoint::SetPointsPerTurn(int)@plt>
    0x21f5a09: mov    rax,rbx
    0x21f5a0c: add    rsp,0x8
    0x21f5a10: pop    rbx
    0x21f5a11: pop    r14
    0x21f5a13: ret
    0x21f5a14: mov    r14,rax
    0x21f5a17: mov    rdi,rbx
    0x21f5a1a: call   1e79f60 <operator delete(void*)@plt>
    0x21f5a1f: mov    rdi,r14
    0x21f5a22: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f5970);
}

// XP2 pending 0x21f5a30
const char * District_GreatPersonPointCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f5a30: lea    rax,[rip+0xc443ff]        # 2e39e36 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4216>
    0x21f5a37: ret
    */
    xp2::unimplemented(0x21f5a30);
}

// XP2 pending 0x21f5a40
const char * District_GreatPersonPointCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f5a40: lea    rax,[rip+0xc4441f]        # 2e39e66 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4246>
    0x21f5a47: ret
    */
    xp2::unimplemented(0x21f5a40);
}

} // namespace xp2::GameCore::Definition
