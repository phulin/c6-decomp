#include "xp2/GameCore/Definition/WMD.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x20df540
int32_t WMD::GetBlastRadius() const {
    /* XP2 assembly
    0x20df540: mov    eax,DWORD PTR [rdi+0x1c]
    0x20df543: ret
    */
    xp2::unimplemented(0x20df540);
}

// XP2 pending 0x20e3270
const char * WMD::GetTypeName() const {
    /* XP2 assembly
    0x20e3270: add    rdi,0x38
    0x20e3274: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x20e3270);
}

// XP2 pending 0x20e3280
uint32_t WMD::GetCollectionIndex() const {
    /* XP2 assembly
    0x20e3280: mov    eax,DWORD PTR [rdi+0x14]
    0x20e3283: ret
    */
    xp2::unimplemented(0x20e3280);
}

// XP2 pending 0x221f370
void WMD::SetName(const char * name) {
    /* XP2 assembly
    0x221f370: add    rdi,0x30
    0x221f374: test   rsi,rsi
    0x221f377: je     221f37e
    0x221f379: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221f37e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x221f370);
}

// XP2 pending 0x221f390
void WMD::SetWeaponType(const char * weaponType) {
    /* XP2 assembly
    0x221f390: push   r14
    0x221f392: push   rbx
    0x221f393: push   rax
    0x221f394: mov    rbx,rsi
    0x221f397: mov    r14,rdi
    0x221f39a: lea    rdi,[r14+0x38]
    0x221f39e: test   rbx,rbx
    0x221f3a1: je     221f3b5
    0x221f3a3: mov    rsi,rbx
    0x221f3a6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221f3ab: mov    rdi,rbx
    0x221f3ae: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221f3b3: jmp    221f3bc
    0x221f3b5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221f3ba: xor    eax,eax
    0x221f3bc: mov    DWORD PTR [r14+0x18],eax
    0x221f3c0: add    rsp,0x8
    0x221f3c4: pop    rbx
    0x221f3c5: pop    r14
    0x221f3c7: ret
    */
    xp2::unimplemented(0x221f390);
}

// XP2 pending 0x22778d0
WMD::WMD() {
    /* XP2 assembly
    0x22778d0: push   r15
    0x22778d2: push   r14
    0x22778d4: push   rbx
    0x22778d5: mov    rbx,rdi
    0x22778d8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22778dd: mov    rax,QWORD PTR [rip+0x18a184c]        # 3b19130 <vtable for GameCore::Definition::WMD+0xf0d48>
    0x22778e4: add    rax,0x10
    0x22778e8: mov    QWORD PTR [rbx],rax
    0x22778eb: lea    r14,[rbx+0x30]
    0x22778ef: mov    rdi,r14
    0x22778f2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22778f7: lea    rdi,[rbx+0x38]
    0x22778fb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2277900: pop    rbx
    0x2277901: pop    r14
    0x2277903: pop    r15
    0x2277905: ret
    0x2277906: mov    r15,rax
    0x2277909: mov    rdi,r14
    0x227790c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2277911: jmp    2277916
    0x2277913: mov    r15,rax
    0x2277916: mov    rdi,rbx
    0x2277919: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x227791e: mov    rdi,r15
    0x2277921: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22778d0);
}

// XP2 pending 0x2277930
void WMD::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2277930: mov    DWORD PTR [rdi+0x10],esi
    0x2277933: ret
    */
    xp2::unimplemented(0x2277930);
}

// XP2 pending 0x2277940
void WMD::SetIsAffectBuildings(bool affectBuildings) {
    /* XP2 assembly
    0x2277940: mov    al,BYTE PTR [rdi+0x40]
    0x2277943: and    al,0xfe
    0x2277945: or     al,sil
    0x2277948: mov    BYTE PTR [rdi+0x40],al
    0x227794b: ret
    */
    xp2::unimplemented(0x2277940);
}

// XP2 pending 0x2277950
void WMD::SetIsAffectImprovements(bool affectImprovements) {
    /* XP2 assembly
    0x2277950: mov    al,BYTE PTR [rdi+0x40]
    0x2277953: add    sil,sil
    0x2277956: and    al,0xfd
    0x2277958: or     al,sil
    0x227795b: mov    BYTE PTR [rdi+0x40],al
    0x227795e: ret
    */
    xp2::unimplemented(0x2277950);
}

