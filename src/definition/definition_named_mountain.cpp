
#if 0 // XP2 scaffold
// GameCore::Definition::NamedMountain
// XP2 pending 0x2240010
GameCore::Definition::NamedMountain::NamedMountain() {
    /* XP2 assembly
    0x2240010: push   r15
    0x2240012: push   r14
    0x2240014: push   rbx
    0x2240015: mov    rbx,rdi
    0x2240018: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x224001d: mov    rax,QWORD PTR [rip+0x18d7fec]        # 3b18010 <vtable for GameCore::Definition::NamedMountain+0xf1ce8>
    0x2240024: add    rax,0x10
    0x2240028: mov    QWORD PTR [rbx],rax
    0x224002b: lea    r14,[rbx+0x20]
    0x224002f: mov    rdi,r14
    0x2240032: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240037: lea    rdi,[rbx+0x28]
    0x224003b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240040: add    rbx,0x30
    0x2240044: mov    rdi,rbx
    0x2240047: pop    rbx
    0x2240048: pop    r14
    0x224004a: pop    r15
    0x224004c: jmp    1e71a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::DefinitionReferenceCollection()@plt>
    0x2240051: mov    r15,rax
    0x2240054: mov    rdi,r14
    0x2240057: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x224005c: jmp    2240061
    0x224005e: mov    r15,rax
    0x2240061: mov    rdi,rbx
    0x2240064: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2240069: mov    rdi,r15
    0x224006c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2240010";
}
// XP2 pending 0x227e380
GameCore::Definition::NamedMountain::~NamedMountain() {
    /* XP2 assembly
    0x227e380: push   rbx
    0x227e381: mov    rbx,rdi
    0x227e384: mov    rax,QWORD PTR [rip+0x1899c85]        # 3b18010 <vtable for GameCore::Definition::NamedMountain+0xf1ce8>
    0x227e38b: add    rax,0x10
    0x227e38f: mov    QWORD PTR [rbx],rax
    0x227e392: lea    rdi,[rbx+0x30]
    0x227e396: call   1eb4a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::~DefinitionReferenceCollection()@plt>
    0x227e39b: lea    rdi,[rbx+0x28]
    0x227e39f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e3a4: lea    rdi,[rbx+0x20]
    0x227e3a8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e3ad: mov    rdi,rbx
    0x227e3b0: pop    rbx
    0x227e3b1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227e380";
}
// XP2 pending 0x227e3c0
GameCore::Definition::NamedMountain::~NamedMountain() {
    /* XP2 assembly
    0x227e3c0: push   rbx
    0x227e3c1: mov    rbx,rdi
    0x227e3c4: call   1e0c2c0 <GameCore::Definition::NamedMountain::~NamedMountain()@plt>
    0x227e3c9: mov    rdi,rbx
    0x227e3cc: pop    rbx
    0x227e3cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227e3c0";
}
// XP2 pending 0x229a140
int32 GameCore::Definition::NamedMountain::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229a140: mov    eax,DWORD PTR [rdi+0x10]
    0x229a143: ret
    */
    throw "TODO: reconstruct 0x229a140";
}
// XP2 pending 0x2240080
void GameCore::Definition::NamedMountain::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2240080: mov    DWORD PTR [rdi+0x10],esi
    0x2240083: ret
    */
    throw "TODO: reconstruct 0x2240080";
}
// XP2 pending 0x22ea4b0
void GameCore::Definition::NamedMountain::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22ea4b0: mov    DWORD PTR [rdi+0x14],esi
    0x22ea4b3: ret
    */
    throw "TODO: reconstruct 0x22ea4b0";
}
// XP2 pending 0x231d1c0
const char * GameCore::Definition::NamedMountain::GetTypeName() const {
    /* XP2 assembly
    0x231d1c0: add    rdi,0x28
    0x231d1c4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231d1c0";
}
// XP2 pending 0x2203be0
void GameCore::Definition::NamedMountain::SetName(const char * name) {
    /* XP2 assembly
    0x2203be0: add    rdi,0x20
    0x2203be4: test   rsi,rsi
    0x2203be7: je     2203bee
    0x2203be9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2203bee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2203be0";
}
// XP2 pending 0x2203c00
void GameCore::Definition::NamedMountain::SetNamedMountainType(const char * namedMountainType) {
    /* XP2 assembly
    0x2203c00: push   r14
    0x2203c02: push   rbx
    0x2203c03: push   rax
    0x2203c04: mov    rbx,rsi
    0x2203c07: mov    r14,rdi
    0x2203c0a: lea    rdi,[r14+0x28]
    0x2203c0e: test   rbx,rbx
    0x2203c11: je     2203c25
    0x2203c13: mov    rsi,rbx
    0x2203c16: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2203c1b: mov    rdi,rbx
    0x2203c1e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2203c23: jmp    2203c2c
    0x2203c25: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2203c2a: xor    eax,eax
    0x2203c2c: mov    DWORD PTR [r14+0x18],eax
    0x2203c30: add    rsp,0x8
    0x2203c34: pop    rbx
    0x2203c35: pop    r14
    0x2203c37: ret
    */
    throw "TODO: reconstruct 0x2203c00";
}
// XP2 pending 0x229a160
void GameCore::Definition::NamedMountain::SetMountainCivilizations(GameCore::Definition::CivilizationReferenceCollection && mountainCivilizations) {
    /* XP2 assembly
    0x229a160: add    rdi,0x30
    0x229a164: jmp    1ee3520 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>&&)@plt>
    */
    throw "TODO: reconstruct 0x229a160";
}
// XP2 pending 0x231d190
void GameCore::Definition::NamedMountain::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d190: push   r14
    0x231d192: push   rbx
    0x231d193: push   rax
    0x231d194: mov    r14,rsi
    0x231d197: mov    rbx,rdi
    0x231d19a: call   1e1f180 <GameCore::Definition::NamedMountain::GetTypeName() const@plt>
    0x231d19f: mov    rdi,rbx
    0x231d1a2: mov    rsi,r14
    0x231d1a5: mov    rdx,rax
    0x231d1a8: add    rsp,0x8
    0x231d1ac: pop    rbx
    0x231d1ad: pop    r14
    0x231d1af: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231d190";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedMountainCollectionBuilder
