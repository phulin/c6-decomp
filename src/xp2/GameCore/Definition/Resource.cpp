#include "xp2/GameCore/Definition/Resource.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x20dff10
const GameCore::Definition::UnitReferenceCollection & Resource::GetStrategicUnitCollection() const {
    /* XP2 assembly
    0x20dff10: lea    rax,[rdi+0x100]
    0x20dff17: ret
    */
    xp2::unimplemented(0x20dff10);
}

// XP2 pending 0x21d68a0
const GameCore::Definition::ProjectReferenceCollection & Resource::GetResourceProjectCollection() const {
    /* XP2 assembly
    0x21d68a0: lea    rax,[rdi+0xd0]
    0x21d68a7: ret
    */
    xp2::unimplemented(0x21d68a0);
}

// XP2 pending 0x2215160
void Resource::SetName(const char * name) {
    /* XP2 assembly
    0x2215160: add    rdi,0x30
    0x2215164: test   rsi,rsi
    0x2215167: je     221516e
    0x2215169: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221516e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2215160);
}

// XP2 pending 0x226b500
Resource::Resource() {
    /* XP2 assembly
    0x226b500: push   rbp
    0x226b501: push   r15
    0x226b503: push   r14
    0x226b505: push   r13
    0x226b507: push   r12
    0x226b509: push   rbx
    0x226b50a: push   rax
    0x226b50b: mov    rbx,rdi
    0x226b50e: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226b513: mov    rax,QWORD PTR [rip+0x18aa276]        # 3b15790 <vtable for GameCore::Definition::Resource+0xee6e8>
    0x226b51a: add    rax,0x10
    0x226b51e: mov    QWORD PTR [rbx],rax
    0x226b521: lea    r14,[rbx+0x30]
    0x226b525: mov    rdi,r14
    0x226b528: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226b52d: lea    r15,[rbx+0x38]
    0x226b531: mov    rdi,r15
    0x226b534: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226b539: lea    r12,[rbx+0x40]
    0x226b53d: mov    rdi,r12
    0x226b540: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226b545: lea    rbp,[rbx+0x48]
    0x226b549: mov    rdi,rbp
    0x226b54c: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226b551: lea    r13,[rbx+0x50]
    0x226b555: mov    rdi,r13
    0x226b558: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226b55d: lea    rdi,[rbx+0x60]
    0x226b561: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226b566: lea    rdi,[rbx+0x78]
    0x226b56a: call   1f5b160 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest>::DefinitionReferenceCollection()@plt>
    0x226b56f: lea    rdi,[rbx+0x90]
    0x226b576: call   1f35970 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::DefinitionReferenceCollection()@plt>
    0x226b57b: lea    rdi,[rbx+0xa8]
    0x226b582: call   1f3e900 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>::DefinitionReferenceCollection()@plt>
    0x226b587: lea    rdi,[rbx+0xd0]
    0x226b58e: call   1f35480 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>::DefinitionReferenceCollection()@plt>
    0x226b593: lea    rdi,[rbx+0xe8]
    0x226b59a: call   1e49f80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource>::DefinitionReferenceCollection()@plt>
    0x226b59f: lea    rdi,[rbx+0x100]
    0x226b5a6: call   1eff0a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::DefinitionReferenceCollection()@plt>
    0x226b5ab: lea    rdi,[rbx+0x118]
    0x226b5b2: call   1f52cd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_TradeRouteYield>::DefinitionReferenceCollection()@plt>
    0x226b5b7: lea    rdi,[rbx+0x130]
    0x226b5be: call   1fa5ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::DefinitionReferenceCollection()@plt>
    0x226b5c3: add    rbx,0x148
    0x226b5ca: mov    rdi,rbx
    0x226b5cd: add    rsp,0x8
    0x226b5d1: pop    rbx
    0x226b5d2: pop    r12
    0x226b5d4: pop    r13
    0x226b5d6: pop    r14
    0x226b5d8: pop    r15
    0x226b5da: pop    rbp
    0x226b5db: jmp    1f21e50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange>::DefinitionReferenceCollection()@plt>
    0x226b5e0: mov    QWORD PTR [rsp],rax
    0x226b5e4: mov    rdi,r13
    0x226b5e7: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x226b5ec: jmp    226b5f2
    0x226b5ee: mov    QWORD PTR [rsp],rax
    0x226b5f2: mov    rdi,rbp
    0x226b5f5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226b5fa: jmp    226b600
    0x226b5fc: mov    QWORD PTR [rsp],rax
    0x226b600: mov    rdi,r12
    0x226b603: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226b608: jmp    226b60e
    0x226b60a: mov    QWORD PTR [rsp],rax
    0x226b60e: mov    rdi,r15
    0x226b611: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226b616: jmp    226b61c
    0x226b618: mov    QWORD PTR [rsp],rax
    0x226b61c: mov    rdi,r14
    0x226b61f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226b624: mov    rdi,rbx
    0x226b627: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226b62c: mov    rdi,QWORD PTR [rsp]
    0x226b630: call   1f76d40 <_Unwind_Resume@plt>
    0x226b635: mov    QWORD PTR [rsp],rax
    0x226b639: jmp    226b624
    */
    xp2::unimplemented(0x226b500);
}