// XP2 pending 0x2277960
void WMD::SetIsAffectPopulation(bool affectPopulation) {
    /* XP2 assembly
    0x2277960: mov    al,BYTE PTR [rdi+0x40]
    0x2277963: shl    sil,0x2
    0x2277967: and    al,0xfb
    0x2277969: or     al,sil
    0x227796c: mov    BYTE PTR [rdi+0x40],al
    0x227796f: ret
    */
    xp2::unimplemented(0x2277960);
}

// XP2 pending 0x2277970
void WMD::SetIsAffectResources(bool affectResources) {
    /* XP2 assembly
    0x2277970: mov    al,BYTE PTR [rdi+0x40]
    0x2277973: shl    sil,0x3
    0x2277977: and    al,0xf7
    0x2277979: or     al,sil
    0x227797c: mov    BYTE PTR [rdi+0x40],al
    0x227797f: ret
    */
    xp2::unimplemented(0x2277970);
}

// XP2 pending 0x2277980
void WMD::SetIsAffectRoutes(bool affectRoutes) {
    /* XP2 assembly
    0x2277980: mov    al,BYTE PTR [rdi+0x40]
    0x2277983: shl    sil,0x4
    0x2277987: and    al,0xef
    0x2277989: or     al,sil
    0x227798c: mov    BYTE PTR [rdi+0x40],al
    0x227798f: ret
    */
    xp2::unimplemented(0x2277980);
}

// XP2 pending 0x2277990
void WMD::SetIsAffectUnits(bool affectUnits) {
    /* XP2 assembly
    0x2277990: mov    al,BYTE PTR [rdi+0x40]
    0x2277993: shl    sil,0x5
    0x2277997: and    al,0xdf
    0x2277999: or     al,sil
    0x227799c: mov    BYTE PTR [rdi+0x40],al
    0x227799f: ret
    */
    xp2::unimplemented(0x2277990);
}

// XP2 pending 0x22779a0
void WMD::SetBlastRadius(int32_t blastRadius) {
    /* XP2 assembly
    0x22779a0: mov    DWORD PTR [rdi+0x1c],esi
    0x22779a3: ret
    */
    xp2::unimplemented(0x22779a0);
}

// XP2 pending 0x22779b0
void WMD::SetFalloutDuration(int32_t falloutDuration) {
    /* XP2 assembly
    0x22779b0: mov    DWORD PTR [rdi+0x20],esi
    0x22779b3: ret
    */
    xp2::unimplemented(0x22779b0);
}

// XP2 pending 0x22779c0
void WMD::SetICBMStrikeRange(int32_t iCBMStrikeRange) {
    /* XP2 assembly
    0x22779c0: mov    DWORD PTR [rdi+0x24],esi
    0x22779c3: ret
    */
    xp2::unimplemented(0x22779c0);
}

// XP2 pending 0x22779d0
void WMD::SetMaintenance(int32_t maintenance) {
    /* XP2 assembly
    0x22779d0: mov    DWORD PTR [rdi+0x28],esi
    0x22779d3: ret
    */
    xp2::unimplemented(0x22779d0);
}

// XP2 pending 0x2281da0
// XP2 pending 0x2281dd0
WMD::~WMD() {
    /* XP2 assembly
    0x2281da0: push   rbx
    0x2281da1: mov    rbx,rdi
    0x2281da4: mov    rax,QWORD PTR [rip+0x1897385]        # 3b19130 <vtable for GameCore::Definition::WMD+0xf0d48>
    0x2281dab: add    rax,0x10
    0x2281daf: mov    QWORD PTR [rbx],rax
    0x2281db2: lea    rdi,[rbx+0x38]
    0x2281db6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281dbb: lea    rdi,[rbx+0x30]
    0x2281dbf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281dc4: mov    rdi,rbx
    0x2281dc7: pop    rbx
    0x2281dc8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2281dd0: push   rbx
    0x2281dd1: mov    rbx,rdi
    0x2281dd4: call   1e4d2e0 <GameCore::Definition::WMD::~WMD()@plt>
    0x2281dd9: mov    rdi,rbx
    0x2281ddc: pop    rbx
    0x2281ddd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2281da0);
}

// XP2 pending 0x2319960
void WMD::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2319960: mov    DWORD PTR [rdi+0x14],esi
    0x2319963: ret
    */
    xp2::unimplemented(0x2319960);
}

