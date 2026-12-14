#include "xp2/GameCore/Definition/StartingBoostedCivicCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2218580
GameCore::Definition::StartingBoostedCivic * StartingBoostedCivicCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2218580: push   r14
    0x2218582: push   rbx
    0x2218583: push   rax
    0x2218584: mov    r14,rdi
    0x2218587: mov    edi,0x38
    0x221858c: call   1e72570 <operator new(unsigned long)@plt>
    0x2218591: mov    rbx,rax
    0x2218594: xorps  xmm0,xmm0
    0x2218597: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221859b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221859f: movaps XMMWORD PTR [rbx],xmm0
    0x22185a2: mov    QWORD PTR [rbx+0x30],0x0
    0x22185aa: mov    rdi,rbx
    0x22185ad: call   1f27c10 <GameCore::Definition::StartingBoostedCivic::StartingBoostedCivic()@plt>
    0x22185b2: mov    rax,QWORD PTR [r14]
    0x22185b5: xor    esi,esi
    0x22185b7: mov    rdi,r14
    0x22185ba: call   QWORD PTR [rax+0xf8]
    0x22185c0: mov    rdi,rbx
    0x22185c3: mov    esi,eax
    0x22185c5: call   1e45d30 <GameCore::Definition::StartingBoostedCivic::SetDatabaseRowId(int)@plt>
    0x22185ca: mov    rax,QWORD PTR [r14]
    0x22185cd: mov    esi,0x1
    0x22185d2: mov    rdi,r14
    0x22185d5: call   QWORD PTR [rax+0xe8]
    0x22185db: mov    rdi,rbx
    0x22185de: mov    rsi,rax
    0x22185e1: call   1e62820 <GameCore::Definition::StartingBoostedCivic::SetCivic(char const*)@plt>
    0x22185e6: mov    rax,QWORD PTR [r14]
    0x22185e9: mov    esi,0x2
    0x22185ee: mov    rdi,r14
    0x22185f1: call   QWORD PTR [rax+0xe8]
    0x22185f7: mov    rdi,rbx
    0x22185fa: mov    rsi,rax
    0x22185fd: call   1e23e50 <GameCore::Definition::StartingBoostedCivic::SetEra(char const*)@plt>
    0x2218602: mov    rax,rbx
    0x2218605: add    rsp,0x8
    0x2218609: pop    rbx
    0x221860a: pop    r14
    0x221860c: ret
    0x221860d: mov    r14,rax
    0x2218610: mov    rdi,rbx
    0x2218613: call   1e79f60 <operator delete(void*)@plt>
    0x2218618: mov    rdi,r14
    0x221861b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2218580);
}

// XP2 pending 0x2218620
const char * StartingBoostedCivicCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2218620: lea    rax,[rip+0xc294ba]        # 2e41ae1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xbec1>
    0x2218627: ret
    */
    xp2::unimplemented(0x2218620);
}

// XP2 pending 0x2218630
const char * StartingBoostedCivicCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2218630: lea    rax,[rip+0xc294d5]        # 2e41b0c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xbeec>
    0x2218637: ret
    */
    xp2::unimplemented(0x2218630);
}

} // namespace xp2::GameCore::Definition
