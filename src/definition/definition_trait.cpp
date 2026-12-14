
#if 0 // XP2 scaffold
// GameCore::Definition::Trait
// XP2 pending 0x2272960
GameCore::Definition::Trait::Trait() {
    /* XP2 assembly
    0x2272960: push   r15
    0x2272962: push   r14
    0x2272964: push   r12
    0x2272966: push   rbx
    0x2272967: push   rax
    0x2272968: mov    rbx,rdi
    0x227296b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2272970: mov    rax,QWORD PTR [rip+0x189cf81]        # 3b0f8f8 <vtable for GameCore::Definition::Trait+0xe7cd0>
    0x2272977: add    rax,0x10
    0x227297b: mov    QWORD PTR [rbx],rax
    0x227297e: lea    r14,[rbx+0x20]
    0x2272982: mov    rdi,r14
    0x2272985: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x227298a: lea    r12,[rbx+0x30]
    0x227298e: mov    rdi,r12
    0x2272991: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2272996: lea    rdi,[rbx+0x40]
    0x227299a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227299f: add    rbx,0x50
    0x22729a3: mov    rdi,rbx
    0x22729a6: add    rsp,0x8
    0x22729aa: pop    rbx
    0x22729ab: pop    r12
    0x22729ad: pop    r14
    0x22729af: pop    r15
    0x22729b1: jmp    1ebe3f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier>::DefinitionReferenceCollection()@plt>
    0x22729b6: mov    r15,rax
    0x22729b9: mov    rdi,r12
    0x22729bc: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22729c1: jmp    22729c6
    0x22729c3: mov    r15,rax
    0x22729c6: mov    rdi,r14
    0x22729c9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22729ce: jmp    22729d3
    0x22729d0: mov    r15,rax
    0x22729d3: mov    rdi,rbx
    0x22729d6: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22729db: mov    rdi,r15
    0x22729de: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2272960";
}
// XP2 pending 0x2280ee0
GameCore::Definition::Trait::~Trait() {
    /* XP2 assembly
    0x2280ee0: push   rbx
    0x2280ee1: mov    rbx,rdi
    0x2280ee4: mov    rax,QWORD PTR [rip+0x188ea0d]        # 3b0f8f8 <vtable for GameCore::Definition::Trait+0xe7cd0>
    0x2280eeb: add    rax,0x10
    0x2280eef: mov    QWORD PTR [rbx],rax
    0x2280ef2: lea    rdi,[rbx+0x50]
    0x2280ef6: call   1f04030 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier>::~DefinitionReferenceCollection()@plt>
    0x2280efb: lea    rdi,[rbx+0x40]
    0x2280eff: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2280f04: lea    rdi,[rbx+0x30]
    0x2280f08: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2280f0d: lea    rdi,[rbx+0x20]
    0x2280f11: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280f16: mov    rdi,rbx
    0x2280f19: pop    rbx
    0x2280f1a: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2280ee0";
}
// XP2 pending 0x2280f20
GameCore::Definition::Trait::~Trait() {
    /* XP2 assembly
    0x2280f20: push   rbx
    0x2280f21: mov    rbx,rdi
    0x2280f24: call   1e3d510 <GameCore::Definition::Trait::~Trait()@plt>
    0x2280f29: mov    rdi,rbx
    0x2280f2c: pop    rbx
    0x2280f2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2280f20";
}
// XP2 pending 0x2282a00
int32 GameCore::Definition::Trait::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2282a00: mov    eax,DWORD PTR [rdi+0x10]
    0x2282a03: ret
    */
    throw "TODO: reconstruct 0x2282a00";
}
// XP2 pending 0x22729f0
void GameCore::Definition::Trait::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22729f0: mov    DWORD PTR [rdi+0x10],esi
    0x22729f3: ret
    */
    throw "TODO: reconstruct 0x22729f0";
}
// XP2 pending 0x230c7f0
void GameCore::Definition::Trait::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x230c7f0: mov    DWORD PTR [rdi+0x14],esi
    0x230c7f3: ret
    */
    throw "TODO: reconstruct 0x230c7f0";
}
// XP2 pending 0x231ea90
const char * GameCore::Definition::Trait::GetTypeName() const {
    /* XP2 assembly
    0x231ea90: add    rdi,0x20
    0x231ea94: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231ea90";
}
// XP2 pending 0x221a140
void GameCore::Definition::Trait::SetDescription(const char * description) {
    /* XP2 assembly
    0x221a140: push   r14
    0x221a142: push   rbx
    0x221a143: push   rax
    0x221a144: mov    rbx,rdi
    0x221a147: test   rsi,rsi
    0x221a14a: je     221a176
    0x221a14c: mov    r14,rsp
    0x221a14f: mov    rdi,r14
    0x221a152: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221a157: add    rbx,0x30
    0x221a15b: mov    rdi,rbx
    0x221a15e: mov    rsi,r14
    0x221a161: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221a166: mov    rdi,rsp
    0x221a169: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221a16e: add    rsp,0x8
    0x221a172: pop    rbx
    0x221a173: pop    r14
    0x221a175: ret
    0x221a176: add    rbx,0x30
    0x221a17a: mov    rdi,rbx
    0x221a17d: add    rsp,0x8
    0x221a181: pop    rbx
    0x221a182: pop    r14
    0x221a184: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221a189: mov    rbx,rax
    0x221a18c: mov    rdi,rsp
    0x221a18f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221a194: mov    rdi,rbx
    0x221a197: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221a140";
}
// XP2 pending 0x2272a00
void GameCore::Definition::Trait::SetIsInternalOnly(bool internalOnly) {
    /* XP2 assembly
    0x2272a00: mov    al,BYTE PTR [rdi+0x28]
    0x2272a03: and    al,0xfe
    0x2272a05: or     al,sil
    0x2272a08: mov    BYTE PTR [rdi+0x28],al
    0x2272a0b: ret
    */
    throw "TODO: reconstruct 0x2272a00";
}
// XP2 pending 0x221a1a0
void GameCore::Definition::Trait::SetName(const char * name) {
    /* XP2 assembly
    0x221a1a0: push   r14
    0x221a1a2: push   rbx
    0x221a1a3: push   rax
    0x221a1a4: mov    rbx,rdi
    0x221a1a7: test   rsi,rsi
    0x221a1aa: je     221a1d6
    0x221a1ac: mov    r14,rsp
    0x221a1af: mov    rdi,r14
    0x221a1b2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221a1b7: add    rbx,0x40
    0x221a1bb: mov    rdi,rbx
    0x221a1be: mov    rsi,r14
    0x221a1c1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221a1c6: mov    rdi,rsp
    0x221a1c9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221a1ce: add    rsp,0x8
    0x221a1d2: pop    rbx
    0x221a1d3: pop    r14
    0x221a1d5: ret
    0x221a1d6: add    rbx,0x40
    0x221a1da: mov    rdi,rbx
    0x221a1dd: add    rsp,0x8
    0x221a1e1: pop    rbx
    0x221a1e2: pop    r14
    0x221a1e4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221a1e9: mov    rbx,rax
    0x221a1ec: mov    rdi,rsp
    0x221a1ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221a1f4: mov    rdi,rbx
    0x221a1f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221a1a0";
}
// XP2 pending 0x263d5c0
const char * GameCore::Definition::Trait::GetTraitType() const {
    /* XP2 assembly
    0x263d5c0: add    rdi,0x20
    0x263d5c4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x263d5c0";
}
// XP2 pending 0x221a200
void GameCore::Definition::Trait::SetTraitType(const char * traitType) {
    /* XP2 assembly
    0x221a200: push   r14
    0x221a202: push   rbx
    0x221a203: push   rax
    0x221a204: mov    rbx,rsi
    0x221a207: mov    r14,rdi
    0x221a20a: lea    rdi,[r14+0x20]
    0x221a20e: test   rbx,rbx
    0x221a211: je     221a225
    0x221a213: mov    rsi,rbx
    0x221a216: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221a21b: mov    rdi,rbx
    0x221a21e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221a223: jmp    221a22c
    0x221a225: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221a22a: xor    eax,eax
    0x221a22c: mov    DWORD PTR [r14+0x18],eax
    0x221a230: add    rsp,0x8
    0x221a234: pop    rbx
    0x221a235: pop    r14
    0x221a237: ret
    */
    throw "TODO: reconstruct 0x221a200";
}
// XP2 pending 0x2915680
const GameCore::Definition::TraitModifierReferenceCollection & GameCore::Definition::Trait::GetModifierCollection() const {
    /* XP2 assembly
    0x2915680: lea    rax,[rdi+0x50]
    0x2915684: ret
    */
    throw "TODO: reconstruct 0x2915680";
}
// XP2 pending 0x23235e0
void GameCore::Definition::Trait::SetModifierCollection(GameCore::Definition::TraitModifierReferenceCollection && modifierCollection) {
    /* XP2 assembly
    0x23235e0: add    rdi,0x50
    0x23235e4: jmp    1e10c40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier>&&)@plt>
    */
    throw "TODO: reconstruct 0x23235e0";
}
// XP2 pending 0x231ea60
void GameCore::Definition::Trait::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ea60: push   r14
    0x231ea62: push   rbx
    0x231ea63: push   rax
    0x231ea64: mov    r14,rsi
    0x231ea67: mov    rbx,rdi
    0x231ea6a: call   1f50c40 <GameCore::Definition::Trait::GetTypeName() const@plt>
    0x231ea6f: mov    rdi,rbx
    0x231ea72: mov    rsi,r14
    0x231ea75: mov    rdx,rax
    0x231ea78: add    rsp,0x8
    0x231ea7c: pop    rbx
    0x231ea7d: pop    r14
    0x231ea7f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231ea60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TraitCollectionBuilder
