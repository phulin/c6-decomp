#include "xp2/GameCore/Definition/TriggeredBehaviorTreeCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221a5a0
GameCore::Definition::TriggeredBehaviorTree * TriggeredBehaviorTreeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221a5a0: push   r14
    0x221a5a2: push   rbx
    0x221a5a3: push   rax
    0x221a5a4: mov    r14,rdi
    0x221a5a7: mov    edi,0x60
    0x221a5ac: call   1e72570 <operator new(unsigned long)@plt>
    0x221a5b1: mov    rbx,rax
    0x221a5b4: xorps  xmm0,xmm0
    0x221a5b7: movaps XMMWORD PTR [rbx+0x50],xmm0
    0x221a5bb: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x221a5bf: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x221a5c3: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221a5c7: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221a5cb: movaps XMMWORD PTR [rbx],xmm0
    0x221a5ce: mov    rdi,rbx
    0x221a5d1: call   1e5b2e0 <GameCore::Definition::TriggeredBehaviorTree::TriggeredBehaviorTree()@plt>
    0x221a5d6: mov    rax,QWORD PTR [r14]
    0x221a5d9: xor    esi,esi
    0x221a5db: mov    rdi,r14
    0x221a5de: call   QWORD PTR [rax+0xf8]
    0x221a5e4: mov    rdi,rbx
    0x221a5e7: mov    esi,eax
    0x221a5e9: call   1f76e20 <GameCore::Definition::TriggeredBehaviorTree::SetDatabaseRowId(int)@plt>
    0x221a5ee: mov    rax,QWORD PTR [r14]
    0x221a5f1: mov    esi,0x1
    0x221a5f6: mov    rdi,r14
    0x221a5f9: call   QWORD PTR [rax+0xe8]
    0x221a5ff: mov    rdi,rbx
    0x221a602: mov    rsi,rax
    0x221a605: call   1ee8200 <GameCore::Definition::TriggeredBehaviorTree::SetAIEvent(char const*)@plt>
    0x221a60a: mov    rax,QWORD PTR [r14]
    0x221a60d: mov    esi,0x2
    0x221a612: mov    rdi,r14
    0x221a615: call   QWORD PTR [rax+0xd0]
    0x221a61b: cmp    eax,0x5
    0x221a61e: jne    221a627
    0x221a620: xor    esi,esi
    0x221a622: mov    rdi,rbx
    0x221a625: jmp    221a63e
    0x221a627: mov    rax,QWORD PTR [r14]
    0x221a62a: mov    esi,0x2
    0x221a62f: mov    rdi,r14
    0x221a632: call   QWORD PTR [rax+0xe8]
    0x221a638: mov    rdi,rbx
    0x221a63b: mov    rsi,rax
    0x221a63e: call   1ee0fa0 <GameCore::Definition::TriggeredBehaviorTree::SetOperationName(char const*)@plt>
    0x221a643: mov    rax,QWORD PTR [r14]
    0x221a646: mov    esi,0x3
    0x221a64b: mov    rdi,r14
    0x221a64e: call   QWORD PTR [rax+0xf8]
    0x221a654: mov    rdi,rbx
    0x221a657: mov    esi,eax
    0x221a659: call   1f8a880 <GameCore::Definition::TriggeredBehaviorTree::SetPriority(int)@plt>
    0x221a65e: mov    rax,QWORD PTR [r14]
    0x221a661: mov    esi,0x4
    0x221a666: mov    rdi,r14
    0x221a669: call   QWORD PTR [rax+0xe8]
    0x221a66f: mov    rdi,rbx
    0x221a672: mov    rsi,rax
    0x221a675: call   1edc210 <GameCore::Definition::TriggeredBehaviorTree::SetTreeName(char const*)@plt>
    0x221a67a: mov    rax,QWORD PTR [r14]
    0x221a67d: mov    esi,0x5
    0x221a682: mov    rdi,r14
    0x221a685: call   QWORD PTR [rax+0xe8]
    0x221a68b: mov    rdi,rbx
    0x221a68e: mov    rsi,rax
    0x221a691: call   1f5caa0 <GameCore::Definition::TriggeredBehaviorTree::SetTriggerType(char const*)@plt>
    0x221a696: mov    rax,rbx
    0x221a699: add    rsp,0x8
    0x221a69d: pop    rbx
    0x221a69e: pop    r14
    0x221a6a0: ret
    0x221a6a1: mov    r14,rax
    0x221a6a4: mov    rdi,rbx
    0x221a6a7: call   1e79f60 <operator delete(void*)@plt>
    0x221a6ac: mov    rdi,r14
    0x221a6af: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221a5a0);
}

// XP2 pending 0x221a6c0
const char * TriggeredBehaviorTreeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221a6c0: lea    rax,[rip+0xc27e35]        # 2e424fc <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc8dc>
    0x221a6c7: ret
    */
    xp2::unimplemented(0x221a6c0);
}

// XP2 pending 0x221a6d0
const char * TriggeredBehaviorTreeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221a6d0: lea    rax,[rip+0xc27e51]        # 2e42528 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc908>
    0x221a6d7: ret
    */
    xp2::unimplemented(0x221a6d0);
}

} // namespace xp2::GameCore::Definition
