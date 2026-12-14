#include "GameCore/Definition/great_person_individual.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fc5d0
void GreatPersonIndividual::SetActionEffectTextOverride(const char* actionEffectTextOverride) {
    if (actionEffectTextOverride) m_ActionEffectTextOverride = actionEffectTextOverride;
    else m_ActionEffectTextOverride.reset();
    m_ActionEffectTextOverrideHash = actionEffectTextOverride ? c6::initialization::MakeHash(actionEffectTextOverride) : 0;
}

// Linux XP2 RVA 0x21fc650
void GreatPersonIndividual::SetActionNameTextOverride(const char* actionNameTextOverride) {
    if (actionNameTextOverride) m_ActionNameTextOverride = actionNameTextOverride;
    else m_ActionNameTextOverride.reset();
    m_ActionNameTextOverrideHash = actionNameTextOverride ? c6::initialization::MakeHash(actionNameTextOverride) : 0;
}

// Linux XP2 RVA 0x21fc6d0
void GreatPersonIndividual::SetActionRequiresCityGreatWorkObjectType(const char* actionRequiresCityGreatWorkObjectType) {
    if (actionRequiresCityGreatWorkObjectType) m_ActionRequiresCityGreatWorkObjectType = actionRequiresCityGreatWorkObjectType;
    else m_ActionRequiresCityGreatWorkObjectType.reset();
    m_ActionRequiresCityGreatWorkObjectTypeHash = actionRequiresCityGreatWorkObjectType ? c6::initialization::MakeHash(actionRequiresCityGreatWorkObjectType) : 0;
}

// Linux XP2 RVA 0x21fc750
void GreatPersonIndividual::SetActionRequiresCompletedDistrictType(const char* actionRequiresCompletedDistrictType) {
    if (actionRequiresCompletedDistrictType) m_ActionRequiresCompletedDistrictType = actionRequiresCompletedDistrictType;
    else m_ActionRequiresCompletedDistrictType.reset();
    m_ActionRequiresCompletedDistrictTypeHash = actionRequiresCompletedDistrictType ? c6::initialization::MakeHash(actionRequiresCompletedDistrictType) : 0;
}

// Linux XP2 RVA 0x21fc7d0
void GreatPersonIndividual::SetActionRequiresMilitaryUnitDomain(const char* actionRequiresMilitaryUnitDomain) {
    if (actionRequiresMilitaryUnitDomain) m_ActionRequiresMilitaryUnitDomain = actionRequiresMilitaryUnitDomain;
    else m_ActionRequiresMilitaryUnitDomain.reset();
    m_ActionRequiresMilitaryUnitDomainHash = actionRequiresMilitaryUnitDomain ? c6::initialization::MakeHash(actionRequiresMilitaryUnitDomain) : 0;
}

// Linux XP2 RVA 0x21fc850
void GreatPersonIndividual::SetActionRequiresMissingBuildingType(const char* actionRequiresMissingBuildingType) {
    if (actionRequiresMissingBuildingType) m_ActionRequiresMissingBuildingType = actionRequiresMissingBuildingType;
    else m_ActionRequiresMissingBuildingType.reset();
    m_ActionRequiresMissingBuildingTypeHash = actionRequiresMissingBuildingType ? c6::initialization::MakeHash(actionRequiresMissingBuildingType) : 0;
}

// Linux XP2 RVA 0x21fc8d0
void GreatPersonIndividual::SetActionRequiresNearbyUnitWithTagA(const char* actionRequiresNearbyUnitWithTagA) {
    if (actionRequiresNearbyUnitWithTagA) m_ActionRequiresNearbyUnitWithTagA = actionRequiresNearbyUnitWithTagA;
    else m_ActionRequiresNearbyUnitWithTagA.reset();
}

// Linux XP2 RVA 0x21fc940
void GreatPersonIndividual::SetActionRequiresNearbyUnitWithTagB(const char* actionRequiresNearbyUnitWithTagB) {
    if (actionRequiresNearbyUnitWithTagB) m_ActionRequiresNearbyUnitWithTagB = actionRequiresNearbyUnitWithTagB;
    else m_ActionRequiresNearbyUnitWithTagB.reset();
}

// Linux XP2 RVA 0x21fc9b0
void GreatPersonIndividual::SetActionRequiresOnOrAdjacentFeatureType(const char* actionRequiresOnOrAdjacentFeatureType) {
    if (actionRequiresOnOrAdjacentFeatureType) m_ActionRequiresOnOrAdjacentFeatureType = actionRequiresOnOrAdjacentFeatureType;
    else m_ActionRequiresOnOrAdjacentFeatureType.reset();
    m_ActionRequiresOnOrAdjacentFeatureTypeHash = actionRequiresOnOrAdjacentFeatureType ? c6::initialization::MakeHash(actionRequiresOnOrAdjacentFeatureType) : 0;
}

