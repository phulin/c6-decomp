
#if 0 // XP2 scaffold
// GameCore::Definition::UnitPromotionClass
// XP2 pending 0x22764e0
GameCore::Definition::UnitPromotionClass::UnitPromotionClass() {
    /* XP2 assembly
    0x22764e0: push   r15
    0x22764e2: push   r14
    0x22764e4: push   rbx
    0x22764e5: mov    rbx,rdi
    0x22764e8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22764ed: mov    rax,QWORD PTR [rip+0x18a009c]        # 3b16590 <vtable for GameCore::Definition::UnitPromotionClass+0xee528>
    0x22764f4: add    rax,0x10
    0x22764f8: mov    QWORD PTR [rbx],rax
    0x22764fb: lea    r14,[rbx+0x20]
    0x22764ff: mov    rdi,r14
    0x2276502: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2276507: lea    rdi,[rbx+0x28]
    0x227650b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2276510: lea    rdi,[rbx+0x30]
    0x2276514: call   1ecaa80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotion>::DefinitionReferenceCollection()@plt>
    0x2276519: add    rbx,0x48
    0x227651d: mov    rdi,rbx
    0x2276520: pop    rbx
    0x2276521: pop    r14
    0x2276523: pop    r15
    0x2276525: jmp    1eff0a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::DefinitionReferenceCollection()@plt>
    0x227652a: mov    r15,rax
    0x227652d: mov    rdi,r14
    0x2276530: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2276535: jmp    227653a
    0x2276537: mov    r15,rax
    0x227653a: mov    rdi,rbx
    0x227653d: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2276542: mov    rdi,r15
    0x2276545: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22764e0";
}
// XP2 pending 0x22818b0
GameCore::Definition::UnitPromotionClass::~UnitPromotionClass() {
    /* XP2 assembly
    0x22818b0: push   rbx
    0x22818b1: mov    rbx,rdi
    0x22818b4: mov    rax,QWORD PTR [rip+0x1894cd5]        # 3b16590 <vtable for GameCore::Definition::UnitPromotionClass+0xee528>
    0x22818bb: add    rax,0x10
    0x22818bf: mov    QWORD PTR [rbx],rax
    0x22818c2: lea    rdi,[rbx+0x48]
    0x22818c6: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x22818cb: lea    rdi,[rbx+0x30]
    0x22818cf: call   1f16410 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotion>::~DefinitionReferenceCollection()@plt>
    0x22818d4: lea    rdi,[rbx+0x28]
    0x22818d8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22818dd: lea    rdi,[rbx+0x20]
    0x22818e1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22818e6: mov    rdi,rbx
    0x22818e9: pop    rbx
    0x22818ea: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x22818b0";
}
// XP2 pending 0x22818f0
GameCore::Definition::UnitPromotionClass::~UnitPromotionClass() {
    /* XP2 assembly
    0x22818f0: push   rbx
    0x22818f1: mov    rbx,rdi
    0x22818f4: call   1e368a0 <GameCore::Definition::UnitPromotionClass::~UnitPromotionClass()@plt>
    0x22818f9: mov    rdi,rbx
    0x22818fc: pop    rbx
    0x22818fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x22818f0";
}
// XP2 pending 0x2110820
int32 GameCore::Definition::UnitPromotionClass::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2110820: mov    eax,DWORD PTR [rdi+0x10]
    0x2110823: ret
    */
    throw "TODO: reconstruct 0x2110820";
}
// XP2 pending 0x2276550
void GameCore::Definition::UnitPromotionClass::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2276550: mov    DWORD PTR [rdi+0x10],esi
    0x2276553: ret
    */
    throw "TODO: reconstruct 0x2276550";
}
// XP2 pending 0x2315740
void GameCore::Definition::UnitPromotionClass::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x2315740: mov    DWORD PTR [rdi+0x14],esi
    0x2315743: ret
    */
    throw "TODO: reconstruct 0x2315740";
}
// XP2 pending 0x295e360
const char * GameCore::Definition::UnitPromotionClass::GetName() const {
    /* XP2 assembly
    0x295e360: add    rdi,0x28
    0x295e364: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x295e360";
}
// XP2 pending 0x221dc40
void GameCore::Definition::UnitPromotionClass::SetName(const char * name) {
    /* XP2 assembly
    0x221dc40: add    rdi,0x28
    0x221dc44: test   rsi,rsi
    0x221dc47: je     221dc4e
    0x221dc49: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221dc4e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x221dc40";
}
// XP2 pending 0x221dc60
void GameCore::Definition::UnitPromotionClass::SetPromotionClassType(const char * promotionClassType) {
    /* XP2 assembly
    0x221dc60: push   r14
    0x221dc62: push   rbx
    0x221dc63: push   rax
    0x221dc64: mov    rbx,rsi
    0x221dc67: mov    r14,rdi
    0x221dc6a: lea    rdi,[r14+0x20]
    0x221dc6e: test   rbx,rbx
    0x221dc71: je     221dc85
    0x221dc73: mov    rsi,rbx
    0x221dc76: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221dc7b: mov    rdi,rbx
    0x221dc7e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221dc83: jmp    221dc8c
    0x221dc85: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221dc8a: xor    eax,eax
    0x221dc8c: mov    DWORD PTR [r14+0x18],eax
    0x221dc90: add    rsp,0x8
    0x221dc94: pop    rbx
    0x221dc95: pop    r14
    0x221dc97: ret
    */
    throw "TODO: reconstruct 0x221dc60";
}
// XP2 pending 0x2325570
void GameCore::Definition::UnitPromotionClass::SetPromotionCollection(GameCore::Definition::UnitPromotionReferenceCollection && promotionCollection) {
    /* XP2 assembly
    0x2325570: add    rdi,0x30
    0x2325574: jmp    1eb02a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotion>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotion>&&)@plt>
    */
    throw "TODO: reconstruct 0x2325570";
}
// XP2 pending 0x2325630
void GameCore::Definition::UnitPromotionClass::SetUnitCollection(GameCore::Definition::UnitReferenceCollection && unitCollection) {
    /* XP2 assembly
    0x2325630: add    rdi,0x48
    0x2325634: jmp    1e52970 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>&&)@plt>
    */
    throw "TODO: reconstruct 0x2325630";
}
// XP2 pending 0x231f120
void GameCore::Definition::UnitPromotionClass::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231f120: push   r14
    0x231f122: push   rbx
    0x231f123: push   rax
    0x231f124: mov    r14,rsi
    0x231f127: mov    rbx,rdi
    0x231f12a: call   1ed4570 <GameCore::Definition::UnitPromotionClass::GetTypeName() const@plt>
    0x231f12f: mov    rdi,rbx
    0x231f132: mov    rsi,r14
    0x231f135: mov    rdx,rax
    0x231f138: add    rsp,0x8
    0x231f13c: pop    rbx
    0x231f13d: pop    r14
    0x231f13f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231f120";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPromotionClassCollectionBuilder
