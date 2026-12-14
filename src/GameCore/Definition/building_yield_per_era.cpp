#include "GameCore/Definition/building_yield_per_era.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eea60
void Building_YieldPerEra::SetBuildingType(const char* buildingType) {
    m_BuildingType = buildingType ? buildingType : "";
    m_BuildingTypeHash = buildingType ? c6::initialization::MakeHash(buildingType) : 0;
}

// Linux XP2 RVA 0x21eeaa0
void Building_YieldPerEra::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
    m_YieldTypeHash = yieldType ? c6::initialization::MakeHash(yieldType) : 0;
}

// XP2 pending 0x2228330
void Building_YieldPerEra::Construct() {
    /* XP2 assembly
    0x2228330: push   r15
    0x2228332: push   r14
    0x2228334: push   rbx
    0x2228335: mov    rbx,rdi
    0x2228338: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222833d: mov    rax,QWORD PTR [rip+0x18f3d2c]        # 3b1c070 <vtable for GameCore::Definition::Building_YieldPerEra+0xf81c8>
    0x2228344: add    rax,0x10
    0x2228348: mov    QWORD PTR [rbx],rax
    0x222834b: lea    r14,[rbx+0x28]
    0x222834f: mov    rdi,r14
    0x2228352: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2228357: lea    rdi,[rbx+0x30]
    0x222835b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2228360: pop    rbx
    0x2228361: pop    r14
    0x2228363: pop    r15
    0x2228365: ret
    0x2228366: mov    r15,rax
    0x2228369: mov    rdi,r14
    0x222836c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2228371: jmp    2228376
    0x2228373: mov    r15,rax
    0x2228376: mov    rdi,rbx
    0x2228379: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222837e: mov    rdi,r15
    0x2228381: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2228330);
}

// XP2 pending 0x2279820
// XP2 pending 0x2279850
void Building_YieldPerEra::Destruct() {
    /* XP2 assembly
    0x2279820: push   rbx
    0x2279821: mov    rbx,rdi
    0x2279824: mov    rax,QWORD PTR [rip+0x18a2845]        # 3b1c070 <vtable for GameCore::Definition::Building_YieldPerEra+0xf81c8>
    0x227982b: add    rax,0x10
    0x227982f: mov    QWORD PTR [rbx],rax
    0x2279832: lea    rdi,[rbx+0x30]
    0x2279836: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227983b: lea    rdi,[rbx+0x28]
    0x227983f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279844: mov    rdi,rbx
    0x2279847: pop    rbx
    0x2279848: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2279850: push   rbx
    0x2279851: mov    rbx,rdi
    0x2279854: call   1e9e750 <GameCore::Definition::Building_YieldPerEra::~Building_YieldPerEra()@plt>
    0x2279859: mov    rdi,rbx
    0x227985c: pop    rbx
    0x227985d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2279820);
}

// XP2 pending 0x231b110
void Building_YieldPerEra::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b110: ret
    */
    ::xp2::unimplemented(0x231b110);
}

} // namespace GameCore::Definition
