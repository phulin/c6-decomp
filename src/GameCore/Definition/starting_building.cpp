#include "GameCore/Definition/starting_building.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2218740
void StartingBuilding::SetBuilding(const char * building) {
    /* XP2 assembly
    0x2218740: add    rdi,0x18
    0x2218744: test   rsi,rsi
    0x2218747: je     221874e
    0x2218749: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221874e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x2218740);
}

// XP2 pending 0x2218760
void StartingBuilding::SetDistrict(const char * district) {
    /* XP2 assembly
    0x2218760: push   r14
    0x2218762: push   rbx
    0x2218763: push   rax
    0x2218764: mov    rbx,rdi
    0x2218767: test   rsi,rsi
    0x221876a: je     2218796
    0x221876c: mov    r14,rsp
    0x221876f: mov    rdi,r14
    0x2218772: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2218777: add    rbx,0x28
    0x221877b: mov    rdi,rbx
    0x221877e: mov    rsi,r14
    0x2218781: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2218786: mov    rdi,rsp
    0x2218789: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221878e: add    rsp,0x8
    0x2218792: pop    rbx
    0x2218793: pop    r14
    0x2218795: ret
    0x2218796: add    rbx,0x28
    0x221879a: mov    rdi,rbx
    0x221879d: add    rsp,0x8
    0x22187a1: pop    rbx
    0x22187a2: pop    r14
    0x22187a4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x22187a9: mov    rbx,rax
    0x22187ac: mov    rdi,rsp
    0x22187af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22187b4: mov    rdi,rbx
    0x22187b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2218760);
}

// XP2 pending 0x22187c0
void StartingBuilding::SetEra(const char * era) {
    /* XP2 assembly
    0x22187c0: add    rdi,0x20
    0x22187c4: test   rsi,rsi
    0x22187c7: je     22187ce
    0x22187c9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22187ce: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x22187c0);
}

// XP2 pending 0x22187e0
void StartingBuilding::SetMinDifficulty(const char * minDifficulty) {
    /* XP2 assembly
    0x22187e0: push   r14
    0x22187e2: push   rbx
    0x22187e3: push   rax
    0x22187e4: mov    rbx,rdi
    0x22187e7: test   rsi,rsi
    0x22187ea: je     2218816
    0x22187ec: mov    r14,rsp
    0x22187ef: mov    rdi,r14
    0x22187f2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x22187f7: add    rbx,0x38
    0x22187fb: mov    rdi,rbx
    0x22187fe: mov    rsi,r14
    0x2218801: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2218806: mov    rdi,rsp
    0x2218809: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221880e: add    rsp,0x8
    0x2218812: pop    rbx
    0x2218813: pop    r14
    0x2218815: ret
    0x2218816: add    rbx,0x38
    0x221881a: mov    rdi,rbx
    0x221881d: add    rsp,0x8
    0x2218821: pop    rbx
    0x2218822: pop    r14
    0x2218824: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2218829: mov    rbx,rax
    0x221882c: mov    rdi,rsp
    0x221882f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2218834: mov    rdi,rbx
    0x2218837: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x22187e0);
}

// XP2 pending 0x226f5c0
void StartingBuilding::Construct() {
    /* XP2 assembly
    0x226f5c0: push   r15
    0x226f5c2: push   r14
    0x226f5c4: push   r13
    0x226f5c6: push   r12
    0x226f5c8: push   rbx
    0x226f5c9: mov    rbx,rdi
    0x226f5cc: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226f5d1: mov    rax,QWORD PTR [rip+0x18a1038]        # 3b10610 <vtable for GameCore::Definition::StartingBuilding+0xe8da8>
    0x226f5d8: add    rax,0x10
    0x226f5dc: mov    QWORD PTR [rbx],rax
    0x226f5df: lea    r14,[rbx+0x18]
    0x226f5e3: mov    rdi,r14
    0x226f5e6: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226f5eb: lea    r15,[rbx+0x20]
    0x226f5ef: mov    rdi,r15
    0x226f5f2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226f5f7: lea    r13,[rbx+0x28]
    0x226f5fb: mov    rdi,r13
    0x226f5fe: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226f603: lea    rdi,[rbx+0x38]
    0x226f607: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226f60c: pop    rbx
    0x226f60d: pop    r12
    0x226f60f: pop    r13
    0x226f611: pop    r14
    0x226f613: pop    r15
    0x226f615: ret
    0x226f616: mov    r12,rax
    0x226f619: mov    rdi,r13
    0x226f61c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x226f621: jmp    226f626
    0x226f623: mov    r12,rax
    0x226f626: mov    rdi,r15
    0x226f629: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226f62e: jmp    226f633
    0x226f630: mov    r12,rax
    0x226f633: mov    rdi,r14
    0x226f636: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226f63b: jmp    226f640
    0x226f63d: mov    r12,rax
    0x226f640: mov    rdi,rbx
    0x226f643: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226f648: mov    rdi,r12
    0x226f64b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x226f5c0);
}

// XP2 pending 0x226f650
void StartingBuilding::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226f650: mov    DWORD PTR [rdi+0x10],esi
    0x226f653: ret
    */
    ::xp2::unimplemented(0x226f650);
}

