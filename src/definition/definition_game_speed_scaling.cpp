
#if 0 // XP2 scaffold
// GameCore::Definition::GameSpeed_Scaling
// XP2 pending 0x2235450
GameCore::Definition::GameSpeed_Scaling::GameSpeed_Scaling() {
    /* XP2 assembly
    0x2235450: push   r15
    0x2235452: push   r14
    0x2235454: push   r12
    0x2235456: push   rbx
    0x2235457: push   rax
    0x2235458: mov    rbx,rdi
    0x223545b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2235460: mov    rax,QWORD PTR [rip+0x18ec3c9]        # 3b21830 <vtable for GameCore::Definition::GameSpeed_Scaling+0xfc788>
    0x2235467: add    rax,0x10
    0x223546b: mov    QWORD PTR [rbx],rax
    0x223546e: lea    r14,[rbx+0x28]
    0x2235472: mov    rdi,r14
    0x2235475: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223547a: lea    r12,[rbx+0x30]
    0x223547e: mov    rdi,r12
    0x2235481: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2235486: lea    rdi,[rbx+0x38]
    0x223548a: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223548f: add    rbx,0x40
    0x2235493: mov    rdi,rbx
    0x2235496: add    rsp,0x8
    0x223549a: pop    rbx
    0x223549b: pop    r12
    0x223549d: pop    r14
    0x223549f: pop    r15
    0x22354a1: jmp    1f3f6c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Duration>::DefinitionReferenceCollection()@plt>
    0x22354a6: mov    r15,rax
    0x22354a9: mov    rdi,r12
    0x22354ac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22354b1: jmp    22354b6
    0x22354b3: mov    r15,rax
    0x22354b6: mov    rdi,r14
    0x22354b9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22354be: jmp    22354c3
    0x22354c0: mov    r15,rax
    0x22354c3: mov    rdi,rbx
    0x22354c6: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22354cb: mov    rdi,r15
    0x22354ce: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2235450";
}
// XP2 pending 0x227c230
GameCore::Definition::GameSpeed_Scaling::~GameSpeed_Scaling() {
    /* XP2 assembly
    0x227c230: push   rbx
    0x227c231: mov    rbx,rdi
    0x227c234: mov    rax,QWORD PTR [rip+0x18a55f5]        # 3b21830 <vtable for GameCore::Definition::GameSpeed_Scaling+0xfc788>
    0x227c23b: add    rax,0x10
    0x227c23f: mov    QWORD PTR [rbx],rax
    0x227c242: lea    rdi,[rbx+0x40]
    0x227c246: call   1f8a760 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Duration>::~DefinitionReferenceCollection()@plt>
    0x227c24b: lea    rdi,[rbx+0x38]
    0x227c24f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c254: lea    rdi,[rbx+0x30]
    0x227c258: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c25d: lea    rdi,[rbx+0x28]
    0x227c261: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c266: mov    rdi,rbx
    0x227c269: pop    rbx
    0x227c26a: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227c230";
}
// XP2 pending 0x227c270
GameCore::Definition::GameSpeed_Scaling::~GameSpeed_Scaling() {
    /* XP2 assembly
    0x227c270: push   rbx
    0x227c271: mov    rbx,rdi
    0x227c274: call   1ec5a40 <GameCore::Definition::GameSpeed_Scaling::~GameSpeed_Scaling()@plt>
    0x227c279: mov    rdi,rbx
    0x227c27c: pop    rbx
    0x227c27d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227c270";
}
// XP2 pending 0x2293b20
int32 GameCore::Definition::GameSpeed_Scaling::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2293b20: mov    eax,DWORD PTR [rdi+0x10]
    0x2293b23: ret
    */
    throw "TODO: reconstruct 0x2293b20";
}
// XP2 pending 0x22354e0
void GameCore::Definition::GameSpeed_Scaling::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22354e0: mov    DWORD PTR [rdi+0x10],esi
    0x22354e3: ret
    */
    throw "TODO: reconstruct 0x22354e0";
}
// XP2 pending 0x22ce8e0
void GameCore::Definition::GameSpeed_Scaling::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22ce8e0: mov    DWORD PTR [rdi+0x14],esi
    0x22ce8e3: ret
    */
    throw "TODO: reconstruct 0x22ce8e0";
}
// XP2 pending 0x22cee10
uint32 GameCore::Definition::GameSpeed_Scaling::GetTypeHash() const {
    /* XP2 assembly
    0x22cee10: mov    eax,DWORD PTR [rdi+0x18]
    0x22cee13: ret
    */
    throw "TODO: reconstruct 0x22cee10";
}
// XP2 pending 0x231c180
const char * GameCore::Definition::GameSpeed_Scaling::GetTypeName() const {
    /* XP2 assembly
    0x231c180: add    rdi,0x28
    0x231c184: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231c180";
}
// XP2 pending 0x22354f0
void GameCore::Definition::GameSpeed_Scaling::SetDefaultCostMultiplier(int32 defaultCostMultiplier) {
    /* XP2 assembly
    0x22354f0: mov    DWORD PTR [rdi+0x20],esi
    0x22354f3: ret
    */
    throw "TODO: reconstruct 0x22354f0";
}
// XP2 pending 0x21f9e20
void GameCore::Definition::GameSpeed_Scaling::SetGameSpeedScalingType(const char * gameSpeedScalingType) {
    /* XP2 assembly
    0x21f9e20: push   r14
    0x21f9e22: push   rbx
    0x21f9e23: push   rax
    0x21f9e24: mov    rbx,rsi
    0x21f9e27: mov    r14,rdi
    0x21f9e2a: lea    rdi,[r14+0x28]
    0x21f9e2e: test   rbx,rbx
    0x21f9e31: je     21f9e45
    0x21f9e33: mov    rsi,rbx
    0x21f9e36: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f9e3b: mov    rdi,rbx
    0x21f9e3e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f9e43: jmp    21f9e4c
    0x21f9e45: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f9e4a: xor    eax,eax
    0x21f9e4c: mov    DWORD PTR [r14+0x18],eax
    0x21f9e50: add    rsp,0x8
    0x21f9e54: pop    rbx
    0x21f9e55: pop    r14
    0x21f9e57: ret
    */
    throw "TODO: reconstruct 0x21f9e20";
}
// XP2 pending 0x21f9e60
void GameCore::Definition::GameSpeed_Scaling::SetGameSpeedType(const char * gameSpeedType) {
    /* XP2 assembly
    0x21f9e60: add    rdi,0x30
    0x21f9e64: test   rsi,rsi
    0x21f9e67: je     21f9e6e
    0x21f9e69: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f9e6e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f9e60";
}
// XP2 pending 0x21f9e80
void GameCore::Definition::GameSpeed_Scaling::SetScalingType(const char * scalingType) {
    /* XP2 assembly
    0x21f9e80: push   r14
    0x21f9e82: push   rbx
    0x21f9e83: push   rax
    0x21f9e84: mov    rbx,rsi
    0x21f9e87: mov    r14,rdi
    0x21f9e8a: lea    rdi,[r14+0x38]
    0x21f9e8e: test   rbx,rbx
    0x21f9e91: je     21f9ea5
    0x21f9e93: mov    rsi,rbx
    0x21f9e96: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f9e9b: mov    rdi,rbx
    0x21f9e9e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f9ea3: jmp    21f9eac
    0x21f9ea5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f9eaa: xor    eax,eax
    0x21f9eac: mov    DWORD PTR [r14+0x1c],eax
    0x21f9eb0: add    rsp,0x8
    0x21f9eb4: pop    rbx
    0x21f9eb5: pop    r14
    0x21f9eb7: ret
    */
    throw "TODO: reconstruct 0x21f9e80";
}
// XP2 pending 0x2294480
void GameCore::Definition::GameSpeed_Scaling::SetGameSpeedDurationCollection(GameCore::Definition::GameSpeed_DurationReferenceCollection && gameSpeedDurationCollection) {
    /* XP2 assembly
    0x2294480: add    rdi,0x40
    0x2294484: jmp    1f86440 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Duration>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Duration>&&)@plt>
    */
    throw "TODO: reconstruct 0x2294480";
}
// XP2 pending 0x231c150
void GameCore::Definition::GameSpeed_Scaling::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c150: push   r14
    0x231c152: push   rbx
    0x231c153: push   rax
    0x231c154: mov    r14,rsi
    0x231c157: mov    rbx,rdi
    0x231c15a: call   1e48750 <GameCore::Definition::GameSpeed_Scaling::GetTypeName() const@plt>
    0x231c15f: mov    rdi,rbx
    0x231c162: mov    rsi,r14
    0x231c165: mov    rdx,rax
    0x231c168: add    rsp,0x8
    0x231c16c: pop    rbx
    0x231c16d: pop    r14
    0x231c16f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231c150";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GameSpeed_ScalingCollectionBuilder
