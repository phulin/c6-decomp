
#if 0 // XP2 scaffold
// GameCore::Definition::GovernmentTier
// XP2 pending 0x22363d0
GameCore::Definition::GovernmentTier::GovernmentTier() {
    /* XP2 assembly
    0x22363d0: push   r14
    0x22363d2: push   rbx
    0x22363d3: push   rax
    0x22363d4: mov    rbx,rdi
    0x22363d7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22363dc: mov    rax,QWORD PTR [rip+0x18dc36d]        # 3b12750 <vtable for GameCore::Definition::GovernmentTier+0xed468>
    0x22363e3: add    rax,0x10
    0x22363e7: mov    QWORD PTR [rbx],rax
    0x22363ea: lea    rdi,[rbx+0x20]
    0x22363ee: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22363f3: add    rbx,0x28
    0x22363f7: mov    rdi,rbx
    0x22363fa: add    rsp,0x8
    0x22363fe: pop    rbx
    0x22363ff: pop    r14
    0x2236401: jmp    1ef0360 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>::DefinitionReferenceCollection()@plt>
    0x2236406: mov    r14,rax
    0x2236409: mov    rdi,rbx
    0x223640c: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2236411: mov    rdi,r14
    0x2236414: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22363d0";
}
// XP2 pending 0x227c650
GameCore::Definition::GovernmentTier::~GovernmentTier() {
    /* XP2 assembly
    0x227c650: push   rbx
    0x227c651: mov    rbx,rdi
    0x227c654: mov    rax,QWORD PTR [rip+0x18960f5]        # 3b12750 <vtable for GameCore::Definition::GovernmentTier+0xed468>
    0x227c65b: add    rax,0x10
    0x227c65f: mov    QWORD PTR [rbx],rax
    0x227c662: lea    rdi,[rbx+0x28]
    0x227c666: call   1ea6d70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>::~DefinitionReferenceCollection()@plt>
    0x227c66b: lea    rdi,[rbx+0x20]
    0x227c66f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c674: mov    rdi,rbx
    0x227c677: pop    rbx
    0x227c678: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227c650";
}
// XP2 pending 0x227c680
GameCore::Definition::GovernmentTier::~GovernmentTier() {
    /* XP2 assembly
    0x227c680: push   rbx
    0x227c681: mov    rbx,rdi
    0x227c684: call   1f90650 <GameCore::Definition::GovernmentTier::~GovernmentTier()@plt>
    0x227c689: mov    rdi,rbx
    0x227c68c: pop    rbx
    0x227c68d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227c680";
}
// XP2 pending 0x2284450
int32 GameCore::Definition::GovernmentTier::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2284450: mov    eax,DWORD PTR [rdi+0x10]
    0x2284453: ret
    */
    throw "TODO: reconstruct 0x2284450";
}
// XP2 pending 0x2236420
void GameCore::Definition::GovernmentTier::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2236420: mov    DWORD PTR [rdi+0x10],esi
    0x2236423: ret
    */
    throw "TODO: reconstruct 0x2236420";
}
// XP2 pending 0x22d3840
void GameCore::Definition::GovernmentTier::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22d3840: mov    DWORD PTR [rdi+0x14],esi
    0x22d3843: ret
    */
    throw "TODO: reconstruct 0x22d3840";
}
// XP2 pending 0x231c490
const char * GameCore::Definition::GovernmentTier::GetTypeName() const {
    /* XP2 assembly
    0x231c490: add    rdi,0x20
    0x231c494: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231c490";
}
// XP2 pending 0x2236430
void GameCore::Definition::GovernmentTier::SetSorting(int32 sorting) {
    /* XP2 assembly
    0x2236430: mov    DWORD PTR [rdi+0x1c],esi
    0x2236433: ret
    */
    throw "TODO: reconstruct 0x2236430";
}
// XP2 pending 0x21fb070
void GameCore::Definition::GovernmentTier::SetTierType(const char * tierType) {
    /* XP2 assembly
    0x21fb070: push   r14
    0x21fb072: push   rbx
    0x21fb073: push   rax
    0x21fb074: mov    rbx,rsi
    0x21fb077: mov    r14,rdi
    0x21fb07a: lea    rdi,[r14+0x20]
    0x21fb07e: test   rbx,rbx
    0x21fb081: je     21fb095
    0x21fb083: mov    rsi,rbx
    0x21fb086: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fb08b: mov    rdi,rbx
    0x21fb08e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fb093: jmp    21fb09c
    0x21fb095: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fb09a: xor    eax,eax
    0x21fb09c: mov    DWORD PTR [r14+0x18],eax
    0x21fb0a0: add    rsp,0x8
    0x21fb0a4: pop    rbx
    0x21fb0a5: pop    r14
    0x21fb0a7: ret
    */
    throw "TODO: reconstruct 0x21fb070";
}
// XP2 pending 0x2294e10
void GameCore::Definition::GovernmentTier::SetGovernmentsOfTier(GameCore::Definition::GovernmentReferenceCollection && governmentsOfTier) {
    /* XP2 assembly
    0x2294e10: add    rdi,0x28
    0x2294e14: jmp    1eb1990 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>&&)@plt>
    */
    throw "TODO: reconstruct 0x2294e10";
}
// XP2 pending 0x231c460
void GameCore::Definition::GovernmentTier::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c460: push   r14
    0x231c462: push   rbx
    0x231c463: push   rax
    0x231c464: mov    r14,rsi
    0x231c467: mov    rbx,rdi
    0x231c46a: call   1ec9670 <GameCore::Definition::GovernmentTier::GetTypeName() const@plt>
    0x231c46f: mov    rdi,rbx
    0x231c472: mov    rsi,r14
    0x231c475: mov    rdx,rax
    0x231c478: add    rsp,0x8
    0x231c47c: pop    rbx
    0x231c47d: pop    r14
    0x231c47f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231c460";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernmentTierCollectionBuilder
