#include "xp2/GameCore/WorldBuilder/Mod/MetaData.hpp"

namespace xp2::GameCore::WorldBuilder::Mod {

// XP2 pending 0x2d67390
MetaData::MetaData() {
    /* XP2 assembly
    0x2d67390: push   rbp
    0x2d67391: push   r15
    0x2d67393: push   r14
    0x2d67395: push   r13
    0x2d67397: push   r12
    0x2d67399: push   rbx
    0x2d6739a: push   rax
    0x2d6739b: mov    rbx,rdi
    0x2d6739e: call   1f4a720 <GameCore::WorldBuilder::Mod::CommonData::CommonData()@plt>
    0x2d673a3: mov    DWORD PTR [rbx+0x14],0x1
    0x2d673aa: lea    rdi,[rbx+0x18]
    0x2d673ae: mov    QWORD PTR [rsp],rdi
    0x2d673b2: call   1f12bf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT()@plt>
    0x2d673b7: lea    r15,[rbx+0x20]
    0x2d673bb: mov    rdi,r15
    0x2d673be: call   1f12bf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT()@plt>
    0x2d673c3: lea    r12,[rbx+0x28]
    0x2d673c7: mov    rdi,r12
    0x2d673ca: call   1f12bf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT()@plt>
    0x2d673cf: lea    rbp,[rbx+0x30]
    0x2d673d3: mov    rdi,rbp
    0x2d673d6: call   1f12bf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT()@plt>
    0x2d673db: lea    r13,[rbx+0x38]
    0x2d673df: mov    rdi,r13
    0x2d673e2: call   1f12bf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT()@plt>
    0x2d673e7: lea    r14,[rbx+0x40]
    0x2d673eb: mov    rdi,r14
    0x2d673ee: call   1f12bf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT()@plt>
    0x2d673f3: mov    rdi,rbx
    0x2d673f6: call   1f38810 <GameCore::WorldBuilder::Mod::MetaData::Clear()@plt>
    0x2d673fb: add    rsp,0x8
    0x2d673ff: pop    rbx
    0x2d67400: pop    r12
    0x2d67402: pop    r13
    0x2d67404: pop    r14
    0x2d67406: pop    r15
    0x2d67408: pop    rbp
    0x2d67409: ret
    0x2d6740a: mov    rbx,rax
    0x2d6740d: mov    rdi,r14
    0x2d67410: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d67415: jmp    2d6741a
    0x2d67417: mov    rbx,rax
    0x2d6741a: mov    rdi,r13
    0x2d6741d: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d67422: jmp    2d67427
    0x2d67424: mov    rbx,rax
    0x2d67427: mov    rdi,rbp
    0x2d6742a: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d6742f: jmp    2d67434
    0x2d67431: mov    rbx,rax
    0x2d67434: mov    rdi,r12
    0x2d67437: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d6743c: jmp    2d67441
    0x2d6743e: mov    rbx,rax
    0x2d67441: mov    rdi,r15
    0x2d67444: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d67449: mov    rdi,QWORD PTR [rsp]
    0x2d6744d: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d67452: mov    rdi,rbx
    0x2d67455: call   1f76d40 <_Unwind_Resume@plt>
    0x2d6745a: mov    rbx,rax
    0x2d6745d: jmp    2d67449
    */
    xp2::unimplemented(0x2d67390);
}

// XP2 pending 0x2d67460
void MetaData::Clear() {
    /* XP2 assembly
    0x2d67460: push   rbx
    0x2d67461: mov    rbx,rdi
    0x2d67464: mov    DWORD PTR [rbx+0x14],0x1
    0x2d6746b: lea    rdi,[rbx+0x4]
    0x2d6746f: call   1e43730 <Platform::ClearGUID(Types::guid_t&)@plt>
    0x2d67474: lea    rdi,[rbx+0x18]
    0x2d67478: lea    rsi,[rip+0x224103]        # 2f8b582 <typeinfo name for GameCore::WorldBuilder::Map::PlotFeatureHandler+0x32>
    0x2d6747f: call   1ede330 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::operator=(char const*)@plt>
    0x2d67484: lea    rdi,[rbx+0x20]
    0x2d67488: call   1e44cf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::Empty()@plt>
    0x2d6748d: lea    rdi,[rbx+0x28]
    0x2d67491: call   1e44cf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::Empty()@plt>
    0x2d67496: lea    rdi,[rbx+0x30]
    0x2d6749a: call   1e44cf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::Empty()@plt>
    0x2d6749f: lea    rdi,[rbx+0x38]
    0x2d674a3: call   1e44cf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::Empty()@plt>
    0x2d674a8: add    rbx,0x40
    0x2d674ac: mov    rdi,rbx
    0x2d674af: pop    rbx
    0x2d674b0: jmp    1e44cf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::Empty()@plt>
    */
    xp2::unimplemented(0x2d67460);
}

// XP2 pending 0x2d674c0
void MetaData::SetID(const Types::GUID & kGUID) {
    /* XP2 assembly
    0x2d674c0: push   r14
    0x2d674c2: push   rbx
    0x2d674c3: push   rax
    0x2d674c4: mov    r14,rsi
    0x2d674c7: mov    rbx,rdi
    0x2d674ca: mov    rdi,QWORD PTR [rbx+0x4]
    0x2d674ce: mov    rsi,QWORD PTR [rbx+0xc]
    0x2d674d2: mov    rdx,QWORD PTR [r14]
    0x2d674d5: mov    rcx,QWORD PTR [r14+0x8]
    0x2d674d9: call   1e2b610 <Types::operator!=(Types::guid_t, Types::guid_t)@plt>
    0x2d674de: test   al,al
    0x2d674e0: je     2d67501
    0x2d674e2: lea    rax,[rbx+0x4]
    0x2d674e6: movups xmm0,XMMWORD PTR [r14]
    0x2d674ea: movups XMMWORD PTR [rax],xmm0
    0x2d674ed: mov    esi,0x1
    0x2d674f2: mov    rdi,rbx
    0x2d674f5: add    rsp,0x8
    0x2d674f9: pop    rbx
    0x2d674fa: pop    r14
    0x2d674fc: jmp    1eac660 <GameCore::WorldBuilder::Mod::CommonData::SetDirty(bool)@plt>
    0x2d67501: add    rsp,0x8
    0x2d67505: pop    rbx
    0x2d67506: pop    r14
    0x2d67508: ret
    */
    xp2::unimplemented(0x2d674c0);
}

// XP2 pending 0x2d67510
void MetaData::SetVersion(unsigned int uiVersion) {
    /* XP2 assembly
    0x2d67510: cmp    DWORD PTR [rdi+0x14],esi
    0x2d67513: jne    2d67516
    0x2d67515: ret
    0x2d67516: mov    DWORD PTR [rdi+0x14],esi
    0x2d67519: mov    esi,0x1
    0x2d6751e: jmp    1eac660 <GameCore::WorldBuilder::Mod::CommonData::SetDirty(bool)@plt>
    */
    xp2::unimplemented(0x2d67510);
}

// XP2 pending 0x2d67530
void MetaData::SetType(const char * pszType) {
    /* XP2 assembly
    0x2d67530: mov    rax,rsi
    0x2d67533: lea    rsi,[rdi+0x18]
    0x2d67537: mov    rdx,rax
    0x2d6753a: jmp    1f14f50 <GameCore::WorldBuilder::Mod::CommonData::SetString(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&, char const*)@plt>
    */
    xp2::unimplemented(0x2d67530);
}

// XP2 pending 0x2d67540
void MetaData::SetTitle(const char * pszTitle) {
    /* XP2 assembly
    0x2d67540: mov    rax,rsi
    0x2d67543: lea    rsi,[rdi+0x20]
    0x2d67547: mov    rdx,rax
    0x2d6754a: jmp    1f14f50 <GameCore::WorldBuilder::Mod::CommonData::SetString(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&, char const*)@plt>
    */
    xp2::unimplemented(0x2d67540);
}

// XP2 pending 0x2d67550
void MetaData::SetTeaser(const char * pszTeaser) {
    /* XP2 assembly
    0x2d67550: mov    rax,rsi
    0x2d67553: lea    rsi,[rdi+0x28]
    0x2d67557: mov    rdx,rax
    0x2d6755a: jmp    1f14f50 <GameCore::WorldBuilder::Mod::CommonData::SetString(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&, char const*)@plt>
    */
    xp2::unimplemented(0x2d67550);
}

// XP2 pending 0x2d67560
void MetaData::SetDescription(const char * pszDescription) {
    /* XP2 assembly
    0x2d67560: mov    rax,rsi
    0x2d67563: lea    rsi,[rdi+0x30]
    0x2d67567: mov    rdx,rax
    0x2d6756a: jmp    1f14f50 <GameCore::WorldBuilder::Mod::CommonData::SetString(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&, char const*)@plt>
    */
    xp2::unimplemented(0x2d67560);
}

// XP2 pending 0x2d67570
void MetaData::SetAuthors(const char * pszAuthors) {
    /* XP2 assembly
    0x2d67570: mov    rax,rsi
    0x2d67573: lea    rsi,[rdi+0x38]
    0x2d67577: mov    rdx,rax
    0x2d6757a: jmp    1f14f50 <GameCore::WorldBuilder::Mod::CommonData::SetString(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&, char const*)@plt>
    */
    xp2::unimplemented(0x2d67570);
}

// XP2 pending 0x2d67580
void MetaData::SetSpecialThanks(const char * pszSpecialThanks) {
    /* XP2 assembly
    0x2d67580: mov    rax,rsi
    0x2d67583: lea    rsi,[rdi+0x40]
    0x2d67587: mov    rdx,rax
    0x2d6758a: jmp    1f14f50 <GameCore::WorldBuilder::Mod::CommonData::SetString(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&, char const*)@plt>
    */
    xp2::unimplemented(0x2d67580);
}

// XP2 pending 0x2d68360
MetaData::~MetaData() {
    /* XP2 assembly
    0x2d68360: push   rbx
    0x2d68361: mov    rbx,rdi
    0x2d68364: lea    rdi,[rbx+0x40]
    0x2d68368: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d6836d: lea    rdi,[rbx+0x38]
    0x2d68371: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d68376: lea    rdi,[rbx+0x30]
    0x2d6837a: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d6837f: lea    rdi,[rbx+0x28]
    0x2d68383: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d68388: lea    rdi,[rbx+0x20]
    0x2d6838c: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d68391: add    rbx,0x18
    0x2d68395: mov    rdi,rbx
    0x2d68398: pop    rbx
    0x2d68399: jmp    1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    */
    xp2::unimplemented(0x2d68360);
}

// XP2 pending 0x2d69ab0
Types::GUID MetaData::GetID() const {
    /* XP2 assembly
    0x2d69ab0: mov    rax,QWORD PTR [rdi+0x4]
    0x2d69ab4: mov    rdx,QWORD PTR [rdi+0xc]
    0x2d69ab8: ret
    */
    xp2::unimplemented(0x2d69ab0);
}

// XP2 pending 0x2d69ac0
unsigned int MetaData::GetVersion() const {
    /* XP2 assembly
    0x2d69ac0: mov    eax,DWORD PTR [rdi+0x14]
    0x2d69ac3: ret
    */
    xp2::unimplemented(0x2d69ac0);
}

// XP2 pending 0x2d69ad0
const String::BasicU8 & MetaData::GetTitle() const {
    /* XP2 assembly
    0x2d69ad0: lea    rax,[rdi+0x20]
    0x2d69ad4: ret
    */
    xp2::unimplemented(0x2d69ad0);
}

// XP2 pending 0x2d69ae0
const String::BasicU8 & MetaData::GetType() const {
    /* XP2 assembly
    0x2d69ae0: lea    rax,[rdi+0x18]
    0x2d69ae4: ret
    */
    xp2::unimplemented(0x2d69ae0);
}

// XP2 pending 0x2d69af0
const String::BasicU8 & MetaData::GetTeaser() const {
    /* XP2 assembly
    0x2d69af0: lea    rax,[rdi+0x28]
    0x2d69af4: ret
    */
    xp2::unimplemented(0x2d69af0);
}

// XP2 pending 0x2d69b00
const String::BasicU8 & MetaData::GetDescription() const {
    /* XP2 assembly
    0x2d69b00: lea    rax,[rdi+0x30]
    0x2d69b04: ret
    */
    xp2::unimplemented(0x2d69b00);
}

// XP2 pending 0x2d69b10
const String::BasicU8 & MetaData::GetAuthors() const {
    /* XP2 assembly
    0x2d69b10: lea    rax,[rdi+0x38]
    0x2d69b14: ret
    */
    xp2::unimplemented(0x2d69b10);
}

// XP2 pending 0x2d69b20
const String::BasicU8 & MetaData::GetSpecialThanks() const {
    /* XP2 assembly
    0x2d69b20: lea    rax,[rdi+0x40]
    0x2d69b24: ret
    */
    xp2::unimplemented(0x2d69b20);
}

} // namespace xp2::GameCore::WorldBuilder::Mod
