
#if 0 // XP2 scaffold
// GameCore::Definition::GoodyHut
// XP2 pending 0x22357a0
GameCore::Definition::GoodyHut::GoodyHut() {
    /* XP2 assembly
    0x22357a0: push   r15
    0x22357a2: push   r14
    0x22357a4: push   rbx
    0x22357a5: mov    rbx,rdi
    0x22357a8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22357ad: mov    rax,QWORD PTR [rip+0x18db32c]        # 3b10ae0 <vtable for GameCore::Definition::GoodyHut+0xeb9b8>
    0x22357b4: add    rax,0x10
    0x22357b8: mov    QWORD PTR [rbx],rax
    0x22357bb: lea    r14,[rbx+0x20]
    0x22357bf: mov    rdi,r14
    0x22357c2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22357c7: lea    rdi,[rbx+0x28]
    0x22357cb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22357d0: add    rbx,0x40
    0x22357d4: mov    rdi,rbx
    0x22357d7: pop    rbx
    0x22357d8: pop    r14
    0x22357da: pop    r15
    0x22357dc: jmp    1e7aff0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GoodyHutSubType>::DefinitionReferenceCollection()@plt>
    0x22357e1: mov    r15,rax
    0x22357e4: mov    rdi,r14
    0x22357e7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22357ec: jmp    22357f1
    0x22357ee: mov    r15,rax
    0x22357f1: mov    rdi,rbx
    0x22357f4: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22357f9: mov    rdi,r15
    0x22357fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22357a0";
}
// XP2 pending 0x227c320
GameCore::Definition::GoodyHut::~GoodyHut() {
    /* XP2 assembly
    0x227c320: push   rbx
    0x227c321: mov    rbx,rdi
    0x227c324: mov    rax,QWORD PTR [rip+0x18947b5]        # 3b10ae0 <vtable for GameCore::Definition::GoodyHut+0xeb9b8>
    0x227c32b: add    rax,0x10
    0x227c32f: mov    QWORD PTR [rbx],rax
    0x227c332: lea    rdi,[rbx+0x40]
    0x227c336: call   1ef98a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GoodyHutSubType>::~DefinitionReferenceCollection()@plt>
    0x227c33b: lea    rdi,[rbx+0x28]
    0x227c33f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c344: lea    rdi,[rbx+0x20]
    0x227c348: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c34d: mov    rdi,rbx
    0x227c350: pop    rbx
    0x227c351: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227c320";
}
// XP2 pending 0x227c360
GameCore::Definition::GoodyHut::~GoodyHut() {
    /* XP2 assembly
    0x227c360: push   rbx
    0x227c361: mov    rbx,rdi
    0x227c364: call   1f6f080 <GameCore::Definition::GoodyHut::~GoodyHut()@plt>
    0x227c369: mov    rdi,rbx
    0x227c36c: pop    rbx
    0x227c36d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227c360";
}
// XP2 pending 0x22945f0
int32 GameCore::Definition::GoodyHut::GetDatabaseRowId() const {
    /* XP2 assembly
    0x22945f0: mov    eax,DWORD PTR [rdi+0x10]
    0x22945f3: ret
    */
    throw "TODO: reconstruct 0x22945f0";
}
// XP2 pending 0x2235810
void GameCore::Definition::GoodyHut::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2235810: mov    DWORD PTR [rdi+0x10],esi
    0x2235813: ret
    */
    throw "TODO: reconstruct 0x2235810";
}
// XP2 pending 0x22cf410
void GameCore::Definition::GoodyHut::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22cf410: mov    DWORD PTR [rdi+0x14],esi
    0x22cf413: ret
    */
    throw "TODO: reconstruct 0x22cf410";
}
// XP2 pending 0x231c1d0
const char * GameCore::Definition::GoodyHut::GetTypeName() const {
    /* XP2 assembly
    0x231c1d0: add    rdi,0x20
    0x231c1d4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231c1d0";
}
// XP2 pending 0x21fa0e0
void GameCore::Definition::GoodyHut::SetGoodyHutType(const char * goodyHutType) {
    /* XP2 assembly
    0x21fa0e0: push   r14
    0x21fa0e2: push   rbx
    0x21fa0e3: push   rax
    0x21fa0e4: mov    rbx,rsi
    0x21fa0e7: mov    r14,rdi
    0x21fa0ea: lea    rdi,[r14+0x20]
    0x21fa0ee: test   rbx,rbx
    0x21fa0f1: je     21fa105
    0x21fa0f3: mov    rsi,rbx
    0x21fa0f6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fa0fb: mov    rdi,rbx
    0x21fa0fe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fa103: jmp    21fa10c
    0x21fa105: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fa10a: xor    eax,eax
    0x21fa10c: mov    DWORD PTR [r14+0x18],eax
    0x21fa110: add    rsp,0x8
    0x21fa114: pop    rbx
    0x21fa115: pop    r14
    0x21fa117: ret
    */
    throw "TODO: reconstruct 0x21fa0e0";
}
// XP2 pending 0x21fa120
void GameCore::Definition::GoodyHut::SetImprovementType(const char * improvementType) {
    /* XP2 assembly
    0x21fa120: add    rdi,0x28
    0x21fa124: test   rsi,rsi
    0x21fa127: je     21fa12e
    0x21fa129: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fa12e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fa120";
}
// XP2 pending 0x2235820
void GameCore::Definition::GoodyHut::SetIsShowMoment(bool showMoment) {
    /* XP2 assembly
    0x2235820: mov    al,BYTE PTR [rdi+0x30]
    0x2235823: and    al,0xfe
    0x2235825: or     al,sil
    0x2235828: mov    BYTE PTR [rdi+0x30],al
    0x223582b: ret
    */
    throw "TODO: reconstruct 0x2235820";
}
// XP2 pending 0x2235830
void GameCore::Definition::GoodyHut::SetWeight(int32 weight) {
    /* XP2 assembly
    0x2235830: mov    DWORD PTR [rdi+0x1c],esi
    0x2235833: ret
    */
    throw "TODO: reconstruct 0x2235830";
}
// XP2 pending 0x2294610
void GameCore::Definition::GoodyHut::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) {
    /* XP2 assembly
    0x2294610: mov    QWORD PTR [rdi+0x38],rsi
    0x2294614: ret
    */
    throw "TODO: reconstruct 0x2294610";
}
// XP2 pending 0x2294900
void GameCore::Definition::GoodyHut::SetSubTypeGoodyHutCollection(GameCore::Definition::GoodyHutSubTypeReferenceCollection && subTypeGoodyHutCollection) {
    /* XP2 assembly
    0x2294900: add    rdi,0x40
    0x2294904: jmp    1eef130 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GoodyHutSubType>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GoodyHutSubType>&&)@plt>
    */
    throw "TODO: reconstruct 0x2294900";
}
// XP2 pending 0x231c1a0
void GameCore::Definition::GoodyHut::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c1a0: push   r14
    0x231c1a2: push   rbx
    0x231c1a3: push   rax
    0x231c1a4: mov    r14,rsi
    0x231c1a7: mov    rbx,rdi
    0x231c1aa: call   1f74340 <GameCore::Definition::GoodyHut::GetTypeName() const@plt>
    0x231c1af: mov    rdi,rbx
    0x231c1b2: mov    rsi,r14
    0x231c1b5: mov    rdx,rax
    0x231c1b8: add    rsp,0x8
    0x231c1bc: pop    rbx
    0x231c1bd: pop    r14
    0x231c1bf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231c1a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GoodyHutCollectionBuilder
