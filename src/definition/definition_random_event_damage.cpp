
#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_Damage
// XP2 pending 0x2245b00
GameCore::Definition::RandomEvent_Damage::RandomEvent_Damage() {
    /* XP2 assembly
    0x2245b00: push   r15
    0x2245b02: push   r14
    0x2245b04: push   rbx
    0x2245b05: mov    rbx,rdi
    0x2245b08: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2245b0d: mov    rax,QWORD PTR [rip+0x18cd83c]        # 3b13350 <vtable for GameCore::Definition::RandomEvent_Damage+0xec668>
    0x2245b14: add    rax,0x10
    0x2245b18: mov    QWORD PTR [rbx],rax
    0x2245b1b: lea    rdi,[rbx+0x34]
    0x2245b1f: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2245b24: lea    rdi,[rbx+0x3c]
    0x2245b28: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2245b2d: lea    rdi,[rbx+0x44]
    0x2245b31: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2245b36: lea    r14,[rbx+0x50]
    0x2245b3a: mov    rdi,r14
    0x2245b3d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245b42: lea    rdi,[rbx+0x58]
    0x2245b46: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245b4b: pop    rbx
    0x2245b4c: pop    r14
    0x2245b4e: pop    r15
    0x2245b50: ret
    0x2245b51: mov    r15,rax
    0x2245b54: mov    rdi,r14
    0x2245b57: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2245b5c: jmp    2245b61
    0x2245b5e: mov    r15,rax
    0x2245b61: mov    rdi,rbx
    0x2245b64: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2245b69: mov    rdi,r15
    0x2245b6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2245b00";
}
// XP2 pending 0x227f590
GameCore::Definition::RandomEvent_Damage::~RandomEvent_Damage() {
    /* XP2 assembly
    0x227f590: push   rbx
    0x227f591: mov    rbx,rdi
    0x227f594: mov    rax,QWORD PTR [rip+0x1893db5]        # 3b13350 <vtable for GameCore::Definition::RandomEvent_Damage+0xec668>
    0x227f59b: add    rax,0x10
    0x227f59f: mov    QWORD PTR [rbx],rax
    0x227f5a2: lea    rdi,[rbx+0x58]
    0x227f5a6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f5ab: lea    rdi,[rbx+0x50]
    0x227f5af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f5b4: mov    rdi,rbx
    0x227f5b7: pop    rbx
    0x227f5b8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227f590";
}
// XP2 pending 0x227f5c0
GameCore::Definition::RandomEvent_Damage::~RandomEvent_Damage() {
    /* XP2 assembly
    0x227f5c0: push   rbx
    0x227f5c1: mov    rbx,rdi
    0x227f5c4: call   1e875a0 <GameCore::Definition::RandomEvent_Damage::~RandomEvent_Damage()@plt>
    0x227f5c9: mov    rdi,rbx
    0x227f5cc: pop    rbx
    0x227f5cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227f5c0";
}
// XP2 pending 0x229c890
int32 GameCore::Definition::RandomEvent_Damage::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229c890: mov    eax,DWORD PTR [rdi+0x10]
    0x229c893: ret
    */
    throw "TODO: reconstruct 0x229c890";
}
// XP2 pending 0x2245b80
void GameCore::Definition::RandomEvent_Damage::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2245b80: mov    DWORD PTR [rdi+0x10],esi
    0x2245b83: ret
    */
    throw "TODO: reconstruct 0x2245b80";
}
// XP2 pending 0x22f9040
void GameCore::Definition::RandomEvent_Damage::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22f9040: mov    DWORD PTR [rdi+0x14],esi
    0x22f9043: ret
    */
    throw "TODO: reconstruct 0x22f9040";
}
// XP2 pending 0x2245b90
void GameCore::Definition::RandomEvent_Damage::SetCoastalLowlandPercentage(const GameCore::Optional<int> & coastalLowlandPercentage) {
    /* XP2 assembly
    0x2245b90: add    rdi,0x34
    0x2245b94: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x2245b90";
}
// XP2 pending 0x2208ca0
void GameCore::Definition::RandomEvent_Damage::SetDamageType(const char * damageType) {
    /* XP2 assembly
    0x2208ca0: push   r14
    0x2208ca2: push   rbx
    0x2208ca3: push   rax
    0x2208ca4: mov    rbx,rsi
    0x2208ca7: mov    r14,rdi
    0x2208caa: lea    rdi,[r14+0x50]
    0x2208cae: test   rbx,rbx
    0x2208cb1: je     2208cc5
    0x2208cb3: mov    rsi,rbx
    0x2208cb6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2208cbb: mov    rdi,rbx
    0x2208cbe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2208cc3: jmp    2208ccc
    0x2208cc5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2208cca: xor    eax,eax
    0x2208ccc: mov    DWORD PTR [r14+0x18],eax
    0x2208cd0: add    rsp,0x8
    0x2208cd4: pop    rbx
    0x2208cd5: pop    r14
    0x2208cd7: ret
    */
    throw "TODO: reconstruct 0x2208ca0";
}
// XP2 pending 0x2245ba0
void GameCore::Definition::RandomEvent_Damage::SetExtraRangePercentage(int32 extraRangePercentage) {
    /* XP2 assembly
    0x2245ba0: mov    DWORD PTR [rdi+0x20],esi
    0x2245ba3: ret
    */
    throw "TODO: reconstruct 0x2245ba0";
}
// XP2 pending 0x2245bb0
void GameCore::Definition::RandomEvent_Damage::SetFalloutDuration(int32 falloutDuration) {
    /* XP2 assembly
    0x2245bb0: mov    DWORD PTR [rdi+0x24],esi
    0x2245bb3: ret
    */
    throw "TODO: reconstruct 0x2245bb0";
}
// XP2 pending 0x2245bc0
void GameCore::Definition::RandomEvent_Damage::SetMaxHP(int32 maxHP) {
    /* XP2 assembly
    0x2245bc0: mov    DWORD PTR [rdi+0x28],esi
    0x2245bc3: ret
    */
    throw "TODO: reconstruct 0x2245bc0";
}
// XP2 pending 0x2245bd0
void GameCore::Definition::RandomEvent_Damage::SetMaxTurn(const GameCore::Optional<int> & maxTurn) {
    /* XP2 assembly
    0x2245bd0: add    rdi,0x3c
    0x2245bd4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x2245bd0";
}
// XP2 pending 0x2245be0
void GameCore::Definition::RandomEvent_Damage::SetMinHP(int32 minHP) {
    /* XP2 assembly
    0x2245be0: mov    DWORD PTR [rdi+0x2c],esi
    0x2245be3: ret
    */
    throw "TODO: reconstruct 0x2245be0";
}
// XP2 pending 0x2245bf0
void GameCore::Definition::RandomEvent_Damage::SetMinTurn(const GameCore::Optional<int> & minTurn) {
    /* XP2 assembly
    0x2245bf0: add    rdi,0x44
    0x2245bf4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x2245bf0";
}
// XP2 pending 0x2245c00
void GameCore::Definition::RandomEvent_Damage::SetPercentage(int32 percentage) {
    /* XP2 assembly
    0x2245c00: mov    DWORD PTR [rdi+0x30],esi
    0x2245c03: ret
    */
    throw "TODO: reconstruct 0x2245c00";
}
// XP2 pending 0x2208ce0
void GameCore::Definition::RandomEvent_Damage::SetRandomEventType(const char * randomEventType) {
    /* XP2 assembly
    0x2208ce0: push   r14
    0x2208ce2: push   rbx
    0x2208ce3: push   rax
    0x2208ce4: mov    rbx,rsi
    0x2208ce7: mov    r14,rdi
    0x2208cea: lea    rdi,[r14+0x58]
    0x2208cee: test   rbx,rbx
    0x2208cf1: je     2208d05
    0x2208cf3: mov    rsi,rbx
    0x2208cf6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2208cfb: mov    rdi,rbx
    0x2208cfe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2208d03: jmp    2208d0c
    0x2208d05: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2208d0a: xor    eax,eax
    0x2208d0c: mov    DWORD PTR [r14+0x1c],eax
    0x2208d10: add    rsp,0x8
    0x2208d14: pop    rbx
    0x2208d15: pop    r14
    0x2208d17: ret
    */
    throw "TODO: reconstruct 0x2208ce0";
}
// XP2 pending 0x229da30
void GameCore::Definition::RandomEvent_Damage::SetRandomEventReference(const GameCore::Definition::RandomEvent * randomEventReference) {
    /* XP2 assembly
    0x229da30: mov    QWORD PTR [rdi+0x60],rsi
    0x229da34: ret
    */
    throw "TODO: reconstruct 0x229da30";
}
// XP2 pending 0x231da20
void GameCore::Definition::RandomEvent_Damage::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231da20: ret
    */
    throw "TODO: reconstruct 0x231da20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_DamageCollectionBuilder