// XP2 pending 0x226b640
void Resource::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226b640: mov    DWORD PTR [rdi+0x10],esi
    0x226b643: ret
    */
    xp2::unimplemented(0x226b640);
}

// XP2 pending 0x226b650
void Resource::SetIsAdjacentToLand(bool adjacentToLand) {
    /* XP2 assembly
    0x226b650: mov    al,BYTE PTR [rdi+0x70]
    0x226b653: and    al,0xfe
    0x226b655: or     al,sil
    0x226b658: mov    BYTE PTR [rdi+0x70],al
    0x226b65b: ret
    */
    xp2::unimplemented(0x226b650);
}

// XP2 pending 0x226b660
void Resource::SetIsClumped(bool clumped) {
    /* XP2 assembly
    0x226b660: mov    al,BYTE PTR [rdi+0x70]
    0x226b663: add    sil,sil
    0x226b666: and    al,0xfd
    0x226b668: or     al,sil
    0x226b66b: mov    BYTE PTR [rdi+0x70],al
    0x226b66e: ret
    */
    xp2::unimplemented(0x226b660);
}

// XP2 pending 0x226b690
void Resource::SetIsLakeEligible(bool lakeEligible) {
    /* XP2 assembly
    0x226b690: mov    al,BYTE PTR [rdi+0x70]
    0x226b693: shl    sil,0x2
    0x226b697: and    al,0xfb
    0x226b699: or     al,sil
    0x226b69c: mov    BYTE PTR [rdi+0x70],al
    0x226b69f: ret
    */
    xp2::unimplemented(0x226b690);
}

// XP2 pending 0x226b6a0
void Resource::SetIsNoRiver(bool noRiver) {
    /* XP2 assembly
    0x226b6a0: mov    al,BYTE PTR [rdi+0x70]
    0x226b6a3: shl    sil,0x3
    0x226b6a7: and    al,0xf7
    0x226b6a9: or     al,sil
    0x226b6ac: mov    BYTE PTR [rdi+0x70],al
    0x226b6af: ret
    */
    xp2::unimplemented(0x226b6a0);
}

// XP2 pending 0x226b6b0
void Resource::SetIsRequiresRiver(bool requiresRiver) {
    /* XP2 assembly
    0x226b6b0: mov    al,BYTE PTR [rdi+0x70]
    0x226b6b3: shl    sil,0x4
    0x226b6b7: and    al,0xef
    0x226b6b9: or     al,sil
    0x226b6bc: mov    BYTE PTR [rdi+0x70],al
    0x226b6bf: ret
    */
    xp2::unimplemented(0x226b6b0);
}

