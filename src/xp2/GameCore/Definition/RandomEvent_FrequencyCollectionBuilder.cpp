#include "xp2/GameCore/Definition/RandomEvent_FrequencyCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22092b0
GameCore::Definition::RandomEvent_Frequency * RandomEvent_FrequencyCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22092b0: push   r14
    0x22092b2: push   rbx
    0x22092b3: push   rax
    0x22092b4: mov    r14,rdi
    0x22092b7: mov    edi,0x38
    0x22092bc: call   1e72570 <operator new(unsigned long)@plt>
    0x22092c1: mov    rbx,rax
    0x22092c4: xorps  xmm0,xmm0
    0x22092c7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22092cb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22092cf: movaps XMMWORD PTR [rbx],xmm0
    0x22092d2: mov    QWORD PTR [rbx+0x30],0x0
    0x22092da: mov    rdi,rbx
    0x22092dd: call   1eb6120 <GameCore::Definition::RandomEvent_Frequency::RandomEvent_Frequency()@plt>
    0x22092e2: mov    rax,QWORD PTR [r14]
    0x22092e5: xor    esi,esi
    0x22092e7: mov    rdi,r14
    0x22092ea: call   QWORD PTR [rax+0xf8]
    0x22092f0: mov    rdi,rbx
    0x22092f3: mov    esi,eax
    0x22092f5: call   1f20ae0 <GameCore::Definition::RandomEvent_Frequency::SetDatabaseRowId(int)@plt>
    0x22092fa: mov    rax,QWORD PTR [r14]
    0x22092fd: mov    esi,0x1
    0x2209302: mov    rdi,r14
    0x2209305: call   QWORD PTR [rax+0x118]
    0x220930b: mov    rdi,rbx
    0x220930e: call   1e418e0 <GameCore::Definition::RandomEvent_Frequency::SetOccurrencesPerGame(float)@plt>
    0x2209313: mov    rax,QWORD PTR [r14]
    0x2209316: mov    esi,0x2
    0x220931b: mov    rdi,r14
    0x220931e: call   QWORD PTR [rax+0xe8]
    0x2209324: mov    rdi,rbx
    0x2209327: mov    rsi,rax
    0x220932a: call   1f8c8c0 <GameCore::Definition::RandomEvent_Frequency::SetRandomEventType(char const*)@plt>
    0x220932f: mov    rax,QWORD PTR [r14]
    0x2209332: mov    esi,0x3
    0x2209337: mov    rdi,r14
    0x220933a: call   QWORD PTR [rax+0xe8]
    0x2209340: mov    rdi,rbx
    0x2209343: mov    rsi,rax
    0x2209346: call   1e4bdc0 <GameCore::Definition::RandomEvent_Frequency::SetRealismSettingType(char const*)@plt>
    0x220934b: mov    rax,rbx
    0x220934e: add    rsp,0x8
    0x2209352: pop    rbx
    0x2209353: pop    r14
    0x2209355: ret
    0x2209356: mov    r14,rax
    0x2209359: mov    rdi,rbx
    0x220935c: call   1e79f60 <operator delete(void*)@plt>
    0x2209361: mov    rdi,r14
    0x2209364: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22092b0);
}

// XP2 pending 0x2209370
const char * RandomEvent_FrequencyCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2209370: lea    rax,[rip+0xc36cce]        # 2e40045 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa425>
    0x2209377: ret
    */
    xp2::unimplemented(0x2209370);
}

// XP2 pending 0x2209380
const char * RandomEvent_FrequencyCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2209380: lea    rax,[rip+0xc36ceb]        # 2e40072 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa452>
    0x2209387: ret
    */
    xp2::unimplemented(0x2209380);
}

} // namespace xp2::GameCore::Definition