// XP2 pending 0x2319e90
uint32_t WMD::GetTypeHash() const {
    /* XP2 assembly
    0x2319e90: mov    eax,DWORD PTR [rdi+0x18]
    0x2319e93: ret
    */
    xp2::unimplemented(0x2319e90);
}

// XP2 pending 0x231f440
void WMD::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231f440: push   r14
    0x231f442: push   rbx
    0x231f443: push   rax
    0x231f444: mov    r14,rsi
    0x231f447: mov    rbx,rdi
    0x231f44a: call   1f2ecd0 <GameCore::Definition::WMD::GetTypeName() const@plt>
    0x231f44f: mov    rdi,rbx
    0x231f452: mov    rsi,r14
    0x231f455: mov    rdx,rax
    0x231f458: add    rsp,0x8
    0x231f45c: pop    rbx
    0x231f45d: pop    r14
    0x231f45f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231f440);
}

// XP2 pending 0x281fc30
int32_t WMD::GetICBMStrikeRange() const {
    /* XP2 assembly
    0x281fc30: mov    eax,DWORD PTR [rdi+0x24]
    0x281fc33: ret
    */
    xp2::unimplemented(0x281fc30);
}

// XP2 pending 0x28e0de0
bool WMD::IsAffectPopulation() const {
    /* XP2 assembly
    0x28e0de0: mov    al,BYTE PTR [rdi+0x40]
    0x28e0de3: and    al,0x4
    0x28e0de5: shr    al,0x2
    0x28e0de8: ret
    */
    xp2::unimplemented(0x28e0de0);
}

// XP2 pending 0x28e0df0
bool WMD::IsAffectBuildings() const {
    /* XP2 assembly
    0x28e0df0: mov    al,BYTE PTR [rdi+0x40]
    0x28e0df3: and    al,0x1
    0x28e0df5: ret
    */
    xp2::unimplemented(0x28e0df0);
}

// XP2 pending 0x28e0e00
bool WMD::IsAffectImprovements() const {
    /* XP2 assembly
    0x28e0e00: mov    al,BYTE PTR [rdi+0x40]
    0x28e0e03: and    al,0x2
    0x28e0e05: shr    al,1
    0x28e0e07: ret
    */
    xp2::unimplemented(0x28e0e00);
}

// XP2 pending 0x28e0e10
bool WMD::IsAffectRoutes() const {
    /* XP2 assembly
    0x28e0e10: mov    al,BYTE PTR [rdi+0x40]
    0x28e0e13: and    al,0x10
    0x28e0e15: shr    al,0x4
    0x28e0e18: ret
    */
    xp2::unimplemented(0x28e0e10);
}

// XP2 pending 0x28e0e20
bool WMD::IsAffectUnits() const {
    /* XP2 assembly
    0x28e0e20: mov    al,BYTE PTR [rdi+0x40]
    0x28e0e23: and    al,0x20
    0x28e0e25: shr    al,0x5
    0x28e0e28: ret
    */
    xp2::unimplemented(0x28e0e20);
}

// XP2 pending 0x28e0e90
int32_t WMD::GetFalloutDuration() const {
    /* XP2 assembly
    0x28e0e90: mov    eax,DWORD PTR [rdi+0x20]
    0x28e0e93: ret
    */
    xp2::unimplemented(0x28e0e90);
}

// XP2 pending 0x295c090
const char * WMD::GetName() const {
    /* XP2 assembly
    0x295c090: add    rdi,0x30
    0x295c094: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x295c090);
}

// XP2 pending 0x2b9cdd0
int32_t WMD::GetMaintenance() const {
    /* XP2 assembly
    0x2b9cdd0: mov    eax,DWORD PTR [rdi+0x28]
    0x2b9cdd3: ret
    */
    xp2::unimplemented(0x2b9cdd0);
}

} // namespace xp2::GameCore::Definition
