#include "xp2/GameCore/Definition/StartEra.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22180c0
void StartEra::SetEraType(const char * eraType) {
    /* XP2 assembly
    0x22180c0: push   r14
    0x22180c2: push   rbx
    0x22180c3: push   rax
    0x22180c4: mov    rbx,rsi
    0x22180c7: mov    r14,rdi
    0x22180ca: lea    rdi,[r14+0x60]
    0x22180ce: test   rbx,rbx
    0x22180d1: je     22180e5
    0x22180d3: mov    rsi,rbx
    0x22180d6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22180db: mov    rdi,rbx
    0x22180de: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22180e3: jmp    22180ec
    0x22180e5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22180ea: xor    eax,eax
    0x22180ec: mov    DWORD PTR [r14+0x18],eax
    0x22180f0: add    rsp,0x8
    0x22180f4: pop    rbx
    0x22180f5: pop    r14
    0x22180f7: ret
    */
    xp2::unimplemented(0x22180c0);
}

// XP2 pending 0x226edf0
StartEra::StartEra() {
    /* XP2 assembly
    0x226edf0: push   r14
    0x226edf2: push   rbx
    0x226edf3: push   rax
    0x226edf4: mov    rbx,rdi
    0x226edf7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226edfc: mov    rax,QWORD PTR [rip+0x18a1005]        # 3b0fe08 <vtable for GameCore::Definition::StartEra+0xe86a0>
    0x226ee03: add    rax,0x10
    0x226ee07: mov    QWORD PTR [rbx],rax
    0x226ee0a: lea    rdi,[rbx+0x60]
    0x226ee0e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226ee13: add    rsp,0x8
    0x226ee17: pop    rbx
    0x226ee18: pop    r14
    0x226ee1a: ret
    0x226ee1b: mov    r14,rax
    0x226ee1e: mov    rdi,rbx
    0x226ee21: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226ee26: mov    rdi,r14
    0x226ee29: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x226edf0);
}

// XP2 pending 0x226ee30
void StartEra::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226ee30: mov    DWORD PTR [rdi+0x10],esi
    0x226ee33: ret
    */
    xp2::unimplemented(0x226ee30);
}

// XP2 pending 0x226ee40
void StartEra::SetDistrictProductionRate(int32_t districtProductionRate) {
    /* XP2 assembly
    0x226ee40: mov    DWORD PTR [rdi+0x1c],esi
    0x226ee43: ret
    */
    xp2::unimplemented(0x226ee40);
}

// XP2 pending 0x226ee50
void StartEra::SetFaith(int32_t faith) {
    /* XP2 assembly
    0x226ee50: mov    DWORD PTR [rdi+0x20],esi
    0x226ee53: ret
    */
    xp2::unimplemented(0x226ee50);
}

// XP2 pending 0x226ee60
void StartEra::SetIsFirstTurnCivicChange(bool firstTurnCivicChange) {
    /* XP2 assembly
    0x226ee60: mov    al,BYTE PTR [rdi+0x68]
    0x226ee63: and    al,0xfe
    0x226ee65: or     al,sil
    0x226ee68: mov    BYTE PTR [rdi+0x68],al
    0x226ee6b: ret
    */
    xp2::unimplemented(0x226ee60);
}

// XP2 pending 0x226ee70
void StartEra::SetGold(int32_t gold) {
    /* XP2 assembly
    0x226ee70: mov    DWORD PTR [rdi+0x24],esi
    0x226ee73: ret
    */
    xp2::unimplemented(0x226ee70);
}

// XP2 pending 0x226ee80
void StartEra::SetGrowthRate(int32_t growthRate) {
    /* XP2 assembly
    0x226ee80: mov    DWORD PTR [rdi+0x28],esi
    0x226ee83: ret
    */
    xp2::unimplemented(0x226ee80);
}

// XP2 pending 0x226ee90
void StartEra::SetIsIgnoreGoodyHutTurn(bool ignoreGoodyHutTurn) {
    /* XP2 assembly
    0x226ee90: mov    al,BYTE PTR [rdi+0x68]
    0x226ee93: add    sil,sil
    0x226ee96: and    al,0xfd
    0x226ee98: or     al,sil
    0x226ee9b: mov    BYTE PTR [rdi+0x68],al
    0x226ee9e: ret
    */
    xp2::unimplemented(0x226ee90);
}

// XP2 pending 0x226eea0
void StartEra::SetIsObsoleteReligion(bool obsoleteReligion) {
    /* XP2 assembly
    0x226eea0: mov    al,BYTE PTR [rdi+0x68]
    0x226eea3: shl    sil,0x2
    0x226eea7: and    al,0xfb
    0x226eea9: or     al,sil
    0x226eeac: mov    BYTE PTR [rdi+0x68],al
    0x226eeaf: ret
    */
    xp2::unimplemented(0x226eea0);
}

// XP2 pending 0x226eeb0
void StartEra::SetProductionRate(int32_t productionRate) {
    /* XP2 assembly
    0x226eeb0: mov    DWORD PTR [rdi+0x2c],esi
    0x226eeb3: ret
    */
    xp2::unimplemented(0x226eeb0);
}

// XP2 pending 0x226eec0
void StartEra::SetStartingAmenitiesCapital(int32_t startingAmenitiesCapital) {
    /* XP2 assembly
    0x226eec0: mov    DWORD PTR [rdi+0x30],esi
    0x226eec3: ret
    */
    xp2::unimplemented(0x226eec0);
}

// XP2 pending 0x226eed0
void StartEra::SetStartingAmenitiesOtherCities(int32_t startingAmenitiesOtherCities) {
    /* XP2 assembly
    0x226eed0: mov    DWORD PTR [rdi+0x34],esi
    0x226eed3: ret
    */
    xp2::unimplemented(0x226eed0);
}