// Linux XP2 RVA 0x21fca30
void GreatPersonIndividual::SetActionRequiresUnitMilitaryFormation(const char* actionRequiresUnitMilitaryFormation) {
    if (actionRequiresUnitMilitaryFormation) m_ActionRequiresUnitMilitaryFormation = actionRequiresUnitMilitaryFormation;
    else m_ActionRequiresUnitMilitaryFormation.reset();
    m_ActionRequiresUnitMilitaryFormationHash = actionRequiresUnitMilitaryFormation ? c6::initialization::MakeHash(actionRequiresUnitMilitaryFormation) : 0;
}

// Linux XP2 RVA 0x21fcab0
void GreatPersonIndividual::SetBirthEffectTextOverride(const char* birthEffectTextOverride) {
    if (birthEffectTextOverride) m_BirthEffectTextOverride = birthEffectTextOverride;
    else m_BirthEffectTextOverride.reset();
    m_BirthEffectTextOverrideHash = birthEffectTextOverride ? c6::initialization::MakeHash(birthEffectTextOverride) : 0;
}

// Linux XP2 RVA 0x21fcb30
void GreatPersonIndividual::SetBirthNameTextOverride(const char* birthNameTextOverride) {
    if (birthNameTextOverride) m_BirthNameTextOverride = birthNameTextOverride;
    else m_BirthNameTextOverride.reset();
    m_BirthNameTextOverrideHash = birthNameTextOverride ? c6::initialization::MakeHash(birthNameTextOverride) : 0;
}

// Linux XP2 RVA 0x21fcbb0
void GreatPersonIndividual::SetEraType(const char* eraType) {
    m_EraType = eraType ? eraType : "";
}

// Linux XP2 RVA 0x21fcbd0
void GreatPersonIndividual::SetGender(const char* gender) {
    m_Gender = gender ? gender : "";
    m_GenderHash = gender ? c6::initialization::MakeHash(gender) : 0;
}

// Linux XP2 RVA 0x21fcc10
void GreatPersonIndividual::SetGreatPersonClassType(const char* greatPersonClassType) {
    m_GreatPersonClassType = greatPersonClassType ? greatPersonClassType : "";
}

// Linux XP2 RVA 0x21fcc30
void GreatPersonIndividual::SetGreatPersonIndividualType(const char* greatPersonIndividualType) {
    m_GreatPersonIndividualType = greatPersonIndividualType ? greatPersonIndividualType : "";
    m_GreatPersonIndividualTypeHash = greatPersonIndividualType ? c6::initialization::MakeHash(greatPersonIndividualType) : 0;
}

// Linux XP2 RVA 0x21fcc70
void GreatPersonIndividual::SetName(const char* name) {
    m_Name = name ? name : "";
}

