#include "xp2/GameCore/Definition/Civic.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x20363d0
const GameCore::Definition::GovernmentReferenceCollection & Civic::GetGovernmentCollection() const {
    /* XP2 assembly
    0x20363d0: lea    rax,[rdi+0xc8]
    0x20363d7: ret
    */
    xp2::unimplemented(0x20363d0);
}

// XP2 pending 0x2036490
const GameCore::Definition::PolicyReferenceCollection & Civic::GetPolicyCollection() const {
    /* XP2 assembly
    0x2036490: lea    rax,[rdi+0x128]
    0x2036497: ret
    */
    xp2::unimplemented(0x2036490);
}

// XP2 pending 0x21d55d0
const GameCore::Definition::UnitReferenceCollection & Civic::GetUnitCollection() const {
    /* XP2 assembly
    0x21d55d0: lea    rax,[rdi+0x170]
    0x21d55d7: ret
    */
    xp2::unimplemented(0x21d55d0);
}

// XP2 pending 0x21d5620
const GameCore::Definition::BuildingReferenceCollection & Civic::GetBuildingCollectionReference() const {
    /* XP2 assembly
    0x21d5620: lea    rax,[rdi+0x90]
    0x21d5627: ret
    */
    xp2::unimplemented(0x21d5620);
}

// XP2 pending 0x21d5630
const GameCore::Definition::DistrictReferenceCollection & Civic::GetDistrictCollectionReference() const {
    /* XP2 assembly
    0x21d5630: lea    rax,[rdi+0xa8]
    0x21d5637: ret
    */
    xp2::unimplemented(0x21d5630);
}

// XP2 pending 0x21e3a50
const char * Civic::GetName() const {
    /* XP2 assembly
    0x21e3a50: add    rdi,0x38
    0x21e3a54: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x21e3a50);
}

// XP2 pending 0x22799e0
// XP2 pending 0x2279ac0
Civic::~Civic() {
    /* XP2 assembly
    0x22799e0: push   rbx
    0x22799e1: mov    rbx,rdi
    0x22799e4: mov    rax,QWORD PTR [rip+0x18a3ec5]        # 3b1d8b0 <vtable for GameCore::Definition::Civic+0xf9908>
    0x22799eb: add    rax,0x10
    0x22799ef: mov    QWORD PTR [rbx],rax
    0x22799f2: lea    rdi,[rbx+0x170]
    0x22799f9: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x22799fe: lea    rdi,[rbx+0x158]
    0x2279a05: call   1f92f00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic>::~DefinitionReferenceCollection()@plt>
    0x2279a0a: lea    rdi,[rbx+0x140]
    0x2279a11: call   1e48040 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivicPrereq>::~DefinitionReferenceCollection()@plt>
    0x2279a16: lea    rdi,[rbx+0x128]
    0x2279a1d: call   1e3b950 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>::~DefinitionReferenceCollection()@plt>
    0x2279a22: lea    rdi,[rbx+0x110]
    0x2279a29: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x2279a2e: lea    rdi,[rbx+0xf8]
    0x2279a35: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x2279a3a: lea    rdi,[rbx+0xe0]
    0x2279a41: call   1e83130 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>::~DefinitionReferenceCollection()@plt>
    0x2279a46: lea    rdi,[rbx+0xc8]
    0x2279a4d: call   1ea6d70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>::~DefinitionReferenceCollection()@plt>
    0x2279a52: lea    rdi,[rbx+0xa8]
    0x2279a59: call   1f87b20 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District>::~DefinitionReferenceCollection()@plt>
    0x2279a5e: lea    rdi,[rbx+0x90]
    0x2279a65: call   1e0d0b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::~DefinitionReferenceCollection()@plt>
    0x2279a6a: lea    rdi,[rbx+0x78]
    0x2279a6e: call   1f41690 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>::~DefinitionReferenceCollection()@plt>
    0x2279a73: lea    rdi,[rbx+0x60]
    0x2279a77: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2279a7c: lea    rdi,[rbx+0x50]
    0x2279a80: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2279a85: lea    rdi,[rbx+0x40]
    0x2279a89: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2279a8e: lea    rdi,[rbx+0x38]
    0x2279a92: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279a97: lea    rdi,[rbx+0x30]
    0x2279a9b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279aa0: lea    rdi,[rbx+0x28]
    0x2279aa4: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279aa9: mov    rdi,rbx
    0x2279aac: pop    rbx
    0x2279aad: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2279ac0: push   rbx
    0x2279ac1: mov    rbx,rdi
    0x2279ac4: call   1f49910 <GameCore::Definition::Civic::~Civic()@plt>
    0x2279ac9: mov    rdi,rbx
    0x2279acc: pop    rbx
    0x2279acd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x22799e0);
}

// XP2 pending 0x22880e0
void Civic::SetBuildingCollectionReference(GameCore::Definition::BuildingReferenceCollection && buildingCollectionReference) {
    /* XP2 assembly
    0x22880e0: add    rdi,0x90
    0x22880e7: jmp    1e12350 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>&&)@plt>
    */
    xp2::unimplemented(0x22880e0);
}

