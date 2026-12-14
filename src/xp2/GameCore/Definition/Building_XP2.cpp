#include "xp2/GameCore/Definition/Building_XP2.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x20a12b0
const GameCore::Definition::Building * Building_XP2::GetBuildingReference() const {
    /* XP2 assembly
    0x20a12b0: mov    rax,QWORD PTR [rdi+0x50]
    0x20a12b4: ret
    */
    xp2::unimplemented(0x20a12b0);
}

// XP2 pending 0x21ee370
void Building_XP2::SetBuildingType(const char * buildingType) {
    /* XP2 assembly
    0x21ee370: push   r14
    0x21ee372: push   rbx
    0x21ee373: push   rax
    0x21ee374: mov    rbx,rsi
    0x21ee377: mov    r14,rdi
    0x21ee37a: lea    rdi,[r14+0x30]
    0x21ee37e: test   rbx,rbx
    0x21ee381: je     21ee395
    0x21ee383: mov    rsi,rbx
    0x21ee386: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ee38b: mov    rdi,rbx
    0x21ee38e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ee393: jmp    21ee39c
    0x21ee395: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21ee39a: xor    eax,eax
    0x21ee39c: mov    DWORD PTR [r14+0x18],eax
    0x21ee3a0: add    rsp,0x8
    0x21ee3a4: pop    rbx
    0x21ee3a5: pop    r14
    0x21ee3a7: ret
    */
    xp2::unimplemented(0x21ee370);
}

// XP2 pending 0x21ee3b0
void Building_XP2::SetResourceTypeConvertedToPower(const char * resourceTypeConvertedToPower) {
    /* XP2 assembly
    0x21ee3b0: push   r14
    0x21ee3b2: push   rbx
    0x21ee3b3: push   rax
    0x21ee3b4: mov    rbx,rdi
    0x21ee3b7: test   rsi,rsi
    0x21ee3ba: je     21ee3e6
    0x21ee3bc: mov    r14,rsp
    0x21ee3bf: mov    rdi,r14
    0x21ee3c2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ee3c7: add    rbx,0x38
    0x21ee3cb: mov    rdi,rbx
    0x21ee3ce: mov    rsi,r14
    0x21ee3d1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ee3d6: mov    rdi,rsp
    0x21ee3d9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ee3de: add    rsp,0x8
    0x21ee3e2: pop    rbx
    0x21ee3e3: pop    r14
    0x21ee3e5: ret
    0x21ee3e6: add    rbx,0x38
    0x21ee3ea: mov    rdi,rbx
    0x21ee3ed: add    rsp,0x8
    0x21ee3f1: pop    rbx
    0x21ee3f2: pop    r14
    0x21ee3f4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ee3f9: mov    rbx,rax
    0x21ee3fc: mov    rdi,rsp
    0x21ee3ff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ee404: mov    rdi,rbx
    0x21ee407: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21ee3b0);
}

// XP2 pending 0x2227980
Building_XP2::Building_XP2() {
    /* XP2 assembly
    0x2227980: push   r15
    0x2227982: push   r14
    0x2227984: push   rbx
    0x2227985: mov    rbx,rdi
    0x2227988: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222798d: mov    rax,QWORD PTR [rip+0x18f12bc]        # 3b18c50 <vtable for GameCore::Definition::Building_XP2+0xf4ea8>
    0x2227994: add    rax,0x10
    0x2227998: mov    QWORD PTR [rbx],rax
    0x222799b: lea    r14,[rbx+0x30]
    0x222799f: mov    rdi,r14
    0x22279a2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22279a7: lea    rdi,[rbx+0x38]
    0x22279ab: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22279b0: pop    rbx
    0x22279b1: pop    r14
    0x22279b3: pop    r15
    0x22279b5: ret
    0x22279b6: mov    r15,rax
    0x22279b9: mov    rdi,r14
    0x22279bc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22279c1: jmp    22279c6
    0x22279c3: mov    r15,rax
    0x22279c6: mov    rdi,rbx
    0x22279c9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22279ce: mov    rdi,r15
    0x22279d1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2227980);
}

// XP2 pending 0x22279e0
void Building_XP2::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22279e0: mov    DWORD PTR [rdi+0x10],esi
    0x22279e3: ret
    */
    xp2::unimplemented(0x22279e0);
}