// XP2 pending 0x226eee0
void StartEra::SetStartingHousingCapital(int32_t startingHousingCapital) {
    /* XP2 assembly
    0x226eee0: mov    DWORD PTR [rdi+0x38],esi
    0x226eee3: ret
    */
    xp2::unimplemented(0x226eee0);
}

// XP2 pending 0x226eef0
void StartEra::SetStartingHousingOtherCities(int32_t startingHousingOtherCities) {
    /* XP2 assembly
    0x226eef0: mov    DWORD PTR [rdi+0x3c],esi
    0x226eef3: ret
    */
    xp2::unimplemented(0x226eef0);
}

// XP2 pending 0x226ef00
void StartEra::SetStartingMeleeStrengthMajor(int32_t startingMeleeStrengthMajor) {
    /* XP2 assembly
    0x226ef00: mov    DWORD PTR [rdi+0x40],esi
    0x226ef03: ret
    */
    xp2::unimplemented(0x226ef00);
}

// XP2 pending 0x226ef10
void StartEra::SetStartingMeleeStrengthMinor(int32_t startingMeleeStrengthMinor) {
    /* XP2 assembly
    0x226ef10: mov    DWORD PTR [rdi+0x44],esi
    0x226ef13: ret
    */
    xp2::unimplemented(0x226ef10);
}

// XP2 pending 0x226ef20
void StartEra::SetStartingPopulationCapital(int32_t startingPopulationCapital) {
    /* XP2 assembly
    0x226ef20: mov    DWORD PTR [rdi+0x48],esi
    0x226ef23: ret
    */
    xp2::unimplemented(0x226ef20);
}

// XP2 pending 0x226ef30
void StartEra::SetStartingPopulationOtherCities(int32_t startingPopulationOtherCities) {
    /* XP2 assembly
    0x226ef30: mov    DWORD PTR [rdi+0x4c],esi
    0x226ef33: ret
    */
    xp2::unimplemented(0x226ef30);
}

// XP2 pending 0x226ef40
void StartEra::SetStartingRangedStrengthMajor(int32_t startingRangedStrengthMajor) {
    /* XP2 assembly
    0x226ef40: mov    DWORD PTR [rdi+0x50],esi
    0x226ef43: ret
    */
    xp2::unimplemented(0x226ef40);
}

// XP2 pending 0x226ef50
void StartEra::SetStartingRangedStrengthMinor(int32_t startingRangedStrengthMinor) {
    /* XP2 assembly
    0x226ef50: mov    DWORD PTR [rdi+0x54],esi
    0x226ef53: ret
    */
    xp2::unimplemented(0x226ef50);
}

// XP2 pending 0x226ef60
void StartEra::SetTiles(int32_t tiles) {
    /* XP2 assembly
    0x226ef60: mov    DWORD PTR [rdi+0x58],esi
    0x226ef63: ret
    */
    xp2::unimplemented(0x226ef60);
}

// XP2 pending 0x226ef70
void StartEra::SetYear(int32_t year) {
    /* XP2 assembly
    0x226ef70: mov    DWORD PTR [rdi+0x5c],esi
    0x226ef73: ret
    */
    xp2::unimplemented(0x226ef70);
}

// XP2 pending 0x2280590
// XP2 pending 0x22805c0
StartEra::~StartEra() {
    /* XP2 assembly
    0x2280590: push   rbx
    0x2280591: mov    rbx,rdi
    0x2280594: mov    rax,QWORD PTR [rip+0x188f86d]        # 3b0fe08 <vtable for GameCore::Definition::StartEra+0xe86a0>
    0x228059b: add    rax,0x10
    0x228059f: mov    QWORD PTR [rbx],rax
    0x22805a2: lea    rdi,[rbx+0x60]
    0x22805a6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22805ab: mov    rdi,rbx
    0x22805ae: pop    rbx
    0x22805af: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x22805c0: push   rbx
    0x22805c1: mov    rbx,rdi
    0x22805c4: call   1e05d60 <GameCore::Definition::StartEra::~StartEra()@plt>
    0x22805c9: mov    rdi,rbx
    0x22805cc: pop    rbx
    0x22805cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2280590);
}

// XP2 pending 0x2291af0
int32_t StartEra::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2291af0: mov    eax,DWORD PTR [rdi+0x10]
    0x2291af3: ret
    */
    xp2::unimplemented(0x2291af0);
}

// XP2 pending 0x23065f0
void StartEra::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x23065f0: mov    DWORD PTR [rdi+0x14],esi
    0x23065f3: ret
    */
    xp2::unimplemented(0x23065f0);
}

// XP2 pending 0x231e540
void StartEra::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231e540: push   r14
    0x231e542: push   rbx
    0x231e543: push   rax
    0x231e544: mov    r14,rsi
    0x231e547: mov    rbx,rdi
    0x231e54a: call   1e3f250 <GameCore::Definition::StartEra::GetTypeName() const@plt>
    0x231e54f: mov    rdi,rbx
    0x231e552: mov    rsi,r14
    0x231e555: mov    rdx,rax
    0x231e558: add    rsp,0x8
    0x231e55c: pop    rbx
    0x231e55d: pop    r14
    0x231e55f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231e540);
}

// XP2 pending 0x231e570
const char * StartEra::GetTypeName() const {
    /* XP2 assembly
    0x231e570: add    rdi,0x60
    0x231e574: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231e570);
}

// XP2 pending 0x23210e0
void StartEra::SetEraReference(const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x23210e0: mov    QWORD PTR [rdi+0x70],rsi
    0x23210e4: ret
    */
    xp2::unimplemented(0x23210e0);
}

} // namespace xp2::GameCore::Definition
