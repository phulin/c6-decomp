
#if 0 // XP2 scaffold
// GameCore::Definition::GreatPersonClass
// XP2 pending 0x22376a0
GameCore::Definition::GreatPersonClass::GreatPersonClass() {
    /* XP2 assembly
    0x22376a0: push   rbp
    0x22376a1: push   r15
    0x22376a3: push   r14
    0x22376a5: push   r13
    0x22376a7: push   r12
    0x22376a9: push   rbx
    0x22376aa: sub    rsp,0x18
    0x22376ae: mov    rbx,rdi
    0x22376b1: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22376b6: mov    rax,QWORD PTR [rip+0x18deea3]        # 3b16560 <vtable for GameCore::Definition::GreatPersonClass+0xf0f38>
    0x22376bd: add    rax,0x10
    0x22376c1: mov    QWORD PTR [rbx],rax
    0x22376c4: lea    rdi,[rbx+0x20]
    0x22376c8: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x22376cd: lea    r14,[rbx+0x28]
    0x22376d1: mov    rdi,r14
    0x22376d4: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22376d9: lea    rbp,[rbx+0x30]
    0x22376dd: mov    rdi,rbp
    0x22376e0: mov    QWORD PTR [rsp+0x10],r14
    0x22376e5: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22376ea: lea    r12,[rbx+0x38]
    0x22376ee: mov    rdi,r12
    0x22376f1: mov    QWORD PTR [rsp+0x8],rbp
    0x22376f6: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22376fb: lea    r15,[rbx+0x40]
    0x22376ff: mov    rdi,r15
    0x2237702: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2237707: lea    r13,[rbx+0x48]
    0x223770b: mov    rdi,r13
    0x223770e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2237713: lea    r14,[rbx+0x50]
    0x2237717: mov    rdi,r14
    0x223771a: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223771f: lea    rdi,[rbx+0x58]
    0x2237723: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237728: add    rbx,0x78
    0x223772c: mov    rdi,rbx
    0x223772f: add    rsp,0x18
    0x2237733: pop    rbx
    0x2237734: pop    r12
    0x2237736: pop    r13
    0x2237738: pop    r14
    0x223773a: pop    r15
    0x223773c: pop    rbp
    0x223773d: jmp    1e7b980 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedGreatPersonClass>::DefinitionReferenceCollection()@plt>
    0x2237742: mov    rbp,rax
    0x2237745: mov    rdi,r14
    0x2237748: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223774d: jmp    2237752
    0x223774f: mov    rbp,rax
    0x2237752: mov    rdi,r13
    0x2237755: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223775a: jmp    223775f
    0x223775c: mov    rbp,rax
    0x223775f: mov    rdi,r15
    0x2237762: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2237767: jmp    223776c
    0x2237769: mov    rbp,rax
    0x223776c: mov    rdi,r12
    0x223776f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2237774: jmp    2237779
    0x2237776: mov    rbp,rax
    0x2237779: mov    rdi,QWORD PTR [rsp+0x8]
    0x223777e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2237783: mov    rdi,QWORD PTR [rsp+0x10]
    0x2237788: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223778d: mov    rdi,rbx
    0x2237790: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2237795: mov    rdi,rbp
    0x2237798: call   1f76d40 <_Unwind_Resume@plt>
    0x223779d: mov    rbp,rax
    0x22377a0: jmp    2237783
    0x22377a2: mov    rbp,rax
    0x22377a5: jmp    223778d
    */
    throw "TODO: reconstruct 0x22376a0";
}
// XP2 pending 0x227cb90
GameCore::Definition::GreatPersonClass::~GreatPersonClass() {
    /* XP2 assembly
    0x227cb90: push   rbx
    0x227cb91: mov    rbx,rdi
    0x227cb94: mov    rax,QWORD PTR [rip+0x18999c5]        # 3b16560 <vtable for GameCore::Definition::GreatPersonClass+0xf0f38>
    0x227cb9b: add    rax,0x10
    0x227cb9f: mov    QWORD PTR [rbx],rax
    0x227cba2: lea    rdi,[rbx+0x78]
    0x227cba6: call   1f8fd90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedGreatPersonClass>::~DefinitionReferenceCollection()@plt>
    0x227cbab: lea    rdi,[rbx+0x58]
    0x227cbaf: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227cbb4: lea    rdi,[rbx+0x50]
    0x227cbb8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cbbd: lea    rdi,[rbx+0x48]
    0x227cbc1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cbc6: lea    rdi,[rbx+0x40]
    0x227cbca: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cbcf: lea    rdi,[rbx+0x38]
    0x227cbd3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cbd8: lea    rdi,[rbx+0x30]
    0x227cbdc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cbe1: lea    rdi,[rbx+0x28]
    0x227cbe5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cbea: mov    rdi,rbx
    0x227cbed: pop    rbx
    0x227cbee: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227cb90";
}
// XP2 pending 0x227cc00
GameCore::Definition::GreatPersonClass::~GreatPersonClass() {
    /* XP2 assembly
    0x227cc00: push   rbx
    0x227cc01: mov    rbx,rdi
    0x227cc04: call   1f84260 <GameCore::Definition::GreatPersonClass::~GreatPersonClass()@plt>
    0x227cc09: mov    rdi,rbx
    0x227cc0c: pop    rbx
    0x227cc0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227cc00";
}
// XP2 pending 0x2287690
int32 GameCore::Definition::GreatPersonClass::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2287690: mov    eax,DWORD PTR [rdi+0x10]
    0x2287693: ret
    */
    throw "TODO: reconstruct 0x2287690";
}
// XP2 pending 0x22377b0
void GameCore::Definition::GreatPersonClass::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22377b0: mov    DWORD PTR [rdi+0x10],esi
    0x22377b3: ret
    */
    throw "TODO: reconstruct 0x22377b0";
}
// XP2 pending 0x22d7810
void GameCore::Definition::GreatPersonClass::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22d7810: mov    DWORD PTR [rdi+0x14],esi
    0x22d7813: ret
    */
    throw "TODO: reconstruct 0x22d7810";
}
// XP2 pending 0x21fc200
void GameCore::Definition::GreatPersonClass::SetActionIcon(const char * actionIcon) {
    /* XP2 assembly
    0x21fc200: add    rdi,0x28
    0x21fc204: test   rsi,rsi
    0x21fc207: je     21fc20e
    0x21fc209: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fc20e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fc200";
}
// XP2 pending 0x22377c0
void GameCore::Definition::GreatPersonClass::SetIsAvailableInTimeline(bool availableInTimeline) {
    /* XP2 assembly
    0x22377c0: mov    al,BYTE PTR [rdi+0x68]
    0x22377c3: and    al,0xfe
    0x22377c5: or     al,sil
    0x22377c8: mov    BYTE PTR [rdi+0x68],al
    0x22377cb: ret
    */
    throw "TODO: reconstruct 0x22377c0";
}
// XP2 pending 0x21fc220
void GameCore::Definition::GreatPersonClass::SetDistrictType(const char * districtType) {
    /* XP2 assembly
    0x21fc220: add    rdi,0x30
    0x21fc224: test   rsi,rsi
    0x21fc227: je     21fc22e
    0x21fc229: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fc22e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fc220";
}
// XP2 pending 0x22377d0
void GameCore::Definition::GreatPersonClass::SetIsGenerateDuplicateIndividuals(bool generateDuplicateIndividuals) {
    /* XP2 assembly
    0x22377d0: mov    al,BYTE PTR [rdi+0x68]
    0x22377d3: add    sil,sil
    0x22377d6: and    al,0xfd
    0x22377d8: or     al,sil
    0x22377db: mov    BYTE PTR [rdi+0x68],al
    0x22377de: ret
    */
    throw "TODO: reconstruct 0x22377d0";
}
// XP2 pending 0x21fc240
void GameCore::Definition::GreatPersonClass::SetGreatPersonClassType(const char * greatPersonClassType) {
    /* XP2 assembly
    0x21fc240: push   r14
    0x21fc242: push   rbx
    0x21fc243: push   rax
    0x21fc244: mov    rbx,rsi
    0x21fc247: mov    r14,rdi
    0x21fc24a: lea    rdi,[r14+0x38]
    0x21fc24e: test   rbx,rbx
    0x21fc251: je     21fc265
    0x21fc253: mov    rsi,rbx
    0x21fc256: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fc25b: mov    rdi,rbx
    0x21fc25e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fc263: jmp    21fc26c
    0x21fc265: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fc26a: xor    eax,eax
    0x21fc26c: mov    DWORD PTR [r14+0x18],eax
    0x21fc270: add    rsp,0x8
    0x21fc274: pop    rbx
    0x21fc275: pop    r14
    0x21fc277: ret
    */
    throw "TODO: reconstruct 0x21fc240";
}
// XP2 pending 0x2c970d0
const char * GameCore::Definition::GreatPersonClass::GetIconString() const {
    /* XP2 assembly
    0x2c970d0: add    rdi,0x40
    0x2c970d4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x2c970d0";
}
// XP2 pending 0x21fc280
void GameCore::Definition::GreatPersonClass::SetIconString(const char * iconString) {
    /* XP2 assembly
    0x21fc280: add    rdi,0x40
    0x21fc284: test   rsi,rsi
    0x21fc287: je     21fc28e
    0x21fc289: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fc28e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fc280";
}
// XP2 pending 0x22377e0
void GameCore::Definition::GreatPersonClass::SetMaxPlayerInstances(const GameCore::Optional<int> & maxPlayerInstances) {
    /* XP2 assembly
    0x22377e0: add    rdi,0x20
    0x22377e4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x22377e0";
}
// XP2 pending 0x21fc2a0
void GameCore::Definition::GreatPersonClass::SetName(const char * name) {
    /* XP2 assembly
    0x21fc2a0: add    rdi,0x48
    0x21fc2a4: test   rsi,rsi
    0x21fc2a7: je     21fc2ae
    0x21fc2a9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fc2ae: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fc2a0";
}
// XP2 pending 0x21fc2c0
void GameCore::Definition::GreatPersonClass::SetPseudoYieldType(const char * pseudoYieldType) {
    /* XP2 assembly
    0x21fc2c0: push   r14
    0x21fc2c2: push   rbx
    0x21fc2c3: push   rax
    0x21fc2c4: mov    rbx,rdi
    0x21fc2c7: test   rsi,rsi
    0x21fc2ca: je     21fc2f6
    0x21fc2cc: mov    r14,rsp
    0x21fc2cf: mov    rdi,r14
    0x21fc2d2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fc2d7: add    rbx,0x58
    0x21fc2db: mov    rdi,rbx
    0x21fc2de: mov    rsi,r14
    0x21fc2e1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fc2e6: mov    rdi,rsp
    0x21fc2e9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fc2ee: add    rsp,0x8
    0x21fc2f2: pop    rbx
    0x21fc2f3: pop    r14
    0x21fc2f5: ret
    0x21fc2f6: add    rbx,0x58
    0x21fc2fa: mov    rdi,rbx
    0x21fc2fd: add    rsp,0x8
    0x21fc301: pop    rbx
    0x21fc302: pop    r14
    0x21fc304: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fc309: mov    rbx,rax
    0x21fc30c: mov    rdi,rsp
    0x21fc30f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fc314: mov    rdi,rbx
    0x21fc317: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fc2c0";
}
// XP2 pending 0x21fc320
void GameCore::Definition::GreatPersonClass::SetUnitType(const char * unitType) {
    /* XP2 assembly
    0x21fc320: push   r14
    0x21fc322: push   rbx
    0x21fc323: push   rax
    0x21fc324: mov    rbx,rsi
    0x21fc327: mov    r14,rdi
    0x21fc32a: lea    rdi,[r14+0x50]
    0x21fc32e: test   rbx,rbx
    0x21fc331: je     21fc345
    0x21fc333: mov    rsi,rbx
    0x21fc336: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fc33b: mov    rdi,rbx
    0x21fc33e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fc343: jmp    21fc34c
    0x21fc345: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fc34a: xor    eax,eax
    0x21fc34c: mov    DWORD PTR [r14+0x1c],eax
    0x21fc350: add    rsp,0x8
    0x21fc354: pop    rbx
    0x21fc355: pop    r14
    0x21fc357: ret
    */
    throw "TODO: reconstruct 0x21fc320";
}
// XP2 pending 0x2295b80
void GameCore::Definition::GreatPersonClass::SetDistrictReference(const GameCore::Definition::District * districtReference) {
    /* XP2 assembly
    0x2295b80: mov    QWORD PTR [rdi+0x70],rsi
    0x2295b84: ret
    */
    throw "TODO: reconstruct 0x2295b80";
}
// XP2 pending 0x2295e60
void GameCore::Definition::GreatPersonClass::SetExclusionReference(GameCore::Definition::ExcludedGreatPersonClassReferenceCollection && exclusionReference) {
    /* XP2 assembly
    0x2295e60: add    rdi,0x78
    0x2295e64: jmp    1e38fe0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedGreatPersonClass>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedGreatPersonClass>&&)@plt>
    */
    throw "TODO: reconstruct 0x2295e60";
}
// XP2 pending 0x2295f20
void GameCore::Definition::GreatPersonClass::SetPseudoYieldReference(const GameCore::Definition::PseudoYield * pseudoYieldReference) {
    /* XP2 assembly
    0x2295f20: mov    QWORD PTR [rdi+0x90],rsi
    0x2295f27: ret
    */
    throw "TODO: reconstruct 0x2295f20";
}
// XP2 pending 0x2295f50
void GameCore::Definition::GreatPersonClass::SetUnitReference(const GameCore::Definition::Unit * unitReference) {
    /* XP2 assembly
    0x2295f50: mov    QWORD PTR [rdi+0x98],rsi
    0x2295f57: ret
    */
    throw "TODO: reconstruct 0x2295f50";
}
// XP2 pending 0x231c6d0
void GameCore::Definition::GreatPersonClass::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c6d0: push   r14
    0x231c6d2: push   rbx
    0x231c6d3: push   rax
    0x231c6d4: mov    r14,rsi
    0x231c6d7: mov    rbx,rdi
    0x231c6da: call   1e349c0 <GameCore::Definition::GreatPersonClass::GetTypeName() const@plt>
    0x231c6df: mov    rdi,rbx
    0x231c6e2: mov    rsi,r14
    0x231c6e5: mov    rdx,rax
    0x231c6e8: add    rsp,0x8
    0x231c6ec: pop    rbx
    0x231c6ed: pop    r14
    0x231c6ef: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231c6d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatPersonClassCollectionBuilder
