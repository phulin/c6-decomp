
#if 0 // XP2 scaffold
// GameCore::Definition::Yield
// XP2 pending 0x2277a70
GameCore::Definition::Yield::Yield() {
    /* XP2 assembly
    0x2277a70: push   r15
    0x2277a72: push   r14
    0x2277a74: push   r12
    0x2277a76: push   rbx
    0x2277a77: push   rax
    0x2277a78: mov    rbx,rdi
    0x2277a7b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2277a80: mov    rax,QWORD PTR [rip+0x189c4d9]        # 3b13f60 <vtable for GameCore::Definition::Yield+0xebaf8>
    0x2277a87: add    rax,0x10
    0x2277a8b: mov    QWORD PTR [rbx],rax
    0x2277a8e: lea    r14,[rbx+0x28]
    0x2277a92: mov    rdi,r14
    0x2277a95: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2277a9a: lea    r12,[rbx+0x30]
    0x2277a9e: mov    rdi,r12
    0x2277aa1: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2277aa6: lea    rdi,[rbx+0x38]
    0x2277aaa: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2277aaf: lea    rdi,[rbx+0x40]
    0x2277ab3: call   1f8e990 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange>::DefinitionReferenceCollection()@plt>
    0x2277ab8: lea    rdi,[rbx+0x58]
    0x2277abc: call   1f89f40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange>::DefinitionReferenceCollection()@plt>
    0x2277ac1: lea    rdi,[rbx+0x70]
    0x2277ac5: call   1f21e50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange>::DefinitionReferenceCollection()@plt>
    0x2277aca: add    rbx,0x88
    0x2277ad1: mov    rdi,rbx
    0x2277ad4: add    rsp,0x8
    0x2277ad8: pop    rbx
    0x2277ad9: pop    r12
    0x2277adb: pop    r14
    0x2277add: pop    r15
    0x2277adf: jmp    1f9f050 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain_YieldChange>::DefinitionReferenceCollection()@plt>
    0x2277ae4: mov    r15,rax
    0x2277ae7: mov    rdi,r12
    0x2277aea: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2277aef: jmp    2277af4
    0x2277af1: mov    r15,rax
    0x2277af4: mov    rdi,r14
    0x2277af7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2277afc: jmp    2277b01
    0x2277afe: mov    r15,rax
    0x2277b01: mov    rdi,rbx
    0x2277b04: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2277b09: mov    rdi,r15
    0x2277b0c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2277a70";
}
// XP2 pending 0x2281e60
GameCore::Definition::Yield::~Yield() {
    /* XP2 assembly
    0x2281e60: push   rbx
    0x2281e61: mov    rbx,rdi
    0x2281e64: mov    rax,QWORD PTR [rip+0x18920f5]        # 3b13f60 <vtable for GameCore::Definition::Yield+0xebaf8>
    0x2281e6b: add    rax,0x10
    0x2281e6f: mov    QWORD PTR [rbx],rax
    0x2281e72: lea    rdi,[rbx+0x88]
    0x2281e79: call   1e8aab0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain_YieldChange>::~DefinitionReferenceCollection()@plt>
    0x2281e7e: lea    rdi,[rbx+0x70]
    0x2281e82: call   1f63060 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange>::~DefinitionReferenceCollection()@plt>
    0x2281e87: lea    rdi,[rbx+0x58]
    0x2281e8b: call   1e0ead0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange>::~DefinitionReferenceCollection()@plt>
    0x2281e90: lea    rdi,[rbx+0x40]
    0x2281e94: call   1e58ea0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange>::~DefinitionReferenceCollection()@plt>
    0x2281e99: lea    rdi,[rbx+0x38]
    0x2281e9d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281ea2: lea    rdi,[rbx+0x30]
    0x2281ea6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281eab: lea    rdi,[rbx+0x28]
    0x2281eaf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281eb4: mov    rdi,rbx
    0x2281eb7: pop    rbx
    0x2281eb8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2281e60";
}
// XP2 pending 0x2281ec0
GameCore::Definition::Yield::~Yield() {
    /* XP2 assembly
    0x2281ec0: push   rbx
    0x2281ec1: mov    rbx,rdi
    0x2281ec4: call   1e83f50 <GameCore::Definition::Yield::~Yield()@plt>
    0x2281ec9: mov    rdi,rbx
    0x2281ecc: pop    rbx
    0x2281ecd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2281ec0";
}
// XP2 pending 0x2110120
int32 GameCore::Definition::Yield::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2110120: mov    eax,DWORD PTR [rdi+0x10]
    0x2110123: ret
    */
    throw "TODO: reconstruct 0x2110120";
}
// XP2 pending 0x2277b20
void GameCore::Definition::Yield::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2277b20: mov    DWORD PTR [rdi+0x10],esi
    0x2277b23: ret
    */
    throw "TODO: reconstruct 0x2277b20";
}
// XP2 pending 0x231a190
void GameCore::Definition::Yield::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x231a190: mov    DWORD PTR [rdi+0x14],esi
    0x231a193: ret
    */
    throw "TODO: reconstruct 0x231a190";
}
// XP2 pending 0x206f3a0
float GameCore::Definition::Yield::GetDefaultValue() const {
    /* XP2 assembly
    0x206f3a0: movss  xmm0,DWORD PTR [rdi+0x1c]
    0x206f3a5: ret
    */
    throw "TODO: reconstruct 0x206f3a0";
}
// XP2 pending 0x2277b30
void GameCore::Definition::Yield::SetDefaultValue(float defaultValue) {
    /* XP2 assembly
    0x2277b30: movss  DWORD PTR [rdi+0x1c],xmm0
    0x2277b35: ret
    */
    throw "TODO: reconstruct 0x2277b30";
}
// XP2 pending 0x221f7d0
void GameCore::Definition::Yield::SetIconString(const char * iconString) {
    /* XP2 assembly
    0x221f7d0: add    rdi,0x28
    0x221f7d4: test   rsi,rsi
    0x221f7d7: je     221f7de
    0x221f7d9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221f7de: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x221f7d0";
}
// XP2 pending 0x221f7f0
void GameCore::Definition::Yield::SetName(const char * name) {
    /* XP2 assembly
    0x221f7f0: add    rdi,0x30
    0x221f7f4: test   rsi,rsi
    0x221f7f7: je     221f7fe
    0x221f7f9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221f7fe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x221f7f0";
}
// XP2 pending 0x2277b40
void GameCore::Definition::Yield::SetOccupiedCityChange(float occupiedCityChange) {
    /* XP2 assembly
    0x2277b40: movss  DWORD PTR [rdi+0x20],xmm0
    0x2277b45: ret
    */
    throw "TODO: reconstruct 0x2277b40";
}
// XP2 pending 0x221f810
void GameCore::Definition::Yield::SetYieldType(const char * yieldType) {
    /* XP2 assembly
    0x221f810: push   r14
    0x221f812: push   rbx
    0x221f813: push   rax
    0x221f814: mov    rbx,rsi
    0x221f817: mov    r14,rdi
    0x221f81a: lea    rdi,[r14+0x38]
    0x221f81e: test   rbx,rbx
    0x221f821: je     221f835
    0x221f823: mov    rsi,rbx
    0x221f826: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221f82b: mov    rdi,rbx
    0x221f82e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221f833: jmp    221f83c
    0x221f835: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221f83a: xor    eax,eax
    0x221f83c: mov    DWORD PTR [r14+0x18],eax
    0x221f840: add    rsp,0x8
    0x221f844: pop    rbx
    0x221f845: pop    r14
    0x221f847: ret
    */
    throw "TODO: reconstruct 0x221f810";
}
// XP2 pending 0x2325830
void GameCore::Definition::Yield::SetFeatureChange_Refs(GameCore::Definition::Feature_YieldChangeReferenceCollection && featureChange_Refs) {
    /* XP2 assembly
    0x2325830: add    rdi,0x40
    0x2325834: jmp    1f53750 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange>&&)@plt>
    */
    throw "TODO: reconstruct 0x2325830";
}
// XP2 pending 0x2325860
void GameCore::Definition::Yield::SetImprovementChange_Refs(GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection && improvementChange_Refs) {
    /* XP2 assembly
    0x2325860: add    rdi,0x58
    0x2325864: jmp    1eff1a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange>&&)@plt>
    */
    throw "TODO: reconstruct 0x2325860";
}
// XP2 pending 0x2325890
void GameCore::Definition::Yield::SetResourceChange_Refs(GameCore::Definition::Resource_YieldChangeReferenceCollection && resourceChange_Refs) {
    /* XP2 assembly
    0x2325890: add    rdi,0x70
    0x2325894: jmp    1e122e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange>&&)@plt>
    */
    throw "TODO: reconstruct 0x2325890";
}
// XP2 pending 0x2325b70
void GameCore::Definition::Yield::SetTerrainChange_Refs(GameCore::Definition::Terrain_YieldChangeReferenceCollection && terrainChange_Refs) {
    /* XP2 assembly
    0x2325b70: add    rdi,0x88
    0x2325b77: jmp    1f41330 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain_YieldChange>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain_YieldChange>&&)@plt>
    */
    throw "TODO: reconstruct 0x2325b70";
}
// XP2 pending 0x231f490
void GameCore::Definition::Yield::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231f490: push   r14
    0x231f492: push   rbx
    0x231f493: push   rax
    0x231f494: mov    r14,rsi
    0x231f497: mov    rbx,rdi
    0x231f49a: call   1f5b530 <GameCore::Definition::Yield::GetTypeName() const@plt>
    0x231f49f: mov    rdi,rbx
    0x231f4a2: mov    rsi,r14
    0x231f4a5: mov    rdx,rax
    0x231f4a8: add    rsp,0x8
    0x231f4ac: pop    rbx
    0x231f4ad: pop    r14
    0x231f4af: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231f490";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::YieldCollectionBuilder
