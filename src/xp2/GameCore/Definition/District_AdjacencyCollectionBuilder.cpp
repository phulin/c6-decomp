#include "xp2/GameCore/Definition/District_AdjacencyCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f54a0
GameCore::Definition::District_Adjacency * District_AdjacencyCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f54a0: push   r14
    0x21f54a2: push   rbx
    0x21f54a3: push   rax
    0x21f54a4: mov    r14,rdi
    0x21f54a7: mov    edi,0x30
    0x21f54ac: call   1e72570 <operator new(unsigned long)@plt>
    0x21f54b1: mov    rbx,rax
    0x21f54b4: xorps  xmm0,xmm0
    0x21f54b7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f54bb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f54bf: movaps XMMWORD PTR [rbx],xmm0
    0x21f54c2: mov    rdi,rbx
    0x21f54c5: call   1f9c0d0 <GameCore::Definition::District_Adjacency::District_Adjacency()@plt>
    0x21f54ca: mov    rax,QWORD PTR [r14]
    0x21f54cd: xor    esi,esi
    0x21f54cf: mov    rdi,r14
    0x21f54d2: call   QWORD PTR [rax+0xf8]
    0x21f54d8: mov    rdi,rbx
    0x21f54db: mov    esi,eax
    0x21f54dd: call   1e9f670 <GameCore::Definition::District_Adjacency::SetDatabaseRowId(int)@plt>
    0x21f54e2: mov    rax,QWORD PTR [r14]
    0x21f54e5: mov    esi,0x1
    0x21f54ea: mov    rdi,r14
    0x21f54ed: call   QWORD PTR [rax+0xe8]
    0x21f54f3: mov    rdi,rbx
    0x21f54f6: mov    rsi,rax
    0x21f54f9: call   1ea8470 <GameCore::Definition::District_Adjacency::SetDistrictType(char const*)@plt>
    0x21f54fe: mov    rax,QWORD PTR [r14]
    0x21f5501: mov    esi,0x2
    0x21f5506: mov    rdi,r14
    0x21f5509: call   QWORD PTR [rax+0xe8]
    0x21f550f: mov    rdi,rbx
    0x21f5512: mov    rsi,rax
    0x21f5515: call   1e82700 <GameCore::Definition::District_Adjacency::SetYieldChangeId(char const*)@plt>
    0x21f551a: mov    rax,rbx
    0x21f551d: add    rsp,0x8
    0x21f5521: pop    rbx
    0x21f5522: pop    r14
    0x21f5524: ret
    0x21f5525: mov    r14,rax
    0x21f5528: mov    rdi,rbx
    0x21f552b: call   1e79f60 <operator delete(void*)@plt>
    0x21f5530: mov    rdi,r14
    0x21f5533: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f54a0);
}

// XP2 pending 0x21f5540
const char * District_AdjacencyCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f5540: lea    rax,[rip+0xc44685]        # 2e39bcc <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x3fac>
    0x21f5547: ret
    */
    xp2::unimplemented(0x21f5540);
}

// XP2 pending 0x21f5550
const char * District_AdjacencyCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f5550: lea    rax,[rip+0xc4469f]        # 2e39bf6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x3fd6>
    0x21f5557: ret
    */
    xp2::unimplemented(0x21f5550);
}

} // namespace xp2::GameCore::Definition