// XP2 pending 0x21fc360
GameCore::Definition::GreatPersonClass * GameCore::Definition::GreatPersonClassCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fc360: push   r15
    0x21fc362: push   r14
    0x21fc364: push   rbx
    0x21fc365: sub    rsp,0x10
    0x21fc369: mov    rbx,rdi
    0x21fc36c: mov    edi,0xa0
    0x21fc371: call   1e72570 <operator new(unsigned long)@plt>
    0x21fc376: mov    r14,rax
    0x21fc379: xorps  xmm0,xmm0
    0x21fc37c: movaps XMMWORD PTR [r14+0x90],xmm0
    0x21fc384: movaps XMMWORD PTR [r14+0x80],xmm0
    0x21fc38c: movaps XMMWORD PTR [r14+0x70],xmm0
    0x21fc391: movaps XMMWORD PTR [r14+0x60],xmm0
    0x21fc396: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21fc39b: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21fc3a0: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21fc3a5: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21fc3aa: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21fc3af: movaps XMMWORD PTR [r14],xmm0
    0x21fc3b3: mov    rdi,r14
    0x21fc3b6: call   1ea4be0 <GameCore::Definition::GreatPersonClass::GreatPersonClass()@plt>
    0x21fc3bb: mov    rax,QWORD PTR [rbx]
    0x21fc3be: xor    esi,esi
    0x21fc3c0: mov    rdi,rbx
    0x21fc3c3: call   QWORD PTR [rax+0xf8]
    0x21fc3c9: mov    rdi,r14
    0x21fc3cc: mov    esi,eax
    0x21fc3ce: call   1e89ba0 <GameCore::Definition::GreatPersonClass::SetDatabaseRowId(int)@plt>
    0x21fc3d3: mov    rax,QWORD PTR [rbx]
    0x21fc3d6: mov    esi,0x1
    0x21fc3db: mov    rdi,rbx
    0x21fc3de: call   QWORD PTR [rax+0xe8]
    0x21fc3e4: mov    rdi,r14
    0x21fc3e7: mov    rsi,rax
    0x21fc3ea: call   1e13c80 <GameCore::Definition::GreatPersonClass::SetActionIcon(char const*)@plt>
    0x21fc3ef: mov    rax,QWORD PTR [rbx]
    0x21fc3f2: mov    esi,0x2
    0x21fc3f7: mov    rdi,rbx
    0x21fc3fa: call   QWORD PTR [rax+0xf0]
    0x21fc400: movzx  esi,al
    0x21fc403: mov    rdi,r14
    0x21fc406: call   1e45d70 <GameCore::Definition::GreatPersonClass::SetIsAvailableInTimeline(bool)@plt>
    0x21fc40b: mov    rax,QWORD PTR [rbx]
    0x21fc40e: mov    esi,0x3
    0x21fc413: mov    rdi,rbx
    0x21fc416: call   QWORD PTR [rax+0xe8]
    0x21fc41c: mov    rdi,r14
    0x21fc41f: mov    rsi,rax
    0x21fc422: call   1f16700 <GameCore::Definition::GreatPersonClass::SetDistrictType(char const*)@plt>
    0x21fc427: mov    rax,QWORD PTR [rbx]
    0x21fc42a: mov    esi,0x4
    0x21fc42f: mov    rdi,rbx
    0x21fc432: call   QWORD PTR [rax+0xf0]
    0x21fc438: movzx  esi,al
    0x21fc43b: mov    rdi,r14
    0x21fc43e: call   1e36860 <GameCore::Definition::GreatPersonClass::SetIsGenerateDuplicateIndividuals(bool)@plt>
    0x21fc443: mov    rax,QWORD PTR [rbx]
    0x21fc446: mov    esi,0x5
    0x21fc44b: mov    rdi,rbx
    0x21fc44e: call   QWORD PTR [rax+0xe8]
    0x21fc454: mov    rdi,r14
    0x21fc457: mov    rsi,rax
    0x21fc45a: call   1e8dbf0 <GameCore::Definition::GreatPersonClass::SetGreatPersonClassType(char const*)@plt>
    0x21fc45f: mov    rax,QWORD PTR [rbx]
    0x21fc462: mov    esi,0x6
    0x21fc467: mov    rdi,rbx
    0x21fc46a: call   QWORD PTR [rax+0xe8]
    0x21fc470: mov    rdi,r14
    0x21fc473: mov    rsi,rax
    0x21fc476: call   1f78190 <GameCore::Definition::GreatPersonClass::SetIconString(char const*)@plt>
    0x21fc47b: mov    rax,QWORD PTR [rbx]
    0x21fc47e: mov    esi,0x7
    0x21fc483: mov    rdi,rbx
    0x21fc486: call   QWORD PTR [rax+0xd0]
    0x21fc48c: cmp    eax,0x5
    0x21fc48f: jne    21fc4ab
    0x21fc491: mov    QWORD PTR [rsp],0x0
    0x21fc499: lea    r15,[rsp+0x8]
    0x21fc49e: mov    rsi,rsp
    0x21fc4a1: mov    rdi,r15
    0x21fc4a4: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21fc4a9: jmp    21fc4cf
    0x21fc4ab: mov    rax,QWORD PTR [rbx]
    0x21fc4ae: mov    esi,0x7
    0x21fc4b3: mov    rdi,rbx
    0x21fc4b6: call   QWORD PTR [rax+0xf8]
    0x21fc4bc: mov    DWORD PTR [rsp],eax
    0x21fc4bf: lea    r15,[rsp+0x8]
    0x21fc4c4: mov    rsi,rsp
    0x21fc4c7: mov    rdi,r15
    0x21fc4ca: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21fc4cf: mov    rdi,r14
    0x21fc4d2: mov    rsi,r15
    0x21fc4d5: call   1fa2380 <GameCore::Definition::GreatPersonClass::SetMaxPlayerInstances(GameCore::Optional<int> const&)@plt>
    0x21fc4da: mov    rax,QWORD PTR [rbx]
    0x21fc4dd: mov    esi,0x8
    0x21fc4e2: mov    rdi,rbx
    0x21fc4e5: call   QWORD PTR [rax+0xe8]
    0x21fc4eb: mov    rdi,r14
    0x21fc4ee: mov    rsi,rax
    0x21fc4f1: call   1ecf240 <GameCore::Definition::GreatPersonClass::SetName(char const*)@plt>
    0x21fc4f6: mov    rax,QWORD PTR [rbx]
    0x21fc4f9: mov    esi,0x9
    0x21fc4fe: mov    rdi,rbx
    0x21fc501: call   QWORD PTR [rax+0xd0]
    0x21fc507: cmp    eax,0x5
    0x21fc50a: jne    21fc513
    0x21fc50c: xor    esi,esi
    0x21fc50e: mov    rdi,r14
    0x21fc511: jmp    21fc52a
    0x21fc513: mov    rax,QWORD PTR [rbx]
    0x21fc516: mov    esi,0x9
    0x21fc51b: mov    rdi,rbx
    0x21fc51e: call   QWORD PTR [rax+0xe8]
    0x21fc524: mov    rdi,r14
    0x21fc527: mov    rsi,rax
    0x21fc52a: call   1f9dd40 <GameCore::Definition::GreatPersonClass::SetPseudoYieldType(char const*)@plt>
    0x21fc52f: mov    rax,QWORD PTR [rbx]
    0x21fc532: mov    esi,0xa
    0x21fc537: mov    rdi,rbx
    0x21fc53a: call   QWORD PTR [rax+0xe8]
    0x21fc540: mov    rdi,r14
    0x21fc543: mov    rsi,rax
    0x21fc546: call   1ed1e90 <GameCore::Definition::GreatPersonClass::SetUnitType(char const*)@plt>
    0x21fc54b: mov    rax,r14
    0x21fc54e: add    rsp,0x10
    0x21fc552: pop    rbx
    0x21fc553: pop    r14
    0x21fc555: pop    r15
    0x21fc557: ret
    0x21fc558: mov    rbx,rax
    0x21fc55b: mov    rdi,r14
    0x21fc55e: call   1e79f60 <operator delete(void*)@plt>
    0x21fc563: mov    rdi,rbx
    0x21fc566: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fc360";
}
// XP2 pending 0x21fc570
const char * GameCore::Definition::GreatPersonClassCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fc570: lea    rax,[rip+0xc3fa52]        # 2e3bfc9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x63a9>
    0x21fc577: ret
    */
    throw "TODO: reconstruct 0x21fc570";
}
// XP2 pending 0x21fc580
const char * GameCore::Definition::GreatPersonClassCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fc580: lea    rax,[rip+0xc3fa6a]        # 2e3bff1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x63d1>
    0x21fc587: ret
    */
    throw "TODO: reconstruct 0x21fc580";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatPersonClassDistrictReferencePropertyBuilder