// XP2 pending 0x221f850
GameCore::Definition::Yield * GameCore::Definition::YieldCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221f850: push   r14
    0x221f852: push   rbx
    0x221f853: push   rax
    0x221f854: mov    r14,rdi
    0x221f857: mov    edi,0xa0
    0x221f85c: call   1e72570 <operator new(unsigned long)@plt>
    0x221f861: mov    rbx,rax
    0x221f864: xorps  xmm0,xmm0
    0x221f867: movaps XMMWORD PTR [rbx+0x90],xmm0
    0x221f86e: movaps XMMWORD PTR [rbx+0x80],xmm0
    0x221f875: movaps XMMWORD PTR [rbx+0x70],xmm0
    0x221f879: movaps XMMWORD PTR [rbx+0x60],xmm0
    0x221f87d: movaps XMMWORD PTR [rbx+0x50],xmm0
    0x221f881: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x221f885: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x221f889: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221f88d: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221f891: movaps XMMWORD PTR [rbx],xmm0
    0x221f894: mov    rdi,rbx
    0x221f897: call   1f3ce50 <GameCore::Definition::Yield::Yield()@plt>
    0x221f89c: mov    rax,QWORD PTR [r14]
    0x221f89f: xor    esi,esi
    0x221f8a1: mov    rdi,r14
    0x221f8a4: call   QWORD PTR [rax+0xf8]
    0x221f8aa: mov    rdi,rbx
    0x221f8ad: mov    esi,eax
    0x221f8af: call   1f9e0e0 <GameCore::Definition::Yield::SetDatabaseRowId(int)@plt>
    0x221f8b4: mov    rax,QWORD PTR [r14]
    0x221f8b7: mov    esi,0x1
    0x221f8bc: mov    rdi,r14
    0x221f8bf: call   QWORD PTR [rax+0x118]
    0x221f8c5: mov    rdi,rbx
    0x221f8c8: call   1f89bd0 <GameCore::Definition::Yield::SetDefaultValue(float)@plt>
    0x221f8cd: mov    rax,QWORD PTR [r14]
    0x221f8d0: mov    esi,0x2
    0x221f8d5: mov    rdi,r14
    0x221f8d8: call   QWORD PTR [rax+0xe8]
    0x221f8de: mov    rdi,rbx
    0x221f8e1: mov    rsi,rax
    0x221f8e4: call   1f7bf30 <GameCore::Definition::Yield::SetIconString(char const*)@plt>
    0x221f8e9: mov    rax,QWORD PTR [r14]
    0x221f8ec: mov    esi,0x3
    0x221f8f1: mov    rdi,r14
    0x221f8f4: call   QWORD PTR [rax+0xe8]
    0x221f8fa: mov    rdi,rbx
    0x221f8fd: mov    rsi,rax
    0x221f900: call   1edb5d0 <GameCore::Definition::Yield::SetName(char const*)@plt>
    0x221f905: mov    rax,QWORD PTR [r14]
    0x221f908: mov    esi,0x4
    0x221f90d: mov    rdi,r14
    0x221f910: call   QWORD PTR [rax+0x118]
    0x221f916: mov    rdi,rbx
    0x221f919: call   1e41cb0 <GameCore::Definition::Yield::SetOccupiedCityChange(float)@plt>
    0x221f91e: mov    rax,QWORD PTR [r14]
    0x221f921: mov    esi,0x5
    0x221f926: mov    rdi,r14
    0x221f929: call   QWORD PTR [rax+0xe8]
    0x221f92f: mov    rdi,rbx
    0x221f932: mov    rsi,rax
    0x221f935: call   1e4dd90 <GameCore::Definition::Yield::SetYieldType(char const*)@plt>
    0x221f93a: mov    rax,rbx
    0x221f93d: add    rsp,0x8
    0x221f941: pop    rbx
    0x221f942: pop    r14
    0x221f944: ret
    0x221f945: mov    r14,rax
    0x221f948: mov    rdi,rbx
    0x221f94b: call   1e79f60 <operator delete(void*)@plt>
    0x221f950: mov    rdi,r14
    0x221f953: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221f850";
}
// XP2 pending 0x221f960
const char * GameCore::Definition::YieldCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221f960: lea    rax,[rip+0xc241fd]        # 2e43b64 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xdf44>
    0x221f967: ret
    */
    throw "TODO: reconstruct 0x221f960";
}
// XP2 pending 0x221f970
const char * GameCore::Definition::YieldCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221f970: lea    rax,[rip+0xc24209]        # 2e43b80 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xdf60>
    0x221f977: ret
    */
    throw "TODO: reconstruct 0x221f970";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::YieldFeatureChange_RefsPropertyBuilder
