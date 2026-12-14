#include "xp2/GameCore/Definition/Technology.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21d6230
const GameCore::Definition::Unit * Technology::GetEmbarkUnitReference() const {
    /* XP2 assembly
    0x21d6230: mov    rax,QWORD PTR [rdi+0xc0]
    0x21d6237: ret
    */
    xp2::unimplemented(0x21d6230);
}

// XP2 pending 0x21d6270
const GameCore::Definition::UnitReferenceCollection & Technology::GetUnitCollection() const {
    /* XP2 assembly
    0x21d6270: lea    rax,[rdi+0x178]
    0x21d6277: ret
    */
    xp2::unimplemented(0x21d6270);
}

// XP2 pending 0x21d6280
const GameCore::Definition::Improvement_TourismReferenceCollection & Technology::GetImprovementTourismCollection() const {
    /* XP2 assembly
    0x21d6280: lea    rax,[rdi+0xe8]
    0x21d6287: ret
    */
    xp2::unimplemented(0x21d6280);
}

// XP2 pending 0x21d62a0
const GameCore::Definition::BuildingReferenceCollection & Technology::GetBuildingCollectionReference() const {
    /* XP2 assembly
    0x21d62a0: lea    rax,[rdi+0x90]
    0x21d62a7: ret
    */
    xp2::unimplemented(0x21d62a0);
}

// XP2 pending 0x21d62b0
const GameCore::Definition::DistrictReferenceCollection & Technology::GetDistrictCollectionReference() const {
    /* XP2 assembly
    0x21d62b0: lea    rax,[rdi+0xa8]
    0x21d62b7: ret
    */
    xp2::unimplemented(0x21d62b0);
}

// XP2 pending 0x21d62c0
const GameCore::Definition::ProjectReferenceCollection & Technology::GetProjectCollection() const {
    /* XP2 assembly
    0x21d62c0: lea    rax,[rdi+0x160]
    0x21d62c7: ret
    */
    xp2::unimplemented(0x21d62c0);
}

// XP2 pending 0x21d62d0
const GameCore::Definition::ImprovementReferenceCollection & Technology::GetImprovementCollection() const {
    /* XP2 assembly
    0x21d62d0: lea    rax,[rdi+0xd0]
    0x21d62d7: ret
    */
    xp2::unimplemented(0x21d62d0);
}

// XP2 pending 0x21d6300
const GameCore::Definition::PolicyReferenceCollection & Technology::GetPolicyCollection() const {
    /* XP2 assembly
    0x21d6300: lea    rax,[rdi+0x130]
    0x21d6307: ret
    */
    xp2::unimplemented(0x21d6300);
}

// XP2 pending 0x21e39f0
const char * Technology::GetName() const {
    /* XP2 assembly
    0x21e39f0: add    rdi,0x30
    0x21e39f4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x21e39f0);
}

// XP2 pending 0x2280a80
// XP2 pending 0x2280b60
Technology::~Technology() {
    /* XP2 assembly
    0x2280a80: push   rbx
    0x2280a81: mov    rbx,rdi
    0x2280a84: mov    rax,QWORD PTR [rip+0x188d525]        # 3b0dfb0 <vtable for GameCore::Definition::Technology+0xe6548>
    0x2280a8b: add    rax,0x10
    0x2280a8f: mov    QWORD PTR [rbx],rax
    0x2280a92: lea    rdi,[rbx+0x178]
    0x2280a99: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x2280a9e: lea    rdi,[rbx+0x160]
    0x2280aa5: call   1e58300 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>::~DefinitionReferenceCollection()@plt>
    0x2280aaa: lea    rdi,[rbx+0x148]
    0x2280ab1: call   1ebdb30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TechnologyPrereq>::~DefinitionReferenceCollection()@plt>
    0x2280ab6: lea    rdi,[rbx+0x130]
    0x2280abd: call   1e3b950 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>::~DefinitionReferenceCollection()@plt>
    0x2280ac2: lea    rdi,[rbx+0x118]
    0x2280ac9: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x2280ace: lea    rdi,[rbx+0x100]
    0x2280ad5: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x2280ada: lea    rdi,[rbx+0xe8]
    0x2280ae1: call   1e83130 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>::~DefinitionReferenceCollection()@plt>
    0x2280ae6: lea    rdi,[rbx+0xd0]
    0x2280aed: call   1fa4670 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement>::~DefinitionReferenceCollection()@plt>
    0x2280af2: lea    rdi,[rbx+0xa8]
    0x2280af9: call   1f87b20 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District>::~DefinitionReferenceCollection()@plt>
    0x2280afe: lea    rdi,[rbx+0x90]
    0x2280b05: call   1e0d0b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::~DefinitionReferenceCollection()@plt>
    0x2280b0a: lea    rdi,[rbx+0x78]
    0x2280b0e: call   1f41690 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>::~DefinitionReferenceCollection()@plt>
    0x2280b13: lea    rdi,[rbx+0x60]
    0x2280b17: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2280b1c: lea    rdi,[rbx+0x50]
    0x2280b20: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2280b25: lea    rdi,[rbx+0x40]
    0x2280b29: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2280b2e: lea    rdi,[rbx+0x38]
    0x2280b32: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280b37: lea    rdi,[rbx+0x30]
    0x2280b3b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280b40: lea    rdi,[rbx+0x28]
    0x2280b44: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280b49: mov    rdi,rbx
    0x2280b4c: pop    rbx
    0x2280b4d: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2280b60: push   rbx
    0x2280b61: mov    rbx,rdi
    0x2280b64: call   1e02020 <GameCore::Definition::Technology::~Technology()@plt>
    0x2280b69: mov    rdi,rbx
    0x2280b6c: pop    rbx
    0x2280b6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2280a80);
}

// XP2 pending 0x231e860
void Technology::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231e860: push   r14
    0x231e862: push   rbx
    0x231e863: push   rax
    0x231e864: mov    r14,rsi
    0x231e867: mov    rbx,rdi
    0x231e86a: call   1e6a670 <GameCore::Definition::Technology::GetTypeName() const@plt>
    0x231e86f: mov    rdi,rbx
    0x231e872: mov    rsi,r14
    0x231e875: mov    rdx,rax
    0x231e878: add    rsp,0x8
    0x231e87c: pop    rbx
    0x231e87d: pop    r14
    0x231e87f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231e860);
}

// XP2 pending 0x2321ef0
void Technology::SetBoostCollectionReference(GameCore::Definition::BoostReferenceCollection && boostCollectionReference) {
    /* XP2 assembly
    0x2321ef0: add    rdi,0x78
    0x2321ef4: jmp    1f89e40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>&&)@plt>
    */
    xp2::unimplemented(0x2321ef0);
}

