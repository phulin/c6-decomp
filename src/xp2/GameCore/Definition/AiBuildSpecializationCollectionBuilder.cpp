#include "xp2/GameCore/Definition/AiBuildSpecializationCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21e85b0
GameCore::Definition::AiBuildSpecialization * AiBuildSpecializationCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21e85b0: push   r14
    0x21e85b2: push   rbx
    0x21e85b3: push   rax
    0x21e85b4: mov    rbx,rdi
    0x21e85b7: mov    edi,0x58
    0x21e85bc: call   1e72570 <operator new(unsigned long)@plt>
    0x21e85c1: mov    r14,rax
    0x21e85c4: xorps  xmm0,xmm0
    0x21e85c7: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21e85cc: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21e85d1: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21e85d6: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21e85db: movaps XMMWORD PTR [r14],xmm0
    0x21e85df: mov    QWORD PTR [r14+0x50],0x0
    0x21e85e7: mov    rdi,r14
    0x21e85ea: call   1eadd80 <GameCore::Definition::AiBuildSpecialization::AiBuildSpecialization()@plt>
    0x21e85ef: mov    rax,QWORD PTR [rbx]
    0x21e85f2: xor    esi,esi
    0x21e85f4: mov    rdi,rbx
    0x21e85f7: call   QWORD PTR [rax+0xf8]
    0x21e85fd: mov    rdi,r14
    0x21e8600: mov    esi,eax
    0x21e8602: call   1facc80 <GameCore::Definition::AiBuildSpecialization::SetDatabaseRowId(int)@plt>
    0x21e8607: mov    rax,QWORD PTR [rbx]
    0x21e860a: mov    esi,0x1
    0x21e860f: mov    rdi,rbx
    0x21e8612: call   QWORD PTR [rax+0xd0]
    0x21e8618: cmp    eax,0x5
    0x21e861b: jne    21e8624
    0x21e861d: xor    esi,esi
    0x21e861f: mov    rdi,r14
    0x21e8622: jmp    21e863b
    0x21e8624: mov    rax,QWORD PTR [rbx]
    0x21e8627: mov    esi,0x1
    0x21e862c: mov    rdi,rbx
    0x21e862f: call   QWORD PTR [rax+0xe8]
    0x21e8635: mov    rdi,r14
    0x21e8638: mov    rsi,rax
    0x21e863b: call   1ef0e90 <GameCore::Definition::AiBuildSpecialization::SetBuildingYield(char const*)@plt>
    0x21e8640: mov    rax,QWORD PTR [rbx]
    0x21e8643: mov    esi,0x2
    0x21e8648: mov    rdi,rbx
    0x21e864b: call   QWORD PTR [rax+0xf0]
    0x21e8651: movzx  esi,al
    0x21e8654: mov    rdi,r14
    0x21e8657: call   1eeef60 <GameCore::Definition::AiBuildSpecialization::SetIsIncludeDefense(bool)@plt>
    0x21e865c: mov    rax,QWORD PTR [rbx]
    0x21e865f: mov    esi,0x3
    0x21e8664: mov    rdi,rbx
    0x21e8667: call   QWORD PTR [rax+0xf0]
    0x21e866d: movzx  esi,al
    0x21e8670: mov    rdi,r14
    0x21e8673: call   1e66020 <GameCore::Definition::AiBuildSpecialization::SetIsIncludeMilitaryUnits(bool)@plt>
    0x21e8678: mov    rax,QWORD PTR [rbx]
    0x21e867b: mov    esi,0x4
    0x21e8680: mov    rdi,rbx
    0x21e8683: call   QWORD PTR [rax+0xf0]
    0x21e8689: movzx  esi,al
    0x21e868c: mov    rdi,r14
    0x21e868f: call   1f76b80 <GameCore::Definition::AiBuildSpecialization::SetIsIncludePopulation(bool)@plt>
    0x21e8694: mov    rax,QWORD PTR [rbx]
    0x21e8697: mov    esi,0x5
    0x21e869c: mov    rdi,rbx
    0x21e869f: call   QWORD PTR [rax+0xf0]
    0x21e86a5: movzx  esi,al
    0x21e86a8: mov    rdi,r14
    0x21e86ab: call   1f08b50 <GameCore::Definition::AiBuildSpecialization::SetIsIncludeTradeUnits(bool)@plt>
    0x21e86b0: mov    rax,QWORD PTR [rbx]
    0x21e86b3: mov    esi,0x6
    0x21e86b8: mov    rdi,rbx
    0x21e86bb: call   QWORD PTR [rax+0xe8]
    0x21e86c1: mov    rdi,r14
    0x21e86c4: mov    rsi,rax
    0x21e86c7: call   1e8a610 <GameCore::Definition::AiBuildSpecialization::SetPrioritizationYield(char const*)@plt>
    0x21e86cc: mov    rax,QWORD PTR [rbx]
    0x21e86cf: mov    esi,0x7
    0x21e86d4: mov    rdi,rbx
    0x21e86d7: call   QWORD PTR [rax+0xf8]
    0x21e86dd: mov    rdi,r14
    0x21e86e0: mov    esi,eax
    0x21e86e2: call   1f8c0a0 <GameCore::Definition::AiBuildSpecialization::SetPriorityOffset(int)@plt>
    0x21e86e7: mov    rax,QWORD PTR [rbx]
    0x21e86ea: mov    esi,0x8
    0x21e86ef: mov    rdi,rbx
    0x21e86f2: call   QWORD PTR [rax+0xe8]
    0x21e86f8: mov    rdi,r14
    0x21e86fb: mov    rsi,rax
    0x21e86fe: call   1e53420 <GameCore::Definition::AiBuildSpecialization::SetSpecializationType(char const*)@plt>
    0x21e8703: mov    rax,r14
    0x21e8706: add    rsp,0x8
    0x21e870a: pop    rbx
    0x21e870b: pop    r14
    0x21e870d: ret
    0x21e870e: mov    rbx,rax
    0x21e8711: mov    rdi,r14
    0x21e8714: call   1e79f60 <operator delete(void*)@plt>
    0x21e8719: mov    rdi,rbx
    0x21e871c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21e85b0);
}

// XP2 pending 0x21e8730
const char * AiBuildSpecializationCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21e8730: lea    rax,[rip+0xc4d98c]        # 2e360c3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4a3>
    0x21e8737: ret
    */
    xp2::unimplemented(0x21e8730);
}

// XP2 pending 0x21e8740
const char * AiBuildSpecializationCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21e8740: lea    rax,[rip+0xc4d9a8]        # 2e360ef <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4cf>
    0x21e8747: ret
    */
    xp2::unimplemented(0x21e8740);
}

} // namespace xp2::GameCore::Definition