// XP2 pending 0x2295b40
const char * GameCore::Definition::GreatPersonClassDistrictReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2295b40: lea    rax,[rip+0xbb7f33]        # 2e4da7a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x17e5a>
    0x2295b47: ret
    */
    throw "TODO: reconstruct 0x2295b40";
}
// XP2 pending 0x2295b70
void GameCore::Definition::GreatPersonClassDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonClass * greatPersonClass, const GameCore::Definition::District * districtReference) {
    /* XP2 assembly
    0x2295b70: jmp    1e4f7a0 <GameCore::Definition::GreatPersonClass::SetDistrictReference(GameCore::Definition::District const*)@plt>
    */
    throw "TODO: reconstruct 0x2295b70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatPersonClassExclusionReferencePropertyBuilder
// XP2 pending 0x2295b90
const char * GameCore::Definition::GreatPersonClassExclusionReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2295b90: lea    rax,[rip+0xbb7f82]        # 2e4db19 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x17ef9>
    0x2295b97: ret
    */
    throw "TODO: reconstruct 0x2295b90";
}
// XP2 pending 0x2295c20
void GameCore::Definition::GreatPersonClassExclusionReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonClass * greatPersonClass, GameCore::Definition::ExcludedGreatPersonClassReferenceCollection && exclusionReference) {
    /* XP2 assembly
    0x2295c20: jmp    1e3eaf0 <GameCore::Definition::GreatPersonClass::SetExclusionReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedGreatPersonClass>&&)@plt>
    */
    throw "TODO: reconstruct 0x2295c20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatPersonClassPseudoYieldReferencePropertyBuilder
// XP2 pending 0x2295f00
const char * GameCore::Definition::GreatPersonClassPseudoYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2295f00: lea    rax,[rip+0xbb7cca]        # 2e4dbd1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x17fb1>
    0x2295f07: ret
    */
    throw "TODO: reconstruct 0x2295f00";
}
// XP2 pending 0x2295f10
void GameCore::Definition::GreatPersonClassPseudoYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonClass * greatPersonClass, const GameCore::Definition::PseudoYield * pseudoYieldReference) {
    /* XP2 assembly
    0x2295f10: jmp    1eac300 <GameCore::Definition::GreatPersonClass::SetPseudoYieldReference(GameCore::Definition::PseudoYield const*)@plt>
    */
    throw "TODO: reconstruct 0x2295f10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatPersonClassUnitReferencePropertyBuilder
// XP2 pending 0x2295f30
const char * GameCore::Definition::GreatPersonClassUnitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2295f30: lea    rax,[rip+0xbb7d42]        # 2e4dc79 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x18059>
    0x2295f37: ret
    */
    throw "TODO: reconstruct 0x2295f30";
}
// XP2 pending 0x2295f40
void GameCore::Definition::GreatPersonClassUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonClass * greatPersonClass, const GameCore::Definition::Unit * unitReference) {
    /* XP2 assembly
    0x2295f40: jmp    1ecc3a0 <GameCore::Definition::GreatPersonClass::SetUnitReference(GameCore::Definition::Unit const*)@plt>
    */
    throw "TODO: reconstruct 0x2295f40";
}
#endif // XP2 scaffold
