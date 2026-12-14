#include "GameCore/WorldBuilder/Mod/MetaData.hpp"

namespace GameCore::WorldBuilder::Mod {

// Linux XP2 RVA 0x2d67390
MetaData::MetaData() : m_uiVersion(1) {
    Clear();
}

// Linux XP2 RVA 0x2d67460
void MetaData::Clear() {
    m_uiVersion = 1;
    m_id = {};
    m_szType = "WorldBuilderMap";
    m_szTitle.Empty();
    m_szTeaser.Empty();
    m_szDescription.Empty();
    m_szAuthors.Empty();
    m_szSpecialThanks.Empty();
}

// XP2 pending 0x2d674c0
void MetaData::SetID(const ::Types::GUID & kGUID) {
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

// Linux XP2 RVA 0x2d68360
MetaData::~MetaData() = default;

// Linux XP2 RVA 0x2d69ab0
::Types::GUID MetaData::GetID() const {
    return m_id;
}

// Linux XP2 RVA 0x2d69ac0
unsigned int MetaData::GetVersion() const {
    return m_uiVersion;
}

// Linux XP2 RVA 0x2d69ad0
const String::BasicU8 & MetaData::GetTitle() const {
    return m_szTitle;
}

// Linux XP2 RVA 0x2d69ae0
const String::BasicU8 & MetaData::GetType() const {
    return m_szType;
}

// Linux XP2 RVA 0x2d69af0
const String::BasicU8 & MetaData::GetTeaser() const {
    return m_szTeaser;
}

// Linux XP2 RVA 0x2d69b00
const String::BasicU8 & MetaData::GetDescription() const {
    return m_szDescription;
}

// Linux XP2 RVA 0x2d69b10
const String::BasicU8 & MetaData::GetAuthors() const {
    return m_szAuthors;
}

// Linux XP2 RVA 0x2d69b20
const String::BasicU8 & MetaData::GetSpecialThanks() const {
    return m_szSpecialThanks;
}

} // namespace GameCore::WorldBuilder::Mod
