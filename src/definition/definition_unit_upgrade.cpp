
#if 0 // XP2 scaffold
// GameCore::Definition::UnitUpgrade
// XP2 pending 0x2276d40
GameCore::Definition::UnitUpgrade::UnitUpgrade() {
    /* XP2 assembly
    0x2276d40: push   r15
    0x2276d42: push   r14
    0x2276d44: push   rbx
    0x2276d45: mov    rbx,rdi
    0x2276d48: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2276d4d: mov    rax,QWORD PTR [rip+0x189df9c]        # 3b14cf0 <vtable for GameCore::Definition::UnitUpgrade+0xecb88>
    0x2276d54: add    rax,0x10
    0x2276d58: mov    QWORD PTR [rbx],rax
    0x2276d5b: lea    r14,[rbx+0x20]
    0x2276d5f: mov    rdi,r14
    0x2276d62: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2276d67: lea    rdi,[rbx+0x28]
    0x2276d6b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2276d70: pop    rbx
    0x2276d71: pop    r14
    0x2276d73: pop    r15
    0x2276d75: ret
    0x2276d76: mov    r15,rax
    0x2276d79: mov    rdi,r14
    0x2276d7c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2276d81: jmp    2276d86
    0x2276d83: mov    r15,rax
    0x2276d86: mov    rdi,rbx
    0x2276d89: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2276d8e: mov    rdi,r15
    0x2276d91: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2276d40";
}
// XP2 pending 0x2281a40
GameCore::Definition::UnitUpgrade::~UnitUpgrade() {
    /* XP2 assembly
    0x2281a40: push   rbx
    0x2281a41: mov    rbx,rdi
    0x2281a44: mov    rax,QWORD PTR [rip+0x18932a5]        # 3b14cf0 <vtable for GameCore::Definition::UnitUpgrade+0xecb88>
    0x2281a4b: add    rax,0x10
    0x2281a4f: mov    QWORD PTR [rbx],rax
    0x2281a52: lea    rdi,[rbx+0x28]
    0x2281a56: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281a5b: lea    rdi,[rbx+0x20]
    0x2281a5f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281a64: mov    rdi,rbx
    0x2281a67: pop    rbx
    0x2281a68: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2281a40";
}
// XP2 pending 0x2281a70
GameCore::Definition::UnitUpgrade::~UnitUpgrade() {
    /* XP2 assembly
    0x2281a70: push   rbx
    0x2281a71: mov    rbx,rdi
    0x2281a74: call   1f3cd80 <GameCore::Definition::UnitUpgrade::~UnitUpgrade()@plt>
    0x2281a79: mov    rdi,rbx
    0x2281a7c: pop    rbx
    0x2281a7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2281a70";
}
// XP2 pending 0x2323c80
int32 GameCore::Definition::UnitUpgrade::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2323c80: mov    eax,DWORD PTR [rdi+0x10]
    0x2323c83: ret
    */
    throw "TODO: reconstruct 0x2323c80";
}
// XP2 pending 0x2276da0
void GameCore::Definition::UnitUpgrade::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2276da0: mov    DWORD PTR [rdi+0x10],esi
    0x2276da3: ret
    */
    throw "TODO: reconstruct 0x2276da0";
}
// XP2 pending 0x2316d60
void GameCore::Definition::UnitUpgrade::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x2316d60: mov    DWORD PTR [rdi+0x14],esi
    0x2316d63: ret
    */
    throw "TODO: reconstruct 0x2316d60";
}
// XP2 pending 0x221e250
void GameCore::Definition::UnitUpgrade::SetUnit(const char * unit) {
    /* XP2 assembly
    0x221e250: push   r14
    0x221e252: push   rbx
    0x221e253: push   rax
    0x221e254: mov    rbx,rsi
    0x221e257: mov    r14,rdi
    0x221e25a: lea    rdi,[r14+0x20]
    0x221e25e: test   rbx,rbx
    0x221e261: je     221e275
    0x221e263: mov    rsi,rbx
    0x221e266: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221e26b: mov    rdi,rbx
    0x221e26e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221e273: jmp    221e27c
    0x221e275: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221e27a: xor    eax,eax
    0x221e27c: mov    DWORD PTR [r14+0x18],eax
    0x221e280: add    rsp,0x8
    0x221e284: pop    rbx
    0x221e285: pop    r14
    0x221e287: ret
    */
    throw "TODO: reconstruct 0x221e250";
}
// XP2 pending 0x221e290
void GameCore::Definition::UnitUpgrade::SetUpgradeUnit(const char * upgradeUnit) {
    /* XP2 assembly
    0x221e290: add    rdi,0x28
    0x221e294: test   rsi,rsi
    0x221e297: je     221e29e
    0x221e299: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221e29e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x221e290";
}
// XP2 pending 0x21d5610
const GameCore::Definition::Unit * GameCore::Definition::UnitUpgrade::GetUnitReference() const {
    /* XP2 assembly
    0x21d5610: mov    rax,QWORD PTR [rdi+0x30]
    0x21d5614: ret
    */
    throw "TODO: reconstruct 0x21d5610";
}
// XP2 pending 0x2325720
void GameCore::Definition::UnitUpgrade::SetUnitReference(const GameCore::Definition::Unit * unitReference) {
    /* XP2 assembly
    0x2325720: mov    QWORD PTR [rdi+0x30],rsi
    0x2325724: ret
    */
    throw "TODO: reconstruct 0x2325720";
}
// XP2 pending 0x2325750
void GameCore::Definition::UnitUpgrade::SetUpgradeUnitReference(const GameCore::Definition::Unit * upgradeUnitReference) {
    /* XP2 assembly
    0x2325750: mov    QWORD PTR [rdi+0x38],rsi
    0x2325754: ret
    */
    throw "TODO: reconstruct 0x2325750";
}
// XP2 pending 0x231f230
void GameCore::Definition::UnitUpgrade::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231f230: ret
    */
    throw "TODO: reconstruct 0x231f230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitUpgradeCollectionBuilder
