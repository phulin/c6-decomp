#include "GameCore/Definition/district.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21127d0
int32_t District::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x21f4860
void District::SetAdvisorType(const char* advisorType) {
    if (advisorType) m_AdvisorType = advisorType;
    else m_AdvisorType.reset();
}

// Linux XP2 RVA 0x21f48d0
void District::SetCostProgressionModel(const char* costProgressionModel) {
    m_CostProgressionModel = costProgressionModel ? costProgressionModel : "";
    m_CostProgressionModelHash = costProgressionModel ? c6::initialization::MakeHash(costProgressionModel) : 0;
}

// Linux XP2 RVA 0x21f4910
void District::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x21f4980
void District::SetDistrictType(const char* districtType) {
    m_DistrictType = districtType ? districtType : "";
    m_DistrictTypeHash = districtType ? c6::initialization::MakeHash(districtType) : 0;
}

// Linux XP2 RVA 0x21f49c0
void District::SetMilitaryDomain(const char* militaryDomain) {
    m_MilitaryDomain = militaryDomain ? militaryDomain : "";
    m_MilitaryDomainHash = militaryDomain ? c6::initialization::MakeHash(militaryDomain) : 0;
}

// Linux XP2 RVA 0x21f4a00
void District::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21f4a20
void District::SetPlunderType(const char* plunderType) {
    m_PlunderType = plunderType ? plunderType : "";
    m_PlunderTypeHash = plunderType ? c6::initialization::MakeHash(plunderType) : 0;
}

// Linux XP2 RVA 0x21f4a60
void District::SetPrereqCivic(const char* prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.reset();
}

// Linux XP2 RVA 0x21f4ad0
void District::SetPrereqTech(const char* prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.reset();
}

// Linux XP2 RVA 0x21f4b40
void District::SetTraitType(const char* traitType) {
    if (traitType) m_TraitType = traitType;
    else m_TraitType.reset();
}

