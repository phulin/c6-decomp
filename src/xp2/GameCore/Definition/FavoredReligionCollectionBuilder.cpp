#include "xp2/GameCore/Definition/FavoredReligionCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f8820
GameCore::Definition::FavoredReligion * FavoredReligionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f8820: push   r14
    0x21f8822: push   rbx
    0x21f8823: push   rax
    0x21f8824: mov    rbx,rdi
    0x21f8827: mov    edi,0x40
    0x21f882c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f8831: mov    r14,rax
    0x21f8834: xorps  xmm0,xmm0
    0x21f8837: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21f883c: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f8841: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f8846: movaps XMMWORD PTR [r14],xmm0
    0x21f884a: mov    rdi,r14
    0x21f884d: call   1efafc0 <GameCore::Definition::FavoredReligion::FavoredReligion()@plt>
    0x21f8852: mov    rax,QWORD PTR [rbx]
    0x21f8855: xor    esi,esi
    0x21f8857: mov    rdi,rbx
    0x21f885a: call   QWORD PTR [rax+0xf8]
    0x21f8860: mov    rdi,r14
    0x21f8863: mov    esi,eax
    0x21f8865: call   1ed6540 <GameCore::Definition::FavoredReligion::SetDatabaseRowId(int)@plt>
    0x21f886a: mov    rax,QWORD PTR [rbx]
    0x21f886d: mov    esi,0x1
    0x21f8872: mov    rdi,rbx
    0x21f8875: call   QWORD PTR [rax+0xd0]
    0x21f887b: cmp    eax,0x5
    0x21f887e: jne    21f8887
    0x21f8880: xor    esi,esi
    0x21f8882: mov    rdi,r14
    0x21f8885: jmp    21f889e
    0x21f8887: mov    rax,QWORD PTR [rbx]
    0x21f888a: mov    esi,0x1
    0x21f888f: mov    rdi,rbx
    0x21f8892: call   QWORD PTR [rax+0xe8]
    0x21f8898: mov    rdi,r14
    0x21f889b: mov    rsi,rax
    0x21f889e: call   1fabfa0 <GameCore::Definition::FavoredReligion::SetCivilizationType(char const*)@plt>
    0x21f88a3: mov    rax,QWORD PTR [rbx]
    0x21f88a6: mov    esi,0x2
    0x21f88ab: mov    rdi,rbx
    0x21f88ae: call   QWORD PTR [rax+0xd0]
    0x21f88b4: cmp    eax,0x5
    0x21f88b7: jne    21f88c0
    0x21f88b9: xor    esi,esi
    0x21f88bb: mov    rdi,r14
    0x21f88be: jmp    21f88d7
    0x21f88c0: mov    rax,QWORD PTR [rbx]
    0x21f88c3: mov    esi,0x2
    0x21f88c8: mov    rdi,rbx
    0x21f88cb: call   QWORD PTR [rax+0xe8]
    0x21f88d1: mov    rdi,r14
    0x21f88d4: mov    rsi,rax
    0x21f88d7: call   1f75830 <GameCore::Definition::FavoredReligion::SetLeaderType(char const*)@plt>
    0x21f88dc: mov    rax,QWORD PTR [rbx]
    0x21f88df: mov    esi,0x3
    0x21f88e4: mov    rdi,rbx
    0x21f88e7: call   QWORD PTR [rax+0xe8]
    0x21f88ed: mov    rdi,r14
    0x21f88f0: mov    rsi,rax
    0x21f88f3: call   1f1ffb0 <GameCore::Definition::FavoredReligion::SetReligionType(char const*)@plt>
    0x21f88f8: mov    rax,r14
    0x21f88fb: add    rsp,0x8
    0x21f88ff: pop    rbx
    0x21f8900: pop    r14
    0x21f8902: ret
    0x21f8903: mov    rbx,rax
    0x21f8906: mov    rdi,r14
    0x21f8909: call   1e79f60 <operator delete(void*)@plt>
    0x21f890e: mov    rdi,rbx
    0x21f8911: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f8820);
}

// XP2 pending 0x21f8920
const char * FavoredReligionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f8920: lea    rax,[rip+0xc4220c]        # 2e3ab33 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4f13>
    0x21f8927: ret
    */
    xp2::unimplemented(0x21f8920);
}

// XP2 pending 0x21f8930
const char * FavoredReligionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f8930: lea    rax,[rip+0xc42222]        # 2e3ab59 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4f39>
    0x21f8937: ret
    */
    xp2::unimplemented(0x21f8930);
}

} // namespace xp2::GameCore::Definition