// XP2 pending 0x2325810
const char * GameCore::Definition::YieldFeatureChange_RefsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2325810: lea    rax,[rip+0xb33643]        # 2e58e5a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2323a>
    0x2325817: ret
    */
    throw "TODO: reconstruct 0x2325810";
}
// XP2 pending 0x2325820
void GameCore::Definition::YieldFeatureChange_RefsPropertyBuilder::AssignProperty(GameCore::Definition::Yield * yield, GameCore::Definition::Feature_YieldChangeReferenceCollection && featureChange_Refs) {
    /* XP2 assembly
    0x2325820: jmp    1e905f0 <GameCore::Definition::Yield::SetFeatureChange_Refs(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange>&&)@plt>
    */
    throw "TODO: reconstruct 0x2325820";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::YieldImprovementChange_RefsPropertyBuilder
// XP2 pending 0x2325840
const char * GameCore::Definition::YieldImprovementChange_RefsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2325840: lea    rax,[rip+0xb336a3]        # 2e58eea <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x232ca>
    0x2325847: ret
    */
    throw "TODO: reconstruct 0x2325840";
}
// XP2 pending 0x2325850
void GameCore::Definition::YieldImprovementChange_RefsPropertyBuilder::AssignProperty(GameCore::Definition::Yield * yield, GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection && improvementChange_Refs) {
    /* XP2 assembly
    0x2325850: jmp    1ef1fe0 <GameCore::Definition::Yield::SetImprovementChange_Refs(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange>&&)@plt>
    */
    throw "TODO: reconstruct 0x2325850";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::YieldResourceChange_RefsPropertyBuilder
// XP2 pending 0x2325870
const char * GameCore::Definition::YieldResourceChange_RefsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2325870: lea    rax,[rip+0xb3370c]        # 2e58f83 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x23363>
    0x2325877: ret
    */
    throw "TODO: reconstruct 0x2325870";
}
// XP2 pending 0x2325880
void GameCore::Definition::YieldResourceChange_RefsPropertyBuilder::AssignProperty(GameCore::Definition::Yield * yield, GameCore::Definition::Resource_YieldChangeReferenceCollection && resourceChange_Refs) {
    /* XP2 assembly
    0x2325880: jmp    1fa8d20 <GameCore::Definition::Yield::SetResourceChange_Refs(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange>&&)@plt>
    */
    throw "TODO: reconstruct 0x2325880";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::YieldTerrainChange_RefsPropertyBuilder
// XP2 pending 0x23258a0
const char * GameCore::Definition::YieldTerrainChange_RefsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23258a0: lea    rax,[rip+0xb3376d]        # 2e59014 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x233f4>
    0x23258a7: ret
    */
    throw "TODO: reconstruct 0x23258a0";
}
// XP2 pending 0x2325930
void GameCore::Definition::YieldTerrainChange_RefsPropertyBuilder::AssignProperty(GameCore::Definition::Yield * yield, GameCore::Definition::Terrain_YieldChangeReferenceCollection && terrainChange_Refs) {
    /* XP2 assembly
    0x2325930: jmp    1e8ff90 <GameCore::Definition::Yield::SetTerrainChange_Refs(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain_YieldChange>&&)@plt>
    */
    throw "TODO: reconstruct 0x2325930";
}
#endif // XP2 scaffold