// XP2 pending 0x2237c20
void GreatPersonIndividual::Construct() {
    /* XP2 assembly
    0x2237c20: push   rbp
    0x2237c21: push   r15
    0x2237c23: push   r14
    0x2237c25: push   r13
    0x2237c27: push   r12
    0x2237c29: push   rbx
    0x2237c2a: sub    rsp,0x68
    0x2237c2e: mov    rbx,rdi
    0x2237c31: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2237c36: mov    rax,QWORD PTR [rip+0x18e4c33]        # 3b1c870 <vtable for GameCore::Definition::GreatPersonIndividual+0xf7208>
    0x2237c3d: add    rax,0x10
    0x2237c41: mov    QWORD PTR [rbx],rax
    0x2237c44: lea    rdi,[rbx+0x4c]
    0x2237c48: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2237c4d: lea    rdi,[rbx+0x54]
    0x2237c51: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2237c56: lea    rdi,[rbx+0x5c]
    0x2237c5a: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2237c5f: lea    rdi,[rbx+0x64]
    0x2237c63: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2237c68: lea    r14,[rbx+0x70]
    0x2237c6c: mov    rdi,r14
    0x2237c6f: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2237c74: lea    r15,[rbx+0x78]
    0x2237c78: mov    rdi,r15
    0x2237c7b: mov    QWORD PTR [rsp+0x60],r14
    0x2237c80: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2237c85: mov    rbp,rbx
    0x2237c88: sub    rbp,0xffffffffffffff80
    0x2237c8c: mov    rdi,rbp
    0x2237c8f: mov    QWORD PTR [rsp+0x58],r15
    0x2237c94: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2237c99: lea    r12,[rbx+0x88]
    0x2237ca0: mov    rdi,r12
    0x2237ca3: mov    QWORD PTR [rsp+0x50],rbp
    0x2237ca8: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2237cad: lea    r13,[rbx+0x90]
    0x2237cb4: mov    rdi,r13
    0x2237cb7: mov    QWORD PTR [rsp+0x48],r12
    0x2237cbc: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2237cc1: lea    rdi,[rbx+0x98]
    0x2237cc8: mov    QWORD PTR [rsp+0x38],rdi
    0x2237ccd: mov    QWORD PTR [rsp+0x40],r13
    0x2237cd2: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237cd7: lea    rdi,[rbx+0xa8]
    0x2237cde: mov    QWORD PTR [rsp+0x30],rdi
    0x2237ce3: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237ce8: lea    rdi,[rbx+0xb8]
    0x2237cef: mov    QWORD PTR [rsp+0x28],rdi
    0x2237cf4: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237cf9: lea    rdi,[rbx+0xc8]
    0x2237d00: mov    QWORD PTR [rsp+0x20],rdi
    0x2237d05: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237d0a: lea    rdi,[rbx+0xd8]
    0x2237d11: mov    QWORD PTR [rsp+0x18],rdi
    0x2237d16: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237d1b: lea    rdi,[rbx+0xe8]
    0x2237d22: mov    QWORD PTR [rsp+0x10],rdi
    0x2237d27: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237d2c: lea    rdi,[rbx+0xf8]
    0x2237d33: mov    QWORD PTR [rsp+0x8],rdi
    0x2237d38: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237d3d: lea    r13,[rbx+0x108]
    0x2237d44: mov    rdi,r13
    0x2237d47: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237d4c: lea    r14,[rbx+0x118]
    0x2237d53: mov    rdi,r14
    0x2237d56: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237d5b: lea    r12,[rbx+0x128]
    0x2237d62: mov    rdi,r12
    0x2237d65: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237d6a: lea    r15,[rbx+0x138]
    0x2237d71: mov    rdi,r15
    0x2237d74: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237d79: lea    rdi,[rbx+0x148]
    0x2237d80: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237d85: add    rbx,0x190
    0x2237d8c: mov    rdi,rbx
    0x2237d8f: add    rsp,0x68
    0x2237d93: pop    rbx
    0x2237d94: pop    r12
    0x2237d96: pop    r13
    0x2237d98: pop    r14
    0x2237d9a: pop    r15
    0x2237d9c: pop    rbp
    0x2237d9d: jmp    1eae810 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork>::DefinitionReferenceCollection()@plt>
    0x2237da2: mov    rbp,rax
    0x2237da5: mov    rdi,r15
    0x2237da8: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2237dad: jmp    2237db2
    0x2237daf: mov    rbp,rax
    0x2237db2: mov    rdi,r12
    0x2237db5: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2237dba: jmp    2237dbf
    0x2237dbc: mov    rbp,rax
    0x2237dbf: mov    rdi,r14
    0x2237dc2: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2237dc7: jmp    2237dcc
    0x2237dc9: mov    rbp,rax
    0x2237dcc: mov    rdi,r13
    0x2237dcf: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2237dd4: jmp    2237dd9
    0x2237dd6: mov    rbp,rax
    0x2237dd9: mov    rdi,QWORD PTR [rsp+0x8]
    0x2237dde: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2237de3: mov    rdi,QWORD PTR [rsp+0x10]
    0x2237de8: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2237ded: mov    rdi,QWORD PTR [rsp+0x18]
    0x2237df2: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2237df7: mov    rdi,QWORD PTR [rsp+0x20]
    0x2237dfc: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2237e01: mov    rdi,QWORD PTR [rsp+0x28]
    0x2237e06: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2237e0b: mov    rdi,QWORD PTR [rsp+0x30]
    0x2237e10: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2237e15: mov    rdi,QWORD PTR [rsp+0x38]
    0x2237e1a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2237e1f: mov    rdi,QWORD PTR [rsp+0x40]
    0x2237e24: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2237e29: mov    rdi,QWORD PTR [rsp+0x48]
    0x2237e2e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2237e33: mov    rdi,QWORD PTR [rsp+0x50]
    0x2237e38: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2237e3d: mov    rdi,QWORD PTR [rsp+0x58]
    0x2237e42: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2237e47: mov    rdi,QWORD PTR [rsp+0x60]
    0x2237e4c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2237e51: mov    rdi,rbx
    0x2237e54: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2237e59: mov    rdi,rbp
    0x2237e5c: call   1f76d40 <_Unwind_Resume@plt>
    0x2237e61: mov    rbp,rax
    0x2237e64: jmp    2237de3
    0x2237e69: mov    rbp,rax
    0x2237e6c: jmp    2237ded
    0x2237e71: mov    rbp,rax
    0x2237e74: jmp    2237df7
    0x2237e76: mov    rbp,rax
    0x2237e79: jmp    2237e01
    0x2237e7b: mov    rbp,rax
    0x2237e7e: jmp    2237e0b
    0x2237e80: mov    rbp,rax
    0x2237e83: jmp    2237e15
    0x2237e85: mov    rbp,rax
    0x2237e88: jmp    2237e1f
    0x2237e8a: mov    rbp,rax
    0x2237e8d: jmp    2237e29
    0x2237e8f: mov    rbp,rax
    0x2237e92: jmp    2237e33
    0x2237e94: mov    rbp,rax
    0x2237e97: jmp    2237e3d
    0x2237e99: mov    rbp,rax
    0x2237e9c: jmp    2237e47
    0x2237e9e: mov    rbp,rax
    0x2237ea1: jmp    2237e51
    */
    ::xp2::unimplemented(0x2237c20);
}

