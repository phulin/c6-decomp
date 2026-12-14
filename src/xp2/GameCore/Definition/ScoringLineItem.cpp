#include "xp2/GameCore/Definition/ScoringLineItem.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22172a0
void ScoringLineItem::SetCategory(const char * category) {
    /* XP2 assembly
    0x22172a0: add    rdi,0x28
    0x22172a4: test   rsi,rsi
    0x22172a7: je     22172ae
    0x22172a9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22172ae: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x22172a0);
}

// XP2 pending 0x22172c0
void ScoringLineItem::SetLineItemType(const char * lineItemType) {
    /* XP2 assembly
    0x22172c0: push   r14
    0x22172c2: push   rbx
    0x22172c3: push   rax
    0x22172c4: mov    rbx,rsi
    0x22172c7: mov    r14,rdi
    0x22172ca: lea    rdi,[r14+0x30]
    0x22172ce: test   rbx,rbx
    0x22172d1: je     22172e5
    0x22172d3: mov    rsi,rbx
    0x22172d6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22172db: mov    rdi,rbx
    0x22172de: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22172e3: jmp    22172ec
    0x22172e5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22172ea: xor    eax,eax
    0x22172ec: mov    DWORD PTR [r14+0x18],eax
    0x22172f0: add    rsp,0x8
    0x22172f4: pop    rbx
    0x22172f5: pop    r14
    0x22172f7: ret
    */
    xp2::unimplemented(0x22172c0);
}

// XP2 pending 0x2217300
void ScoringLineItem::SetName(const char * name) {
    /* XP2 assembly
    0x2217300: add    rdi,0x38
    0x2217304: test   rsi,rsi
    0x2217307: je     221730e
    0x2217309: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221730e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2217300);
}

// XP2 pending 0x226de60
ScoringLineItem::ScoringLineItem() {
    /* XP2 assembly
    0x226de60: push   r15
    0x226de62: push   r14
    0x226de64: push   r12
    0x226de66: push   rbx
    0x226de67: push   rax
    0x226de68: mov    rbx,rdi
    0x226de6b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226de70: mov    rax,QWORD PTR [rip+0x18a8391]        # 3b16208 <vtable for GameCore::Definition::ScoringLineItem+0xeeca0>
    0x226de77: add    rax,0x10
    0x226de7b: mov    QWORD PTR [rbx],rax
    0x226de7e: lea    r14,[rbx+0x28]
    0x226de82: mov    rdi,r14
    0x226de85: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226de8a: lea    r12,[rbx+0x30]
    0x226de8e: mov    rdi,r12
    0x226de91: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226de96: lea    rdi,[rbx+0x38]
    0x226de9a: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226de9f: add    rsp,0x8
    0x226dea3: pop    rbx
    0x226dea4: pop    r12
    0x226dea6: pop    r14
    0x226dea8: pop    r15
    0x226deaa: ret
    0x226deab: mov    r15,rax
    0x226deae: mov    rdi,r12
    0x226deb1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226deb6: jmp    226debb
    0x226deb8: mov    r15,rax
    0x226debb: mov    rdi,r14
    0x226debe: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226dec3: jmp    226dec8
    0x226dec5: mov    r15,rax
    0x226dec8: mov    rdi,rbx
    0x226decb: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226ded0: mov    rdi,r15
    0x226ded3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x226de60);
}

// XP2 pending 0x226dee0
void ScoringLineItem::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226dee0: mov    DWORD PTR [rdi+0x10],esi
    0x226dee3: ret
    */
    xp2::unimplemented(0x226dee0);
}

// XP2 pending 0x226def0
void ScoringLineItem::SetIsBuildings(bool buildings) {
    /* XP2 assembly
    0x226def0: mov    eax,DWORD PTR [rdi+0x40]
    0x226def3: and    eax,0xfffffffe
    0x226def6: or     eax,esi
    0x226def8: mov    DWORD PTR [rdi+0x40],eax
    0x226defb: ret
    */
    xp2::unimplemented(0x226def0);
}