// XP2 pending 0x221e2b0
GameCore::Definition::UnitUpgrade * GameCore::Definition::UnitUpgradeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221e2b0: push   r14
    0x221e2b2: push   rbx
    0x221e2b3: push   rax
    0x221e2b4: mov    r14,rdi
    0x221e2b7: mov    edi,0x40
    0x221e2bc: call   1e72570 <operator new(unsigned long)@plt>
    0x221e2c1: mov    rbx,rax
    0x221e2c4: xorps  xmm0,xmm0
    0x221e2c7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x221e2cb: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221e2cf: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221e2d3: movaps XMMWORD PTR [rbx],xmm0
    0x221e2d6: mov    rdi,rbx
    0x221e2d9: call   1e9e4f0 <GameCore::Definition::UnitUpgrade::UnitUpgrade()@plt>
    0x221e2de: mov    rax,QWORD PTR [r14]
    0x221e2e1: xor    esi,esi
    0x221e2e3: mov    rdi,r14
    0x221e2e6: call   QWORD PTR [rax+0xf8]
    0x221e2ec: mov    rdi,rbx
    0x221e2ef: mov    esi,eax
    0x221e2f1: call   1edf100 <GameCore::Definition::UnitUpgrade::SetDatabaseRowId(int)@plt>
    0x221e2f6: mov    rax,QWORD PTR [r14]
    0x221e2f9: mov    esi,0x1
    0x221e2fe: mov    rdi,r14
    0x221e301: call   QWORD PTR [rax+0xe8]
    0x221e307: mov    rdi,rbx
    0x221e30a: mov    rsi,rax
    0x221e30d: call   1fb40d0 <GameCore::Definition::UnitUpgrade::SetUnit(char const*)@plt>
    0x221e312: mov    rax,QWORD PTR [r14]
    0x221e315: mov    esi,0x2
    0x221e31a: mov    rdi,r14
    0x221e31d: call   QWORD PTR [rax+0xe8]
    0x221e323: mov    rdi,rbx
    0x221e326: mov    rsi,rax
    0x221e329: call   1f0c7e0 <GameCore::Definition::UnitUpgrade::SetUpgradeUnit(char const*)@plt>
    0x221e32e: mov    rax,rbx
    0x221e331: add    rsp,0x8
    0x221e335: pop    rbx
    0x221e336: pop    r14
    0x221e338: ret
    0x221e339: mov    r14,rax
    0x221e33c: mov    rdi,rbx
    0x221e33f: call   1e79f60 <operator delete(void*)@plt>
    0x221e344: mov    rdi,r14
    0x221e347: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221e2b0";
}
// XP2 pending 0x221e350
const char * GameCore::Definition::UnitUpgradeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221e350: lea    rax,[rip+0xc25089]        # 2e433e0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd7c0>
    0x221e357: ret
    */
    throw "TODO: reconstruct 0x221e350";
}
// XP2 pending 0x221e360
const char * GameCore::Definition::UnitUpgradeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221e360: lea    rax,[rip+0xc2509b]        # 2e43402 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd7e2>
    0x221e367: ret
    */
    throw "TODO: reconstruct 0x221e360";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitUpgradeUnitReferencePropertyBuilder
// XP2 pending 0x2325700
const char * GameCore::Definition::UnitUpgradeUnitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2325700: lea    rax,[rip+0xb33465]        # 2e58b6c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x22f4c>
    0x2325707: ret
    */
    throw "TODO: reconstruct 0x2325700";
}
// XP2 pending 0x2325710
void GameCore::Definition::UnitUpgradeUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitUpgrade * unitUpgrade, const GameCore::Definition::Unit * unitReference) {
    /* XP2 assembly
    0x2325710: jmp    1f15950 <GameCore::Definition::UnitUpgrade::SetUnitReference(GameCore::Definition::Unit const*)@plt>
    */
    throw "TODO: reconstruct 0x2325710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitUpgradeUpgradeUnitReferencePropertyBuilder
// XP2 pending 0x2325730
const char * GameCore::Definition::UnitUpgradeUpgradeUnitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2325730: lea    rax,[rip+0xb334be]        # 2e58bf5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x22fd5>
    0x2325737: ret
    */
    throw "TODO: reconstruct 0x2325730";
}
// XP2 pending 0x2325740
void GameCore::Definition::UnitUpgradeUpgradeUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitUpgrade * unitUpgrade, const GameCore::Definition::Unit * upgradeUnitReference) {
    /* XP2 assembly
    0x2325740: jmp    1e417b0 <GameCore::Definition::UnitUpgrade::SetUpgradeUnitReference(GameCore::Definition::Unit const*)@plt>
    */
    throw "TODO: reconstruct 0x2325740";
}
#endif // XP2 scaffold
