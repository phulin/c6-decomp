
#if 0 // XP2 scaffold
// GameCore::Definition::Leader
// XP2 pending 0x223d960
GameCore::Definition::Leader::Leader() {
    /* XP2 assembly
    0x223d960: push   rbp
    0x223d961: push   r15
    0x223d963: push   r14
    0x223d965: push   r13
    0x223d967: push   r12
    0x223d969: push   rbx
    0x223d96a: push   rax
    0x223d96b: mov    rbx,rdi
    0x223d96e: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223d973: mov    rax,QWORD PTR [rip+0x18cf6b6]        # 3b0d030 <vtable for GameCore::Definition::Leader+0xe7248>
    0x223d97a: add    rax,0x10
    0x223d97e: mov    QWORD PTR [rbx],rax
    0x223d981: lea    r14,[rbx+0x28]
    0x223d985: mov    rdi,r14
    0x223d988: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223d98d: lea    r15,[rbx+0x30]
    0x223d991: mov    rdi,r15
    0x223d994: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223d999: lea    r13,[rbx+0x38]
    0x223d99d: mov    rdi,r13
    0x223d9a0: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223d9a5: lea    rbp,[rbx+0x40]
    0x223d9a9: mov    rdi,rbp
    0x223d9ac: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223d9b1: lea    rdi,[rbx+0x50]
    0x223d9b5: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223d9ba: lea    rdi,[rbx+0x68]
    0x223d9be: call   1e71a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::DefinitionReferenceCollection()@plt>
    0x223d9c3: lea    rdi,[rbx+0x88]
    0x223d9ca: call   1fa5c20 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaPreferredLeader>::DefinitionReferenceCollection()@plt>
    0x223d9cf: lea    rdi,[rbx+0xa0]
    0x223d9d6: call   1e829c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>::DefinitionReferenceCollection()@plt>
    0x223d9db: add    rbx,0xb8
    0x223d9e2: mov    rdi,rbx
    0x223d9e5: add    rsp,0x8
    0x223d9e9: pop    rbx
    0x223d9ea: pop    r12
    0x223d9ec: pop    r13
    0x223d9ee: pop    r14
    0x223d9f0: pop    r15
    0x223d9f2: pop    rbp
    0x223d9f3: jmp    1e1f280 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::DefinitionReferenceCollection()@plt>
    0x223d9f8: mov    r12,rax
    0x223d9fb: mov    rdi,rbp
    0x223d9fe: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223da03: jmp    223da08
    0x223da05: mov    r12,rax
    0x223da08: mov    rdi,r13
    0x223da0b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223da10: jmp    223da15
    0x223da12: mov    r12,rax
    0x223da15: mov    rdi,r15
    0x223da18: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223da1d: jmp    223da22
    0x223da1f: mov    r12,rax
    0x223da22: mov    rdi,r14
    0x223da25: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223da2a: jmp    223da2f
    0x223da2c: mov    r12,rax
    0x223da2f: mov    rdi,rbx
    0x223da32: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223da37: mov    rdi,r12
    0x223da3a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223d960";
}
// XP2 pending 0x227db30
GameCore::Definition::Leader::~Leader() {
    /* XP2 assembly
    0x227db30: push   rbx
    0x227db31: mov    rbx,rdi
    0x227db34: mov    rax,QWORD PTR [rip+0x188f4f5]        # 3b0d030 <vtable for GameCore::Definition::Leader+0xe7248>
    0x227db3b: add    rax,0x10
    0x227db3f: mov    QWORD PTR [rbx],rax
    0x227db42: lea    rdi,[rbx+0xb8]
    0x227db49: call   1f6a3a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::~DefinitionReferenceCollection()@plt>
    0x227db4e: lea    rdi,[rbx+0xa0]
    0x227db55: call   1ea7960 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>::~DefinitionReferenceCollection()@plt>
    0x227db5a: lea    rdi,[rbx+0x88]
    0x227db61: call   1e0d5c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaPreferredLeader>::~DefinitionReferenceCollection()@plt>
    0x227db66: lea    rdi,[rbx+0x68]
    0x227db6a: call   1eb4a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::~DefinitionReferenceCollection()@plt>
    0x227db6f: lea    rdi,[rbx+0x50]
    0x227db73: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227db78: lea    rdi,[rbx+0x40]
    0x227db7c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227db81: lea    rdi,[rbx+0x38]
    0x227db85: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227db8a: lea    rdi,[rbx+0x30]
    0x227db8e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227db93: lea    rdi,[rbx+0x28]
    0x227db97: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227db9c: mov    rdi,rbx
    0x227db9f: pop    rbx
    0x227dba0: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227db30";
}
// XP2 pending 0x227dbb0
GameCore::Definition::Leader::~Leader() {
    /* XP2 assembly
    0x227dbb0: push   rbx
    0x227dbb1: mov    rbx,rdi
    0x227dbb4: call   1f99a30 <GameCore::Definition::Leader::~Leader()@plt>
    0x227dbb9: mov    rdi,rbx
    0x227dbbc: pop    rbx
    0x227dbbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227dbb0";
}
// XP2 pending 0x2282d80
int32 GameCore::Definition::Leader::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2282d80: mov    eax,DWORD PTR [rdi+0x10]
    0x2282d83: ret
    */
    throw "TODO: reconstruct 0x2282d80";
}
// XP2 pending 0x223da40
void GameCore::Definition::Leader::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x223da40: mov    DWORD PTR [rdi+0x10],esi
    0x223da43: ret
    */
    throw "TODO: reconstruct 0x223da40";
}
// XP2 pending 0x22e2270
void GameCore::Definition::Leader::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22e2270: mov    DWORD PTR [rdi+0x14],esi
    0x22e2273: ret
    */
    throw "TODO: reconstruct 0x22e2270";
}
// XP2 pending 0x2201350
void GameCore::Definition::Leader::SetInheritFrom(const char * inheritFrom) {
    /* XP2 assembly
    0x2201350: push   r14
    0x2201352: push   rbx
    0x2201353: push   rax
    0x2201354: mov    rbx,rdi
    0x2201357: test   rsi,rsi
    0x220135a: je     2201386
    0x220135c: mov    r14,rsp
    0x220135f: mov    rdi,r14
    0x2201362: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2201367: add    rbx,0x40
    0x220136b: mov    rdi,rbx
    0x220136e: mov    rsi,r14
    0x2201371: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2201376: mov    rdi,rsp
    0x2201379: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220137e: add    rsp,0x8
    0x2201382: pop    rbx
    0x2201383: pop    r14
    0x2201385: ret
    0x2201386: add    rbx,0x40
    0x220138a: mov    rdi,rbx
    0x220138d: add    rsp,0x8
    0x2201391: pop    rbx
    0x2201392: pop    r14
    0x2201394: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2201399: mov    rbx,rax
    0x220139c: mov    rdi,rsp
    0x220139f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22013a4: mov    rdi,rbx
    0x22013a7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2201350";
}
// XP2 pending 0x2104020
bool GameCore::Definition::Leader::IsIsBarbarianLeader() const {
    /* XP2 assembly
    0x2104020: mov    al,BYTE PTR [rdi+0x60]
    0x2104023: and    al,0x1
    0x2104025: ret
    */
    throw "TODO: reconstruct 0x2104020";
}
// XP2 pending 0x223da50
void GameCore::Definition::Leader::SetIsIsBarbarianLeader(bool isBarbarianLeader) {
    /* XP2 assembly
    0x223da50: mov    al,BYTE PTR [rdi+0x60]
    0x223da53: and    al,0xfe
    0x223da55: or     al,sil
    0x223da58: mov    BYTE PTR [rdi+0x60],al
    0x223da5b: ret
    */
    throw "TODO: reconstruct 0x223da50";
}
// XP2 pending 0x22013b0
void GameCore::Definition::Leader::SetLeaderType(const char * leaderType) {
    /* XP2 assembly
    0x22013b0: push   r14
    0x22013b2: push   rbx
    0x22013b3: push   rax
    0x22013b4: mov    rbx,rsi
    0x22013b7: mov    r14,rdi
    0x22013ba: lea    rdi,[r14+0x28]
    0x22013be: test   rbx,rbx
    0x22013c1: je     22013d5
    0x22013c3: mov    rsi,rbx
    0x22013c6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22013cb: mov    rdi,rbx
    0x22013ce: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22013d3: jmp    22013dc
    0x22013d5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22013da: xor    eax,eax
    0x22013dc: mov    DWORD PTR [r14+0x18],eax
    0x22013e0: add    rsp,0x8
    0x22013e4: pop    rbx
    0x22013e5: pop    r14
    0x22013e7: ret
    */
    throw "TODO: reconstruct 0x22013b0";
}
// XP2 pending 0x22013f0
void GameCore::Definition::Leader::SetName(const char * name) {
    /* XP2 assembly
    0x22013f0: add    rdi,0x30
    0x22013f4: test   rsi,rsi
    0x22013f7: je     22013fe
    0x22013f9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22013fe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x22013f0";
}
// XP2 pending 0x214f660
const char * GameCore::Definition::Leader::GetOperationList() const {
    /* XP2 assembly
    0x214f660: push   rbx
    0x214f661: mov    rbx,rdi
    0x214f664: add    rbx,0x50
    0x214f668: mov    rdi,rbx
    0x214f66b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x214f670: test   al,al
    0x214f672: je     214f685
    0x214f674: mov    rdi,rbx
    0x214f677: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x214f67c: mov    rdi,rax
    0x214f67f: pop    rbx
    0x214f680: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x214f685: xor    eax,eax
    0x214f687: pop    rbx
    0x214f688: ret
    */
    throw "TODO: reconstruct 0x214f660";
}
// XP2 pending 0x2201410
void GameCore::Definition::Leader::SetOperationList(const char * operationList) {
    /* XP2 assembly
    0x2201410: push   r14
    0x2201412: push   rbx
    0x2201413: push   rax
    0x2201414: mov    rbx,rdi
    0x2201417: test   rsi,rsi
    0x220141a: je     2201446
    0x220141c: mov    r14,rsp
    0x220141f: mov    rdi,r14
    0x2201422: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2201427: add    rbx,0x50
    0x220142b: mov    rdi,rbx
    0x220142e: mov    rsi,r14
    0x2201431: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2201436: mov    rdi,rsp
    0x2201439: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220143e: add    rsp,0x8
    0x2201442: pop    rbx
    0x2201443: pop    r14
    0x2201445: ret
    0x2201446: add    rbx,0x50
    0x220144a: mov    rdi,rbx
    0x220144d: add    rsp,0x8
    0x2201451: pop    rbx
    0x2201452: pop    r14
    0x2201454: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2201459: mov    rbx,rax
    0x220145c: mov    rdi,rsp
    0x220145f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2201464: mov    rdi,rbx
    0x2201467: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2201410";
}
// XP2 pending 0x223da60
void GameCore::Definition::Leader::SetSameSexPercentage(int32 sameSexPercentage) {
    /* XP2 assembly
    0x223da60: mov    DWORD PTR [rdi+0x1c],esi
    0x223da63: ret
    */
    throw "TODO: reconstruct 0x223da60";
}
// XP2 pending 0x223da70
void GameCore::Definition::Leader::SetSceneLayers(int32 sceneLayers) {
    /* XP2 assembly
    0x223da70: mov    DWORD PTR [rdi+0x20],esi
    0x223da73: ret
    */
    throw "TODO: reconstruct 0x223da70";
}
// XP2 pending 0x2201470
void GameCore::Definition::Leader::SetSex(const char * sex) {
    /* XP2 assembly
    0x2201470: add    rdi,0x38
    0x2201474: test   rsi,rsi
    0x2201477: je     220147e
    0x2201479: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220147e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2201470";
}
// XP2 pending 0x2299330
void GameCore::Definition::Leader::SetCivilizationCollection(GameCore::Definition::CivilizationReferenceCollection && civilizationCollection) {
    /* XP2 assembly
    0x2299330: add    rdi,0x68
    0x2299334: jmp    1ee3520 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>&&)@plt>
    */
    throw "TODO: reconstruct 0x2299330";
}
// XP2 pending 0x22993f0
void GameCore::Definition::Leader::SetInheritLeaderReference(const GameCore::Definition::Leader * inheritLeaderReference) {
    /* XP2 assembly
    0x22993f0: mov    QWORD PTR [rdi+0x80],rsi
    0x22993f7: ret
    */
    throw "TODO: reconstruct 0x22993f0";
}
// XP2 pending 0x22996d0
void GameCore::Definition::Leader::SetPreferredAgendaCollection(GameCore::Definition::AgendaPreferredLeaderReferenceCollection && preferredAgendaCollection) {
    /* XP2 assembly
    0x22996d0: add    rdi,0x88
    0x22996d7: jmp    1eb6710 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaPreferredLeader>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaPreferredLeader>&&)@plt>
    */
    throw "TODO: reconstruct 0x22996d0";
}
// XP2 pending 0x217a460
const GameCore::Definition::ReligionReferenceCollection & GameCore::Definition::Leader::GetReligionCollection() const {
    /* XP2 assembly
    0x217a460: lea    rax,[rdi+0xa0]
    0x217a467: ret
    */
    throw "TODO: reconstruct 0x217a460";
}
// XP2 pending 0x2299790
void GameCore::Definition::Leader::SetReligionCollection(GameCore::Definition::ReligionReferenceCollection && religionCollection) {
    /* XP2 assembly
    0x2299790: add    rdi,0xa0
    0x2299797: jmp    1f03ae0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>&&)@plt>
    */
    throw "TODO: reconstruct 0x2299790";
}
// XP2 pending 0x22997c0
void GameCore::Definition::Leader::SetTraitCollection(GameCore::Definition::TraitReferenceCollection && traitCollection) {
    /* XP2 assembly
    0x22997c0: add    rdi,0xb8
    0x22997c7: jmp    1f4deb0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>&&)@plt>
    */
    throw "TODO: reconstruct 0x22997c0";
}
// XP2 pending 0x231cc90
void GameCore::Definition::Leader::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231cc90: push   r14
    0x231cc92: push   rbx
    0x231cc93: push   rax
    0x231cc94: mov    r14,rsi
    0x231cc97: mov    rbx,rdi
    0x231cc9a: call   1e3cbc0 <GameCore::Definition::Leader::GetTypeName() const@plt>
    0x231cc9f: mov    rdi,rbx
    0x231cca2: mov    rsi,r14
    0x231cca5: mov    rdx,rax
    0x231cca8: add    rsp,0x8
    0x231ccac: pop    rbx
    0x231ccad: pop    r14
    0x231ccaf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231cc90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::LeaderCivilizationCollectionPropertyBuilder
