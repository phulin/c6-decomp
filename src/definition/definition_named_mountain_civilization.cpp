
#if 0 // XP2 scaffold
// GameCore::Definition::NamedMountainCivilization
// XP2 pending 0x22401c0
GameCore::Definition::NamedMountainCivilization::NamedMountainCivilization() {
    /* XP2 assembly
    0x22401c0: push   r15
    0x22401c2: push   r14
    0x22401c4: push   rbx
    0x22401c5: mov    rbx,rdi
    0x22401c8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22401cd: mov    rax,QWORD PTR [rip+0x18c647c]        # 3b06650 <vtable for GameCore::Definition::NamedMountainCivilization+0xe02e8>
    0x22401d4: add    rax,0x10
    0x22401d8: mov    QWORD PTR [rbx],rax
    0x22401db: lea    r14,[rbx+0x18]
    0x22401df: mov    rdi,r14
    0x22401e2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22401e7: lea    rdi,[rbx+0x20]
    0x22401eb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22401f0: pop    rbx
    0x22401f1: pop    r14
    0x22401f3: pop    r15
    0x22401f5: ret
    0x22401f6: mov    r15,rax
    0x22401f9: mov    rdi,r14
    0x22401fc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2240201: jmp    2240206
    0x2240203: mov    r15,rax
    0x2240206: mov    rdi,rbx
    0x2240209: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x224020e: mov    rdi,r15
    0x2240211: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22401c0";
}
// XP2 pending 0x227e3e0
GameCore::Definition::NamedMountainCivilization::~NamedMountainCivilization() {
    /* XP2 assembly
    0x227e3e0: push   rbx
    0x227e3e1: mov    rbx,rdi
    0x227e3e4: mov    rax,QWORD PTR [rip+0x1888265]        # 3b06650 <vtable for GameCore::Definition::NamedMountainCivilization+0xe02e8>
    0x227e3eb: add    rax,0x10
    0x227e3ef: mov    QWORD PTR [rbx],rax
    0x227e3f2: lea    rdi,[rbx+0x20]
    0x227e3f6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e3fb: lea    rdi,[rbx+0x18]
    0x227e3ff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e404: mov    rdi,rbx
    0x227e407: pop    rbx
    0x227e408: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227e3e0";
}
// XP2 pending 0x227e410
GameCore::Definition::NamedMountainCivilization::~NamedMountainCivilization() {
    /* XP2 assembly
    0x227e410: push   rbx
    0x227e411: mov    rbx,rdi
    0x227e414: call   1e01620 <GameCore::Definition::NamedMountainCivilization::~NamedMountainCivilization()@plt>
    0x227e419: mov    rdi,rbx
    0x227e41c: pop    rbx
    0x227e41d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227e410";
}
// XP2 pending 0x229a1a0
int32 GameCore::Definition::NamedMountainCivilization::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229a1a0: mov    eax,DWORD PTR [rdi+0x10]
    0x229a1a3: ret
    */
    throw "TODO: reconstruct 0x229a1a0";
}
// XP2 pending 0x2240220
void GameCore::Definition::NamedMountainCivilization::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2240220: mov    DWORD PTR [rdi+0x10],esi
    0x2240223: ret
    */
    throw "TODO: reconstruct 0x2240220";
}
// XP2 pending 0x22eacc0
void GameCore::Definition::NamedMountainCivilization::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22eacc0: mov    DWORD PTR [rdi+0x14],esi
    0x22eacc3: ret
    */
    throw "TODO: reconstruct 0x22eacc0";
}
// XP2 pending 0x2203d20
void GameCore::Definition::NamedMountainCivilization::SetCivilizationType(const char * civilizationType) {
    /* XP2 assembly
    0x2203d20: add    rdi,0x18
    0x2203d24: test   rsi,rsi
    0x2203d27: je     2203d2e
    0x2203d29: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2203d2e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2203d20";
}
// XP2 pending 0x2203d40
void GameCore::Definition::NamedMountainCivilization::SetNamedMountainType(const char * namedMountainType) {
    /* XP2 assembly
    0x2203d40: add    rdi,0x20
    0x2203d44: test   rsi,rsi
    0x2203d47: je     2203d4e
    0x2203d49: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2203d4e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2203d40";
}
// XP2 pending 0x229a210
void GameCore::Definition::NamedMountainCivilization::SetNamedMountainReference(const GameCore::Definition::NamedMountain * namedMountainReference) {
    /* XP2 assembly
    0x229a210: mov    QWORD PTR [rdi+0x28],rsi
    0x229a214: ret
    */
    throw "TODO: reconstruct 0x229a210";
}
// XP2 pending 0x231d1d0
void GameCore::Definition::NamedMountainCivilization::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d1d0: ret
    */
    throw "TODO: reconstruct 0x231d1d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedMountainCivilizationCollectionBuilder
