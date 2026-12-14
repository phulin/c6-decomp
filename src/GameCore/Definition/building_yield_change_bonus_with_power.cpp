#include "GameCore/Definition/building_yield_change_bonus_with_power.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ee7a0
void Building_YieldChangeBonusWithPower::SetBuildingType(const char* buildingType) {
    m_BuildingType = buildingType ? buildingType : "";
    m_BuildingTypeHash = buildingType ? c6::initialization::MakeHash(buildingType) : 0;
}

// Linux XP2 RVA 0x21ee7e0
void Building_YieldChangeBonusWithPower::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
}

// XP2 pending 0x2227e20
void Building_YieldChangeBonusWithPower::Construct() {
    /* XP2 assembly
    0x2227e20: push   r15
    0x2227e22: push   r14
    0x2227e24: push   rbx
    0x2227e25: mov    rbx,rdi
    0x2227e28: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2227e2d: mov    rax,QWORD PTR [rip+0x18e5834]        # 3b0d668 <vtable for GameCore::Definition::Building_YieldChangeBonusWithPower+0xe9840>
    0x2227e34: add    rax,0x10
    0x2227e38: mov    QWORD PTR [rbx],rax
    0x2227e3b: lea    r14,[rbx+0x20]
    0x2227e3f: mov    rdi,r14
    0x2227e42: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2227e47: lea    rdi,[rbx+0x28]
    0x2227e4b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2227e50: pop    rbx
    0x2227e51: pop    r14
    0x2227e53: pop    r15
    0x2227e55: ret
    0x2227e56: mov    r15,rax
    0x2227e59: mov    rdi,r14
    0x2227e5c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2227e61: jmp    2227e66
    0x2227e63: mov    r15,rax
    0x2227e66: mov    rdi,rbx
    0x2227e69: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2227e6e: mov    rdi,r15
    0x2227e71: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2227e20);
}

// XP2 pending 0x2279770
// XP2 pending 0x22797a0
void Building_YieldChangeBonusWithPower::Destruct() {
    /* XP2 assembly
    0x2279770: push   rbx
    0x2279771: mov    rbx,rdi
    0x2279774: mov    rax,QWORD PTR [rip+0x1893eed]        # 3b0d668 <vtable for GameCore::Definition::Building_YieldChangeBonusWithPower+0xe9840>
    0x227977b: add    rax,0x10
    0x227977f: mov    QWORD PTR [rbx],rax
    0x2279782: lea    rdi,[rbx+0x28]
    0x2279786: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227978b: lea    rdi,[rbx+0x20]
    0x227978f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279794: mov    rdi,rbx
    0x2279797: pop    rbx
    0x2279798: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x22797a0: push   rbx
    0x22797a1: mov    rbx,rdi
    0x22797a4: call   1ef7900 <GameCore::Definition::Building_YieldChangeBonusWithPower::~Building_YieldChangeBonusWithPower()@plt>
    0x22797a9: mov    rdi,rbx
    0x22797ac: pop    rbx
    0x22797ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2279770);
}

// XP2 pending 0x231b0d0
void Building_YieldChangeBonusWithPower::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b0d0: ret
    */
    ::xp2::unimplemented(0x231b0d0);
}

} // namespace GameCore::Definition