// XP2 pending 0x2299040
const char * GameCore::Definition::LeaderCivilizationCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2299040: lea    rax,[rip+0xbb78e2]        # 2e50929 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ad09>
    0x2299047: ret
    */
    throw "TODO: reconstruct 0x2299040";
}
// XP2 pending 0x22990f0
void GameCore::Definition::LeaderCivilizationCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Leader * leader, GameCore::Definition::CivilizationReferenceCollection && civilizationCollection) {
    /* XP2 assembly
    0x22990f0: jmp    1e45ec0 <GameCore::Definition::Leader::SetCivilizationCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>&&)@plt>
    */
    throw "TODO: reconstruct 0x22990f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::LeaderCollectionBuilder
// XP2 pending 0x2201490
GameCore::Definition::Leader * GameCore::Definition::LeaderCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2201490: push   r14
    0x2201492: push   rbx
    0x2201493: push   rax
    0x2201494: mov    r14,rdi
    0x2201497: mov    edi,0xd0
    0x220149c: call   1e72570 <operator new(unsigned long)@plt>
    0x22014a1: mov    rbx,rax
    0x22014a4: xorps  xmm0,xmm0
    0x22014a7: movaps XMMWORD PTR [rbx+0xc0],xmm0
    0x22014ae: movaps XMMWORD PTR [rbx+0xb0],xmm0
    0x22014b5: movaps XMMWORD PTR [rbx+0xa0],xmm0
    0x22014bc: movaps XMMWORD PTR [rbx+0x90],xmm0
    0x22014c3: movaps XMMWORD PTR [rbx+0x80],xmm0
    0x22014ca: movaps XMMWORD PTR [rbx+0x70],xmm0
    0x22014ce: movaps XMMWORD PTR [rbx+0x60],xmm0
    0x22014d2: movaps XMMWORD PTR [rbx+0x50],xmm0
    0x22014d6: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x22014da: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x22014de: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22014e2: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22014e6: movaps XMMWORD PTR [rbx],xmm0
    0x22014e9: mov    rdi,rbx
    0x22014ec: call   1e6ef80 <GameCore::Definition::Leader::Leader()@plt>
    0x22014f1: mov    rax,QWORD PTR [r14]
    0x22014f4: xor    esi,esi
    0x22014f6: mov    rdi,r14
    0x22014f9: call   QWORD PTR [rax+0xf8]
    0x22014ff: mov    rdi,rbx
    0x2201502: mov    esi,eax
    0x2201504: call   1e9d310 <GameCore::Definition::Leader::SetDatabaseRowId(int)@plt>
    0x2201509: mov    rax,QWORD PTR [r14]
    0x220150c: mov    esi,0x1
    0x2201511: mov    rdi,r14
    0x2201514: call   QWORD PTR [rax+0xd0]
    0x220151a: cmp    eax,0x5
    0x220151d: jne    2201526
    0x220151f: xor    esi,esi
    0x2201521: mov    rdi,rbx
    0x2201524: jmp    220153d
    0x2201526: mov    rax,QWORD PTR [r14]
    0x2201529: mov    esi,0x1
    0x220152e: mov    rdi,r14
    0x2201531: call   QWORD PTR [rax+0xe8]
    0x2201537: mov    rdi,rbx
    0x220153a: mov    rsi,rax
    0x220153d: call   1f12790 <GameCore::Definition::Leader::SetInheritFrom(char const*)@plt>
    0x2201542: mov    rax,QWORD PTR [r14]
    0x2201545: mov    esi,0x2
    0x220154a: mov    rdi,r14
    0x220154d: call   QWORD PTR [rax+0xf0]
    0x2201553: movzx  esi,al
    0x2201556: mov    rdi,rbx
    0x2201559: call   1f9f510 <GameCore::Definition::Leader::SetIsIsBarbarianLeader(bool)@plt>
    0x220155e: mov    rax,QWORD PTR [r14]
    0x2201561: mov    esi,0x3
    0x2201566: mov    rdi,r14
    0x2201569: call   QWORD PTR [rax+0xe8]
    0x220156f: mov    rdi,rbx
    0x2201572: mov    rsi,rax
    0x2201575: call   1fa8010 <GameCore::Definition::Leader::SetLeaderType(char const*)@plt>
    0x220157a: mov    rax,QWORD PTR [r14]
    0x220157d: mov    esi,0x4
    0x2201582: mov    rdi,r14
    0x2201585: call   QWORD PTR [rax+0xe8]
    0x220158b: mov    rdi,rbx
    0x220158e: mov    rsi,rax
    0x2201591: call   1e95650 <GameCore::Definition::Leader::SetName(char const*)@plt>
    0x2201596: mov    rax,QWORD PTR [r14]
    0x2201599: mov    esi,0x5
    0x220159e: mov    rdi,r14
    0x22015a1: call   QWORD PTR [rax+0xd0]
    0x22015a7: cmp    eax,0x5
    0x22015aa: jne    22015b3
    0x22015ac: xor    esi,esi
    0x22015ae: mov    rdi,rbx
    0x22015b1: jmp    22015ca
    0x22015b3: mov    rax,QWORD PTR [r14]
    0x22015b6: mov    esi,0x5
    0x22015bb: mov    rdi,r14
    0x22015be: call   QWORD PTR [rax+0xe8]
    0x22015c4: mov    rdi,rbx
    0x22015c7: mov    rsi,rax
    0x22015ca: call   1f9f240 <GameCore::Definition::Leader::SetOperationList(char const*)@plt>
    0x22015cf: mov    rax,QWORD PTR [r14]
    0x22015d2: mov    esi,0x6
    0x22015d7: mov    rdi,r14
    0x22015da: call   QWORD PTR [rax+0xf8]
    0x22015e0: mov    rdi,rbx
    0x22015e3: mov    esi,eax
    0x22015e5: call   1eec840 <GameCore::Definition::Leader::SetSameSexPercentage(int)@plt>
    0x22015ea: mov    rax,QWORD PTR [r14]
    0x22015ed: mov    esi,0x7
    0x22015f2: mov    rdi,r14
    0x22015f5: call   QWORD PTR [rax+0xf8]
    0x22015fb: mov    rdi,rbx
    0x22015fe: mov    esi,eax
    0x2201600: call   1e772e0 <GameCore::Definition::Leader::SetSceneLayers(int)@plt>
    0x2201605: mov    rax,QWORD PTR [r14]
    0x2201608: mov    esi,0x8
    0x220160d: mov    rdi,r14
    0x2201610: call   QWORD PTR [rax+0xe8]
    0x2201616: mov    rdi,rbx
    0x2201619: mov    rsi,rax
    0x220161c: call   1fb2810 <GameCore::Definition::Leader::SetSex(char const*)@plt>
    0x2201621: mov    rax,rbx
    0x2201624: add    rsp,0x8
    0x2201628: pop    rbx
    0x2201629: pop    r14
    0x220162b: ret
    0x220162c: mov    r14,rax
    0x220162f: mov    rdi,rbx
    0x2201632: call   1e79f60 <operator delete(void*)@plt>
    0x2201637: mov    rdi,r14
    0x220163a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2201490";
}
// XP2 pending 0x2201640
const char * GameCore::Definition::LeaderCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2201640: lea    rax,[rip+0xc3c350]        # 2e3d997 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7d77>
    0x2201647: ret
    */
    throw "TODO: reconstruct 0x2201640";
}
// XP2 pending 0x2201650
const char * GameCore::Definition::LeaderCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2201650: lea    rax,[rip+0xc3c35d]        # 2e3d9b4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7d94>
    0x2201657: ret
    */
    throw "TODO: reconstruct 0x2201650";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::LeaderInheritLeaderReferencePropertyBuilder