// XP2 pending 0x222e470
void District::Construct() {
    /* XP2 assembly
    0x222e470: push   rbp
    0x222e471: push   r15
    0x222e473: push   r14
    0x222e475: push   r13
    0x222e477: push   r12
    0x222e479: push   rbx
    0x222e47a: sub    rsp,0x28
    0x222e47e: mov    rbx,rdi
    0x222e481: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222e486: mov    rax,QWORD PTR [rip+0x18f27bb]        # 3b20c48 <vtable for GameCore::Definition::District+0xfc420>
    0x222e48d: add    rax,0x10
    0x222e491: mov    QWORD PTR [rbx],rax
    0x222e494: lea    rdi,[rbx+0x50]
    0x222e498: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x222e49d: lea    rdi,[rbx+0x58]
    0x222e4a1: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x222e4a6: lea    r14,[rbx+0x68]
    0x222e4aa: mov    rdi,r14
    0x222e4ad: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222e4b2: lea    rbp,[rbx+0x70]
    0x222e4b6: mov    rdi,rbp
    0x222e4b9: mov    QWORD PTR [rsp+0x20],r14
    0x222e4be: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222e4c3: lea    r15,[rbx+0x78]
    0x222e4c7: mov    rdi,r15
    0x222e4ca: mov    QWORD PTR [rsp+0x18],rbp
    0x222e4cf: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222e4d4: mov    r13,rbx
    0x222e4d7: sub    r13,0xffffffffffffff80
    0x222e4db: mov    rdi,r13
    0x222e4de: mov    QWORD PTR [rsp+0x10],r15
    0x222e4e3: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222e4e8: lea    rbp,[rbx+0x88]
    0x222e4ef: mov    rdi,rbp
    0x222e4f2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222e4f7: lea    r14,[rbx+0x90]
    0x222e4fe: mov    rdi,r14
    0x222e501: mov    QWORD PTR [rsp+0x8],rbp
    0x222e506: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222e50b: lea    r15,[rbx+0xa0]
    0x222e512: mov    rdi,r15
    0x222e515: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222e51a: lea    r12,[rbx+0xb0]
    0x222e521: mov    rdi,r12
    0x222e524: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222e529: lea    rbp,[rbx+0xc0]
    0x222e530: mov    rdi,rbp
    0x222e533: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222e538: lea    rdi,[rbx+0xd0]
    0x222e53f: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222e544: lea    rdi,[rbx+0xe2]
    0x222e54b: call   1ea2c90 <GameCore::Optional<bool>::Optional()@plt>
    0x222e550: lea    rdi,[rbx+0xe8]
    0x222e557: call   1f94290 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Adjacent_AppealYieldChange>::DefinitionReferenceCollection()@plt>
    0x222e55c: lea    rdi,[rbx+0x100]
    0x222e563: call   1f492a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_Adjacency>::DefinitionReferenceCollection()@plt>
    0x222e568: lea    rdi,[rbx+0x118]
    0x222e56f: call   1e7fb10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AppealHousingChange>::DefinitionReferenceCollection()@plt>
    0x222e574: lea    rdi,[rbx+0x130]
    0x222e57b: call   1ea83e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::DefinitionReferenceCollection()@plt>
    0x222e580: lea    rdi,[rbx+0x148]
    0x222e587: call   1e4f6b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenGreatPersonPoint>::DefinitionReferenceCollection()@plt>
    0x222e58c: lea    rdi,[rbx+0x160]
    0x222e593: call   1ef3a50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenYieldChange>::DefinitionReferenceCollection()@plt>
    0x222e598: lea    rdi,[rbx+0x178]
    0x222e59f: call   1fb6210 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedDistrict>::DefinitionReferenceCollection()@plt>
    0x222e5a4: lea    rdi,[rbx+0x190]
    0x222e5ab: call   1f30ee0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_GreatPersonPoint>::DefinitionReferenceCollection()@plt>
    0x222e5b0: lea    rdi,[rbx+0x1a8]
    0x222e5b7: call   1f46d40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveDistrict>::DefinitionReferenceCollection()@plt>
    0x222e5bc: lea    rdi,[rbx+0x1d0]
    0x222e5c3: call   1f35480 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>::DefinitionReferenceCollection()@plt>
    0x222e5c8: lea    rdi,[rbx+0x1e8]
    0x222e5cf: call   1fa6a30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace>::DefinitionReferenceCollection()@plt>
    0x222e5d4: lea    rdi,[rbx+0x200]
    0x222e5db: call   1fa6a30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace>::DefinitionReferenceCollection()@plt>
    0x222e5e0: lea    rdi,[rbx+0x218]
    0x222e5e7: call   1ee2050 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::DefinitionReferenceCollection()@plt>
    0x222e5ec: lea    rdi,[rbx+0x230]
    0x222e5f3: call   1f3dfd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::DefinitionReferenceCollection()@plt>
    0x222e5f8: lea    rdi,[rbx+0x248]
    0x222e5ff: call   1e848e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_TradeRouteYield>::DefinitionReferenceCollection()@plt>
    0x222e604: add    rbx,0x268
    0x222e60b: mov    rdi,rbx
    0x222e60e: add    rsp,0x28
    0x222e612: pop    rbx
    0x222e613: pop    r12
    0x222e615: pop    r13
    0x222e617: pop    r14
    0x222e619: pop    r15
    0x222e61b: pop    rbp
    0x222e61c: jmp    1fa5ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::DefinitionReferenceCollection()@plt>
    0x222e621: mov    QWORD PTR [rsp],rax
    0x222e625: mov    rdi,rbp
    0x222e628: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222e62d: jmp    222e633
    0x222e62f: mov    QWORD PTR [rsp],rax
    0x222e633: mov    rdi,r12
    0x222e636: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222e63b: jmp    222e641
    0x222e63d: mov    QWORD PTR [rsp],rax
    0x222e641: mov    rdi,r15
    0x222e644: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222e649: jmp    222e64f
    0x222e64b: mov    QWORD PTR [rsp],rax
    0x222e64f: mov    rdi,r14
    0x222e652: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222e657: jmp    222e65d
    0x222e659: mov    QWORD PTR [rsp],rax
    0x222e65d: mov    rdi,QWORD PTR [rsp+0x8]
    0x222e662: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222e667: mov    rdi,r13
    0x222e66a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222e66f: mov    rdi,QWORD PTR [rsp+0x10]
    0x222e674: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222e679: mov    rdi,QWORD PTR [rsp+0x18]
    0x222e67e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222e683: mov    rdi,QWORD PTR [rsp+0x20]
    0x222e688: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222e68d: mov    rdi,rbx
    0x222e690: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222e695: mov    rdi,QWORD PTR [rsp]
    0x222e699: call   1f76d40 <_Unwind_Resume@plt>
    0x222e69e: mov    QWORD PTR [rsp],rax
    0x222e6a2: jmp    222e667
    0x222e6a4: mov    QWORD PTR [rsp],rax
    0x222e6a8: jmp    222e66f
    0x222e6aa: mov    QWORD PTR [rsp],rax
    0x222e6ae: jmp    222e679
    0x222e6b0: mov    QWORD PTR [rsp],rax
    0x222e6b4: jmp    222e683
    0x222e6b6: mov    QWORD PTR [rsp],rax
    0x222e6ba: jmp    222e68d
    */
    ::xp2::unimplemented(0x222e470);
}

// Linux XP2 RVA 0x222e6c0
void District::SetDatabaseRowId(int32_t rowId) {
    m_DatabaseRowId = rowId;
}