// XP2 pending 0x2203c40
GameCore::Definition::NamedMountain * GameCore::Definition::NamedMountainCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2203c40: push   r14
    0x2203c42: push   rbx
    0x2203c43: push   rax
    0x2203c44: mov    r14,rdi
    0x2203c47: mov    edi,0x48
    0x2203c4c: call   1e72570 <operator new(unsigned long)@plt>
    0x2203c51: mov    rbx,rax
    0x2203c54: xorps  xmm0,xmm0
    0x2203c57: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x2203c5b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2203c5f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2203c63: movaps XMMWORD PTR [rbx],xmm0
    0x2203c66: mov    QWORD PTR [rbx+0x40],0x0
    0x2203c6e: mov    rdi,rbx
    0x2203c71: call   1ef6890 <GameCore::Definition::NamedMountain::NamedMountain()@plt>
    0x2203c76: mov    rax,QWORD PTR [r14]
    0x2203c79: xor    esi,esi
    0x2203c7b: mov    rdi,r14
    0x2203c7e: call   QWORD PTR [rax+0xf8]
    0x2203c84: mov    rdi,rbx
    0x2203c87: mov    esi,eax
    0x2203c89: call   1e569e0 <GameCore::Definition::NamedMountain::SetDatabaseRowId(int)@plt>
    0x2203c8e: mov    rax,QWORD PTR [r14]
    0x2203c91: mov    esi,0x1
    0x2203c96: mov    rdi,r14
    0x2203c99: call   QWORD PTR [rax+0xe8]
    0x2203c9f: mov    rdi,rbx
    0x2203ca2: mov    rsi,rax
    0x2203ca5: call   1f21bb0 <GameCore::Definition::NamedMountain::SetName(char const*)@plt>
    0x2203caa: mov    rax,QWORD PTR [r14]
    0x2203cad: mov    esi,0x2
    0x2203cb2: mov    rdi,r14
    0x2203cb5: call   QWORD PTR [rax+0xe8]
    0x2203cbb: mov    rdi,rbx
    0x2203cbe: mov    rsi,rax
    0x2203cc1: call   1e38f40 <GameCore::Definition::NamedMountain::SetNamedMountainType(char const*)@plt>
    0x2203cc6: mov    rax,rbx
    0x2203cc9: add    rsp,0x8
    0x2203ccd: pop    rbx
    0x2203cce: pop    r14
    0x2203cd0: ret
    0x2203cd1: mov    r14,rax
    0x2203cd4: mov    rdi,rbx
    0x2203cd7: call   1e79f60 <operator delete(void*)@plt>
    0x2203cdc: mov    rdi,r14
    0x2203cdf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2203c40";
}
// XP2 pending 0x2203cf0
const char * GameCore::Definition::NamedMountainCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2203cf0: lea    rax,[rip+0xc3a9b3]        # 2e3e6aa <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8a8a>
    0x2203cf7: ret
    */
    throw "TODO: reconstruct 0x2203cf0";
}
// XP2 pending 0x2203d00
const char * GameCore::Definition::NamedMountainCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2203d00: lea    rax,[rip+0xc3a9c7]        # 2e3e6ce <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8aae>
    0x2203d07: ret
    */
    throw "TODO: reconstruct 0x2203d00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedMountainMountainCivilizationsPropertyBuilder
// XP2 pending 0x229a110
const char * GameCore::Definition::NamedMountainMountainCivilizationsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229a110: lea    rax,[rip+0xbb7777]        # 2e5188e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1bc6e>
    0x229a117: ret
    */
    throw "TODO: reconstruct 0x229a110";
}
// XP2 pending 0x229a150
void GameCore::Definition::NamedMountainMountainCivilizationsPropertyBuilder::AssignProperty(GameCore::Definition::NamedMountain * namedMountain, GameCore::Definition::CivilizationReferenceCollection && mountainCivilizations) {
    /* XP2 assembly
    0x229a150: jmp    1e7cf30 <GameCore::Definition::NamedMountain::SetMountainCivilizations(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>&&)@plt>
    */
    throw "TODO: reconstruct 0x229a150";
}
#endif // XP2 scaffold