// XP2 pending 0x22279f0
void Building_XP2::SetIsBlocksCoastalFlooding(bool blocksCoastalFlooding) {
    /* XP2 assembly
    0x22279f0: mov    al,BYTE PTR [rdi+0x48]
    0x22279f3: and    al,0xfe
    0x22279f5: or     al,sil
    0x22279f8: mov    BYTE PTR [rdi+0x48],al
    0x22279fb: ret
    */
    xp2::unimplemented(0x22279f0);
}

// XP2 pending 0x2227a00
void Building_XP2::SetIsBridge(bool bridge) {
    /* XP2 assembly
    0x2227a00: mov    al,BYTE PTR [rdi+0x48]
    0x2227a03: add    sil,sil
    0x2227a06: and    al,0xfd
    0x2227a08: or     al,sil
    0x2227a0b: mov    BYTE PTR [rdi+0x48],al
    0x2227a0e: ret
    */
    xp2::unimplemented(0x2227a00);
}

// XP2 pending 0x2227a10
void Building_XP2::SetIsCanalWonder(bool canalWonder) {
    /* XP2 assembly
    0x2227a10: mov    al,BYTE PTR [rdi+0x48]
    0x2227a13: shl    sil,0x2
    0x2227a17: and    al,0xfb
    0x2227a19: or     al,sil
    0x2227a1c: mov    BYTE PTR [rdi+0x48],al
    0x2227a1f: ret
    */
    xp2::unimplemented(0x2227a10);
}

// XP2 pending 0x2227a20
void Building_XP2::SetCostMultiplierPerSeaLevel(int32_t costMultiplierPerSeaLevel) {
    /* XP2 assembly
    0x2227a20: mov    DWORD PTR [rdi+0x1c],esi
    0x2227a23: ret
    */
    xp2::unimplemented(0x2227a20);
}

// XP2 pending 0x2227a30
void Building_XP2::SetCostMultiplierPerTile(int32_t costMultiplierPerTile) {
    /* XP2 assembly
    0x2227a30: mov    DWORD PTR [rdi+0x20],esi
    0x2227a33: ret
    */
    xp2::unimplemented(0x2227a30);
}

// XP2 pending 0x2227a40
void Building_XP2::SetEntertainmentBonusWithPower(int32_t entertainmentBonusWithPower) {
    /* XP2 assembly
    0x2227a40: mov    DWORD PTR [rdi+0x24],esi
    0x2227a43: ret
    */
    xp2::unimplemented(0x2227a40);
}

// XP2 pending 0x2227a50
void Building_XP2::SetIsNuclearReactor(bool nuclearReactor) {
    /* XP2 assembly
    0x2227a50: mov    al,BYTE PTR [rdi+0x48]
    0x2227a53: shl    sil,0x3
    0x2227a57: and    al,0xf7
    0x2227a59: or     al,sil
    0x2227a5c: mov    BYTE PTR [rdi+0x48],al
    0x2227a5f: ret
    */
    xp2::unimplemented(0x2227a50);
}

// XP2 pending 0x2227a60
void Building_XP2::SetIsPillage(bool pillage) {
    /* XP2 assembly
    0x2227a60: mov    al,BYTE PTR [rdi+0x48]
    0x2227a63: shl    sil,0x4
    0x2227a67: and    al,0xef
    0x2227a69: or     al,sil
    0x2227a6c: mov    BYTE PTR [rdi+0x48],al
    0x2227a6f: ret
    */
    xp2::unimplemented(0x2227a60);
}

// XP2 pending 0x2227a70
void Building_XP2::SetIsPreventsDrought(bool preventsDrought) {
    /* XP2 assembly
    0x2227a70: mov    al,BYTE PTR [rdi+0x48]
    0x2227a73: shl    sil,0x5
    0x2227a77: and    al,0xdf
    0x2227a79: or     al,sil
    0x2227a7c: mov    BYTE PTR [rdi+0x48],al
    0x2227a7f: ret
    */
    xp2::unimplemented(0x2227a70);
}

