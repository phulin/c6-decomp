#include "xp2/GameCore/Definition/MapTemperatureCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2202270
GameCore::Definition::MapTemperature * MapTemperatureCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2202270: push   r15
    0x2202272: push   r14
    0x2202274: push   rbx
    0x2202275: sub    rsp,0x10
    0x2202279: mov    rbx,rdi
    0x220227c: mov    edi,0x48
    0x2202281: call   1e72570 <operator new(unsigned long)@plt>
    0x2202286: mov    r14,rax
    0x2202289: xorps  xmm0,xmm0
    0x220228c: movaps XMMWORD PTR [r14+0x30],xmm0
    0x2202291: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2202296: movaps XMMWORD PTR [r14+0x10],xmm0
    0x220229b: movaps XMMWORD PTR [r14],xmm0
    0x220229f: mov    QWORD PTR [r14+0x40],0x0
    0x22022a7: mov    rdi,r14
    0x22022aa: call   1f80500 <GameCore::Definition::MapTemperature::MapTemperature()@plt>
    0x22022af: mov    rax,QWORD PTR [rbx]
    0x22022b2: xor    esi,esi
    0x22022b4: mov    rdi,rbx
    0x22022b7: call   QWORD PTR [rax+0xf8]
    0x22022bd: mov    rdi,r14
    0x22022c0: mov    esi,eax
    0x22022c2: call   1e7de20 <GameCore::Definition::MapTemperature::SetDatabaseRowId(int)@plt>
    0x22022c7: mov    rax,QWORD PTR [rbx]
    0x22022ca: mov    esi,0x1
    0x22022cf: mov    rdi,rbx
    0x22022d2: call   QWORD PTR [rax+0xd0]
    0x22022d8: cmp    eax,0x5
    0x22022db: jne    22022f7
    0x22022dd: mov    QWORD PTR [rsp],0x0
    0x22022e5: lea    r15,[rsp+0x8]
    0x22022ea: mov    rsi,rsp
    0x22022ed: mov    rdi,r15
    0x22022f0: call   1e33100 <GameCore::Optional<float>::Optional(decltype(nullptr) const&)@plt>
    0x22022f5: jmp    220231d
    0x22022f7: mov    rax,QWORD PTR [rbx]
    0x22022fa: mov    esi,0x1
    0x22022ff: mov    rdi,rbx
    0x2202302: call   QWORD PTR [rax+0x118]
    0x2202308: movss  DWORD PTR [rsp],xmm0
    0x220230d: lea    r15,[rsp+0x8]
    0x2202312: mov    rsi,rsp
    0x2202315: mov    rdi,r15
    0x2202318: call   1f04080 <GameCore::Optional<float>::Optional(float const&)@plt>
    0x220231d: mov    rdi,r14
    0x2202320: mov    rsi,r15
    0x2202323: call   1e02b20 <GameCore::Definition::MapTemperature::SetAverageStartingTemperature(GameCore::Optional<float> const&)@plt>
    0x2202328: mov    rax,QWORD PTR [rbx]
    0x220232b: mov    esi,0x2
    0x2202330: mov    rdi,rbx
    0x2202333: call   QWORD PTR [rax+0xe8]
    0x2202339: mov    rdi,r14
    0x220233c: mov    rsi,rax
    0x220233f: call   1f56d50 <GameCore::Definition::MapTemperature::SetDescription(char const*)@plt>
    0x2202344: mov    rax,QWORD PTR [rbx]
    0x2202347: mov    esi,0x3
    0x220234c: mov    rdi,rbx
    0x220234f: call   QWORD PTR [rax+0xe8]
    0x2202355: mov    rdi,r14
    0x2202358: mov    rsi,rax
    0x220235b: call   1e47f70 <GameCore::Definition::MapTemperature::SetMapTemperatureType(char const*)@plt>
    0x2202360: mov    rax,QWORD PTR [rbx]
    0x2202363: mov    esi,0x4
    0x2202368: mov    rdi,rbx
    0x220236b: call   QWORD PTR [rax+0xe8]
    0x2202371: mov    rdi,r14
    0x2202374: mov    rsi,rax
    0x2202377: call   1f9b1e0 <GameCore::Definition::MapTemperature::SetName(char const*)@plt>
    0x220237c: mov    rax,QWORD PTR [rbx]
    0x220237f: mov    esi,0x5
    0x2202384: mov    rdi,rbx
    0x2202387: call   QWORD PTR [rax+0xd0]
    0x220238d: cmp    eax,0x5
    0x2202390: jne    22023ac
    0x2202392: mov    QWORD PTR [rsp],0x0
    0x220239a: lea    rbx,[rsp+0x8]
    0x220239f: mov    rsi,rsp
    0x22023a2: mov    rdi,rbx
    0x22023a5: call   1e33100 <GameCore::Optional<float>::Optional(decltype(nullptr) const&)@plt>
    0x22023aa: jmp    22023d2
    0x22023ac: mov    rax,QWORD PTR [rbx]
    0x22023af: mov    esi,0x5
    0x22023b4: mov    rdi,rbx
    0x22023b7: call   QWORD PTR [rax+0x118]
    0x22023bd: movss  DWORD PTR [rsp],xmm0
    0x22023c2: lea    rbx,[rsp+0x8]
    0x22023c7: mov    rsi,rsp
    0x22023ca: mov    rdi,rbx
    0x22023cd: call   1f04080 <GameCore::Optional<float>::Optional(float const&)@plt>
    0x22023d2: mov    rdi,r14
    0x22023d5: mov    rsi,rbx
    0x22023d8: call   1e97c20 <GameCore::Definition::MapTemperature::SetScale(GameCore::Optional<float> const&)@plt>
    0x22023dd: mov    rax,r14
    0x22023e0: add    rsp,0x10
    0x22023e4: pop    rbx
    0x22023e5: pop    r14
    0x22023e7: pop    r15
    0x22023e9: ret
    0x22023ea: mov    rbx,rax
    0x22023ed: mov    rdi,r14
    0x22023f0: call   1e79f60 <operator delete(void*)@plt>
    0x22023f5: mov    rdi,rbx
    0x22023f8: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2202270);
}

// XP2 pending 0x2202400
const char * MapTemperatureCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2202400: lea    rax,[rip+0xc3ba1e]        # 2e3de25 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8205>
    0x2202407: ret
    */
    xp2::unimplemented(0x2202400);
}

// XP2 pending 0x2202410
const char * MapTemperatureCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2202410: lea    rax,[rip+0xc3ba33]        # 2e3de4a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x822a>
    0x2202417: ret
    */
    xp2::unimplemented(0x2202410);
}

} // namespace xp2::GameCore::Definition
