#include "xp2/GameCore/Definition/Unit_RebellionTagCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221e610
GameCore::Definition::Unit_RebellionTag * Unit_RebellionTagCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221e610: push   r14
    0x221e612: push   rbx
    0x221e613: push   rax
    0x221e614: mov    rbx,rdi
    0x221e617: mov    edi,0x38
    0x221e61c: call   1e72570 <operator new(unsigned long)@plt>
    0x221e621: mov    r14,rax
    0x221e624: xorps  xmm0,xmm0
    0x221e627: movaps XMMWORD PTR [r14+0x20],xmm0
    0x221e62c: movaps XMMWORD PTR [r14+0x10],xmm0
    0x221e631: movaps XMMWORD PTR [r14],xmm0
    0x221e635: mov    QWORD PTR [r14+0x30],0x0
    0x221e63d: mov    rdi,r14
    0x221e640: call   1ec68f0 <GameCore::Definition::Unit_RebellionTag::Unit_RebellionTag()@plt>
    0x221e645: mov    rax,QWORD PTR [rbx]
    0x221e648: xor    esi,esi
    0x221e64a: mov    rdi,rbx
    0x221e64d: call   QWORD PTR [rax+0xf8]
    0x221e653: mov    rdi,r14
    0x221e656: mov    esi,eax
    0x221e658: call   1efa2b0 <GameCore::Definition::Unit_RebellionTag::SetDatabaseRowId(int)@plt>
    0x221e65d: mov    rax,QWORD PTR [rbx]
    0x221e660: mov    esi,0x1
    0x221e665: mov    rdi,rbx
    0x221e668: call   QWORD PTR [rax+0xd0]
    0x221e66e: cmp    eax,0x5
    0x221e671: jne    221e67a
    0x221e673: xor    esi,esi
    0x221e675: mov    rdi,r14
    0x221e678: jmp    221e691
    0x221e67a: mov    rax,QWORD PTR [rbx]
    0x221e67d: mov    esi,0x1
    0x221e682: mov    rdi,rbx
    0x221e685: call   QWORD PTR [rax+0xe8]
    0x221e68b: mov    rdi,r14
    0x221e68e: mov    rsi,rax
    0x221e691: call   1f4f290 <GameCore::Definition::Unit_RebellionTag::SetForbiddenTag(char const*)@plt>
    0x221e696: mov    rax,QWORD PTR [rbx]
    0x221e699: mov    esi,0x2
    0x221e69e: mov    rdi,rbx
    0x221e6a1: call   QWORD PTR [rax+0xf8]
    0x221e6a7: mov    rdi,r14
    0x221e6aa: mov    esi,eax
    0x221e6ac: call   1f15850 <GameCore::Definition::Unit_RebellionTag::SetNumCreated(int)@plt>
    0x221e6b1: mov    rax,QWORD PTR [rbx]
    0x221e6b4: mov    esi,0x3
    0x221e6b9: mov    rdi,rbx
    0x221e6bc: call   QWORD PTR [rax+0xf8]
    0x221e6c2: mov    rdi,r14
    0x221e6c5: mov    esi,eax
    0x221e6c7: call   1e849c0 <GameCore::Definition::Unit_RebellionTag::SetRebellionLevel(int)@plt>
    0x221e6cc: mov    rax,QWORD PTR [rbx]
    0x221e6cf: mov    esi,0x4
    0x221e6d4: mov    rdi,rbx
    0x221e6d7: call   QWORD PTR [rax+0xe8]
    0x221e6dd: mov    rdi,r14
    0x221e6e0: mov    rsi,rax
    0x221e6e3: call   1e2a020 <GameCore::Definition::Unit_RebellionTag::SetTag(char const*)@plt>
    0x221e6e8: mov    rax,r14
    0x221e6eb: add    rsp,0x8
    0x221e6ef: pop    rbx
    0x221e6f0: pop    r14
    0x221e6f2: ret
    0x221e6f3: mov    rbx,rax
    0x221e6f6: mov    rdi,r14
    0x221e6f9: call   1e79f60 <operator delete(void*)@plt>
    0x221e6fe: mov    rdi,rbx
    0x221e701: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221e610);
}

// XP2 pending 0x221e710
const char * Unit_RebellionTagCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221e710: lea    rax,[rip+0xc24e15]        # 2e4352c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd90c>
    0x221e717: ret
    */
    xp2::unimplemented(0x221e710);
}

// XP2 pending 0x221e720
const char * Unit_RebellionTagCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221e720: lea    rax,[rip+0xc24e2d]        # 2e43554 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd934>
    0x221e727: ret
    */
    xp2::unimplemented(0x221e720);
}

} // namespace xp2::GameCore::Definition
