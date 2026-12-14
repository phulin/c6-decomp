
#if 0 // XP2 scaffold
// GameCore::Definition::UnitAbility
// XP2 pending 0x2275210
GameCore::Definition::UnitAbility::UnitAbility() {
    /* XP2 assembly
    0x2275210: push   r15
    0x2275212: push   r14
    0x2275214: push   r12
    0x2275216: push   rbx
    0x2275217: push   rax
    0x2275218: mov    rbx,rdi
    0x227521b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2275220: mov    rax,QWORD PTR [rip+0x18950d1]        # 3b0a2f8 <vtable for GameCore::Definition::UnitAbility+0xe24d0>
    0x2275227: add    rax,0x10
    0x227522b: mov    QWORD PTR [rbx],rax
    0x227522e: lea    r14,[rbx+0x20]
    0x2275232: mov    rdi,r14
    0x2275235: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x227523a: lea    r12,[rbx+0x30]
    0x227523e: mov    rdi,r12
    0x2275241: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2275246: lea    rdi,[rbx+0x40]
    0x227524a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227524f: add    rbx,0x50
    0x2275253: mov    rdi,rbx
    0x2275256: add    rsp,0x8
    0x227525a: pop    rbx
    0x227525b: pop    r12
    0x227525d: pop    r14
    0x227525f: pop    r15
    0x2275261: jmp    1f3a730 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier>::DefinitionReferenceCollection()@plt>
    0x2275266: mov    r15,rax
    0x2275269: mov    rdi,r12
    0x227526c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2275271: jmp    2275276
    0x2275273: mov    r15,rax
    0x2275276: mov    rdi,r14
    0x2275279: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227527e: jmp    2275283
    0x2275280: mov    r15,rax
    0x2275283: mov    rdi,rbx
    0x2275286: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x227528b: mov    rdi,r15
    0x227528e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2275210";
}
// XP2 pending 0x2281450
GameCore::Definition::UnitAbility::~UnitAbility() {
    /* XP2 assembly
    0x2281450: push   rbx
    0x2281451: mov    rbx,rdi
    0x2281454: mov    rax,QWORD PTR [rip+0x1888e9d]        # 3b0a2f8 <vtable for GameCore::Definition::UnitAbility+0xe24d0>
    0x228145b: add    rax,0x10
    0x228145f: mov    QWORD PTR [rbx],rax
    0x2281462: lea    rdi,[rbx+0x50]
    0x2281466: call   1eed420 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier>::~DefinitionReferenceCollection()@plt>
    0x228146b: lea    rdi,[rbx+0x40]
    0x228146f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281474: lea    rdi,[rbx+0x30]
    0x2281478: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228147d: lea    rdi,[rbx+0x20]
    0x2281481: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281486: mov    rdi,rbx
    0x2281489: pop    rbx
    0x228148a: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2281450";
}
// XP2 pending 0x2281490
GameCore::Definition::UnitAbility::~UnitAbility() {
    /* XP2 assembly
    0x2281490: push   rbx
    0x2281491: mov    rbx,rdi
    0x2281494: call   1f3c7a0 <GameCore::Definition::UnitAbility::~UnitAbility()@plt>
    0x2281499: mov    rdi,rbx
    0x228149c: pop    rbx
    0x228149d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2281490";
}
// XP2 pending 0x23249a0
int32 GameCore::Definition::UnitAbility::GetDatabaseRowId() const {
    /* XP2 assembly
    0x23249a0: mov    eax,DWORD PTR [rdi+0x10]
    0x23249a3: ret
    */
    throw "TODO: reconstruct 0x23249a0";
}
// XP2 pending 0x22752a0
void GameCore::Definition::UnitAbility::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22752a0: mov    DWORD PTR [rdi+0x10],esi
    0x22752a3: ret
    */
    throw "TODO: reconstruct 0x22752a0";
}
// XP2 pending 0x2311d60
void GameCore::Definition::UnitAbility::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x2311d60: mov    DWORD PTR [rdi+0x14],esi
    0x2311d63: ret
    */
    throw "TODO: reconstruct 0x2311d60";
}
// XP2 pending 0x221c1a0
void GameCore::Definition::UnitAbility::SetDescription(const char * description) {
    /* XP2 assembly
    0x221c1a0: push   r14
    0x221c1a2: push   rbx
    0x221c1a3: push   rax
    0x221c1a4: mov    rbx,rdi
    0x221c1a7: test   rsi,rsi
    0x221c1aa: je     221c1d6
    0x221c1ac: mov    r14,rsp
    0x221c1af: mov    rdi,r14
    0x221c1b2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221c1b7: add    rbx,0x30
    0x221c1bb: mov    rdi,rbx
    0x221c1be: mov    rsi,r14
    0x221c1c1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221c1c6: mov    rdi,rsp
    0x221c1c9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221c1ce: add    rsp,0x8
    0x221c1d2: pop    rbx
    0x221c1d3: pop    r14
    0x221c1d5: ret
    0x221c1d6: add    rbx,0x30
    0x221c1da: mov    rdi,rbx
    0x221c1dd: add    rsp,0x8
    0x221c1e1: pop    rbx
    0x221c1e2: pop    r14
    0x221c1e4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221c1e9: mov    rbx,rax
    0x221c1ec: mov    rdi,rsp
    0x221c1ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221c1f4: mov    rdi,rbx
    0x221c1f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221c1a0";
}
// XP2 pending 0x22752b0
void GameCore::Definition::UnitAbility::SetIsInactive(bool inactive) {
    /* XP2 assembly
    0x22752b0: mov    al,BYTE PTR [rdi+0x28]
    0x22752b3: and    al,0xfe
    0x22752b5: or     al,sil
    0x22752b8: mov    BYTE PTR [rdi+0x28],al
    0x22752bb: ret
    */
    throw "TODO: reconstruct 0x22752b0";
}
// XP2 pending 0x295b9e0
const char * GameCore::Definition::UnitAbility::GetName() const {
    /* XP2 assembly
    0x295b9e0: push   rbx
    0x295b9e1: mov    rbx,rdi
    0x295b9e4: add    rbx,0x40
    0x295b9e8: mov    rdi,rbx
    0x295b9eb: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x295b9f0: test   al,al
    0x295b9f2: je     295ba05
    0x295b9f4: mov    rdi,rbx
    0x295b9f7: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x295b9fc: mov    rdi,rax
    0x295b9ff: pop    rbx
    0x295ba00: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x295ba05: xor    eax,eax
    0x295ba07: pop    rbx
    0x295ba08: ret
    */
    throw "TODO: reconstruct 0x295b9e0";
}
// XP2 pending 0x221c200
void GameCore::Definition::UnitAbility::SetName(const char * name) {
    /* XP2 assembly
    0x221c200: push   r14
    0x221c202: push   rbx
    0x221c203: push   rax
    0x221c204: mov    rbx,rdi
    0x221c207: test   rsi,rsi
    0x221c20a: je     221c236
    0x221c20c: mov    r14,rsp
    0x221c20f: mov    rdi,r14
    0x221c212: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221c217: add    rbx,0x40
    0x221c21b: mov    rdi,rbx
    0x221c21e: mov    rsi,r14
    0x221c221: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221c226: mov    rdi,rsp
    0x221c229: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221c22e: add    rsp,0x8
    0x221c232: pop    rbx
    0x221c233: pop    r14
    0x221c235: ret
    0x221c236: add    rbx,0x40
    0x221c23a: mov    rdi,rbx
    0x221c23d: add    rsp,0x8
    0x221c241: pop    rbx
    0x221c242: pop    r14
    0x221c244: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221c249: mov    rbx,rax
    0x221c24c: mov    rdi,rsp
    0x221c24f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221c254: mov    rdi,rbx
    0x221c257: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221c200";
}
// XP2 pending 0x22752c0
void GameCore::Definition::UnitAbility::SetIsPermanent(bool permanent) {
    /* XP2 assembly
    0x22752c0: mov    al,BYTE PTR [rdi+0x28]
    0x22752c3: add    sil,sil
    0x22752c6: and    al,0xfd
    0x22752c8: or     al,sil
    0x22752cb: mov    BYTE PTR [rdi+0x28],al
    0x22752ce: ret
    */
    throw "TODO: reconstruct 0x22752c0";
}
// XP2 pending 0x22752d0
void GameCore::Definition::UnitAbility::SetIsShowFloatTextWhenEarned(bool showFloatTextWhenEarned) {
    /* XP2 assembly
    0x22752d0: mov    al,BYTE PTR [rdi+0x28]
    0x22752d3: shl    sil,0x2
    0x22752d7: and    al,0xfb
    0x22752d9: or     al,sil
    0x22752dc: mov    BYTE PTR [rdi+0x28],al
    0x22752df: ret
    */
    throw "TODO: reconstruct 0x22752d0";
}
// XP2 pending 0x221c260
void GameCore::Definition::UnitAbility::SetUnitAbilityType(const char * unitAbilityType) {
    /* XP2 assembly
    0x221c260: push   r14
    0x221c262: push   rbx
    0x221c263: push   rax
    0x221c264: mov    rbx,rsi
    0x221c267: mov    r14,rdi
    0x221c26a: lea    rdi,[r14+0x20]
    0x221c26e: test   rbx,rbx
    0x221c271: je     221c285
    0x221c273: mov    rsi,rbx
    0x221c276: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221c27b: mov    rdi,rbx
    0x221c27e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221c283: jmp    221c28c
    0x221c285: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221c28a: xor    eax,eax
    0x221c28c: mov    DWORD PTR [r14+0x18],eax
    0x221c290: add    rsp,0x8
    0x221c294: pop    rbx
    0x221c295: pop    r14
    0x221c297: ret
    */
    throw "TODO: reconstruct 0x221c260";
}
// XP2 pending 0x20dfbb0
const GameCore::Definition::UnitAbilityModifierReferenceCollection & GameCore::Definition::UnitAbility::GetUnitAbilityModifierCollection() const {
    /* XP2 assembly
    0x20dfbb0: lea    rax,[rdi+0x50]
    0x20dfbb4: ret
    */
    throw "TODO: reconstruct 0x20dfbb0";
}
// XP2 pending 0x2324c80
void GameCore::Definition::UnitAbility::SetUnitAbilityModifierCollection(GameCore::Definition::UnitAbilityModifierReferenceCollection && unitAbilityModifierCollection) {
    /* XP2 assembly
    0x2324c80: add    rdi,0x50
    0x2324c84: jmp    1f79170 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier>&&)@plt>
    */
    throw "TODO: reconstruct 0x2324c80";
}
// XP2 pending 0x231ee70
void GameCore::Definition::UnitAbility::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ee70: push   r14
    0x231ee72: push   rbx
    0x231ee73: push   rax
    0x231ee74: mov    r14,rsi
    0x231ee77: mov    rbx,rdi
    0x231ee7a: call   1efe5d0 <GameCore::Definition::UnitAbility::GetTypeName() const@plt>
    0x231ee7f: mov    rdi,rbx
    0x231ee82: mov    rsi,r14
    0x231ee85: mov    rdx,rax
    0x231ee88: add    rsp,0x8
    0x231ee8c: pop    rbx
    0x231ee8d: pop    r14
    0x231ee8f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231ee70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitAbilityCollectionBuilder
