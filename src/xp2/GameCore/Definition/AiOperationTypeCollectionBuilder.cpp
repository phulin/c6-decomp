#include "xp2/GameCore/Definition/AiOperationTypeCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21e8c30
GameCore::Definition::AiOperationType * AiOperationTypeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21e8c30: push   r14
    0x21e8c32: push   rbx
    0x21e8c33: push   rax
    0x21e8c34: mov    r14,rdi
    0x21e8c37: mov    edi,0x28
    0x21e8c3c: call   1e72570 <operator new(unsigned long)@plt>
    0x21e8c41: mov    rbx,rax
    0x21e8c44: xorps  xmm0,xmm0
    0x21e8c47: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21e8c4b: movaps XMMWORD PTR [rbx],xmm0
    0x21e8c4e: mov    QWORD PTR [rbx+0x20],0x0
    0x21e8c56: mov    rdi,rbx
    0x21e8c59: call   1f0c070 <GameCore::Definition::AiOperationType::AiOperationType()@plt>
    0x21e8c5e: mov    rax,QWORD PTR [r14]
    0x21e8c61: xor    esi,esi
    0x21e8c63: mov    rdi,r14
    0x21e8c66: call   QWORD PTR [rax+0xf8]
    0x21e8c6c: mov    rdi,rbx
    0x21e8c6f: mov    esi,eax
    0x21e8c71: call   1e73c10 <GameCore::Definition::AiOperationType::SetDatabaseRowId(int)@plt>
    0x21e8c76: mov    rax,QWORD PTR [r14]
    0x21e8c79: mov    esi,0x1
    0x21e8c7e: mov    rdi,r14
    0x21e8c81: call   QWORD PTR [rax+0xe8]
    0x21e8c87: mov    rdi,rbx
    0x21e8c8a: mov    rsi,rax
    0x21e8c8d: call   1f5c930 <GameCore::Definition::AiOperationType::SetOperationType(char const*)@plt>
    0x21e8c92: mov    rax,QWORD PTR [r14]
    0x21e8c95: mov    esi,0x2
    0x21e8c9a: mov    rdi,r14
    0x21e8c9d: call   QWORD PTR [rax+0xf8]
    0x21e8ca3: mov    rdi,rbx
    0x21e8ca6: mov    esi,eax
    0x21e8ca8: call   1e5ad80 <GameCore::Definition::AiOperationType::SetValue(int)@plt>
    0x21e8cad: mov    rax,rbx
    0x21e8cb0: add    rsp,0x8
    0x21e8cb4: pop    rbx
    0x21e8cb5: pop    r14
    0x21e8cb7: ret
    0x21e8cb8: mov    r14,rax
    0x21e8cbb: mov    rdi,rbx
    0x21e8cbe: call   1e79f60 <operator delete(void*)@plt>
    0x21e8cc3: mov    rdi,r14
    0x21e8cc6: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21e8c30);
}

// XP2 pending 0x21e8cd0
const char * AiOperationTypeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21e8cd0: lea    rax,[rip+0xc4d5c5]        # 2e3629c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x67c>
    0x21e8cd7: ret
    */
    xp2::unimplemented(0x21e8cd0);
}

// XP2 pending 0x21e8ce0
const char * AiOperationTypeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21e8ce0: lea    rax,[rip+0xc4d5db]        # 2e362c2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6a2>
    0x21e8ce7: ret
    */
    xp2::unimplemented(0x21e8ce0);
}

} // namespace xp2::GameCore::Definition
