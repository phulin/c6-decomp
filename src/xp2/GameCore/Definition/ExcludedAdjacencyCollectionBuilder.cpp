#include "xp2/GameCore/Definition/ExcludedAdjacencyCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f8330
GameCore::Definition::ExcludedAdjacency * ExcludedAdjacencyCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f8330: push   r14
    0x21f8332: push   rbx
    0x21f8333: push   rax
    0x21f8334: mov    r14,rdi
    0x21f8337: mov    edi,0x30
    0x21f833c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f8341: mov    rbx,rax
    0x21f8344: xorps  xmm0,xmm0
    0x21f8347: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f834b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f834f: movaps XMMWORD PTR [rbx],xmm0
    0x21f8352: mov    rdi,rbx
    0x21f8355: call   1f35ff0 <GameCore::Definition::ExcludedAdjacency::ExcludedAdjacency()@plt>
    0x21f835a: mov    rax,QWORD PTR [r14]
    0x21f835d: xor    esi,esi
    0x21f835f: mov    rdi,r14
    0x21f8362: call   QWORD PTR [rax+0xf8]
    0x21f8368: mov    rdi,rbx
    0x21f836b: mov    esi,eax
    0x21f836d: call   1e435c0 <GameCore::Definition::ExcludedAdjacency::SetDatabaseRowId(int)@plt>
    0x21f8372: mov    rax,QWORD PTR [r14]
    0x21f8375: mov    esi,0x1
    0x21f837a: mov    rdi,r14
    0x21f837d: call   QWORD PTR [rax+0xe8]
    0x21f8383: mov    rdi,rbx
    0x21f8386: mov    rsi,rax
    0x21f8389: call   1e2f6a0 <GameCore::Definition::ExcludedAdjacency::SetTraitType(char const*)@plt>
    0x21f838e: mov    rax,QWORD PTR [r14]
    0x21f8391: mov    esi,0x2
    0x21f8396: mov    rdi,r14
    0x21f8399: call   QWORD PTR [rax+0xe8]
    0x21f839f: mov    rdi,rbx
    0x21f83a2: mov    rsi,rax
    0x21f83a5: call   1e33390 <GameCore::Definition::ExcludedAdjacency::SetYieldChangeId(char const*)@plt>
    0x21f83aa: mov    rax,rbx
    0x21f83ad: add    rsp,0x8
    0x21f83b1: pop    rbx
    0x21f83b2: pop    r14
    0x21f83b4: ret
    0x21f83b5: mov    r14,rax
    0x21f83b8: mov    rdi,rbx
    0x21f83bb: call   1e79f60 <operator delete(void*)@plt>
    0x21f83c0: mov    rdi,r14
    0x21f83c3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f8330);
}

// XP2 pending 0x21f83d0
const char * ExcludedAdjacencyCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f83d0: lea    rax,[rip+0xc42576]        # 2e3a94d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4d2d>
    0x21f83d7: ret
    */
    xp2::unimplemented(0x21f83d0);
}

// XP2 pending 0x21f83e0
const char * ExcludedAdjacencyCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f83e0: lea    rax,[rip+0xc4258f]        # 2e3a976 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4d56>
    0x21f83e7: ret
    */
    xp2::unimplemented(0x21f83e0);
}

} // namespace xp2::GameCore::Definition