// XP2 pending 0x221dca0
GameCore::Definition::UnitPromotionClass * GameCore::Definition::UnitPromotionClassCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221dca0: push   r14
    0x221dca2: push   rbx
    0x221dca3: push   rax
    0x221dca4: mov    r14,rdi
    0x221dca7: mov    edi,0x60
    0x221dcac: call   1e72570 <operator new(unsigned long)@plt>
    0x221dcb1: mov    rbx,rax
    0x221dcb4: xorps  xmm0,xmm0
    0x221dcb7: movaps XMMWORD PTR [rbx+0x50],xmm0
    0x221dcbb: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x221dcbf: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x221dcc3: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221dcc7: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221dccb: movaps XMMWORD PTR [rbx],xmm0
    0x221dcce: mov    rdi,rbx
    0x221dcd1: call   1ea10a0 <GameCore::Definition::UnitPromotionClass::UnitPromotionClass()@plt>
    0x221dcd6: mov    rax,QWORD PTR [r14]
    0x221dcd9: xor    esi,esi
    0x221dcdb: mov    rdi,r14
    0x221dcde: call   QWORD PTR [rax+0xf8]
    0x221dce4: mov    rdi,rbx
    0x221dce7: mov    esi,eax
    0x221dce9: call   1ec7510 <GameCore::Definition::UnitPromotionClass::SetDatabaseRowId(int)@plt>
    0x221dcee: mov    rax,QWORD PTR [r14]
    0x221dcf1: mov    esi,0x1
    0x221dcf6: mov    rdi,r14
    0x221dcf9: call   QWORD PTR [rax+0xe8]
    0x221dcff: mov    rdi,rbx
    0x221dd02: mov    rsi,rax
    0x221dd05: call   1eabfc0 <GameCore::Definition::UnitPromotionClass::SetName(char const*)@plt>
    0x221dd0a: mov    rax,QWORD PTR [r14]
    0x221dd0d: mov    esi,0x2
    0x221dd12: mov    rdi,r14
    0x221dd15: call   QWORD PTR [rax+0xe8]
    0x221dd1b: mov    rdi,rbx
    0x221dd1e: mov    rsi,rax
    0x221dd21: call   1f01ef0 <GameCore::Definition::UnitPromotionClass::SetPromotionClassType(char const*)@plt>
    0x221dd26: mov    rax,rbx
    0x221dd29: add    rsp,0x8
    0x221dd2d: pop    rbx
    0x221dd2e: pop    r14
    0x221dd30: ret
    0x221dd31: mov    r14,rax
    0x221dd34: mov    rdi,rbx
    0x221dd37: call   1e79f60 <operator delete(void*)@plt>
    0x221dd3c: mov    rdi,r14
    0x221dd3f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221dca0";
}
// XP2 pending 0x221dd50
const char * GameCore::Definition::UnitPromotionClassCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221dd50: lea    rax,[rip+0xc25484]        # 2e431db <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd5bb>
    0x221dd57: ret
    */
    throw "TODO: reconstruct 0x221dd50";
}
// XP2 pending 0x221dd60
const char * GameCore::Definition::UnitPromotionClassCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221dd60: lea    rax,[rip+0xc2549e]        # 2e43205 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd5e5>
    0x221dd67: ret
    */
    throw "TODO: reconstruct 0x221dd60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPromotionClassPromotionCollectionPropertyBuilder
