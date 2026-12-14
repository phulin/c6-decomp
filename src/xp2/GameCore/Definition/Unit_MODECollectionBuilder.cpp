#include "xp2/GameCore/Definition/Unit_MODECollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221e4d0
GameCore::Definition::Unit_MODE * Unit_MODECollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221e4d0: push   r14
    0x221e4d2: push   rbx
    0x221e4d3: push   rax
    0x221e4d4: mov    r14,rdi
    0x221e4d7: mov    edi,0x28
    0x221e4dc: call   1e72570 <operator new(unsigned long)@plt>
    0x221e4e1: mov    rbx,rax
    0x221e4e4: xorps  xmm0,xmm0
    0x221e4e7: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221e4eb: movaps XMMWORD PTR [rbx],xmm0
    0x221e4ee: mov    QWORD PTR [rbx+0x20],0x0
    0x221e4f6: mov    rdi,rbx
    0x221e4f9: call   1ea3840 <GameCore::Definition::Unit_MODE::Unit_MODE()@plt>
    0x221e4fe: mov    rax,QWORD PTR [r14]
    0x221e501: xor    esi,esi
    0x221e503: mov    rdi,r14
    0x221e506: call   QWORD PTR [rax+0xf8]
    0x221e50c: mov    rdi,rbx
    0x221e50f: mov    esi,eax
    0x221e511: call   1eef7a0 <GameCore::Definition::Unit_MODE::SetDatabaseRowId(int)@plt>
    0x221e516: mov    rax,QWORD PTR [r14]
    0x221e519: mov    esi,0x1
    0x221e51e: mov    rdi,r14
    0x221e521: call   QWORD PTR [rax+0xf8]
    0x221e527: mov    rdi,rbx
    0x221e52a: mov    esi,eax
    0x221e52c: call   1eed280 <GameCore::Definition::Unit_MODE::SetActionCharges(int)@plt>
    0x221e531: mov    rax,QWORD PTR [r14]
    0x221e534: mov    esi,0x2
    0x221e539: mov    rdi,r14
    0x221e53c: call   QWORD PTR [rax+0xe8]
    0x221e542: mov    rdi,rbx
    0x221e545: mov    rsi,rax
    0x221e548: call   1e32830 <GameCore::Definition::Unit_MODE::SetUnitType(char const*)@plt>
    0x221e54d: mov    rax,rbx
    0x221e550: add    rsp,0x8
    0x221e554: pop    rbx
    0x221e555: pop    r14
    0x221e557: ret
    0x221e558: mov    r14,rax
    0x221e55b: mov    rdi,rbx
    0x221e55e: call   1e79f60 <operator delete(void*)@plt>
    0x221e563: mov    rdi,r14
    0x221e566: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221e4d0);
}

// XP2 pending 0x221e570
const char * Unit_MODECollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221e570: lea    rax,[rip+0xc24f50]        # 2e434c7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd8a7>
    0x221e577: ret
    */
    xp2::unimplemented(0x221e570);
}

// XP2 pending 0x221e580
const char * Unit_MODECollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221e580: lea    rax,[rip+0xc24f60]        # 2e434e7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd8c7>
    0x221e587: ret
    */
    xp2::unimplemented(0x221e580);
}

} // namespace xp2::GameCore::Definition
