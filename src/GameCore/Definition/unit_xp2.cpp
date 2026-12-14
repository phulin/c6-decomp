#include "GameCore/Definition/unit_xp2.hpp"

namespace GameCore::Definition {

// XP2 pending 0x221e960
void Unit_XP2::SetResourceMaintenanceType(const char * resourceMaintenanceType) {
    /* XP2 assembly
    0x221e960: push   r15
    0x221e962: push   r14
    0x221e964: push   rbx
    0x221e965: sub    rsp,0x10
    0x221e969: mov    rbx,rsi
    0x221e96c: mov    r14,rdi
    0x221e96f: test   rbx,rbx
    0x221e972: je     221e9a4
    0x221e974: lea    r15,[rsp+0x8]
    0x221e979: mov    rdi,r15
    0x221e97c: mov    rsi,rbx
    0x221e97f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221e984: lea    rdi,[r14+0x38]
    0x221e988: mov    rsi,r15
    0x221e98b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221e990: lea    rdi,[rsp+0x8]
    0x221e995: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221e99a: mov    rdi,rbx
    0x221e99d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221e9a2: jmp    221e9af
    0x221e9a4: lea    rdi,[r14+0x38]
    0x221e9a8: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221e9ad: xor    eax,eax
    0x221e9af: mov    DWORD PTR [r14+0x1c],eax
    0x221e9b3: add    rsp,0x10
    0x221e9b7: pop    rbx
    0x221e9b8: pop    r14
    0x221e9ba: pop    r15
    0x221e9bc: ret
    0x221e9bd: mov    rbx,rax
    0x221e9c0: lea    rdi,[rsp+0x8]
    0x221e9c5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221e9ca: mov    rdi,rbx
    0x221e9cd: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x221e960);
}

// XP2 pending 0x221e9e0
void Unit_XP2::SetUnitType(const char * unitType) {
    /* XP2 assembly
    0x221e9e0: push   r14
    0x221e9e2: push   rbx
    0x221e9e3: push   rax
    0x221e9e4: mov    rbx,rsi
    0x221e9e7: mov    r14,rdi
    0x221e9ea: lea    rdi,[r14+0x30]
    0x221e9ee: test   rbx,rbx
    0x221e9f1: je     221ea05
    0x221e9f3: mov    rsi,rbx
    0x221e9f6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221e9fb: mov    rdi,rbx
    0x221e9fe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221ea03: jmp    221ea0c
    0x221ea05: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221ea0a: xor    eax,eax
    0x221ea0c: mov    DWORD PTR [r14+0x18],eax
    0x221ea10: add    rsp,0x8
    0x221ea14: pop    rbx
    0x221ea15: pop    r14
    0x221ea17: ret
    */
    ::xp2::unimplemented(0x221e9e0);
}

// XP2 pending 0x2277420
void Unit_XP2::Construct() {
    /* XP2 assembly
    0x2277420: push   r15
    0x2277422: push   r14
    0x2277424: push   rbx
    0x2277425: mov    rbx,rdi
    0x2277428: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x227742d: mov    rax,QWORD PTR [rip+0x18a3ed4]        # 3b1b308 <vtable for GameCore::Definition::Unit_XP2+0xf3060>
    0x2277434: add    rax,0x10
    0x2277438: mov    QWORD PTR [rbx],rax
    0x227743b: lea    r14,[rbx+0x30]
    0x227743f: mov    rdi,r14
    0x2277442: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2277447: lea    rdi,[rbx+0x38]
    0x227744b: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2277450: pop    rbx
    0x2277451: pop    r14
    0x2277453: pop    r15
    0x2277455: ret
    0x2277456: mov    r15,rax
    0x2277459: mov    rdi,r14
    0x227745c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2277461: jmp    2277466
    0x2277463: mov    r15,rax
    0x2277466: mov    rdi,rbx
    0x2277469: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x227746e: mov    rdi,r15
    0x2277471: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2277420);
}

// XP2 pending 0x2277480
void Unit_XP2::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2277480: mov    DWORD PTR [rdi+0x10],esi
    0x2277483: ret
    */
    ::xp2::unimplemented(0x2277480);
}

// XP2 pending 0x2277490
void Unit_XP2::SetIsCanCauseDisasters(bool canCauseDisasters) {
    /* XP2 assembly
    0x2277490: mov    al,BYTE PTR [rdi+0x48]
    0x2277493: and    al,0xfe
    0x2277495: or     al,sil
    0x2277498: mov    BYTE PTR [rdi+0x48],al
    0x227749b: ret
    */
    ::xp2::unimplemented(0x2277490);
}

// XP2 pending 0x22774a0
void Unit_XP2::SetIsCanEarnExperience(bool canEarnExperience) {
    /* XP2 assembly
    0x22774a0: mov    al,BYTE PTR [rdi+0x48]
    0x22774a3: add    sil,sil
    0x22774a6: and    al,0xfd
    0x22774a8: or     al,sil
    0x22774ab: mov    BYTE PTR [rdi+0x48],al
    0x22774ae: ret
    */
    ::xp2::unimplemented(0x22774a0);
}

// XP2 pending 0x22774b0
void Unit_XP2::SetIsCanFormMilitaryFormation(bool canFormMilitaryFormation) {
    /* XP2 assembly
    0x22774b0: mov    al,BYTE PTR [rdi+0x48]
    0x22774b3: shl    sil,0x2
    0x22774b7: and    al,0xfb
    0x22774b9: or     al,sil
    0x22774bc: mov    BYTE PTR [rdi+0x48],al
    0x22774bf: ret
    */
    ::xp2::unimplemented(0x22774b0);
}

// XP2 pending 0x22774c0
void Unit_XP2::SetIsCanSacrificeUnits(bool canSacrificeUnits) {
    /* XP2 assembly
    0x22774c0: mov    al,BYTE PTR [rdi+0x48]
    0x22774c3: shl    sil,0x3
    0x22774c7: and    al,0xf7
    0x22774c9: or     al,sil
    0x22774cc: mov    BYTE PTR [rdi+0x48],al
    0x22774cf: ret
    */
    ::xp2::unimplemented(0x22774c0);
}

// XP2 pending 0x22774d0
void Unit_XP2::SetIsMajorCivOnly(bool majorCivOnly) {
    /* XP2 assembly
    0x22774d0: mov    al,BYTE PTR [rdi+0x48]
    0x22774d3: shl    sil,0x4
    0x22774d7: and    al,0xef
    0x22774d9: or     al,sil
    0x22774dc: mov    BYTE PTR [rdi+0x48],al
    0x22774df: ret
    */
    ::xp2::unimplemented(0x22774d0);
}

// XP2 pending 0x22774e0
void Unit_XP2::SetResourceCost(int32_t resourceCost) {
    /* XP2 assembly
    0x22774e0: mov    DWORD PTR [rdi+0x20],esi
    0x22774e3: ret
    */
    ::xp2::unimplemented(0x22774e0);
}

// XP2 pending 0x22774f0
void Unit_XP2::SetResourceMaintenanceAmount(int32_t resourceMaintenanceAmount) {
    /* XP2 assembly
    0x22774f0: mov    DWORD PTR [rdi+0x24],esi
    0x22774f3: ret
    */
    ::xp2::unimplemented(0x22774f0);
}

// XP2 pending 0x2277500
void Unit_XP2::SetTourismBomb(int32_t tourismBomb) {
    /* XP2 assembly
    0x2277500: mov    DWORD PTR [rdi+0x28],esi
    0x2277503: ret
    */
    ::xp2::unimplemented(0x2277500);
}

// XP2 pending 0x2277510
void Unit_XP2::SetIsTourismBombPossible(bool tourismBombPossible) {
    /* XP2 assembly
    0x2277510: mov    al,BYTE PTR [rdi+0x48]
    0x2277513: shl    sil,0x5
    0x2277517: and    al,0xdf
    0x2277519: or     al,sil
    0x227751c: mov    BYTE PTR [rdi+0x48],al
    0x227751f: ret
    */
    ::xp2::unimplemented(0x2277510);
}

// XP2 pending 0x2281be0
// XP2 pending 0x2281c10
void Unit_XP2::Destruct() {
    /* XP2 assembly
    0x2281be0: push   rbx
    0x2281be1: mov    rbx,rdi
    0x2281be4: mov    rax,QWORD PTR [rip+0x189971d]        # 3b1b308 <vtable for GameCore::Definition::Unit_XP2+0xf3060>
    0x2281beb: add    rax,0x10
    0x2281bef: mov    QWORD PTR [rbx],rax
    0x2281bf2: lea    rdi,[rbx+0x38]
    0x2281bf6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281bfb: lea    rdi,[rbx+0x30]
    0x2281bff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281c04: mov    rdi,rbx
    0x2281c07: pop    rbx
    0x2281c08: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2281c10: push   rbx
    0x2281c11: mov    rbx,rdi
    0x2281c14: call   1eb4dd0 <GameCore::Definition::Unit_XP2::~Unit_XP2()@plt>
    0x2281c19: mov    rdi,rbx
    0x2281c1c: pop    rbx
    0x2281c1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2281be0);
}

// XP2 pending 0x2311540
void Unit_XP2::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2311540: mov    DWORD PTR [rdi+0x14],esi
    0x2311543: ret
    */
    ::xp2::unimplemented(0x2311540);
}

// XP2 pending 0x231ee10
void Unit_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ee10: push   r14
    0x231ee12: push   rbx
    0x231ee13: push   rax
    0x231ee14: mov    r14,rsi
    0x231ee17: mov    rbx,rdi
    0x231ee1a: call   1e24bc0 <GameCore::Definition::Unit_XP2::GetTypeName() const@plt>
    0x231ee1f: mov    rdi,rbx
    0x231ee22: mov    rsi,r14
    0x231ee25: mov    rdx,rax
    0x231ee28: add    rsp,0x8
    0x231ee2c: pop    rbx
    0x231ee2d: pop    r14
    0x231ee2f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231ee10);
}

// XP2 pending 0x231ee40
const char * Unit_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231ee40: add    rdi,0x30
    0x231ee44: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231ee40);
}

// XP2 pending 0x23257e0
int32_t Unit_XP2::GetDatabaseRowId() const {
    /* XP2 assembly
    0x23257e0: mov    eax,DWORD PTR [rdi+0x10]
    0x23257e3: ret
    */
    ::xp2::unimplemented(0x23257e0);
}

// XP2 pending 0x2325800
void Unit_XP2::SetResourceReference(const GameCore::Definition::Resource * resourceReference) {
    /* XP2 assembly
    0x2325800: mov    QWORD PTR [rdi+0x50],rsi
    0x2325804: ret
    */
    ::xp2::unimplemented(0x2325800);
}

// XP2 pending 0x26da270
bool Unit_XP2::IsCanCauseDisasters() const {
    /* XP2 assembly
    0x26da270: mov    al,BYTE PTR [rdi+0x48]
    0x26da273: and    al,0x1
    0x26da275: ret
    */
    ::xp2::unimplemented(0x26da270);
}

} // namespace GameCore::Definition
