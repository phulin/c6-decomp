#include "xp2/GameCore/Definition/KindCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2201290
GameCore::Definition::Kind * KindCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2201290: push   r14
    0x2201292: push   rbx
    0x2201293: push   rax
    0x2201294: mov    r14,rdi
    0x2201297: mov    edi,0x28
    0x220129c: call   1e72570 <operator new(unsigned long)@plt>
    0x22012a1: mov    rbx,rax
    0x22012a4: xorps  xmm0,xmm0
    0x22012a7: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22012ab: movaps XMMWORD PTR [rbx],xmm0
    0x22012ae: mov    QWORD PTR [rbx+0x20],0x0
    0x22012b6: mov    rdi,rbx
    0x22012b9: call   1f0e690 <GameCore::Definition::Kind::Kind()@plt>
    0x22012be: mov    rax,QWORD PTR [r14]
    0x22012c1: xor    esi,esi
    0x22012c3: mov    rdi,r14
    0x22012c6: call   QWORD PTR [rax+0xf8]
    0x22012cc: mov    rdi,rbx
    0x22012cf: mov    esi,eax
    0x22012d1: call   1e40560 <GameCore::Definition::Kind::SetDatabaseRowId(int)@plt>
    0x22012d6: mov    rax,QWORD PTR [r14]
    0x22012d9: mov    esi,0x1
    0x22012de: mov    rdi,r14
    0x22012e1: call   QWORD PTR [rax+0xf8]
    0x22012e7: mov    rdi,rbx
    0x22012ea: mov    esi,eax
    0x22012ec: call   1dfee30 <GameCore::Definition::Kind::SetHash(int)@plt>
    0x22012f1: mov    rax,QWORD PTR [r14]
    0x22012f4: mov    esi,0x2
    0x22012f9: mov    rdi,r14
    0x22012fc: call   QWORD PTR [rax+0xe8]
    0x2201302: mov    rdi,rbx
    0x2201305: mov    rsi,rax
    0x2201308: call   1e0f500 <GameCore::Definition::Kind::SetKind(char const*)@plt>
    0x220130d: mov    rax,rbx
    0x2201310: add    rsp,0x8
    0x2201314: pop    rbx
    0x2201315: pop    r14
    0x2201317: ret
    0x2201318: mov    r14,rax
    0x220131b: mov    rdi,rbx
    0x220131e: call   1e79f60 <operator delete(void*)@plt>
    0x2201323: mov    rdi,r14
    0x2201326: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2201290);
}

// XP2 pending 0x2201330
const char * KindCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2201330: lea    rax,[rip+0xc3c612]        # 2e3d949 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7d29>
    0x2201337: ret
    */
    xp2::unimplemented(0x2201330);
}

// XP2 pending 0x2201340
const char * KindCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2201340: lea    rax,[rip+0xc3c61d]        # 2e3d964 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7d44>
    0x2201347: ret
    */
    xp2::unimplemented(0x2201340);
}

} // namespace xp2::GameCore::Definition