// XP2 pending 0x226df00
void ScoringLineItem::SetIsCities(bool cities) {
    /* XP2 assembly
    0x226df00: mov    eax,DWORD PTR [rdi+0x40]
    0x226df03: and    eax,0xfffffffd
    0x226df06: lea    eax,[rax+rsi*2]
    0x226df09: mov    DWORD PTR [rdi+0x40],eax
    0x226df0c: ret
    */
    xp2::unimplemented(0x226df00);
}

// XP2 pending 0x226df10
void ScoringLineItem::SetIsCivics(bool civics) {
    /* XP2 assembly
    0x226df10: mov    eax,DWORD PTR [rdi+0x40]
    0x226df13: and    eax,0xfffffffb
    0x226df16: lea    eax,[rax+rsi*4]
    0x226df19: mov    DWORD PTR [rdi+0x40],eax
    0x226df1c: ret
    */
    xp2::unimplemented(0x226df10);
}

// XP2 pending 0x226df20
void ScoringLineItem::SetIsConverted(bool converted) {
    /* XP2 assembly
    0x226df20: mov    eax,DWORD PTR [rdi+0x40]
    0x226df23: and    eax,0xfffffff7
    0x226df26: lea    eax,[rax+rsi*8]
    0x226df29: mov    DWORD PTR [rdi+0x40],eax
    0x226df2c: ret
    */
    xp2::unimplemented(0x226df20);
}

// XP2 pending 0x226df30
void ScoringLineItem::SetIsDistricts(bool districts) {
    /* XP2 assembly
    0x226df30: mov    eax,DWORD PTR [rdi+0x40]
    0x226df33: shl    esi,0x4
    0x226df36: and    eax,0xffffffef
    0x226df39: or     eax,esi
    0x226df3b: mov    DWORD PTR [rdi+0x40],eax
    0x226df3e: ret
    */
    xp2::unimplemented(0x226df30);
}

// XP2 pending 0x226df40
void ScoringLineItem::SetIsEraScore(bool eraScore) {
    /* XP2 assembly
    0x226df40: mov    eax,DWORD PTR [rdi+0x40]
    0x226df43: shl    esi,0x5
    0x226df46: and    eax,0xffffffdf
    0x226df49: or     eax,esi
    0x226df4b: mov    DWORD PTR [rdi+0x40],eax
    0x226df4e: ret
    */
    xp2::unimplemented(0x226df40);
}

// XP2 pending 0x226df50
void ScoringLineItem::SetIsGoldPerTurn(bool goldPerTurn) {
    /* XP2 assembly
    0x226df50: mov    eax,DWORD PTR [rdi+0x40]
    0x226df53: shl    esi,0x6
    0x226df56: and    eax,0xffffffbf
    0x226df59: or     eax,esi
    0x226df5b: mov    DWORD PTR [rdi+0x40],eax
    0x226df5e: ret
    */
    xp2::unimplemented(0x226df50);
}

// XP2 pending 0x226df60
void ScoringLineItem::SetIsGreatPeople(bool greatPeople) {
    /* XP2 assembly
    0x226df60: mov    eax,0xffffff7f
    0x226df65: and    eax,DWORD PTR [rdi+0x40]
    0x226df68: shl    esi,0x7
    0x226df6b: or     eax,esi
    0x226df6d: mov    DWORD PTR [rdi+0x40],eax
    0x226df70: ret
    */
    xp2::unimplemented(0x226df60);
}

// XP2 pending 0x226df80
void ScoringLineItem::SetMultiplier(float multiplier) {
    /* XP2 assembly
    0x226df80: movss  DWORD PTR [rdi+0x20],xmm0
    0x226df85: ret
    */
    xp2::unimplemented(0x226df80);
}

// XP2 pending 0x226df90
void ScoringLineItem::SetIsPillage(bool pillage) {
    /* XP2 assembly
    0x226df90: mov    eax,0xfffffeff
    0x226df95: and    eax,DWORD PTR [rdi+0x40]
    0x226df98: shl    esi,0x8
    0x226df9b: or     eax,esi
    0x226df9d: mov    DWORD PTR [rdi+0x40],eax
    0x226dfa0: ret
    */
    xp2::unimplemented(0x226df90);
}

