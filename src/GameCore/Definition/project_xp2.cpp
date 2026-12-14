#include "GameCore/Definition/project_xp2.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d6190
const char* Project_XP2::GetCreateBuilding() const {
    return m_CreateBuilding ? m_CreateBuilding->c_str() : nullptr;
}

// Linux XP2 RVA 0x2207020
void Project_XP2::SetCreateBuilding(const char* createBuilding) {
    if (createBuilding) m_CreateBuilding = createBuilding;
    else m_CreateBuilding.reset();
    m_CreateBuildingHash = createBuilding ? c6::initialization::MakeHash(createBuilding) : 0;
}

// Linux XP2 RVA 0x22070a0
void Project_XP2::SetProjectType(const char* projectType) {
    m_ProjectType = projectType ? projectType : "";
    m_ProjectTypeHash = projectType ? c6::initialization::MakeHash(projectType) : 0;
}

// Linux XP2 RVA 0x22070e0
void Project_XP2::SetRequiredBuilding(const char* requiredBuilding) {
    if (requiredBuilding) m_RequiredBuilding = requiredBuilding;
    else m_RequiredBuilding.reset();
    m_RequiredBuildingHash = requiredBuilding ? c6::initialization::MakeHash(requiredBuilding) : 0;
}

// XP2 pending 0x2243880
void Project_XP2::Construct() {
    /* XP2 assembly
    0x2243880: push   r15
    0x2243882: push   r14
    0x2243884: push   r12
    0x2243886: push   rbx
    0x2243887: push   rax
    0x2243888: mov    rbx,rdi
    0x224388b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2243890: mov    rax,QWORD PTR [rip+0x18cfa61]        # 3b132f8 <vtable for GameCore::Definition::Project_XP2+0xec950>
    0x2243897: add    rax,0x10
    0x224389b: mov    QWORD PTR [rbx],rax
    0x224389e: lea    rdi,[rbx+0x2c]
    0x22438a2: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x22438a7: lea    r14,[rbx+0x38]
    0x22438ab: mov    rdi,r14
    0x22438ae: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22438b3: lea    r12,[rbx+0x40]
    0x22438b7: mov    rdi,r12
    0x22438ba: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22438bf: lea    rdi,[rbx+0x50]
    0x22438c3: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22438c8: lea    rdi,[rbx+0x61]
    0x22438cc: call   1ea2c90 <GameCore::Optional<bool>::Optional()@plt>
    0x22438d1: lea    rdi,[rbx+0x68]
    0x22438d5: call   1e93fe0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_BuildingCost>::DefinitionReferenceCollection()@plt>
    0x22438da: add    rbx,0x88
    0x22438e1: mov    rdi,rbx
    0x22438e4: add    rsp,0x8
    0x22438e8: pop    rbx
    0x22438e9: pop    r12
    0x22438eb: pop    r14
    0x22438ed: pop    r15
    0x22438ef: jmp    1f002a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>::DefinitionReferenceCollection()@plt>
    0x22438f4: mov    r15,rax
    0x22438f7: mov    rdi,r12
    0x22438fa: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22438ff: jmp    2243904
    0x2243901: mov    r15,rax
    0x2243904: mov    rdi,r14
    0x2243907: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x224390c: jmp    2243911
    0x224390e: mov    r15,rax
    0x2243911: mov    rdi,rbx
    0x2243914: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2243919: mov    rdi,r15
    0x224391c: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2243880);
}

// XP2 pending 0x227ee60
// XP2 pending 0x227eeb0
void Project_XP2::Destruct() {
    /* XP2 assembly
    0x227ee60: push   rbx
    0x227ee61: mov    rbx,rdi
    0x227ee64: mov    rax,QWORD PTR [rip+0x189448d]        # 3b132f8 <vtable for GameCore::Definition::Project_XP2+0xec950>
    0x227ee6b: add    rax,0x10
    0x227ee6f: mov    QWORD PTR [rbx],rax
    0x227ee72: lea    rdi,[rbx+0x88]
    0x227ee79: call   1eb3180 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>::~DefinitionReferenceCollection()@plt>
    0x227ee7e: lea    rdi,[rbx+0x68]
    0x227ee82: call   1e8c390 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_BuildingCost>::~DefinitionReferenceCollection()@plt>
    0x227ee87: lea    rdi,[rbx+0x50]
    0x227ee8b: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ee90: lea    rdi,[rbx+0x40]
    0x227ee94: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ee99: lea    rdi,[rbx+0x38]
    0x227ee9d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227eea2: mov    rdi,rbx
    0x227eea5: pop    rbx
    0x227eea6: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227eeb0: push   rbx
    0x227eeb1: mov    rbx,rdi
    0x227eeb4: call   1f79720 <GameCore::Definition::Project_XP2::~Project_XP2()@plt>
    0x227eeb9: mov    rdi,rbx
    0x227eebc: pop    rbx
    0x227eebd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227ee60);
}

// XP2 pending 0x231d680
void Project_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d680: push   r14
    0x231d682: push   rbx
    0x231d683: push   rax
    0x231d684: mov    r14,rsi
    0x231d687: mov    rbx,rdi
    0x231d68a: call   1ebd220 <GameCore::Definition::Project_XP2::GetTypeName() const@plt>
    0x231d68f: mov    rdi,rbx
    0x231d692: mov    rsi,r14
    0x231d695: mov    rdx,rax
    0x231d698: add    rsp,0x8
    0x231d69c: pop    rbx
    0x231d69d: pop    r14
    0x231d69f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231d680);
}

// Linux XP2 RVA 0x231d6b0
const char* Project_XP2::GetTypeName() const {
    return m_ProjectType.c_str();
}

} // namespace GameCore::Definition