// XP2 pending 0x226f660
void StartingBuilding::SetIsMinorOnly(bool minorOnly) {
    /* XP2 assembly
    0x226f660: mov    al,BYTE PTR [rdi+0x48]
    0x226f663: and    al,0xfe
    0x226f665: or     al,sil
    0x226f668: mov    BYTE PTR [rdi+0x48],al
    0x226f66b: ret
    */
    ::xp2::unimplemented(0x226f660);
}

// XP2 pending 0x22806d0
// XP2 pending 0x2280710
void StartingBuilding::Destruct() {
    /* XP2 assembly
    0x22806d0: push   rbx
    0x22806d1: mov    rbx,rdi
    0x22806d4: mov    rax,QWORD PTR [rip+0x188ff35]        # 3b10610 <vtable for GameCore::Definition::StartingBuilding+0xe8da8>
    0x22806db: add    rax,0x10
    0x22806df: mov    QWORD PTR [rbx],rax
    0x22806e2: lea    rdi,[rbx+0x38]
    0x22806e6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22806eb: lea    rdi,[rbx+0x28]
    0x22806ef: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22806f4: lea    rdi,[rbx+0x20]
    0x22806f8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22806fd: lea    rdi,[rbx+0x18]
    0x2280701: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280706: mov    rdi,rbx
    0x2280709: pop    rbx
    0x228070a: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2280710: push   rbx
    0x2280711: mov    rbx,rdi
    0x2280714: call   1e356c0 <GameCore::Definition::StartingBuilding::~StartingBuilding()@plt>
    0x2280719: mov    rdi,rbx
    0x228071c: pop    rbx
    0x228071d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x22806d0);
}

// XP2 pending 0x2286010
int32_t StartingBuilding::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2286010: mov    eax,DWORD PTR [rdi+0x10]
    0x2286013: ret
    */
    ::xp2::unimplemented(0x2286010);
}

// XP2 pending 0x2307c30
void StartingBuilding::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2307c30: mov    DWORD PTR [rdi+0x14],esi
    0x2307c33: ret
    */
    ::xp2::unimplemented(0x2307c30);
}

// XP2 pending 0x231e680
void StartingBuilding::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e680: ret
    */
    ::xp2::unimplemented(0x231e680);
}

// XP2 pending 0x23211d0
void StartingBuilding::SetBuildingReference(const GameCore::Definition::Building * buildingReference) {
    /* XP2 assembly
    0x23211d0: mov    QWORD PTR [rdi+0x50],rsi
    0x23211d4: ret
    */
    ::xp2::unimplemented(0x23211d0);
}

// XP2 pending 0x2321200
void StartingBuilding::SetDifficultyReference(const GameCore::Definition::Difficulty * difficultyReference) {
    /* XP2 assembly
    0x2321200: mov    QWORD PTR [rdi+0x58],rsi
    0x2321204: ret
    */
    ::xp2::unimplemented(0x2321200);
}

// XP2 pending 0x2321230
void StartingBuilding::SetDistrictReference(const GameCore::Definition::District * districtReference) {
    /* XP2 assembly
    0x2321230: mov    QWORD PTR [rdi+0x60],rsi
    0x2321234: ret
    */
    ::xp2::unimplemented(0x2321230);
}

// XP2 pending 0x2321260
void StartingBuilding::SetEraReference(const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x2321260: mov    QWORD PTR [rdi+0x68],rsi
    0x2321264: ret
    */
    ::xp2::unimplemented(0x2321260);
}

} // namespace GameCore::Definition