// XP2 pending 0x23252a0
const char * GameCore::Definition::UnitPromotionClassPromotionCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23252a0: lea    rax,[rip+0xb334f9]        # 2e587a0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x22b80>
    0x23252a7: ret
    */
    throw "TODO: reconstruct 0x23252a0";
}
// XP2 pending 0x2325330
void GameCore::Definition::UnitPromotionClassPromotionCollectionPropertyBuilder::AssignProperty(GameCore::Definition::UnitPromotionClass * unitPromotionClass, GameCore::Definition::UnitPromotionReferenceCollection && promotionCollection) {
    /* XP2 assembly
    0x2325330: jmp    1fa0dd0 <GameCore::Definition::UnitPromotionClass::SetPromotionCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotion>&&)@plt>
    */
    throw "TODO: reconstruct 0x2325330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPromotionClassUnitCollectionPropertyBuilder
// XP2 pending 0x2325610
const char * GameCore::Definition::UnitPromotionClassUnitCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2325610: lea    rax,[rip+0xb3322f]        # 2e58846 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x22c26>
    0x2325617: ret
    */
    throw "TODO: reconstruct 0x2325610";
}
// XP2 pending 0x2325620
void GameCore::Definition::UnitPromotionClassUnitCollectionPropertyBuilder::AssignProperty(GameCore::Definition::UnitPromotionClass * unitPromotionClass, GameCore::Definition::UnitReferenceCollection && unitCollection) {
    /* XP2 assembly
    0x2325620: jmp    1ec0bb0 <GameCore::Definition::UnitPromotionClass::SetUnitCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>&&)@plt>
    */
    throw "TODO: reconstruct 0x2325620";
}
#endif // XP2 scaffold