// XP2 pending 0x2227a80
void Building_XP2::SetIsPreventsFloods(bool preventsFloods) {
    /* XP2 assembly
    0x2227a80: mov    al,BYTE PTR [rdi+0x48]
    0x2227a83: shl    sil,0x6
    0x2227a87: and    al,0xbf
    0x2227a89: or     al,sil
    0x2227a8c: mov    BYTE PTR [rdi+0x48],al
    0x2227a8f: ret
    */
    xp2::unimplemented(0x2227a80);
}

// XP2 pending 0x2227a90
void Building_XP2::SetRequiredPower(int32_t requiredPower) {
    /* XP2 assembly
    0x2227a90: mov    DWORD PTR [rdi+0x28],esi
    0x2227a93: ret
    */
    xp2::unimplemented(0x2227a90);
}

// XP2 pending 0x22796d0
// XP2 pending 0x2279700
Building_XP2::~Building_XP2() {
    /* XP2 assembly
    0x22796d0: push   rbx
    0x22796d1: mov    rbx,rdi
    0x22796d4: mov    rax,QWORD PTR [rip+0x189f575]        # 3b18c50 <vtable for GameCore::Definition::Building_XP2+0xf4ea8>
    0x22796db: add    rax,0x10
    0x22796df: mov    QWORD PTR [rbx],rax
    0x22796e2: lea    rdi,[rbx+0x38]
    0x22796e6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22796eb: lea    rdi,[rbx+0x30]
    0x22796ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22796f4: mov    rdi,rbx
    0x22796f7: pop    rbx
    0x22796f8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2279700: push   rbx
    0x2279701: mov    rbx,rdi
    0x2279704: call   1ef9920 <GameCore::Definition::Building_XP2::~Building_XP2()@plt>
    0x2279709: mov    rdi,rbx
    0x227970c: pop    rbx
    0x227970d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x22796d0);
}

// XP2 pending 0x2287b70
int32_t Building_XP2::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2287b70: mov    eax,DWORD PTR [rdi+0x10]
    0x2287b73: ret
    */
    xp2::unimplemented(0x2287b70);
}

// XP2 pending 0x2287b90
void Building_XP2::SetBuildingReference(const GameCore::Definition::Building * buildingReference) {
    /* XP2 assembly
    0x2287b90: mov    QWORD PTR [rdi+0x50],rsi
    0x2287b94: ret
    */
    xp2::unimplemented(0x2287b90);
}

// XP2 pending 0x2287bc0
void Building_XP2::SetResourceTypeConvertedToPowerReference(const GameCore::Definition::Resource * resourceTypeConvertedToPowerReference) {
    /* XP2 assembly
    0x2287bc0: mov    QWORD PTR [rdi+0x58],rsi
    0x2287bc4: ret
    */
    xp2::unimplemented(0x2287bc0);
}

// XP2 pending 0x22b2920
void Building_XP2::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22b2920: mov    DWORD PTR [rdi+0x14],esi
    0x22b2923: ret
    */
    xp2::unimplemented(0x22b2920);
}

// XP2 pending 0x231b080
void Building_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b080: push   r14
    0x231b082: push   rbx
    0x231b083: push   rax
    0x231b084: mov    r14,rsi
    0x231b087: mov    rbx,rdi
    0x231b08a: call   1f05c30 <GameCore::Definition::Building_XP2::GetTypeName() const@plt>
    0x231b08f: mov    rdi,rbx
    0x231b092: mov    rsi,r14
    0x231b095: mov    rdx,rax
    0x231b098: add    rsp,0x8
    0x231b09c: pop    rbx
    0x231b09d: pop    r14
    0x231b09f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231b080);
}

// XP2 pending 0x231b0b0
const char * Building_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231b0b0: add    rdi,0x30
    0x231b0b4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231b0b0);
}

} // namespace xp2::GameCore::Definition