// XP2 pending 0x2208d20
GameCore::Definition::RandomEvent_Damage * GameCore::Definition::RandomEvent_DamageCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2208d20: push   r15
    0x2208d22: push   r14
    0x2208d24: push   rbx
    0x2208d25: sub    rsp,0x10
    0x2208d29: mov    rbx,rdi
    0x2208d2c: mov    edi,0x68
    0x2208d31: call   1e72570 <operator new(unsigned long)@plt>
    0x2208d36: mov    r14,rax
    0x2208d39: xorps  xmm0,xmm0
    0x2208d3c: movaps XMMWORD PTR [r14+0x50],xmm0
    0x2208d41: movaps XMMWORD PTR [r14+0x40],xmm0
    0x2208d46: movaps XMMWORD PTR [r14+0x30],xmm0
    0x2208d4b: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2208d50: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2208d55: movaps XMMWORD PTR [r14],xmm0
    0x2208d59: mov    QWORD PTR [r14+0x60],0x0
    0x2208d61: mov    rdi,r14
    0x2208d64: call   1e16d50 <GameCore::Definition::RandomEvent_Damage::RandomEvent_Damage()@plt>
    0x2208d69: mov    rax,QWORD PTR [rbx]
    0x2208d6c: xor    esi,esi
    0x2208d6e: mov    rdi,rbx
    0x2208d71: call   QWORD PTR [rax+0xf8]
    0x2208d77: mov    rdi,r14
    0x2208d7a: mov    esi,eax
    0x2208d7c: call   1e568b0 <GameCore::Definition::RandomEvent_Damage::SetDatabaseRowId(int)@plt>
    0x2208d81: mov    rax,QWORD PTR [rbx]
    0x2208d84: mov    esi,0x1
    0x2208d89: mov    rdi,rbx
    0x2208d8c: call   QWORD PTR [rax+0xd0]
    0x2208d92: cmp    eax,0x5
    0x2208d95: jne    2208db1
    0x2208d97: mov    QWORD PTR [rsp],0x0
    0x2208d9f: lea    r15,[rsp+0x8]
    0x2208da4: mov    rsi,rsp
    0x2208da7: mov    rdi,r15
    0x2208daa: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x2208daf: jmp    2208dd5
    0x2208db1: mov    rax,QWORD PTR [rbx]
    0x2208db4: mov    esi,0x1
    0x2208db9: mov    rdi,rbx
    0x2208dbc: call   QWORD PTR [rax+0xf8]
    0x2208dc2: mov    DWORD PTR [rsp],eax
    0x2208dc5: lea    r15,[rsp+0x8]
    0x2208dca: mov    rsi,rsp
    0x2208dcd: mov    rdi,r15
    0x2208dd0: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x2208dd5: mov    rdi,r14
    0x2208dd8: mov    rsi,r15
    0x2208ddb: call   1fa1c50 <GameCore::Definition::RandomEvent_Damage::SetCoastalLowlandPercentage(GameCore::Optional<int> const&)@plt>
    0x2208de0: mov    rax,QWORD PTR [rbx]
    0x2208de3: mov    esi,0x2
    0x2208de8: mov    rdi,rbx
    0x2208deb: call   QWORD PTR [rax+0xe8]
    0x2208df1: mov    rdi,r14
    0x2208df4: mov    rsi,rax
    0x2208df7: call   1fad760 <GameCore::Definition::RandomEvent_Damage::SetDamageType(char const*)@plt>
    0x2208dfc: mov    rax,QWORD PTR [rbx]
    0x2208dff: mov    esi,0x3
    0x2208e04: mov    rdi,rbx
    0x2208e07: call   QWORD PTR [rax+0xf8]
    0x2208e0d: mov    rdi,r14
    0x2208e10: mov    esi,eax
    0x2208e12: call   1e42310 <GameCore::Definition::RandomEvent_Damage::SetExtraRangePercentage(int)@plt>
    0x2208e17: mov    rax,QWORD PTR [rbx]
    0x2208e1a: mov    esi,0x4
    0x2208e1f: mov    rdi,rbx
    0x2208e22: call   QWORD PTR [rax+0xf8]
    0x2208e28: mov    rdi,r14
    0x2208e2b: mov    esi,eax
    0x2208e2d: call   1f83e90 <GameCore::Definition::RandomEvent_Damage::SetFalloutDuration(int)@plt>
    0x2208e32: mov    rax,QWORD PTR [rbx]
    0x2208e35: mov    esi,0x5
    0x2208e3a: mov    rdi,rbx
    0x2208e3d: call   QWORD PTR [rax+0xf8]
    0x2208e43: mov    rdi,r14
    0x2208e46: mov    esi,eax
    0x2208e48: call   1f72e40 <GameCore::Definition::RandomEvent_Damage::SetMaxHP(int)@plt>
    0x2208e4d: mov    rax,QWORD PTR [rbx]
    0x2208e50: mov    esi,0x6
    0x2208e55: mov    rdi,rbx
    0x2208e58: call   QWORD PTR [rax+0xd0]
    0x2208e5e: cmp    eax,0x5
    0x2208e61: jne    2208e7d
    0x2208e63: mov    QWORD PTR [rsp],0x0
    0x2208e6b: lea    r15,[rsp+0x8]
    0x2208e70: mov    rsi,rsp
    0x2208e73: mov    rdi,r15
    0x2208e76: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x2208e7b: jmp    2208ea1
    0x2208e7d: mov    rax,QWORD PTR [rbx]
    0x2208e80: mov    esi,0x6
    0x2208e85: mov    rdi,rbx
    0x2208e88: call   QWORD PTR [rax+0xf8]
    0x2208e8e: mov    DWORD PTR [rsp],eax
    0x2208e91: lea    r15,[rsp+0x8]
    0x2208e96: mov    rsi,rsp
    0x2208e99: mov    rdi,r15
    0x2208e9c: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x2208ea1: mov    rdi,r14
    0x2208ea4: mov    rsi,r15
    0x2208ea7: call   1eef870 <GameCore::Definition::RandomEvent_Damage::SetMaxTurn(GameCore::Optional<int> const&)@plt>
    0x2208eac: mov    rax,QWORD PTR [rbx]
    0x2208eaf: mov    esi,0x7
    0x2208eb4: mov    rdi,rbx
    0x2208eb7: call   QWORD PTR [rax+0xf8]
    0x2208ebd: mov    rdi,r14
    0x2208ec0: mov    esi,eax
    0x2208ec2: call   1eb4380 <GameCore::Definition::RandomEvent_Damage::SetMinHP(int)@plt>
    0x2208ec7: mov    rax,QWORD PTR [rbx]
    0x2208eca: mov    esi,0x8
    0x2208ecf: mov    rdi,rbx
    0x2208ed2: call   QWORD PTR [rax+0xd0]
    0x2208ed8: cmp    eax,0x5
    0x2208edb: jne    2208ef7
    0x2208edd: mov    QWORD PTR [rsp],0x0
    0x2208ee5: lea    r15,[rsp+0x8]
    0x2208eea: mov    rsi,rsp
    0x2208eed: mov    rdi,r15
    0x2208ef0: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x2208ef5: jmp    2208f1b
    0x2208ef7: mov    rax,QWORD PTR [rbx]
    0x2208efa: mov    esi,0x8
    0x2208eff: mov    rdi,rbx
    0x2208f02: call   QWORD PTR [rax+0xf8]
    0x2208f08: mov    DWORD PTR [rsp],eax
    0x2208f0b: lea    r15,[rsp+0x8]
    0x2208f10: mov    rsi,rsp
    0x2208f13: mov    rdi,r15
    0x2208f16: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x2208f1b: mov    rdi,r14
    0x2208f1e: mov    rsi,r15
    0x2208f21: call   1eef860 <GameCore::Definition::RandomEvent_Damage::SetMinTurn(GameCore::Optional<int> const&)@plt>
    0x2208f26: mov    rax,QWORD PTR [rbx]
    0x2208f29: mov    esi,0x9
    0x2208f2e: mov    rdi,rbx
    0x2208f31: call   QWORD PTR [rax+0xf8]
    0x2208f37: mov    rdi,r14
    0x2208f3a: mov    esi,eax
    0x2208f3c: call   1ed1370 <GameCore::Definition::RandomEvent_Damage::SetPercentage(int)@plt>
    0x2208f41: mov    rax,QWORD PTR [rbx]
    0x2208f44: mov    esi,0xa
    0x2208f49: mov    rdi,rbx
    0x2208f4c: call   QWORD PTR [rax+0xe8]
    0x2208f52: mov    rdi,r14
    0x2208f55: mov    rsi,rax
    0x2208f58: call   1f7f8e0 <GameCore::Definition::RandomEvent_Damage::SetRandomEventType(char const*)@plt>
    0x2208f5d: mov    rax,r14
    0x2208f60: add    rsp,0x10
    0x2208f64: pop    rbx
    0x2208f65: pop    r14
    0x2208f67: pop    r15
    0x2208f69: ret
    0x2208f6a: mov    rbx,rax
    0x2208f6d: mov    rdi,r14
    0x2208f70: call   1e79f60 <operator delete(void*)@plt>
    0x2208f75: mov    rdi,rbx
    0x2208f78: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2208d20";
}
// XP2 pending 0x2208f80
const char * GameCore::Definition::RandomEvent_DamageCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2208f80: lea    rax,[rip+0xc36ed5]        # 2e3fe5c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa23c>
    0x2208f87: ret
    */
    throw "TODO: reconstruct 0x2208f80";
}
// XP2 pending 0x2208f90
const char * GameCore::Definition::RandomEvent_DamageCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2208f90: lea    rax,[rip+0xc36eee]        # 2e3fe85 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa265>
    0x2208f97: ret
    */
    throw "TODO: reconstruct 0x2208f90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_DamageRandomEventReferencePropertyBuilder
// XP2 pending 0x229d9a0
const char * GameCore::Definition::RandomEvent_DamageRandomEventReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229d9a0: lea    rax,[rip+0xbb6653]        # 2e53ffa <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1e3da>
    0x229d9a7: ret
    */
    throw "TODO: reconstruct 0x229d9a0";
}
// XP2 pending 0x229da20
void GameCore::Definition::RandomEvent_DamageRandomEventReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomEvent_Damage * randomEvent_Damage, const GameCore::Definition::RandomEvent * randomEventReference) {
    /* XP2 assembly
    0x229da20: jmp    1ed36d0 <GameCore::Definition::RandomEvent_Damage::SetRandomEventReference(GameCore::Definition::RandomEvent const*)@plt>
    */
    throw "TODO: reconstruct 0x229da20";
}
#endif // XP2 scaffold