// XP2 pending 0x226b6c0
void Resource::SetRevealedEra(int32_t revealedEra) {
    /* XP2 assembly
    0x226b6c0: mov    DWORD PTR [rdi+0x28],esi
    0x226b6c3: ret
    */
    xp2::unimplemented(0x226b6c0);
}

// XP2 pending 0x227fb50
// XP2 pending 0x227fc10
Resource::~Resource() {
    /* XP2 assembly
    0x227fb50: push   rbx
    0x227fb51: mov    rbx,rdi
    0x227fb54: mov    rax,QWORD PTR [rip+0x1895c35]        # 3b15790 <vtable for GameCore::Definition::Resource+0xee6e8>
    0x227fb5b: add    rax,0x10
    0x227fb5f: mov    QWORD PTR [rbx],rax
    0x227fb62: lea    rdi,[rbx+0x148]
    0x227fb69: call   1f63060 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange>::~DefinitionReferenceCollection()@plt>
    0x227fb6e: lea    rdi,[rbx+0x130]
    0x227fb75: call   1e5b120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::~DefinitionReferenceCollection()@plt>
    0x227fb7a: lea    rdi,[rbx+0x118]
    0x227fb81: call   1e986b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_TradeRouteYield>::~DefinitionReferenceCollection()@plt>
    0x227fb86: lea    rdi,[rbx+0x100]
    0x227fb8d: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x227fb92: lea    rdi,[rbx+0xe8]
    0x227fb99: call   1f48b70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource>::~DefinitionReferenceCollection()@plt>
    0x227fb9e: lea    rdi,[rbx+0xd0]
    0x227fba5: call   1e58300 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>::~DefinitionReferenceCollection()@plt>
    0x227fbaa: lea    rdi,[rbx+0xa8]
    0x227fbb1: call   1e18170 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>::~DefinitionReferenceCollection()@plt>
    0x227fbb6: lea    rdi,[rbx+0x90]
    0x227fbbd: call   1e3a320 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::~DefinitionReferenceCollection()@plt>
    0x227fbc2: lea    rdi,[rbx+0x78]
    0x227fbc6: call   1e83c90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest>::~DefinitionReferenceCollection()@plt>
    0x227fbcb: lea    rdi,[rbx+0x60]
    0x227fbcf: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227fbd4: lea    rdi,[rbx+0x50]
    0x227fbd8: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227fbdd: lea    rdi,[rbx+0x48]
    0x227fbe1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227fbe6: lea    rdi,[rbx+0x40]
    0x227fbea: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227fbef: lea    rdi,[rbx+0x38]
    0x227fbf3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227fbf8: lea    rdi,[rbx+0x30]
    0x227fbfc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227fc01: mov    rdi,rbx
    0x227fc04: pop    rbx
    0x227fc05: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227fc10: push   rbx
    0x227fc11: mov    rbx,rdi
    0x227fc14: call   1ef6400 <GameCore::Definition::Resource::~Resource()@plt>
    0x227fc19: mov    rdi,rbx
    0x227fc1c: pop    rbx
    0x227fc1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227fb50);
}

// XP2 pending 0x2283780
int32_t Resource::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2283780: mov    eax,DWORD PTR [rdi+0x10]
    0x2283783: ret
    */
    xp2::unimplemented(0x2283780);
}

// XP2 pending 0x22fccb0
void Resource::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22fccb0: mov    DWORD PTR [rdi+0x14],esi
    0x22fccb3: ret
    */
    xp2::unimplemented(0x22fccb0);
}