// XP2 pending 0x227ad20
// XP2 pending 0x227ae70
void District::Destruct() {
    /* XP2 assembly
    0x227ad20: push   rbx
    0x227ad21: mov    rbx,rdi
    0x227ad24: mov    rax,QWORD PTR [rip+0x18a5f1d]        # 3b20c48 <vtable for GameCore::Definition::District+0xfc420>
    0x227ad2b: add    rax,0x10
    0x227ad2f: mov    QWORD PTR [rbx],rax
    0x227ad32: lea    rdi,[rbx+0x268]
    0x227ad39: call   1e5b120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::~DefinitionReferenceCollection()@plt>
    0x227ad3e: lea    rdi,[rbx+0x248]
    0x227ad45: call   1e80c90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_TradeRouteYield>::~DefinitionReferenceCollection()@plt>
    0x227ad4a: lea    rdi,[rbx+0x230]
    0x227ad51: call   1eb9380 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::~DefinitionReferenceCollection()@plt>
    0x227ad56: lea    rdi,[rbx+0x218]
    0x227ad5d: call   1eaf8d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::~DefinitionReferenceCollection()@plt>
    0x227ad62: lea    rdi,[rbx+0x200]
    0x227ad69: call   1e4bc90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace>::~DefinitionReferenceCollection()@plt>
    0x227ad6e: lea    rdi,[rbx+0x1e8]
    0x227ad75: call   1e4bc90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace>::~DefinitionReferenceCollection()@plt>
    0x227ad7a: lea    rdi,[rbx+0x1d0]
    0x227ad81: call   1e58300 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>::~DefinitionReferenceCollection()@plt>
    0x227ad86: lea    rdi,[rbx+0x1a8]
    0x227ad8d: call   1f0b370 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveDistrict>::~DefinitionReferenceCollection()@plt>
    0x227ad92: lea    rdi,[rbx+0x190]
    0x227ad99: call   1f70660 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_GreatPersonPoint>::~DefinitionReferenceCollection()@plt>
    0x227ad9e: lea    rdi,[rbx+0x178]
    0x227ada5: call   1f41050 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedDistrict>::~DefinitionReferenceCollection()@plt>
    0x227adaa: lea    rdi,[rbx+0x160]
    0x227adb1: call   1e03f80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenYieldChange>::~DefinitionReferenceCollection()@plt>
    0x227adb6: lea    rdi,[rbx+0x148]
    0x227adbd: call   1e9a130 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenGreatPersonPoint>::~DefinitionReferenceCollection()@plt>
    0x227adc2: lea    rdi,[rbx+0x130]
    0x227adc9: call   1e0d0b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::~DefinitionReferenceCollection()@plt>
    0x227adce: lea    rdi,[rbx+0x118]
    0x227add5: call   1f7c5b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AppealHousingChange>::~DefinitionReferenceCollection()@plt>
    0x227adda: lea    rdi,[rbx+0x100]
    0x227ade1: call   1fae5d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_Adjacency>::~DefinitionReferenceCollection()@plt>
    0x227ade6: lea    rdi,[rbx+0xe8]
    0x227aded: call   1fb79c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Adjacent_AppealYieldChange>::~DefinitionReferenceCollection()@plt>
    0x227adf2: lea    rdi,[rbx+0xd0]
    0x227adf9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227adfe: lea    rdi,[rbx+0xc0]
    0x227ae05: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ae0a: lea    rdi,[rbx+0xb0]
    0x227ae11: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ae16: lea    rdi,[rbx+0xa0]
    0x227ae1d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ae22: lea    rdi,[rbx+0x90]
    0x227ae29: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ae2e: lea    rdi,[rbx+0x88]
    0x227ae35: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ae3a: mov    rdi,rbx
    0x227ae3d: sub    rdi,0xffffffffffffff80
    0x227ae41: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ae46: lea    rdi,[rbx+0x78]
    0x227ae4a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ae4f: lea    rdi,[rbx+0x70]
    0x227ae53: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ae58: lea    rdi,[rbx+0x68]
    0x227ae5c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ae61: mov    rdi,rbx
    0x227ae64: pop    rbx
    0x227ae65: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227ae70: push   rbx
    0x227ae71: mov    rbx,rdi
    0x227ae74: call   1e033e0 <GameCore::Definition::District::~District()@plt>
    0x227ae79: mov    rdi,rbx
    0x227ae7c: pop    rbx
    0x227ae7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227ad20);
}

// Linux XP2 RVA 0x228d850
void District::SetAdjacencyYieldChanges(District_AdjacencyReferenceCollection&& values) {
    m_AdjacencyYieldChanges = std::move(values);
}

// XP2 pending 0x231ba30
void District::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ba30: push   r14
    0x231ba32: push   rbx
    0x231ba33: push   rax
    0x231ba34: mov    r14,rsi
    0x231ba37: mov    rbx,rdi
    0x231ba3a: call   1efa1c0 <GameCore::Definition::District::GetTypeName() const@plt>
    0x231ba3f: mov    rdi,rbx
    0x231ba42: mov    rsi,r14
    0x231ba45: mov    rdx,rax
    0x231ba48: add    rsp,0x8
    0x231ba4c: pop    rbx
    0x231ba4d: pop    r14
    0x231ba4f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231ba30);
}

// Linux XP2 RVA 0x284bfb0
const char* District::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x2a81250
const char* District::GetPrereqCivic() const {
    return m_PrereqCivic ? m_PrereqCivic->c_str() : nullptr;
}

} // namespace GameCore::Definition