// XP2 pending 0x221a240
GameCore::Definition::Trait * GameCore::Definition::TraitCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221a240: push   r14
    0x221a242: push   rbx
    0x221a243: push   rax
    0x221a244: mov    r14,rdi
    0x221a247: mov    edi,0x68
    0x221a24c: call   1e72570 <operator new(unsigned long)@plt>
    0x221a251: mov    rbx,rax
    0x221a254: xorps  xmm0,xmm0
    0x221a257: movaps XMMWORD PTR [rbx+0x50],xmm0
    0x221a25b: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x221a25f: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x221a263: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221a267: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221a26b: movaps XMMWORD PTR [rbx],xmm0
    0x221a26e: mov    QWORD PTR [rbx+0x60],0x0
    0x221a276: mov    rdi,rbx
    0x221a279: call   1e948f0 <GameCore::Definition::Trait::Trait()@plt>
    0x221a27e: mov    rax,QWORD PTR [r14]
    0x221a281: xor    esi,esi
    0x221a283: mov    rdi,r14
    0x221a286: call   QWORD PTR [rax+0xf8]
    0x221a28c: mov    rdi,rbx
    0x221a28f: mov    esi,eax
    0x221a291: call   1f64a00 <GameCore::Definition::Trait::SetDatabaseRowId(int)@plt>
    0x221a296: mov    rax,QWORD PTR [r14]
    0x221a299: mov    esi,0x1
    0x221a29e: mov    rdi,r14
    0x221a2a1: call   QWORD PTR [rax+0xd0]
    0x221a2a7: cmp    eax,0x5
    0x221a2aa: jne    221a2b3
    0x221a2ac: xor    esi,esi
    0x221a2ae: mov    rdi,rbx
    0x221a2b1: jmp    221a2ca
    0x221a2b3: mov    rax,QWORD PTR [r14]
    0x221a2b6: mov    esi,0x1
    0x221a2bb: mov    rdi,r14
    0x221a2be: call   QWORD PTR [rax+0xe8]
    0x221a2c4: mov    rdi,rbx
    0x221a2c7: mov    rsi,rax
    0x221a2ca: call   1f69440 <GameCore::Definition::Trait::SetDescription(char const*)@plt>
    0x221a2cf: mov    rax,QWORD PTR [r14]
    0x221a2d2: mov    esi,0x2
    0x221a2d7: mov    rdi,r14
    0x221a2da: call   QWORD PTR [rax+0xf0]
    0x221a2e0: movzx  esi,al
    0x221a2e3: mov    rdi,rbx
    0x221a2e6: call   1e35760 <GameCore::Definition::Trait::SetIsInternalOnly(bool)@plt>
    0x221a2eb: mov    rax,QWORD PTR [r14]
    0x221a2ee: mov    esi,0x3
    0x221a2f3: mov    rdi,r14
    0x221a2f6: call   QWORD PTR [rax+0xd0]
    0x221a2fc: cmp    eax,0x5
    0x221a2ff: jne    221a308
    0x221a301: xor    esi,esi
    0x221a303: mov    rdi,rbx
    0x221a306: jmp    221a31f
    0x221a308: mov    rax,QWORD PTR [r14]
    0x221a30b: mov    esi,0x3
    0x221a310: mov    rdi,r14
    0x221a313: call   QWORD PTR [rax+0xe8]
    0x221a319: mov    rdi,rbx
    0x221a31c: mov    rsi,rax
    0x221a31f: call   1f14100 <GameCore::Definition::Trait::SetName(char const*)@plt>
    0x221a324: mov    rax,QWORD PTR [r14]
    0x221a327: mov    esi,0x4
    0x221a32c: mov    rdi,r14
    0x221a32f: call   QWORD PTR [rax+0xe8]
    0x221a335: mov    rdi,rbx
    0x221a338: mov    rsi,rax
    0x221a33b: call   1fa2ee0 <GameCore::Definition::Trait::SetTraitType(char const*)@plt>
    0x221a340: mov    rax,rbx
    0x221a343: add    rsp,0x8
    0x221a347: pop    rbx
    0x221a348: pop    r14
    0x221a34a: ret
    0x221a34b: mov    r14,rax
    0x221a34e: mov    rdi,rbx
    0x221a351: call   1e79f60 <operator delete(void*)@plt>
    0x221a356: mov    rdi,r14
    0x221a359: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221a240";
}
// XP2 pending 0x221a360
const char * GameCore::Definition::TraitCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221a360: lea    rax,[rip+0xc280ba]        # 2e42421 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc801>
    0x221a367: ret
    */
    throw "TODO: reconstruct 0x221a360";
}
// XP2 pending 0x221a370
const char * GameCore::Definition::TraitCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221a370: lea    rax,[rip+0xc280c6]        # 2e4243d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc81d>
    0x221a377: ret
    */
    throw "TODO: reconstruct 0x221a370";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TraitModifierCollectionPropertyBuilder
// XP2 pending 0x2323300
const char * GameCore::Definition::TraitModifierCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2323300: lea    rax,[rip+0xb33f6e]        # 2e57275 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x21655>
    0x2323307: ret
    */
    throw "TODO: reconstruct 0x2323300";
}
// XP2 pending 0x2323390
void GameCore::Definition::TraitModifierCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Trait * trait, GameCore::Definition::TraitModifierReferenceCollection && modifierCollection) {
    /* XP2 assembly
    0x2323390: jmp    1efb360 <GameCore::Definition::Trait::SetModifierCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier>&&)@plt>
    */
    throw "TODO: reconstruct 0x2323390";
}
#endif // XP2 scaffold