// XP2 pending 0x226dfb0
void ScoringLineItem::SetIsPopulation(bool population) {
    /* XP2 assembly
    0x226dfb0: mov    eax,0xfffffdff
    0x226dfb5: and    eax,DWORD PTR [rdi+0x40]
    0x226dfb8: shl    esi,0x9
    0x226dfbb: or     eax,esi
    0x226dfbd: mov    DWORD PTR [rdi+0x40],eax
    0x226dfc0: ret
    */
    xp2::unimplemented(0x226dfb0);
}

// XP2 pending 0x226dfd0
void ScoringLineItem::SetIsReligion(bool religion) {
    /* XP2 assembly
    0x226dfd0: mov    eax,0xfffffbff
    0x226dfd5: and    eax,DWORD PTR [rdi+0x40]
    0x226dfd8: shl    esi,0xa
    0x226dfdb: or     eax,esi
    0x226dfdd: mov    DWORD PTR [rdi+0x40],eax
    0x226dfe0: ret
    */
    xp2::unimplemented(0x226dfd0);
}

// XP2 pending 0x226dff0
void ScoringLineItem::SetIsScaleByCost(bool scaleByCost) {
    /* XP2 assembly
    0x226dff0: mov    eax,0xfffff7ff
    0x226dff5: and    eax,DWORD PTR [rdi+0x40]
    0x226dff8: shl    esi,0xb
    0x226dffb: or     eax,esi
    0x226dffd: mov    DWORD PTR [rdi+0x40],eax
    0x226e000: ret
    */
    xp2::unimplemented(0x226dff0);
}

// XP2 pending 0x226e010
void ScoringLineItem::SetIsScoringScenario1(bool scoringScenario1) {
    /* XP2 assembly
    0x226e010: mov    eax,0xffffefff
    0x226e015: and    eax,DWORD PTR [rdi+0x40]
    0x226e018: shl    esi,0xc
    0x226e01b: or     eax,esi
    0x226e01d: mov    DWORD PTR [rdi+0x40],eax
    0x226e020: ret
    */
    xp2::unimplemented(0x226e010);
}

// XP2 pending 0x226e030
void ScoringLineItem::SetIsScoringScenario2(bool scoringScenario2) {
    /* XP2 assembly
    0x226e030: mov    eax,0xffffdfff
    0x226e035: and    eax,DWORD PTR [rdi+0x40]
    0x226e038: shl    esi,0xd
    0x226e03b: or     eax,esi
    0x226e03d: mov    DWORD PTR [rdi+0x40],eax
    0x226e040: ret
    */
    xp2::unimplemented(0x226e030);
}

// XP2 pending 0x226e050
void ScoringLineItem::SetIsScoringScenario3(bool scoringScenario3) {
    /* XP2 assembly
    0x226e050: mov    eax,0xffffbfff
    0x226e055: and    eax,DWORD PTR [rdi+0x40]
    0x226e058: shl    esi,0xe
    0x226e05b: or     eax,esi
    0x226e05d: mov    DWORD PTR [rdi+0x40],eax
    0x226e060: ret
    */
    xp2::unimplemented(0x226e050);
}

// XP2 pending 0x226e070
void ScoringLineItem::SetIsTechs(bool techs) {
    /* XP2 assembly
    0x226e070: mov    eax,0xffff7fff
    0x226e075: and    eax,DWORD PTR [rdi+0x40]
    0x226e078: shl    esi,0xf
    0x226e07b: or     eax,esi
    0x226e07d: mov    DWORD PTR [rdi+0x40],eax
    0x226e080: ret
    */
    xp2::unimplemented(0x226e070);
}

// XP2 pending 0x226e090
void ScoringLineItem::SetTieBreakerPriority(int32_t tieBreakerPriority) {
    /* XP2 assembly
    0x226e090: mov    DWORD PTR [rdi+0x1c],esi
    0x226e093: ret
    */
    xp2::unimplemented(0x226e090);
}