// XP2 pending 0x21fa140
GameCore::Definition::GoodyHut * GameCore::Definition::GoodyHutCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fa140: push   r14
    0x21fa142: push   rbx
    0x21fa143: push   rax
    0x21fa144: mov    r14,rdi
    0x21fa147: mov    edi,0x58
    0x21fa14c: call   1e72570 <operator new(unsigned long)@plt>
    0x21fa151: mov    rbx,rax
    0x21fa154: xorps  xmm0,xmm0
    0x21fa157: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x21fa15b: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21fa15f: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21fa163: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fa167: movaps XMMWORD PTR [rbx],xmm0
    0x21fa16a: mov    QWORD PTR [rbx+0x50],0x0
    0x21fa172: mov    rdi,rbx
    0x21fa175: call   1f84230 <GameCore::Definition::GoodyHut::GoodyHut()@plt>
    0x21fa17a: mov    rax,QWORD PTR [r14]
    0x21fa17d: xor    esi,esi
    0x21fa17f: mov    rdi,r14
    0x21fa182: call   QWORD PTR [rax+0xf8]
    0x21fa188: mov    rdi,rbx
    0x21fa18b: mov    esi,eax
    0x21fa18d: call   1e92700 <GameCore::Definition::GoodyHut::SetDatabaseRowId(int)@plt>
    0x21fa192: mov    rax,QWORD PTR [r14]
    0x21fa195: mov    esi,0x1
    0x21fa19a: mov    rdi,r14
    0x21fa19d: call   QWORD PTR [rax+0xe8]
    0x21fa1a3: mov    rdi,rbx
    0x21fa1a6: mov    rsi,rax
    0x21fa1a9: call   1eda8d0 <GameCore::Definition::GoodyHut::SetGoodyHutType(char const*)@plt>
    0x21fa1ae: mov    rax,QWORD PTR [r14]
    0x21fa1b1: mov    esi,0x2
    0x21fa1b6: mov    rdi,r14
    0x21fa1b9: call   QWORD PTR [rax+0xe8]
    0x21fa1bf: mov    rdi,rbx
    0x21fa1c2: mov    rsi,rax
    0x21fa1c5: call   1e82060 <GameCore::Definition::GoodyHut::SetImprovementType(char const*)@plt>
    0x21fa1ca: mov    rax,QWORD PTR [r14]
    0x21fa1cd: mov    esi,0x3
    0x21fa1d2: mov    rdi,r14
    0x21fa1d5: call   QWORD PTR [rax+0xf0]
    0x21fa1db: movzx  esi,al
    0x21fa1de: mov    rdi,rbx
    0x21fa1e1: call   1e6ed80 <GameCore::Definition::GoodyHut::SetIsShowMoment(bool)@plt>
    0x21fa1e6: mov    rax,QWORD PTR [r14]
    0x21fa1e9: mov    esi,0x4
    0x21fa1ee: mov    rdi,r14
    0x21fa1f1: call   QWORD PTR [rax+0xf8]
    0x21fa1f7: mov    rdi,rbx
    0x21fa1fa: mov    esi,eax
    0x21fa1fc: call   1ecd390 <GameCore::Definition::GoodyHut::SetWeight(int)@plt>
    0x21fa201: mov    rax,rbx
    0x21fa204: add    rsp,0x8
    0x21fa208: pop    rbx
    0x21fa209: pop    r14
    0x21fa20b: ret
    0x21fa20c: mov    r14,rax
    0x21fa20f: mov    rdi,rbx
    0x21fa212: call   1e79f60 <operator delete(void*)@plt>
    0x21fa217: mov    rdi,r14
    0x21fa21a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fa140";
}
// XP2 pending 0x21fa220
const char * GameCore::Definition::GoodyHutCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fa220: lea    rax,[rip+0xc411c6]        # 2e3b3ed <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x57cd>
    0x21fa227: ret
    */
    throw "TODO: reconstruct 0x21fa220";
}
// XP2 pending 0x21fa230
const char * GameCore::Definition::GoodyHutCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fa230: lea    rax,[rip+0xc411d5]        # 2e3b40c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x57ec>
    0x21fa237: ret
    */
    throw "TODO: reconstruct 0x21fa230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GoodyHutImprovementReferencePropertyBuilder