// XP2 pending 0x2288370
void Civic::SetDistrictCollectionReference(GameCore::Definition::DistrictReferenceCollection && districtCollectionReference) {
    /* XP2 assembly
    0x2288370: add    rdi,0xa8
    0x2288377: jmp    1e352f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District>&&)@plt>
    */
    xp2::unimplemented(0x2288370);
}

// XP2 pending 0x2288720
void Civic::SetGovernmentCollection(GameCore::Definition::GovernmentReferenceCollection && governmentCollection) {
    /* XP2 assembly
    0x2288720: add    rdi,0xc8
    0x2288727: jmp    1eb1990 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>&&)@plt>
    */
    xp2::unimplemented(0x2288720);
}

// XP2 pending 0x2288aa0
void Civic::SetImprovementTourismCollection(GameCore::Definition::Improvement_TourismReferenceCollection && improvementTourismCollection) {
    /* XP2 assembly
    0x2288aa0: add    rdi,0xe0
    0x2288aa7: jmp    1f74820 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>&&)@plt>
    */
    xp2::unimplemented(0x2288aa0);
}

// XP2 pending 0x2288b60
void Civic::SetMandatoryObsoleteCivicCollection(GameCore::Definition::UnitReferenceCollection && mandatoryObsoleteCivicCollection) {
    /* XP2 assembly
    0x2288b60: add    rdi,0xf8
    0x2288b67: jmp    1e52970 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>&&)@plt>
    */
    xp2::unimplemented(0x2288b60);
}

// XP2 pending 0x2288b90
void Civic::SetObsoleteCivicCollection(GameCore::Definition::UnitReferenceCollection && obsoleteCivicCollection) {
    /* XP2 assembly
    0x2288b90: add    rdi,0x110
    0x2288b97: jmp    1e52970 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>&&)@plt>
    */
    xp2::unimplemented(0x2288b90);
}

// XP2 pending 0x2288e20
void Civic::SetPolicyCollection(GameCore::Definition::PolicyReferenceCollection && policyCollection) {
    /* XP2 assembly
    0x2288e20: add    rdi,0x128
    0x2288e27: jmp    1eeff60 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>&&)@plt>
    */
    xp2::unimplemented(0x2288e20);
}

// XP2 pending 0x2289520
void Civic::SetStartingCivicCollection(GameCore::Definition::StartingCivicReferenceCollection && startingCivicCollection) {
    /* XP2 assembly
    0x2289520: add    rdi,0x158
    0x2289527: jmp    1f6dba0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic>&&)@plt>
    */
    xp2::unimplemented(0x2289520);
}

// XP2 pending 0x22895e0
void Civic::SetUnitCollection(GameCore::Definition::UnitReferenceCollection && unitCollection) {
    /* XP2 assembly
    0x22895e0: add    rdi,0x170
    0x22895e7: jmp    1e52970 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>&&)@plt>
    */
    xp2::unimplemented(0x22895e0);
}

// XP2 pending 0x231b270
void Civic::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b270: push   r14
    0x231b272: push   rbx
    0x231b273: push   rax
    0x231b274: mov    r14,rsi
    0x231b277: mov    rbx,rdi
    0x231b27a: call   1f35d60 <GameCore::Definition::Civic::GetTypeName() const@plt>
    0x231b27f: mov    rdi,rbx
    0x231b282: mov    rsi,r14
    0x231b285: mov    rdx,rax
    0x231b288: add    rsp,0x8
    0x231b28c: pop    rbx
    0x231b28d: pop    r14
    0x231b28f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231b270);
}

} // namespace xp2::GameCore::Definition