// XP2 pending 0x21fb0b0
GameCore::Definition::GovernmentTier * GameCore::Definition::GovernmentTierCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fb0b0: push   r14
    0x21fb0b2: push   rbx
    0x21fb0b3: push   rax
    0x21fb0b4: mov    r14,rdi
    0x21fb0b7: mov    edi,0x40
    0x21fb0bc: call   1e72570 <operator new(unsigned long)@plt>
    0x21fb0c1: mov    rbx,rax
    0x21fb0c4: xorps  xmm0,xmm0
    0x21fb0c7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21fb0cb: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21fb0cf: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fb0d3: movaps XMMWORD PTR [rbx],xmm0
    0x21fb0d6: mov    rdi,rbx
    0x21fb0d9: call   1e2f5d0 <GameCore::Definition::GovernmentTier::GovernmentTier()@plt>
    0x21fb0de: mov    rax,QWORD PTR [r14]
    0x21fb0e1: xor    esi,esi
    0x21fb0e3: mov    rdi,r14
    0x21fb0e6: call   QWORD PTR [rax+0xf8]
    0x21fb0ec: mov    rdi,rbx
    0x21fb0ef: mov    esi,eax
    0x21fb0f1: call   1f498c0 <GameCore::Definition::GovernmentTier::SetDatabaseRowId(int)@plt>
    0x21fb0f6: mov    rax,QWORD PTR [r14]
    0x21fb0f9: mov    esi,0x1
    0x21fb0fe: mov    rdi,r14
    0x21fb101: call   QWORD PTR [rax+0xf8]
    0x21fb107: mov    rdi,rbx
    0x21fb10a: mov    esi,eax
    0x21fb10c: call   1e53ac0 <GameCore::Definition::GovernmentTier::SetSorting(int)@plt>
    0x21fb111: mov    rax,QWORD PTR [r14]
    0x21fb114: mov    esi,0x2
    0x21fb119: mov    rdi,r14
    0x21fb11c: call   QWORD PTR [rax+0xe8]
    0x21fb122: mov    rdi,rbx
    0x21fb125: mov    rsi,rax
    0x21fb128: call   1e6bc30 <GameCore::Definition::GovernmentTier::SetTierType(char const*)@plt>
    0x21fb12d: mov    rax,rbx
    0x21fb130: add    rsp,0x8
    0x21fb134: pop    rbx
    0x21fb135: pop    r14
    0x21fb137: ret
    0x21fb138: mov    r14,rax
    0x21fb13b: mov    rdi,rbx
    0x21fb13e: call   1e79f60 <operator delete(void*)@plt>
    0x21fb143: mov    rdi,r14
    0x21fb146: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fb0b0";
}
// XP2 pending 0x21fb150
const char * GameCore::Definition::GovernmentTierCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fb150: lea    rax,[rip+0xc4076a]        # 2e3b8c1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5ca1>
    0x21fb157: ret
    */
    throw "TODO: reconstruct 0x21fb150";
}
// XP2 pending 0x21fb160
const char * GameCore::Definition::GovernmentTierCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fb160: lea    rax,[rip+0xc4077f]        # 2e3b8e6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5cc6>
    0x21fb167: ret
    */
    throw "TODO: reconstruct 0x21fb160";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernmentTierGovernmentsOfTierPropertyBuilder
// XP2 pending 0x2294dd0
const char * GameCore::Definition::GovernmentTierGovernmentsOfTierPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2294dd0: lea    rax,[rip+0xbb8487]        # 2e4d25e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1763e>
    0x2294dd7: ret
    */
    throw "TODO: reconstruct 0x2294dd0";
}
// XP2 pending 0x2294e00
void GameCore::Definition::GovernmentTierGovernmentsOfTierPropertyBuilder::AssignProperty(GameCore::Definition::GovernmentTier * governmentTier, GameCore::Definition::GovernmentReferenceCollection && governmentsOfTier) {
    /* XP2 assembly
    0x2294e00: jmp    1f05870 <GameCore::Definition::GovernmentTier::SetGovernmentsOfTier(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>&&)@plt>
    */
    throw "TODO: reconstruct 0x2294e00";
}
#endif // XP2 scaffold
