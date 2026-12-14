#include "xp2/GameCore/Definition/DiplomaticVisibilitySource_XP1CollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f44c0
GameCore::Definition::DiplomaticVisibilitySource_XP1 * DiplomaticVisibilitySource_XP1CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f44c0: push   r14
    0x21f44c2: push   rbx
    0x21f44c3: push   rax
    0x21f44c4: mov    r14,rdi
    0x21f44c7: mov    edi,0x40
    0x21f44cc: call   1e72570 <operator new(unsigned long)@plt>
    0x21f44d1: mov    rbx,rax
    0x21f44d4: xorps  xmm0,xmm0
    0x21f44d7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21f44db: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f44df: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f44e3: movaps XMMWORD PTR [rbx],xmm0
    0x21f44e6: mov    rdi,rbx
    0x21f44e9: call   1e29810 <GameCore::Definition::DiplomaticVisibilitySource_XP1::DiplomaticVisibilitySource_XP1()@plt>
    0x21f44ee: mov    rax,QWORD PTR [r14]
    0x21f44f1: xor    esi,esi
    0x21f44f3: mov    rdi,r14
    0x21f44f6: call   QWORD PTR [rax+0xf8]
    0x21f44fc: mov    rdi,rbx
    0x21f44ff: mov    esi,eax
    0x21f4501: call   1ed8d50 <GameCore::Definition::DiplomaticVisibilitySource_XP1::SetDatabaseRowId(int)@plt>
    0x21f4506: mov    rax,QWORD PTR [r14]
    0x21f4509: mov    esi,0x1
    0x21f450e: mov    rdi,r14
    0x21f4511: call   QWORD PTR [rax+0xd0]
    0x21f4517: cmp    eax,0x5
    0x21f451a: jne    21f4523
    0x21f451c: xor    esi,esi
    0x21f451e: mov    rdi,rbx
    0x21f4521: jmp    21f453a
    0x21f4523: mov    rax,QWORD PTR [r14]
    0x21f4526: mov    esi,0x1
    0x21f452b: mov    rdi,r14
    0x21f452e: call   QWORD PTR [rax+0xe8]
    0x21f4534: mov    rdi,rbx
    0x21f4537: mov    rsi,rax
    0x21f453a: call   1e6e0b0 <GameCore::Definition::DiplomaticVisibilitySource_XP1::SetTradePostTrait(char const*)@plt>
    0x21f453f: mov    rax,QWORD PTR [r14]
    0x21f4542: mov    esi,0x2
    0x21f4547: mov    rdi,r14
    0x21f454a: call   QWORD PTR [rax+0xe8]
    0x21f4550: mov    rdi,rbx
    0x21f4553: mov    rsi,rax
    0x21f4556: call   1f91510 <GameCore::Definition::DiplomaticVisibilitySource_XP1::SetVisibilitySourceType(char const*)@plt>
    0x21f455b: mov    rax,rbx
    0x21f455e: add    rsp,0x8
    0x21f4562: pop    rbx
    0x21f4563: pop    r14
    0x21f4565: ret
    0x21f4566: mov    r14,rax
    0x21f4569: mov    rdi,rbx
    0x21f456c: call   1e79f60 <operator delete(void*)@plt>
    0x21f4571: mov    rdi,r14
    0x21f4574: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f44c0);
}

// XP2 pending 0x21f4580
const char * DiplomaticVisibilitySource_XP1CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f4580: lea    rax,[rip+0xc45217]        # 2e3979e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x3b7e>
    0x21f4587: ret
    */
    xp2::unimplemented(0x21f4580);
}

// XP2 pending 0x21f4590
const char * DiplomaticVisibilitySource_XP1CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f4590: lea    rax,[rip+0xc4523c]        # 2e397d3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x3bb3>
    0x21f4597: ret
    */
    xp2::unimplemented(0x21f4590);
}

} // namespace xp2::GameCore::Definition
