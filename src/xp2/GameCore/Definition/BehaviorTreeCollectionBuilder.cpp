#include "xp2/GameCore/Definition/BehaviorTreeCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21eaf30
GameCore::Definition::BehaviorTree * BehaviorTreeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21eaf30: push   r14
    0x21eaf32: push   rbx
    0x21eaf33: push   rax
    0x21eaf34: mov    r14,rdi
    0x21eaf37: mov    edi,0x40
    0x21eaf3c: call   1e72570 <operator new(unsigned long)@plt>
    0x21eaf41: mov    rbx,rax
    0x21eaf44: xorps  xmm0,xmm0
    0x21eaf47: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21eaf4b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21eaf4f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21eaf53: movaps XMMWORD PTR [rbx],xmm0
    0x21eaf56: mov    rdi,rbx
    0x21eaf59: call   1f0c770 <GameCore::Definition::BehaviorTree::BehaviorTree()@plt>
    0x21eaf5e: mov    rax,QWORD PTR [r14]
    0x21eaf61: xor    esi,esi
    0x21eaf63: mov    rdi,r14
    0x21eaf66: call   QWORD PTR [rax+0xf8]
    0x21eaf6c: mov    rdi,rbx
    0x21eaf6f: mov    esi,eax
    0x21eaf71: call   1e875e0 <GameCore::Definition::BehaviorTree::SetDatabaseRowId(int)@plt>
    0x21eaf76: mov    rax,QWORD PTR [r14]
    0x21eaf79: mov    esi,0x1
    0x21eaf7e: mov    rdi,r14
    0x21eaf81: call   QWORD PTR [rax+0xe8]
    0x21eaf87: mov    rdi,rbx
    0x21eaf8a: mov    rsi,rax
    0x21eaf8d: call   1ea0640 <GameCore::Definition::BehaviorTree::SetTreeName(char const*)@plt>
    0x21eaf92: mov    rax,rbx
    0x21eaf95: add    rsp,0x8
    0x21eaf99: pop    rbx
    0x21eaf9a: pop    r14
    0x21eaf9c: ret
    0x21eaf9d: mov    r14,rax
    0x21eafa0: mov    rdi,rbx
    0x21eafa3: call   1e79f60 <operator delete(void*)@plt>
    0x21eafa8: mov    rdi,r14
    0x21eafab: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21eaf30);
}

// XP2 pending 0x21eafb0
const char * BehaviorTreeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21eafb0: lea    rax,[rip+0xc4bc59]        # 2e36c10 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xff0>
    0x21eafb7: ret
    */
    xp2::unimplemented(0x21eafb0);
}

// XP2 pending 0x21eafc0
const char * BehaviorTreeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21eafc0: lea    rax,[rip+0xc4bc6c]        # 2e36c33 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1013>
    0x21eafc7: ret
    */
    xp2::unimplemented(0x21eafc0);
}

} // namespace xp2::GameCore::Definition
