#include "xp2/GameCore/Definition/AllowedMoveCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21e91d0
GameCore::Definition::AllowedMove * AllowedMoveCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21e91d0: push   r14
    0x21e91d2: push   rbx
    0x21e91d3: push   rax
    0x21e91d4: mov    rbx,rdi
    0x21e91d7: mov    edi,0x30
    0x21e91dc: call   1e72570 <operator new(unsigned long)@plt>
    0x21e91e1: mov    r14,rax
    0x21e91e4: xorps  xmm0,xmm0
    0x21e91e7: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21e91ec: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21e91f1: movaps XMMWORD PTR [r14],xmm0
    0x21e91f5: mov    rdi,r14
    0x21e91f8: call   1e7b5e0 <GameCore::Definition::AllowedMove::AllowedMove()@plt>
    0x21e91fd: mov    rax,QWORD PTR [rbx]
    0x21e9200: xor    esi,esi
    0x21e9202: mov    rdi,rbx
    0x21e9205: call   QWORD PTR [rax+0xf8]
    0x21e920b: mov    rdi,r14
    0x21e920e: mov    esi,eax
    0x21e9210: call   1e7d2f0 <GameCore::Definition::AllowedMove::SetDatabaseRowId(int)@plt>
    0x21e9215: mov    rax,QWORD PTR [rbx]
    0x21e9218: mov    esi,0x1
    0x21e921d: mov    rdi,rbx
    0x21e9220: call   QWORD PTR [rax+0xe8]
    0x21e9226: mov    rdi,r14
    0x21e9229: mov    rsi,rax
    0x21e922c: call   1ea2110 <GameCore::Definition::AllowedMove::SetAllowedMoveType(char const*)@plt>
    0x21e9231: mov    rax,QWORD PTR [rbx]
    0x21e9234: mov    esi,0x2
    0x21e9239: mov    rdi,rbx
    0x21e923c: call   QWORD PTR [rax+0xf0]
    0x21e9242: movzx  esi,al
    0x21e9245: mov    rdi,r14
    0x21e9248: call   1f086b0 <GameCore::Definition::AllowedMove::SetIsIsHomeland(bool)@plt>
    0x21e924d: mov    rax,QWORD PTR [rbx]
    0x21e9250: mov    esi,0x3
    0x21e9255: mov    rdi,rbx
    0x21e9258: call   QWORD PTR [rax+0xf0]
    0x21e925e: movzx  esi,al
    0x21e9261: mov    rdi,r14
    0x21e9264: call   1e0be50 <GameCore::Definition::AllowedMove::SetIsIsTactical(bool)@plt>
    0x21e9269: mov    rax,QWORD PTR [rbx]
    0x21e926c: mov    esi,0x4
    0x21e9271: mov    rdi,rbx
    0x21e9274: call   QWORD PTR [rax+0xf8]
    0x21e927a: mov    rdi,r14
    0x21e927d: mov    esi,eax
    0x21e927f: call   1e2deb0 <GameCore::Definition::AllowedMove::SetValue(int)@plt>
    0x21e9284: mov    rax,r14
    0x21e9287: add    rsp,0x8
    0x21e928b: pop    rbx
    0x21e928c: pop    r14
    0x21e928e: ret
    0x21e928f: mov    rbx,rax
    0x21e9292: mov    rdi,r14
    0x21e9295: call   1e79f60 <operator delete(void*)@plt>
    0x21e929a: mov    rdi,rbx
    0x21e929d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21e91d0);
}

// XP2 pending 0x21e92b0
const char * AllowedMoveCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21e92b0: lea    rax,[rip+0xc4d19c]        # 2e36453 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x833>
    0x21e92b7: ret
    */
    xp2::unimplemented(0x21e92b0);
}

// XP2 pending 0x21e92c0
const char * AllowedMoveCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21e92c0: lea    rax,[rip+0xc4d1ae]        # 2e36475 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x855>
    0x21e92c7: ret
    */
    xp2::unimplemented(0x21e92c0);
}

} // namespace xp2::GameCore::Definition