// XP2 pending 0x22993d0
const char * GameCore::Definition::LeaderInheritLeaderReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22993d0: lea    rax,[rip+0xbb7630]        # 2e50a07 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ade7>
    0x22993d7: ret
    */
    throw "TODO: reconstruct 0x22993d0";
}
// XP2 pending 0x22993e0
void GameCore::Definition::LeaderInheritLeaderReferencePropertyBuilder::AssignProperty(GameCore::Definition::Leader * leader, const GameCore::Definition::Leader * inheritLeaderReference) {
    /* XP2 assembly
    0x22993e0: jmp    1f972e0 <GameCore::Definition::Leader::SetInheritLeaderReference(GameCore::Definition::Leader const*)@plt>
    */
    throw "TODO: reconstruct 0x22993e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::LeaderPreferredAgendaCollectionPropertyBuilder
// XP2 pending 0x2299400
const char * GameCore::Definition::LeaderPreferredAgendaCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2299400: lea    rax,[rip+0xbb768f]        # 2e50a96 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ae76>
    0x2299407: ret
    */
    throw "TODO: reconstruct 0x2299400";
}
// XP2 pending 0x2299490
void GameCore::Definition::LeaderPreferredAgendaCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Leader * leader, GameCore::Definition::AgendaPreferredLeaderReferenceCollection && preferredAgendaCollection) {
    /* XP2 assembly
    0x2299490: jmp    1f4a830 <GameCore::Definition::Leader::SetPreferredAgendaCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaPreferredLeader>&&)@plt>
    */
    throw "TODO: reconstruct 0x2299490";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::LeaderReligionCollectionPropertyBuilder
// XP2 pending 0x2299770
const char * GameCore::Definition::LeaderReligionCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2299770: lea    rax,[rip+0xbb73b4]        # 2e50b2b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1af0b>
    0x2299777: ret
    */
    throw "TODO: reconstruct 0x2299770";
}
// XP2 pending 0x2299780
void GameCore::Definition::LeaderReligionCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Leader * leader, GameCore::Definition::ReligionReferenceCollection && religionCollection) {
    /* XP2 assembly
    0x2299780: jmp    1e66ea0 <GameCore::Definition::Leader::SetReligionCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>&&)@plt>
    */
    throw "TODO: reconstruct 0x2299780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::LeaderTraitCollectionPropertyBuilder
// XP2 pending 0x22997a0
const char * GameCore::Definition::LeaderTraitCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22997a0: lea    rax,[rip+0xbb7453]        # 2e50bfa <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1afda>
    0x22997a7: ret
    */
    throw "TODO: reconstruct 0x22997a0";
}
// XP2 pending 0x22997b0
void GameCore::Definition::LeaderTraitCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Leader * leader, GameCore::Definition::TraitReferenceCollection && traitCollection) {
    /* XP2 assembly
    0x22997b0: jmp    1e25b60 <GameCore::Definition::Leader::SetTraitCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>&&)@plt>
    */
    throw "TODO: reconstruct 0x22997b0";
}
#endif // XP2 scaffold
