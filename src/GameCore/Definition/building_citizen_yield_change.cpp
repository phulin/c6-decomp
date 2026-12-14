#include "GameCore/Definition/building_citizen_yield_change.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21edb80
void Building_CitizenYieldChange::SetBuildingType(const char* buildingType) {
    m_BuildingType = buildingType ? buildingType : "";
    m_BuildingTypeHash = buildingType ? c6::initialization::MakeHash(buildingType) : 0;
}

// Linux XP2 RVA 0x21edbc0
void Building_CitizenYieldChange::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
    m_YieldTypeHash = yieldType ? c6::initialization::MakeHash(yieldType) : 0;
}

// XP2 pending 0x2226f30
void Building_CitizenYieldChange::Construct() {
    /* XP2 assembly
    0x2226f30: push   r15
    0x2226f32: push   r14
    0x2226f34: push   rbx
    0x2226f35: mov    rbx,rdi
    0x2226f38: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2226f3d: mov    rax,QWORD PTR [rip+0x18ee994]        # 3b158d8 <vtable for GameCore::Definition::Building_CitizenYieldChange+0xf1c70>
    0x2226f44: add    rax,0x10
    0x2226f48: mov    QWORD PTR [rbx],rax
    0x2226f4b: lea    r14,[rbx+0x28]
    0x2226f4f: mov    rdi,r14
    0x2226f52: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2226f57: lea    rdi,[rbx+0x30]
    0x2226f5b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2226f60: pop    rbx
    0x2226f61: pop    r14
    0x2226f63: pop    r15
    0x2226f65: ret
    0x2226f66: mov    r15,rax
    0x2226f69: mov    rdi,r14
    0x2226f6c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2226f71: jmp    2226f76
    0x2226f73: mov    r15,rax
    0x2226f76: mov    rdi,rbx
    0x2226f79: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2226f7e: mov    rdi,r15
    0x2226f81: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2226f30);
}

// XP2 pending 0x22794f0
// XP2 pending 0x2279520
void Building_CitizenYieldChange::Destruct() {
    /* XP2 assembly
    0x22794f0: push   rbx
    0x22794f1: mov    rbx,rdi
    0x22794f4: mov    rax,QWORD PTR [rip+0x189c3dd]        # 3b158d8 <vtable for GameCore::Definition::Building_CitizenYieldChange+0xf1c70>
    0x22794fb: add    rax,0x10
    0x22794ff: mov    QWORD PTR [rbx],rax
    0x2279502: lea    rdi,[rbx+0x30]
    0x2279506: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227950b: lea    rdi,[rbx+0x28]
    0x227950f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279514: mov    rdi,rbx
    0x2279517: pop    rbx
    0x2279518: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2279520: push   rbx
    0x2279521: mov    rbx,rdi
    0x2279524: call   1e97a90 <GameCore::Definition::Building_CitizenYieldChange::~Building_CitizenYieldChange()@plt>
    0x2279529: mov    rdi,rbx
    0x227952c: pop    rbx
    0x227952d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x22794f0);
}

// XP2 pending 0x231b000
void Building_CitizenYieldChange::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b000: ret
    */
    ::xp2::unimplemented(0x231b000);
}

} // namespace GameCore::Definition