// XP2 pending 0x22945c0
const char * GameCore::Definition::GoodyHutImprovementReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22945c0: lea    rax,[rip+0xbb8905]        # 2e4cecc <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x172ac>
    0x22945c7: ret
    */
    throw "TODO: reconstruct 0x22945c0";
}
// XP2 pending 0x2294600
void GameCore::Definition::GoodyHutImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::GoodyHut * goodyHut, const GameCore::Definition::Improvement * improvementReference) {
    /* XP2 assembly
    0x2294600: jmp    1e5cc10 <GameCore::Definition::GoodyHut::SetImprovementReference(GameCore::Definition::Improvement const*)@plt>
    */
    throw "TODO: reconstruct 0x2294600";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GoodyHutSubTypeGoodyHutCollectionPropertyBuilder
// XP2 pending 0x2294620
const char * GameCore::Definition::GoodyHutSubTypeGoodyHutCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2294620: lea    rax,[rip+0xbb8944]        # 2e4cf6b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1734b>
    0x2294627: ret
    */
    throw "TODO: reconstruct 0x2294620";
}
// XP2 pending 0x22946b0
void GameCore::Definition::GoodyHutSubTypeGoodyHutCollectionPropertyBuilder::AssignProperty(GameCore::Definition::GoodyHut * goodyHut, GameCore::Definition::GoodyHutSubTypeReferenceCollection && subTypeGoodyHutCollection) {
    /* XP2 assembly
    0x22946b0: jmp    1e3d200 <GameCore::Definition::GoodyHut::SetSubTypeGoodyHutCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GoodyHutSubType>&&)@plt>
    */
    throw "TODO: reconstruct 0x22946b0";
}
#endif // XP2 scaffold