// XP2 pending 0x21f9ec0
GameCore::Definition::GameSpeed_Scaling * GameCore::Definition::GameSpeed_ScalingCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f9ec0: push   r14
    0x21f9ec2: push   rbx
    0x21f9ec3: push   rax
    0x21f9ec4: mov    r14,rdi
    0x21f9ec7: mov    edi,0x58
    0x21f9ecc: call   1e72570 <operator new(unsigned long)@plt>
    0x21f9ed1: mov    rbx,rax
    0x21f9ed4: xorps  xmm0,xmm0
    0x21f9ed7: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x21f9edb: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21f9edf: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f9ee3: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f9ee7: movaps XMMWORD PTR [rbx],xmm0
    0x21f9eea: mov    QWORD PTR [rbx+0x50],0x0
    0x21f9ef2: mov    rdi,rbx
    0x21f9ef5: call   1f65aa0 <GameCore::Definition::GameSpeed_Scaling::GameSpeed_Scaling()@plt>
    0x21f9efa: mov    rax,QWORD PTR [r14]
    0x21f9efd: xor    esi,esi
    0x21f9eff: mov    rdi,r14
    0x21f9f02: call   QWORD PTR [rax+0xf8]
    0x21f9f08: mov    rdi,rbx
    0x21f9f0b: mov    esi,eax
    0x21f9f0d: call   1e3ce40 <GameCore::Definition::GameSpeed_Scaling::SetDatabaseRowId(int)@plt>
    0x21f9f12: mov    rax,QWORD PTR [r14]
    0x21f9f15: mov    esi,0x1
    0x21f9f1a: mov    rdi,r14
    0x21f9f1d: call   QWORD PTR [rax+0xf8]
    0x21f9f23: mov    rdi,rbx
    0x21f9f26: mov    esi,eax
    0x21f9f28: call   1eace40 <GameCore::Definition::GameSpeed_Scaling::SetDefaultCostMultiplier(int)@plt>
    0x21f9f2d: mov    rax,QWORD PTR [r14]
    0x21f9f30: mov    esi,0x2
    0x21f9f35: mov    rdi,r14
    0x21f9f38: call   QWORD PTR [rax+0xe8]
    0x21f9f3e: mov    rdi,rbx
    0x21f9f41: mov    rsi,rax
    0x21f9f44: call   1e92b70 <GameCore::Definition::GameSpeed_Scaling::SetGameSpeedScalingType(char const*)@plt>
    0x21f9f49: mov    rax,QWORD PTR [r14]
    0x21f9f4c: mov    esi,0x3
    0x21f9f51: mov    rdi,r14
    0x21f9f54: call   QWORD PTR [rax+0xe8]
    0x21f9f5a: mov    rdi,rbx
    0x21f9f5d: mov    rsi,rax
    0x21f9f60: call   1f8a020 <GameCore::Definition::GameSpeed_Scaling::SetGameSpeedType(char const*)@plt>
    0x21f9f65: mov    rax,QWORD PTR [r14]
    0x21f9f68: mov    esi,0x4
    0x21f9f6d: mov    rdi,r14
    0x21f9f70: call   QWORD PTR [rax+0xe8]
    0x21f9f76: mov    rdi,rbx
    0x21f9f79: mov    rsi,rax
    0x21f9f7c: call   1e2e390 <GameCore::Definition::GameSpeed_Scaling::SetScalingType(char const*)@plt>
    0x21f9f81: mov    rax,rbx
    0x21f9f84: add    rsp,0x8
    0x21f9f88: pop    rbx
    0x21f9f89: pop    r14
    0x21f9f8b: ret
    0x21f9f8c: mov    r14,rax
    0x21f9f8f: mov    rdi,rbx
    0x21f9f92: call   1e79f60 <operator delete(void*)@plt>
    0x21f9f97: mov    rdi,r14
    0x21f9f9a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f9ec0";
}
// XP2 pending 0x21f9fa0
const char * GameCore::Definition::GameSpeed_ScalingCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f9fa0: lea    rax,[rip+0xc41319]        # 2e3b2c0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x56a0>
    0x21f9fa7: ret
    */
    throw "TODO: reconstruct 0x21f9fa0";
}
// XP2 pending 0x21f9fb0
const char * GameCore::Definition::GameSpeed_ScalingCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f9fb0: lea    rax,[rip+0xc41331]        # 2e3b2e8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x56c8>
    0x21f9fb7: ret
    */
    throw "TODO: reconstruct 0x21f9fb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder
// XP2 pending 0x2294180
const char * GameCore::Definition::GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2294180: lea    rax,[rip+0xbb8bf5]        # 2e4cd7c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1715c>
    0x2294187: ret
    */
    throw "TODO: reconstruct 0x2294180";
}
// XP2 pending 0x2294230
void GameCore::Definition::GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder::AssignProperty(GameCore::Definition::GameSpeed_Scaling * gameSpeed_Scaling, GameCore::Definition::GameSpeed_DurationReferenceCollection && gameSpeedDurationCollection) {
    /* XP2 assembly
    0x2294230: jmp    1f10c40 <GameCore::Definition::GameSpeed_Scaling::SetGameSpeedDurationCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Duration>&&)@plt>
    */
    throw "TODO: reconstruct 0x2294230";
}
#endif // XP2 scaffold