// XP2 pending 0x2203d60
GameCore::Definition::NamedMountainCivilization * GameCore::Definition::NamedMountainCivilizationCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2203d60: push   r14
    0x2203d62: push   rbx
    0x2203d63: push   rax
    0x2203d64: mov    r14,rdi
    0x2203d67: mov    edi,0x30
    0x2203d6c: call   1e72570 <operator new(unsigned long)@plt>
    0x2203d71: mov    rbx,rax
    0x2203d74: xorps  xmm0,xmm0
    0x2203d77: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2203d7b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2203d7f: movaps XMMWORD PTR [rbx],xmm0
    0x2203d82: mov    rdi,rbx
    0x2203d85: call   1e72360 <GameCore::Definition::NamedMountainCivilization::NamedMountainCivilization()@plt>
    0x2203d8a: mov    rax,QWORD PTR [r14]
    0x2203d8d: xor    esi,esi
    0x2203d8f: mov    rdi,r14
    0x2203d92: call   QWORD PTR [rax+0xf8]
    0x2203d98: mov    rdi,rbx
    0x2203d9b: mov    esi,eax
    0x2203d9d: call   1e78e60 <GameCore::Definition::NamedMountainCivilization::SetDatabaseRowId(int)@plt>
    0x2203da2: mov    rax,QWORD PTR [r14]
    0x2203da5: mov    esi,0x1
    0x2203daa: mov    rdi,r14
    0x2203dad: call   QWORD PTR [rax+0xe8]
    0x2203db3: mov    rdi,rbx
    0x2203db6: mov    rsi,rax
    0x2203db9: call   1faa460 <GameCore::Definition::NamedMountainCivilization::SetCivilizationType(char const*)@plt>
    0x2203dbe: mov    rax,QWORD PTR [r14]
    0x2203dc1: mov    esi,0x2
    0x2203dc6: mov    rdi,r14
    0x2203dc9: call   QWORD PTR [rax+0xe8]
    0x2203dcf: mov    rdi,rbx
    0x2203dd2: mov    rsi,rax
    0x2203dd5: call   1f69f80 <GameCore::Definition::NamedMountainCivilization::SetNamedMountainType(char const*)@plt>
    0x2203dda: mov    rax,rbx
    0x2203ddd: add    rsp,0x8
    0x2203de1: pop    rbx
    0x2203de2: pop    r14
    0x2203de4: ret
    0x2203de5: mov    r14,rax
    0x2203de8: mov    rdi,rbx
    0x2203deb: call   1e79f60 <operator delete(void*)@plt>
    0x2203df0: mov    rdi,r14
    0x2203df3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2203d60";
}
// XP2 pending 0x2203e00
const char * GameCore::Definition::NamedMountainCivilizationCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2203e00: lea    rax,[rip+0xc3a910]        # 2e3e717 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8af7>
    0x2203e07: ret
    */
    throw "TODO: reconstruct 0x2203e00";
}
// XP2 pending 0x2203e10
const char * GameCore::Definition::NamedMountainCivilizationCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2203e10: lea    rax,[rip+0xc3a930]        # 2e3e747 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8b27>
    0x2203e17: ret
    */
    throw "TODO: reconstruct 0x2203e10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedMountainCivilizationNamedMountainReferencePropertyBuilder
// XP2 pending 0x229a170
const char * GameCore::Definition::NamedMountainCivilizationNamedMountainReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229a170: lea    rax,[rip+0xbb7811]        # 2e51988 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1bd68>
    0x229a177: ret
    */
    throw "TODO: reconstruct 0x229a170";
}
// XP2 pending 0x229a200
void GameCore::Definition::NamedMountainCivilizationNamedMountainReferencePropertyBuilder::AssignProperty(GameCore::Definition::NamedMountainCivilization * namedMountainCivilization, const GameCore::Definition::NamedMountain * namedMountainReference) {
    /* XP2 assembly
    0x229a200: jmp    1f46b80 <GameCore::Definition::NamedMountainCivilization::SetNamedMountainReference(GameCore::Definition::NamedMountain const*)@plt>
    */
    throw "TODO: reconstruct 0x229a200";
}
#endif // XP2 scaffold
