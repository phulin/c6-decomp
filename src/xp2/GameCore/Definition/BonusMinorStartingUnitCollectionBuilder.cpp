#include "xp2/GameCore/Definition/BonusMinorStartingUnitCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21eb3f0
GameCore::Definition::BonusMinorStartingUnit * BonusMinorStartingUnitCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21eb3f0: push   r14
    0x21eb3f2: push   rbx
    0x21eb3f3: push   rax
    0x21eb3f4: mov    rbx,rdi
    0x21eb3f7: mov    edi,0x70
    0x21eb3fc: call   1e72570 <operator new(unsigned long)@plt>
    0x21eb401: mov    r14,rax
    0x21eb404: xorps  xmm0,xmm0
    0x21eb407: movaps XMMWORD PTR [r14+0x60],xmm0
    0x21eb40c: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21eb411: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21eb416: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21eb41b: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21eb420: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21eb425: movaps XMMWORD PTR [r14],xmm0
    0x21eb429: mov    rdi,r14
    0x21eb42c: call   1e9b2b0 <GameCore::Definition::BonusMinorStartingUnit::BonusMinorStartingUnit()@plt>
    0x21eb431: mov    rax,QWORD PTR [rbx]
    0x21eb434: xor    esi,esi
    0x21eb436: mov    rdi,rbx
    0x21eb439: call   QWORD PTR [rax+0xf8]
    0x21eb43f: mov    rdi,r14
    0x21eb442: mov    esi,eax
    0x21eb444: call   1f5d2f0 <GameCore::Definition::BonusMinorStartingUnit::SetDatabaseRowId(int)@plt>
    0x21eb449: mov    rax,QWORD PTR [rbx]
    0x21eb44c: mov    esi,0x1
    0x21eb451: mov    rdi,rbx
    0x21eb454: call   QWORD PTR [rax+0x118]
    0x21eb45a: mov    rdi,r14
    0x21eb45d: call   1ed98f0 <GameCore::Definition::BonusMinorStartingUnit::SetDifficultyDelta(float)@plt>
    0x21eb462: mov    rax,QWORD PTR [rbx]
    0x21eb465: mov    esi,0x2
    0x21eb46a: mov    rdi,rbx
    0x21eb46d: call   QWORD PTR [rax+0xe8]
    0x21eb473: mov    rdi,r14
    0x21eb476: mov    rsi,rax
    0x21eb479: call   1f5d2d0 <GameCore::Definition::BonusMinorStartingUnit::SetDistrict(char const*)@plt>
    0x21eb47e: mov    rax,QWORD PTR [rbx]
    0x21eb481: mov    esi,0x3
    0x21eb486: mov    rdi,rbx
    0x21eb489: call   QWORD PTR [rax+0xe8]
    0x21eb48f: mov    rdi,r14
    0x21eb492: mov    rsi,rax
    0x21eb495: call   1f1e230 <GameCore::Definition::BonusMinorStartingUnit::SetEra(char const*)@plt>
    0x21eb49a: mov    rax,QWORD PTR [rbx]
    0x21eb49d: mov    esi,0x4
    0x21eb4a2: mov    rdi,rbx
    0x21eb4a5: call   QWORD PTR [rax+0xd0]
    0x21eb4ab: cmp    eax,0x5
    0x21eb4ae: jne    21eb4b7
    0x21eb4b0: xor    esi,esi
    0x21eb4b2: mov    rdi,r14
    0x21eb4b5: jmp    21eb4ce
    0x21eb4b7: mov    rax,QWORD PTR [rbx]
    0x21eb4ba: mov    esi,0x4
    0x21eb4bf: mov    rdi,rbx
    0x21eb4c2: call   QWORD PTR [rax+0xe8]
    0x21eb4c8: mov    rdi,r14
    0x21eb4cb: mov    rsi,rax
    0x21eb4ce: call   1e7b3e0 <GameCore::Definition::BonusMinorStartingUnit::SetMinDifficulty(char const*)@plt>
    0x21eb4d3: mov    rax,QWORD PTR [rbx]
    0x21eb4d6: mov    esi,0x5
    0x21eb4db: mov    rdi,rbx
    0x21eb4de: call   QWORD PTR [rax+0xf0]
    0x21eb4e4: movzx  esi,al
    0x21eb4e7: mov    rdi,r14
    0x21eb4ea: call   1f14710 <GameCore::Definition::BonusMinorStartingUnit::SetIsOnDistrictCreated(bool)@plt>
    0x21eb4ef: mov    rax,QWORD PTR [rbx]
    0x21eb4f2: mov    esi,0x6
    0x21eb4f7: mov    rdi,rbx
    0x21eb4fa: call   QWORD PTR [rax+0xf8]
    0x21eb500: mov    rdi,r14
    0x21eb503: mov    esi,eax
    0x21eb505: call   1e5b0a0 <GameCore::Definition::BonusMinorStartingUnit::SetQuantity(int)@plt>
    0x21eb50a: mov    rax,QWORD PTR [rbx]
    0x21eb50d: mov    esi,0x7
    0x21eb512: mov    rdi,rbx
    0x21eb515: call   QWORD PTR [rax+0xe8]
    0x21eb51b: mov    rdi,r14
    0x21eb51e: mov    rsi,rax
    0x21eb521: call   1e70e00 <GameCore::Definition::BonusMinorStartingUnit::SetUnit(char const*)@plt>
    0x21eb526: mov    rax,r14
    0x21eb529: add    rsp,0x8
    0x21eb52d: pop    rbx
    0x21eb52e: pop    r14
    0x21eb530: ret
    0x21eb531: mov    rbx,rax
    0x21eb534: mov    rdi,r14
    0x21eb537: call   1e79f60 <operator delete(void*)@plt>
    0x21eb53c: mov    rdi,rbx
    0x21eb53f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21eb3f0);
}

// XP2 pending 0x21eb550
const char * BonusMinorStartingUnitCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21eb550: lea    rax,[rip+0xc4b812]        # 2e36d69 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1149>
    0x21eb557: ret
    */
    xp2::unimplemented(0x21eb550);
}

// XP2 pending 0x21eb560
const char * BonusMinorStartingUnitCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21eb560: lea    rax,[rip+0xc4b82f]        # 2e36d96 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1176>
    0x21eb567: ret
    */
    xp2::unimplemented(0x21eb560);
}

} // namespace xp2::GameCore::Definition
