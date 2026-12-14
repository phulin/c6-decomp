#include "xp2/GameCore/Definition/NodeDefinitionCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22047d0
GameCore::Definition::NodeDefinition * NodeDefinitionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22047d0: push   r14
    0x22047d2: push   rbx
    0x22047d3: push   rax
    0x22047d4: mov    r14,rdi
    0x22047d7: mov    edi,0x38
    0x22047dc: call   1e72570 <operator new(unsigned long)@plt>
    0x22047e1: mov    rbx,rax
    0x22047e4: xorps  xmm0,xmm0
    0x22047e7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22047eb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22047ef: movaps XMMWORD PTR [rbx],xmm0
    0x22047f2: mov    QWORD PTR [rbx+0x30],0x0
    0x22047fa: mov    rdi,rbx
    0x22047fd: call   1ed7d10 <GameCore::Definition::NodeDefinition::NodeDefinition()@plt>
    0x2204802: mov    rax,QWORD PTR [r14]
    0x2204805: xor    esi,esi
    0x2204807: mov    rdi,r14
    0x220480a: call   QWORD PTR [rax+0xf8]
    0x2204810: mov    rdi,rbx
    0x2204813: mov    esi,eax
    0x2204815: call   1ea40c0 <GameCore::Definition::NodeDefinition::SetDatabaseRowId(int)@plt>
    0x220481a: mov    rax,QWORD PTR [r14]
    0x220481d: mov    esi,0x1
    0x2204822: mov    rdi,r14
    0x2204825: call   QWORD PTR [rax+0xe8]
    0x220482b: mov    rdi,rbx
    0x220482e: mov    rsi,rax
    0x2204831: call   1f72cf0 <GameCore::Definition::NodeDefinition::SetDescription(char const*)@plt>
    0x2204836: mov    rax,QWORD PTR [r14]
    0x2204839: mov    esi,0x2
    0x220483e: mov    rdi,r14
    0x2204841: call   QWORD PTR [rax+0xf8]
    0x2204847: mov    rdi,rbx
    0x220484a: mov    esi,eax
    0x220484c: call   1fad9f0 <GameCore::Definition::NodeDefinition::SetNodeId(int)@plt>
    0x2204851: mov    rax,QWORD PTR [r14]
    0x2204854: mov    esi,0x3
    0x2204859: mov    rdi,r14
    0x220485c: call   QWORD PTR [rax+0xe8]
    0x2204862: mov    rdi,rbx
    0x2204865: mov    rsi,rax
    0x2204868: call   1e66650 <GameCore::Definition::NodeDefinition::SetNodeType(char const*)@plt>
    0x220486d: mov    rax,QWORD PTR [r14]
    0x2204870: mov    esi,0x4
    0x2204875: mov    rdi,r14
    0x2204878: call   QWORD PTR [rax+0xf8]
    0x220487e: mov    rdi,rbx
    0x2204881: mov    esi,eax
    0x2204883: call   1f58d20 <GameCore::Definition::NodeDefinition::SetShapeId(int)@plt>
    0x2204888: mov    rax,rbx
    0x220488b: add    rsp,0x8
    0x220488f: pop    rbx
    0x2204890: pop    r14
    0x2204892: ret
    0x2204893: mov    r14,rax
    0x2204896: mov    rdi,rbx
    0x2204899: call   1e79f60 <operator delete(void*)@plt>
    0x220489e: mov    rdi,r14
    0x22048a1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22047d0);
}

// XP2 pending 0x22048b0
const char * NodeDefinitionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22048b0: lea    rax,[rip+0xc3a2a3]        # 2e3eb5a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8f3a>
    0x22048b7: ret
    */
    xp2::unimplemented(0x22048b0);
}

// XP2 pending 0x22048c0
const char * NodeDefinitionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22048c0: lea    rax,[rip+0xc3a2b8]        # 2e3eb7f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8f5f>
    0x22048c7: ret
    */
    xp2::unimplemented(0x22048c0);
}

} // namespace xp2::GameCore::Definition
