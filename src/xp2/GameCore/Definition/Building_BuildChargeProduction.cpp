#include "xp2/GameCore/Definition/Building_BuildChargeProduction.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21eda60
void Building_BuildChargeProduction::SetBuildingType(const char * buildingType) {
    /* XP2 assembly
    0x21eda60: add    rdi,0x20
    0x21eda64: test   rsi,rsi
    0x21eda67: je     21eda6e
    0x21eda69: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21eda6e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21eda60);
}

// XP2 pending 0x21eda80
void Building_BuildChargeProduction::SetUnitType(const char * unitType) {
    /* XP2 assembly
    0x21eda80: add    rdi,0x28
    0x21eda84: test   rsi,rsi
    0x21eda87: je     21eda8e
    0x21eda89: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21eda8e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21eda80);
}

// XP2 pending 0x2226eb0
Building_BuildChargeProduction::Building_BuildChargeProduction() {
    /* XP2 assembly
    0x2226eb0: push   r15
    0x2226eb2: push   r14
    0x2226eb4: push   rbx
    0x2226eb5: mov    rbx,rdi
    0x2226eb8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2226ebd: mov    rax,QWORD PTR [rip+0x18ed97c]        # 3b14840 <vtable for GameCore::Definition::Building_BuildChargeProduction+0xf0c18>
    0x2226ec4: add    rax,0x10
    0x2226ec8: mov    QWORD PTR [rbx],rax
    0x2226ecb: lea    r14,[rbx+0x20]
    0x2226ecf: mov    rdi,r14
    0x2226ed2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2226ed7: lea    rdi,[rbx+0x28]
    0x2226edb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2226ee0: pop    rbx
    0x2226ee1: pop    r14
    0x2226ee3: pop    r15
    0x2226ee5: ret
    0x2226ee6: mov    r15,rax
    0x2226ee9: mov    rdi,r14
    0x2226eec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2226ef1: jmp    2226ef6
    0x2226ef3: mov    r15,rax
    0x2226ef6: mov    rdi,rbx
    0x2226ef9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2226efe: mov    rdi,r15
    0x2226f01: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2226eb0);
}

// XP2 pending 0x2226f10
void Building_BuildChargeProduction::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2226f10: mov    DWORD PTR [rdi+0x10],esi
    0x2226f13: ret
    */
    xp2::unimplemented(0x2226f10);
}

// XP2 pending 0x2226f20
void Building_BuildChargeProduction::SetPercentProductionPerCharge(int32_t percentProductionPerCharge) {
    /* XP2 assembly
    0x2226f20: mov    DWORD PTR [rdi+0x18],esi
    0x2226f23: ret
    */
    xp2::unimplemented(0x2226f20);
}

// XP2 pending 0x22794a0
// XP2 pending 0x22794d0
Building_BuildChargeProduction::~Building_BuildChargeProduction() {
    /* XP2 assembly
    0x22794a0: push   rbx
    0x22794a1: mov    rbx,rdi
    0x22794a4: mov    rax,QWORD PTR [rip+0x189b395]        # 3b14840 <vtable for GameCore::Definition::Building_BuildChargeProduction+0xf0c18>
    0x22794ab: add    rax,0x10
    0x22794af: mov    QWORD PTR [rbx],rax
    0x22794b2: lea    rdi,[rbx+0x28]
    0x22794b6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22794bb: lea    rdi,[rbx+0x20]
    0x22794bf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22794c4: mov    rdi,rbx
    0x22794c7: pop    rbx
    0x22794c8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x22794d0: push   rbx
    0x22794d1: mov    rbx,rdi
    0x22794d4: call   1f207f0 <GameCore::Definition::Building_BuildChargeProduction::~Building_BuildChargeProduction()@plt>
    0x22794d9: mov    rdi,rbx
    0x22794dc: pop    rbx
    0x22794dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x22794a0);
}

// XP2 pending 0x22b11d0
void Building_BuildChargeProduction::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22b11d0: mov    DWORD PTR [rdi+0x14],esi
    0x22b11d3: ret
    */
    xp2::unimplemented(0x22b11d0);
}

// XP2 pending 0x231aff0
void Building_BuildChargeProduction::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231aff0: ret
    */
    xp2::unimplemented(0x231aff0);
}

} // namespace xp2::GameCore::Definition
