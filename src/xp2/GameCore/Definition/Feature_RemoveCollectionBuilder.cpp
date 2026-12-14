#include "xp2/GameCore/Definition/Feature_RemoveCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f9470
GameCore::Definition::Feature_Remove * Feature_RemoveCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f9470: push   r14
    0x21f9472: push   rbx
    0x21f9473: push   rax
    0x21f9474: mov    r14,rdi
    0x21f9477: mov    edi,0x40
    0x21f947c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f9481: mov    rbx,rax
    0x21f9484: xorps  xmm0,xmm0
    0x21f9487: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21f948b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f948f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f9493: movaps XMMWORD PTR [rbx],xmm0
    0x21f9496: mov    rdi,rbx
    0x21f9499: call   1e25aa0 <GameCore::Definition::Feature_Remove::Feature_Remove()@plt>
    0x21f949e: mov    rax,QWORD PTR [r14]
    0x21f94a1: xor    esi,esi
    0x21f94a3: mov    rdi,r14
    0x21f94a6: call   QWORD PTR [rax+0xf8]
    0x21f94ac: mov    rdi,rbx
    0x21f94af: mov    esi,eax
    0x21f94b1: call   1e38360 <GameCore::Definition::Feature_Remove::SetDatabaseRowId(int)@plt>
    0x21f94b6: mov    rax,QWORD PTR [r14]
    0x21f94b9: mov    esi,0x1
    0x21f94be: mov    rdi,r14
    0x21f94c1: call   QWORD PTR [rax+0xe8]
    0x21f94c7: mov    rdi,rbx
    0x21f94ca: mov    rsi,rax
    0x21f94cd: call   1e910a0 <GameCore::Definition::Feature_Remove::SetFeatureType(char const*)@plt>
    0x21f94d2: mov    rax,QWORD PTR [r14]
    0x21f94d5: mov    esi,0x2
    0x21f94da: mov    rdi,r14
    0x21f94dd: call   QWORD PTR [rax+0xf8]
    0x21f94e3: mov    rdi,rbx
    0x21f94e6: mov    esi,eax
    0x21f94e8: call   1f35e20 <GameCore::Definition::Feature_Remove::SetYield(int)@plt>
    0x21f94ed: mov    rax,QWORD PTR [r14]
    0x21f94f0: mov    esi,0x3
    0x21f94f5: mov    rdi,r14
    0x21f94f8: call   QWORD PTR [rax+0xe8]
    0x21f94fe: mov    rdi,rbx
    0x21f9501: mov    rsi,rax
    0x21f9504: call   1eebac0 <GameCore::Definition::Feature_Remove::SetYieldType(char const*)@plt>
    0x21f9509: mov    rax,rbx
    0x21f950c: add    rsp,0x8
    0x21f9510: pop    rbx
    0x21f9511: pop    r14
    0x21f9513: ret
    0x21f9514: mov    r14,rax
    0x21f9517: mov    rdi,rbx
    0x21f951a: call   1e79f60 <operator delete(void*)@plt>
    0x21f951f: mov    rdi,r14
    0x21f9522: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f9470);
}

// XP2 pending 0x21f9530
const char * Feature_RemoveCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f9530: lea    rax,[rip+0xc41996]        # 2e3aecd <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x52ad>
    0x21f9537: ret
    */
    xp2::unimplemented(0x21f9530);
}

// XP2 pending 0x21f9540
const char * Feature_RemoveCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f9540: lea    rax,[rip+0xc419ab]        # 2e3aef2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x52d2>
    0x21f9547: ret
    */
    xp2::unimplemented(0x21f9540);
}

} // namespace xp2::GameCore::Definition