// XP2 pending 0x227cc60
// XP2 pending 0x227cd50
void GreatPersonIndividual::Destruct() {
    /* XP2 assembly
    0x227cc60: push   rbx
    0x227cc61: mov    rbx,rdi
    0x227cc64: mov    rax,QWORD PTR [rip+0x189fc05]        # 3b1c870 <vtable for GameCore::Definition::GreatPersonIndividual+0xf7208>
    0x227cc6b: add    rax,0x10
    0x227cc6f: mov    QWORD PTR [rbx],rax
    0x227cc72: lea    rdi,[rbx+0x190]
    0x227cc79: call   1f9c480 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork>::~DefinitionReferenceCollection()@plt>
    0x227cc7e: lea    rdi,[rbx+0x148]
    0x227cc85: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227cc8a: lea    rdi,[rbx+0x138]
    0x227cc91: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227cc96: lea    rdi,[rbx+0x128]
    0x227cc9d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227cca2: lea    rdi,[rbx+0x118]
    0x227cca9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ccae: lea    rdi,[rbx+0x108]
    0x227ccb5: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ccba: lea    rdi,[rbx+0xf8]
    0x227ccc1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ccc6: lea    rdi,[rbx+0xe8]
    0x227cccd: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ccd2: lea    rdi,[rbx+0xd8]
    0x227ccd9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ccde: lea    rdi,[rbx+0xc8]
    0x227cce5: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ccea: lea    rdi,[rbx+0xb8]
    0x227ccf1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ccf6: lea    rdi,[rbx+0xa8]
    0x227ccfd: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227cd02: lea    rdi,[rbx+0x98]
    0x227cd09: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227cd0e: lea    rdi,[rbx+0x90]
    0x227cd15: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cd1a: lea    rdi,[rbx+0x88]
    0x227cd21: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cd26: mov    rdi,rbx
    0x227cd29: sub    rdi,0xffffffffffffff80
    0x227cd2d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cd32: lea    rdi,[rbx+0x78]
    0x227cd36: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cd3b: lea    rdi,[rbx+0x70]
    0x227cd3f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cd44: mov    rdi,rbx
    0x227cd47: pop    rbx
    0x227cd48: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227cd50: push   rbx
    0x227cd51: mov    rbx,rdi
    0x227cd54: call   1e39320 <GameCore::Definition::GreatPersonIndividual::~GreatPersonIndividual()@plt>
    0x227cd59: mov    rdi,rbx
    0x227cd5c: pop    rbx
    0x227cd5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227cc60);
}

// XP2 pending 0x231c700
void GreatPersonIndividual::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c700: push   r14
    0x231c702: push   rbx
    0x231c703: push   rax
    0x231c704: mov    r14,rsi
    0x231c707: mov    rbx,rdi
    0x231c70a: call   1ecced0 <GameCore::Definition::GreatPersonIndividual::GetTypeName() const@plt>
    0x231c70f: mov    rdi,rbx
    0x231c712: mov    rsi,r14
    0x231c715: mov    rdx,rax
    0x231c718: add    rsp,0x8
    0x231c71c: pop    rbx
    0x231c71d: pop    r14
    0x231c71f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231c700);
}

// Linux XP2 RVA 0x29074b0
const char* GreatPersonIndividual::GetGreatPersonClassType() const {
    return m_GreatPersonClassType.c_str();
}

// Linux XP2 RVA 0x29d40b0
const char* GreatPersonIndividual::GetBirthNameTextOverride() const {
    return m_BirthNameTextOverride ? m_BirthNameTextOverride->c_str() : nullptr;
}

// Linux XP2 RVA 0x29d40e0
const char* GreatPersonIndividual::GetBirthEffectTextOverride() const {
    return m_BirthEffectTextOverride ? m_BirthEffectTextOverride->c_str() : nullptr;
}

} // namespace GameCore::Definition