// XP2 pending 0x231dd80
void Resource::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231dd80: push   r14
    0x231dd82: push   rbx
    0x231dd83: push   rax
    0x231dd84: mov    r14,rsi
    0x231dd87: mov    rbx,rdi
    0x231dd8a: call   1eb3140 <GameCore::Definition::Resource::GetTypeName() const@plt>
    0x231dd8f: mov    rdi,rbx
    0x231dd92: mov    rsi,r14
    0x231dd95: mov    rdx,rax
    0x231dd98: add    rsp,0x8
    0x231dd9c: pop    rbx
    0x231dd9d: pop    r14
    0x231dd9f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231dd80);
}

// XP2 pending 0x231fb50
void Resource::SetHarvests(GameCore::Definition::Resource_HarvestReferenceCollection && harvests) {
    /* XP2 assembly
    0x231fb50: add    rdi,0x78
    0x231fb54: jmp    1f797e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest>&&)@plt>
    */
    xp2::unimplemented(0x231fb50);
}

// XP2 pending 0x231fc10
void Resource::SetImprovementAdjacentResourceCollection(GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection && improvementAdjacentResourceCollection) {
    /* XP2 assembly
    0x231fc10: add    rdi,0x90
    0x231fc17: jmp    1e43a10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource>&&)@plt>
    */
    xp2::unimplemented(0x231fc10);
}

// XP2 pending 0x231fc40
void Resource::SetImprovementCollection(GameCore::Definition::Improvement_ValidResourceReferenceCollection && improvementCollection) {
    /* XP2 assembly
    0x231fc40: add    rdi,0xa8
    0x231fc47: jmp    1ef51a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>&&)@plt>
    */
    xp2::unimplemented(0x231fc40);
}

// XP2 pending 0x231fcd0
void Resource::SetResourceProjectCollection(GameCore::Definition::ProjectReferenceCollection && resourceProjectCollection) {
    /* XP2 assembly
    0x231fcd0: add    rdi,0xd0
    0x231fcd7: jmp    1f74000 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>&&)@plt>
    */
    xp2::unimplemented(0x231fcd0);
}

// XP2 pending 0x231fd00
void Resource::SetStartBiasResourceCollection(GameCore::Definition::StartBiasResourceReferenceCollection && startBiasResourceCollection) {
    /* XP2 assembly
    0x231fd00: add    rdi,0xe8
    0x231fd07: jmp    1f6bec0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource>&&)@plt>
    */
    xp2::unimplemented(0x231fd00);
}

// XP2 pending 0x231fd30
void Resource::SetStrategicUnitCollection(GameCore::Definition::UnitReferenceCollection && strategicUnitCollection) {
    /* XP2 assembly
    0x231fd30: add    rdi,0x100
    0x231fd37: jmp    1e52970 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>&&)@plt>
    */
    xp2::unimplemented(0x231fd30);
}

// XP2 pending 0x2320020
void Resource::SetTradeRouteYieldChanges(GameCore::Definition::Resource_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges) {
    /* XP2 assembly
    0x2320020: add    rdi,0x118
    0x2320027: jmp    1e14520 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_TradeRouteYield>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_TradeRouteYield>&&)@plt>
    */
    xp2::unimplemented(0x2320020);
}

// XP2 pending 0x23200e0
void Resource::SetValidTerrains(GameCore::Definition::TerrainReferenceCollection && validTerrains) {
    /* XP2 assembly
    0x23200e0: add    rdi,0x130
    0x23200e7: jmp    1f3af90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>&&)@plt>
    */
    xp2::unimplemented(0x23200e0);
}

// XP2 pending 0x23203d0
void Resource::SetYieldChangeCollection(GameCore::Definition::Resource_YieldChangeReferenceCollection && yieldChangeCollection) {
    /* XP2 assembly
    0x23203d0: add    rdi,0x148
    0x23203d7: jmp    1e122e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange>&&)@plt>
    */
    xp2::unimplemented(0x23203d0);
}

// XP2 pending 0x264cae0
const char * Resource::GetName() const {
    /* XP2 assembly
    0x264cae0: add    rdi,0x30
    0x264cae4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x264cae0);
}

} // namespace xp2::GameCore::Definition
