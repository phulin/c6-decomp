#include "xp2/GameCore/Definition/BarbarianTribeNameCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21ea2b0
GameCore::Definition::BarbarianTribeName * BarbarianTribeNameCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21ea2b0: push   r15
    0x21ea2b2: push   r14
    0x21ea2b4: push   rbx
    0x21ea2b5: sub    rsp,0x10
    0x21ea2b9: mov    rbx,rdi
    0x21ea2bc: mov    edi,0xa0
    0x21ea2c1: call   1e72570 <operator new(unsigned long)@plt>
    0x21ea2c6: mov    r14,rax
    0x21ea2c9: xorps  xmm0,xmm0
    0x21ea2cc: movaps XMMWORD PTR [r14+0x90],xmm0
    0x21ea2d4: movaps XMMWORD PTR [r14+0x80],xmm0
    0x21ea2dc: movaps XMMWORD PTR [r14+0x70],xmm0
    0x21ea2e1: movaps XMMWORD PTR [r14+0x60],xmm0
    0x21ea2e6: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21ea2eb: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21ea2f0: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21ea2f5: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21ea2fa: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21ea2ff: movaps XMMWORD PTR [r14],xmm0
    0x21ea303: mov    rdi,r14
    0x21ea306: call   1e9e3a0 <GameCore::Definition::BarbarianTribeName::BarbarianTribeName()@plt>
    0x21ea30b: mov    rax,QWORD PTR [rbx]
    0x21ea30e: xor    esi,esi
    0x21ea310: mov    rdi,rbx
    0x21ea313: call   QWORD PTR [rax+0xf8]
    0x21ea319: mov    rdi,r14
    0x21ea31c: mov    esi,eax
    0x21ea31e: call   1e72bb0 <GameCore::Definition::BarbarianTribeName::SetDatabaseRowId(int)@plt>
    0x21ea323: mov    rax,QWORD PTR [rbx]
    0x21ea326: mov    esi,0x1
    0x21ea32b: mov    rdi,rbx
    0x21ea32e: call   QWORD PTR [rax+0xd0]
    0x21ea334: cmp    eax,0x5
    0x21ea337: jne    21ea353
    0x21ea339: mov    QWORD PTR [rsp],0x0
    0x21ea341: lea    r15,[rsp+0x8]
    0x21ea346: mov    rsi,rsp
    0x21ea349: mov    rdi,r15
    0x21ea34c: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21ea351: jmp    21ea377
    0x21ea353: mov    rax,QWORD PTR [rbx]
    0x21ea356: mov    esi,0x1
    0x21ea35b: mov    rdi,rbx
    0x21ea35e: call   QWORD PTR [rax+0xf8]
    0x21ea364: mov    DWORD PTR [rsp],eax
    0x21ea367: lea    r15,[rsp+0x8]
    0x21ea36c: mov    rsi,rsp
    0x21ea36f: mov    rdi,r15
    0x21ea372: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21ea377: mov    rdi,r14
    0x21ea37a: mov    rsi,r15
    0x21ea37d: call   1ea0610 <GameCore::Definition::BarbarianTribeName::SetNumMilitary(GameCore::Optional<int> const&)@plt>
    0x21ea382: mov    rax,QWORD PTR [rbx]
    0x21ea385: mov    esi,0x2
    0x21ea38a: mov    rdi,rbx
    0x21ea38d: call   QWORD PTR [rax+0xd0]
    0x21ea393: cmp    eax,0x5
    0x21ea396: jne    21ea3b2
    0x21ea398: mov    QWORD PTR [rsp],0x0
    0x21ea3a0: lea    r15,[rsp+0x8]
    0x21ea3a5: mov    rsi,rsp
    0x21ea3a8: mov    rdi,r15
    0x21ea3ab: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21ea3b0: jmp    21ea3d6
    0x21ea3b2: mov    rax,QWORD PTR [rbx]
    0x21ea3b5: mov    esi,0x2
    0x21ea3ba: mov    rdi,rbx
    0x21ea3bd: call   QWORD PTR [rax+0xf8]
    0x21ea3c3: mov    DWORD PTR [rsp],eax
    0x21ea3c6: lea    r15,[rsp+0x8]
    0x21ea3cb: mov    rsi,rsp
    0x21ea3ce: mov    rdi,r15
    0x21ea3d1: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21ea3d6: mov    rdi,r14
    0x21ea3d9: mov    rsi,r15
    0x21ea3dc: call   1e61d60 <GameCore::Definition::BarbarianTribeName::SetNumScouts(GameCore::Optional<int> const&)@plt>
    0x21ea3e1: mov    rax,QWORD PTR [rbx]
    0x21ea3e4: mov    esi,0x3
    0x21ea3e9: mov    rdi,rbx
    0x21ea3ec: call   QWORD PTR [rax+0xd0]
    0x21ea3f2: cmp    eax,0x5
    0x21ea3f5: jne    21ea411
    0x21ea3f7: mov    QWORD PTR [rsp],0x0
    0x21ea3ff: lea    r15,[rsp+0x8]
    0x21ea404: mov    rsi,rsp
    0x21ea407: mov    rdi,r15
    0x21ea40a: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21ea40f: jmp    21ea435
    0x21ea411: mov    rax,QWORD PTR [rbx]
    0x21ea414: mov    esi,0x3
    0x21ea419: mov    rdi,rbx
    0x21ea41c: call   QWORD PTR [rax+0xf8]
    0x21ea422: mov    DWORD PTR [rsp],eax
    0x21ea425: lea    r15,[rsp+0x8]
    0x21ea42a: mov    rsi,rsp
    0x21ea42d: mov    rdi,r15
    0x21ea430: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21ea435: mov    rdi,r14
    0x21ea438: mov    rsi,r15
    0x21ea43b: call   1e83970 <GameCore::Definition::BarbarianTribeName::SetPercentRangedUnits(GameCore::Optional<int> const&)@plt>
    0x21ea440: mov    rax,QWORD PTR [rbx]
    0x21ea443: mov    esi,0x4
    0x21ea448: mov    rdi,rbx
    0x21ea44b: call   QWORD PTR [rax+0xd0]
    0x21ea451: cmp    eax,0x5
    0x21ea454: jne    21ea45d
    0x21ea456: xor    esi,esi
    0x21ea458: mov    rdi,r14
    0x21ea45b: jmp    21ea474
    0x21ea45d: mov    rax,QWORD PTR [rbx]
    0x21ea460: mov    esi,0x4
    0x21ea465: mov    rdi,rbx
    0x21ea468: call   QWORD PTR [rax+0xe8]
    0x21ea46e: mov    rdi,r14
    0x21ea471: mov    rsi,rax
    0x21ea474: call   1f26f00 <GameCore::Definition::BarbarianTribeName::SetRaidingBehaviorTree(char const*)@plt>
    0x21ea479: mov    rax,QWORD PTR [rbx]
    0x21ea47c: mov    esi,0x5
    0x21ea481: mov    rdi,rbx
    0x21ea484: call   QWORD PTR [rax+0xd0]
    0x21ea48a: cmp    eax,0x5
    0x21ea48d: jne    21ea4a9
    0x21ea48f: mov    QWORD PTR [rsp],0x0
    0x21ea497: lea    r15,[rsp+0x8]
    0x21ea49c: mov    rsi,rsp
    0x21ea49f: mov    rdi,r15
    0x21ea4a2: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21ea4a7: jmp    21ea4cd
    0x21ea4a9: mov    rax,QWORD PTR [rbx]
    0x21ea4ac: mov    esi,0x5
    0x21ea4b1: mov    rdi,rbx
    0x21ea4b4: call   QWORD PTR [rax+0xf8]
    0x21ea4ba: mov    DWORD PTR [rsp],eax
    0x21ea4bd: lea    r15,[rsp+0x8]
    0x21ea4c2: mov    rsi,rsp
    0x21ea4c5: mov    rdi,r15
    0x21ea4c8: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21ea4cd: mov    rdi,r14
    0x21ea4d0: mov    rsi,r15
    0x21ea4d3: call   1e88870 <GameCore::Definition::BarbarianTribeName::SetRaidingBoldness(GameCore::Optional<int> const&)@plt>
    0x21ea4d8: mov    rax,QWORD PTR [rbx]
    0x21ea4db: mov    esi,0x6
    0x21ea4e0: mov    rdi,rbx
    0x21ea4e3: call   QWORD PTR [rax+0xd0]
    0x21ea4e9: cmp    eax,0x5
    0x21ea4ec: jne    21ea4f5
    0x21ea4ee: xor    esi,esi
    0x21ea4f0: mov    rdi,r14
    0x21ea4f3: jmp    21ea50c
    0x21ea4f5: mov    rax,QWORD PTR [rbx]
    0x21ea4f8: mov    esi,0x6
    0x21ea4fd: mov    rdi,rbx
    0x21ea500: call   QWORD PTR [rax+0xe8]
    0x21ea506: mov    rdi,r14
    0x21ea509: mov    rsi,rax
    0x21ea50c: call   1f061a0 <GameCore::Definition::BarbarianTribeName::SetScoutingBehaviorTree(char const*)@plt>
    0x21ea511: mov    rax,QWORD PTR [rbx]
    0x21ea514: mov    esi,0x7
    0x21ea519: mov    rdi,rbx
    0x21ea51c: call   QWORD PTR [rax+0xe8]
    0x21ea522: mov    rdi,r14
    0x21ea525: mov    rsi,rax
    0x21ea528: call   1f86b40 <GameCore::Definition::BarbarianTribeName::SetTribeDisplayName(char const*)@plt>
    0x21ea52d: mov    rax,QWORD PTR [rbx]
    0x21ea530: mov    esi,0x8
    0x21ea535: mov    rdi,rbx
    0x21ea538: call   QWORD PTR [rax+0xe8]
    0x21ea53e: mov    rdi,r14
    0x21ea541: mov    rsi,rax
    0x21ea544: call   1f659c0 <GameCore::Definition::BarbarianTribeName::SetTribeNameType(char const*)@plt>
    0x21ea549: mov    rax,QWORD PTR [rbx]
    0x21ea54c: mov    esi,0x9
    0x21ea551: mov    rdi,rbx
    0x21ea554: call   QWORD PTR [rax+0xe8]
    0x21ea55a: mov    rdi,r14
    0x21ea55d: mov    rsi,rax
    0x21ea560: call   1f38cf0 <GameCore::Definition::BarbarianTribeName::SetTribeType(char const*)@plt>
    0x21ea565: mov    rax,QWORD PTR [rbx]
    0x21ea568: mov    esi,0xa
    0x21ea56d: mov    rdi,rbx
    0x21ea570: call   QWORD PTR [rax+0xd0]
    0x21ea576: cmp    eax,0x5
    0x21ea579: jne    21ea595
    0x21ea57b: mov    QWORD PTR [rsp],0x0
    0x21ea583: lea    rbx,[rsp+0x8]
    0x21ea588: mov    rsi,rsp
    0x21ea58b: mov    rdi,rbx
    0x21ea58e: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21ea593: jmp    21ea5b9
    0x21ea595: mov    rax,QWORD PTR [rbx]
    0x21ea598: mov    esi,0xa
    0x21ea59d: mov    rdi,rbx
    0x21ea5a0: call   QWORD PTR [rax+0xf8]
    0x21ea5a6: mov    DWORD PTR [rsp],eax
    0x21ea5a9: lea    rbx,[rsp+0x8]
    0x21ea5ae: mov    rsi,rsp
    0x21ea5b1: mov    rdi,rbx
    0x21ea5b4: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21ea5b9: mov    rdi,r14
    0x21ea5bc: mov    rsi,rbx
    0x21ea5bf: call   1e12420 <GameCore::Definition::BarbarianTribeName::SetTurnsToWarriorSpawn(GameCore::Optional<int> const&)@plt>
    0x21ea5c4: mov    rax,r14
    0x21ea5c7: add    rsp,0x10
    0x21ea5cb: pop    rbx
    0x21ea5cc: pop    r14
    0x21ea5ce: pop    r15
    0x21ea5d0: ret
    0x21ea5d1: mov    rbx,rax
    0x21ea5d4: mov    rdi,r14
    0x21ea5d7: call   1e79f60 <operator delete(void*)@plt>
    0x21ea5dc: mov    rdi,rbx
    0x21ea5df: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21ea2b0);
}

// XP2 pending 0x21ea5f0
const char * BarbarianTribeNameCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21ea5f0: lea    rax,[rip+0xc4c283]        # 2e3687a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc5a>
    0x21ea5f7: ret
    */
    xp2::unimplemented(0x21ea5f0);
}

// XP2 pending 0x21ea600
const char * BarbarianTribeNameCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ea600: lea    rax,[rip+0xc4c29c]        # 2e368a3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc83>
    0x21ea607: ret
    */
    xp2::unimplemented(0x21ea600);
}

} // namespace xp2::GameCore::Definition
