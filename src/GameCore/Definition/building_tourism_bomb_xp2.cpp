#include "GameCore/Definition/building_tourism_bomb_xp2.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ee260
void Building_TourismBomb_XP2::SetBuildingType(const char* buildingType) {
    m_BuildingType = buildingType ? buildingType : "";
    m_BuildingTypeHash = buildingType ? c6::initialization::MakeHash(buildingType) : 0;
}

// XP2 pending 0x2227820
void Building_TourismBomb_XP2::Construct() {
    /* XP2 assembly
    0x2227820: push   r14
    0x2227822: push   rbx
    0x2227823: push   rax
    0x2227824: mov    rbx,rdi
    0x2227827: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222782c: mov    rax,QWORD PTR [rip+0x18e9a95]        # 3b112c8 <vtable for GameCore::Definition::Building_TourismBomb_XP2+0xed560>
    0x2227833: add    rax,0x10
    0x2227837: mov    QWORD PTR [rbx],rax
    0x222783a: lea    rdi,[rbx+0x20]
    0x222783e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2227843: add    rsp,0x8
    0x2227847: pop    rbx
    0x2227848: pop    r14
    0x222784a: ret
    0x222784b: mov    r14,rax
    0x222784e: mov    rdi,rbx
    0x2227851: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2227856: mov    rdi,r14
    0x2227859: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2227820);
}

// XP2 pending 0x2279680
// XP2 pending 0x22796b0
void Building_TourismBomb_XP2::Destruct() {
    /* XP2 assembly
    0x2279680: push   rbx
    0x2279681: mov    rbx,rdi
    0x2279684: mov    rax,QWORD PTR [rip+0x1897c3d]        # 3b112c8 <vtable for GameCore::Definition::Building_TourismBomb_XP2+0xed560>
    0x227968b: add    rax,0x10
    0x227968f: mov    QWORD PTR [rbx],rax
    0x2279692: lea    rdi,[rbx+0x20]
    0x2279696: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227969b: mov    rdi,rbx
    0x227969e: pop    rbx
    0x227969f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x22796b0: push   rbx
    0x22796b1: mov    rbx,rdi
    0x22796b4: call   1f26c70 <GameCore::Definition::Building_TourismBomb_XP2::~Building_TourismBomb_XP2()@plt>
    0x22796b9: mov    rdi,rbx
    0x22796bc: pop    rbx
    0x22796bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2279680);
}

// XP2 pending 0x231b040
void Building_TourismBomb_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b040: push   r14
    0x231b042: push   rbx
    0x231b043: push   rax
    0x231b044: mov    r14,rsi
    0x231b047: mov    rbx,rdi
    0x231b04a: call   1f0beb0 <GameCore::Definition::Building_TourismBomb_XP2::GetTypeName() const@plt>
    0x231b04f: mov    rdi,rbx
    0x231b052: mov    rsi,r14
    0x231b055: mov    rdx,rax
    0x231b058: add    rsp,0x8
    0x231b05c: pop    rbx
    0x231b05d: pop    r14
    0x231b05f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231b040);
}

// Linux XP2 RVA 0x231b070
const char* Building_TourismBomb_XP2::GetTypeName() const {
    return m_BuildingType.c_str();
}

} // namespace GameCore::Definition