// XP2 pending 0x221c2a0
GameCore::Definition::UnitAbility * GameCore::Definition::UnitAbilityCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221c2a0: push   r14
    0x221c2a2: push   rbx
    0x221c2a3: push   rax
    0x221c2a4: mov    rbx,rdi
    0x221c2a7: mov    edi,0x68
    0x221c2ac: call   1e72570 <operator new(unsigned long)@plt>
    0x221c2b1: mov    r14,rax
    0x221c2b4: xorps  xmm0,xmm0
    0x221c2b7: movaps XMMWORD PTR [r14+0x50],xmm0
    0x221c2bc: movaps XMMWORD PTR [r14+0x40],xmm0
    0x221c2c1: movaps XMMWORD PTR [r14+0x30],xmm0
    0x221c2c6: movaps XMMWORD PTR [r14+0x20],xmm0
    0x221c2cb: movaps XMMWORD PTR [r14+0x10],xmm0
    0x221c2d0: movaps XMMWORD PTR [r14],xmm0
    0x221c2d4: mov    QWORD PTR [r14+0x60],0x0
    0x221c2dc: mov    rdi,r14
    0x221c2df: call   1ea3620 <GameCore::Definition::UnitAbility::UnitAbility()@plt>
    0x221c2e4: mov    rax,QWORD PTR [rbx]
    0x221c2e7: xor    esi,esi
    0x221c2e9: mov    rdi,rbx
    0x221c2ec: call   QWORD PTR [rax+0xf8]
    0x221c2f2: mov    rdi,r14
    0x221c2f5: mov    esi,eax
    0x221c2f7: call   1ede300 <GameCore::Definition::UnitAbility::SetDatabaseRowId(int)@plt>
    0x221c2fc: mov    rax,QWORD PTR [rbx]
    0x221c2ff: mov    esi,0x1
    0x221c304: mov    rdi,rbx
    0x221c307: call   QWORD PTR [rax+0xd0]
    0x221c30d: cmp    eax,0x5
    0x221c310: jne    221c319
    0x221c312: xor    esi,esi
    0x221c314: mov    rdi,r14
    0x221c317: jmp    221c330
    0x221c319: mov    rax,QWORD PTR [rbx]
    0x221c31c: mov    esi,0x1
    0x221c321: mov    rdi,rbx
    0x221c324: call   QWORD PTR [rax+0xe8]
    0x221c32a: mov    rdi,r14
    0x221c32d: mov    rsi,rax
    0x221c330: call   1ee9600 <GameCore::Definition::UnitAbility::SetDescription(char const*)@plt>
    0x221c335: mov    rax,QWORD PTR [rbx]
    0x221c338: mov    esi,0x2
    0x221c33d: mov    rdi,rbx
    0x221c340: call   QWORD PTR [rax+0xf0]
    0x221c346: movzx  esi,al
    0x221c349: mov    rdi,r14
    0x221c34c: call   1f1f850 <GameCore::Definition::UnitAbility::SetIsInactive(bool)@plt>
    0x221c351: mov    rax,QWORD PTR [rbx]
    0x221c354: mov    esi,0x3
    0x221c359: mov    rdi,rbx
    0x221c35c: call   QWORD PTR [rax+0xd0]
    0x221c362: cmp    eax,0x5
    0x221c365: jne    221c36e
    0x221c367: xor    esi,esi
    0x221c369: mov    rdi,r14
    0x221c36c: jmp    221c385
    0x221c36e: mov    rax,QWORD PTR [rbx]
    0x221c371: mov    esi,0x3
    0x221c376: mov    rdi,rbx
    0x221c379: call   QWORD PTR [rax+0xe8]
    0x221c37f: mov    rdi,r14
    0x221c382: mov    rsi,rax
    0x221c385: call   1e011c0 <GameCore::Definition::UnitAbility::SetName(char const*)@plt>
    0x221c38a: mov    rax,QWORD PTR [rbx]
    0x221c38d: mov    esi,0x4
    0x221c392: mov    rdi,rbx
    0x221c395: call   QWORD PTR [rax+0xf0]
    0x221c39b: movzx  esi,al
    0x221c39e: mov    rdi,r14
    0x221c3a1: call   1e858d0 <GameCore::Definition::UnitAbility::SetIsPermanent(bool)@plt>
    0x221c3a6: mov    rax,QWORD PTR [rbx]
    0x221c3a9: mov    esi,0x5
    0x221c3ae: mov    rdi,rbx
    0x221c3b1: call   QWORD PTR [rax+0xf0]
    0x221c3b7: movzx  esi,al
    0x221c3ba: mov    rdi,r14
    0x221c3bd: call   1f6ccf0 <GameCore::Definition::UnitAbility::SetIsShowFloatTextWhenEarned(bool)@plt>
    0x221c3c2: mov    rax,QWORD PTR [rbx]
    0x221c3c5: mov    esi,0x6
    0x221c3ca: mov    rdi,rbx
    0x221c3cd: call   QWORD PTR [rax+0xe8]
    0x221c3d3: mov    rdi,r14
    0x221c3d6: mov    rsi,rax
    0x221c3d9: call   1e16140 <GameCore::Definition::UnitAbility::SetUnitAbilityType(char const*)@plt>
    0x221c3de: mov    rax,r14
    0x221c3e1: add    rsp,0x8
    0x221c3e5: pop    rbx
    0x221c3e6: pop    r14
    0x221c3e8: ret
    0x221c3e9: mov    rbx,rax
    0x221c3ec: mov    rdi,r14
    0x221c3ef: call   1e79f60 <operator delete(void*)@plt>
    0x221c3f4: mov    rdi,rbx
    0x221c3f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221c2a0";
}
// XP2 pending 0x221c400
const char * GameCore::Definition::UnitAbilityCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221c400: lea    rax,[rip+0xc26803]        # 2e42c0a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xcfea>
    0x221c407: ret
    */
    throw "TODO: reconstruct 0x221c400";
}
// XP2 pending 0x221c410
const char * GameCore::Definition::UnitAbilityCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221c410: lea    rax,[rip+0xc26816]        # 2e42c2d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd00d>
    0x221c417: ret
    */
    throw "TODO: reconstruct 0x221c410";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitAbilityUnitAbilityModifierCollectionPropertyBuilder
// XP2 pending 0x2324990
const char * GameCore::Definition::UnitAbilityUnitAbilityModifierCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2324990: lea    rax,[rip+0xb337f5]        # 2e5818c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2256c>
    0x2324997: ret
    */
    throw "TODO: reconstruct 0x2324990";
}
// XP2 pending 0x2324a30
void GameCore::Definition::UnitAbilityUnitAbilityModifierCollectionPropertyBuilder::AssignProperty(GameCore::Definition::UnitAbility * unitAbility, GameCore::Definition::UnitAbilityModifierReferenceCollection && unitAbilityModifierCollection) {
    /* XP2 assembly
    0x2324a30: jmp    1e728b0 <GameCore::Definition::UnitAbility::SetUnitAbilityModifierCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier>&&)@plt>
    */
    throw "TODO: reconstruct 0x2324a30";
}
#endif // XP2 scaffold