// XP2 pending 0x2321f20
void Technology::SetBuildingCollectionReference(GameCore::Definition::BuildingReferenceCollection && buildingCollectionReference) {
    /* XP2 assembly
    0x2321f20: add    rdi,0x90
    0x2321f27: jmp    1e12350 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>&&)@plt>
    */
    xp2::unimplemented(0x2321f20);
}

// XP2 pending 0x2321f50
void Technology::SetDistrictCollectionReference(GameCore::Definition::DistrictReferenceCollection && districtCollectionReference) {
    /* XP2 assembly
    0x2321f50: add    rdi,0xa8
    0x2321f57: jmp    1e352f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District>&&)@plt>
    */
    xp2::unimplemented(0x2321f50);
}

// XP2 pending 0x2321f80
void Technology::SetEmbarkUnitReference(const GameCore::Definition::Unit * embarkUnitReference) {
    /* XP2 assembly
    0x2321f80: mov    QWORD PTR [rdi+0xc0],rsi
    0x2321f87: ret
    */
    xp2::unimplemented(0x2321f80);
}

// XP2 pending 0x2322240
void Technology::SetImprovementCollection(GameCore::Definition::ImprovementReferenceCollection && improvementCollection) {
    /* XP2 assembly
    0x2322240: add    rdi,0xd0
    0x2322247: jmp    1ee1400 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement>&&)@plt>
    */
    xp2::unimplemented(0x2322240);
}

// XP2 pending 0x2322300
void Technology::SetImprovementTourismCollection(GameCore::Definition::Improvement_TourismReferenceCollection && improvementTourismCollection) {
    /* XP2 assembly
    0x2322300: add    rdi,0xe8
    0x2322307: jmp    1f74820 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>&&)@plt>
    */
    xp2::unimplemented(0x2322300);
}

// XP2 pending 0x2322330
void Technology::SetMandatoryObsoleteTechCollection(GameCore::Definition::UnitReferenceCollection && mandatoryObsoleteTechCollection) {
    /* XP2 assembly
    0x2322330: add    rdi,0x100
    0x2322337: jmp    1e52970 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>&&)@plt>
    */
    xp2::unimplemented(0x2322330);
}

// XP2 pending 0x2322360
void Technology::SetObsoleteTechCollection(GameCore::Definition::UnitReferenceCollection && obsoleteTechCollection) {
    /* XP2 assembly
    0x2322360: add    rdi,0x118
    0x2322367: jmp    1e52970 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>&&)@plt>
    */
    xp2::unimplemented(0x2322360);
}

// XP2 pending 0x2322390
void Technology::SetPolicyCollection(GameCore::Definition::PolicyReferenceCollection && policyCollection) {
    /* XP2 assembly
    0x2322390: add    rdi,0x130
    0x2322397: jmp    1eeff60 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>&&)@plt>
    */
    xp2::unimplemented(0x2322390);
}

// XP2 pending 0x2322680
void Technology::SetPrereqTechCollection(GameCore::Definition::TechnologyPrereqReferenceCollection && prereqTechCollection) {
    /* XP2 assembly
    0x2322680: add    rdi,0x148
    0x2322687: jmp    1f57710 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TechnologyPrereq>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TechnologyPrereq>&&)@plt>
    */
    xp2::unimplemented(0x2322680);
}

// XP2 pending 0x2322740
void Technology::SetProjectCollection(GameCore::Definition::ProjectReferenceCollection && projectCollection) {
    /* XP2 assembly
    0x2322740: add    rdi,0x160
    0x2322747: jmp    1f74000 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>&&)@plt>
    */
    xp2::unimplemented(0x2322740);
}

// XP2 pending 0x2322770
void Technology::SetUnitCollection(GameCore::Definition::UnitReferenceCollection && unitCollection) {
    /* XP2 assembly
    0x2322770: add    rdi,0x178
    0x2322777: jmp    1e52970 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>&&)@plt>
    */
    xp2::unimplemented(0x2322770);
}

} // namespace xp2::GameCore::Definition