// XP2 pending 0x226e0a0
void ScoringLineItem::SetIsTrade(bool trade) {
    /* XP2 assembly
    0x226e0a0: mov    eax,0xfffeffff
    0x226e0a5: and    eax,DWORD PTR [rdi+0x40]
    0x226e0a8: shl    esi,0x10
    0x226e0ab: or     eax,esi
    0x226e0ad: mov    DWORD PTR [rdi+0x40],eax
    0x226e0b0: ret
    */
    xp2::unimplemented(0x226e0a0);
}

// XP2 pending 0x226e0c0
void ScoringLineItem::SetIsWonders(bool wonders) {
    /* XP2 assembly
    0x226e0c0: mov    eax,0xfffdffff
    0x226e0c5: and    eax,DWORD PTR [rdi+0x40]
    0x226e0c8: shl    esi,0x11
    0x226e0cb: or     eax,esi
    0x226e0cd: mov    DWORD PTR [rdi+0x40],eax
    0x226e0d0: ret
    */
    xp2::unimplemented(0x226e0c0);
}

// XP2 pending 0x22802c0
// XP2 pending 0x2280300
ScoringLineItem::~ScoringLineItem() {
    /* XP2 assembly
    0x22802c0: push   rbx
    0x22802c1: mov    rbx,rdi
    0x22802c4: mov    rax,QWORD PTR [rip+0x1895f3d]        # 3b16208 <vtable for GameCore::Definition::ScoringLineItem+0xeeca0>
    0x22802cb: add    rax,0x10
    0x22802cf: mov    QWORD PTR [rbx],rax
    0x22802d2: lea    rdi,[rbx+0x38]
    0x22802d6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22802db: lea    rdi,[rbx+0x30]
    0x22802df: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22802e4: lea    rdi,[rbx+0x28]
    0x22802e8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22802ed: mov    rdi,rbx
    0x22802f0: pop    rbx
    0x22802f1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2280300: push   rbx
    0x2280301: mov    rbx,rdi
    0x2280304: call   1f5c110 <GameCore::Definition::ScoringLineItem::~ScoringLineItem()@plt>
    0x2280309: mov    rdi,rbx
    0x228030c: pop    rbx
    0x228030d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x22802c0);
}

// XP2 pending 0x2303420
void ScoringLineItem::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2303420: mov    DWORD PTR [rdi+0x14],esi
    0x2303423: ret
    */
    xp2::unimplemented(0x2303420);
}

// XP2 pending 0x2303950
uint32_t ScoringLineItem::GetTypeHash() const {
    /* XP2 assembly
    0x2303950: mov    eax,DWORD PTR [rdi+0x18]
    0x2303953: ret
    */
    xp2::unimplemented(0x2303950);
}

// XP2 pending 0x231e2b0
void ScoringLineItem::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231e2b0: push   r14
    0x231e2b2: push   rbx
    0x231e2b3: push   rax
    0x231e2b4: mov    r14,rsi
    0x231e2b7: mov    rbx,rdi
    0x231e2ba: call   1e60150 <GameCore::Definition::ScoringLineItem::GetTypeName() const@plt>
    0x231e2bf: mov    rdi,rbx
    0x231e2c2: mov    rsi,r14
    0x231e2c5: mov    rdx,rax
    0x231e2c8: add    rsp,0x8
    0x231e2cc: pop    rbx
    0x231e2cd: pop    r14
    0x231e2cf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231e2b0);
}

// XP2 pending 0x231e2e0
const char * ScoringLineItem::GetTypeName() const {
    /* XP2 assembly
    0x231e2e0: add    rdi,0x30
    0x231e2e4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231e2e0);
}

// XP2 pending 0x2320be0
int32_t ScoringLineItem::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2320be0: mov    eax,DWORD PTR [rdi+0x10]
    0x2320be3: ret
    */
    xp2::unimplemented(0x2320be0);
}

// XP2 pending 0x2320f30
void ScoringLineItem::SetCategoryReference(const GameCore::Definition::ScoringCategory * categoryReference) {
    /* XP2 assembly
    0x2320f30: mov    QWORD PTR [rdi+0x48],rsi
    0x2320f34: ret
    */
    xp2::unimplemented(0x2320f30);
}

} // namespace xp2::GameCore::Definition
