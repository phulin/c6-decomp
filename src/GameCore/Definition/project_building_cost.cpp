#include "GameCore/Definition/project_building_cost.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2206840
void Project_BuildingCost::SetConsumedBuildingType(const char* consumedBuildingType) {
    m_ConsumedBuildingType = consumedBuildingType ? consumedBuildingType : "";
    m_ConsumedBuildingTypeHash = consumedBuildingType ? c6::initialization::MakeHash(consumedBuildingType) : 0;
}

// Linux XP2 RVA 0x2206880
void Project_BuildingCost::SetProjectType(const char* projectType) {
    m_ProjectType = projectType ? projectType : "";
    m_ProjectTypeHash = projectType ? c6::initialization::MakeHash(projectType) : 0;
}

// XP2 pending 0x2242fe0
void Project_BuildingCost::Construct() {
    /* XP2 assembly
    0x2242fe0: push   r15
    0x2242fe2: push   r14
    0x2242fe4: push   rbx
    0x2242fe5: mov    rbx,rdi
    0x2242fe8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2242fed: mov    rax,QWORD PTR [rip+0x18d9764]        # 3b1c758 <vtable for GameCore::Definition::Project_BuildingCost+0xf5ef0>
    0x2242ff4: add    rax,0x10
    0x2242ff8: mov    QWORD PTR [rbx],rax
    0x2242ffb: lea    r14,[rbx+0x20]
    0x2242fff: mov    rdi,r14
    0x2243002: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2243007: lea    rdi,[rbx+0x28]
    0x224300b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2243010: pop    rbx
    0x2243011: pop    r14
    0x2243013: pop    r15
    0x2243015: ret
    0x2243016: mov    r15,rax
    0x2243019: mov    rdi,r14
    0x224301c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2243021: jmp    2243026
    0x2243023: mov    r15,rax
    0x2243026: mov    rdi,rbx
    0x2243029: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x224302e: mov    rdi,r15
    0x2243031: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2242fe0);
}

// XP2 pending 0x227eca0
// XP2 pending 0x227ecd0
void Project_BuildingCost::Destruct() {
    /* XP2 assembly
    0x227eca0: push   rbx
    0x227eca1: mov    rbx,rdi
    0x227eca4: mov    rax,QWORD PTR [rip+0x189daad]        # 3b1c758 <vtable for GameCore::Definition::Project_BuildingCost+0xf5ef0>
    0x227ecab: add    rax,0x10
    0x227ecaf: mov    QWORD PTR [rbx],rax
    0x227ecb2: lea    rdi,[rbx+0x28]
    0x227ecb6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ecbb: lea    rdi,[rbx+0x20]
    0x227ecbf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ecc4: mov    rdi,rbx
    0x227ecc7: pop    rbx
    0x227ecc8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227ecd0: push   rbx
    0x227ecd1: mov    rbx,rdi
    0x227ecd4: call   1f7bf10 <GameCore::Definition::Project_BuildingCost::~Project_BuildingCost()@plt>
    0x227ecd9: mov    rdi,rbx
    0x227ecdc: pop    rbx
    0x227ecdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227eca0);
}

// XP2 pending 0x231d590
void Project_BuildingCost::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d590: ret
    */
    ::xp2::unimplemented(0x231d590);
}

} // namespace GameCore::Definition
