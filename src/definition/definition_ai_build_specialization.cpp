
#if 0 // XP2 scaffold
// GameCore::Definition::AiBuildSpecialization
// XP2 pending 0x22211a0
GameCore::Definition::AiBuildSpecialization::AiBuildSpecialization() {
    /* XP2 assembly
    0x22211a0: push   r15
    0x22211a2: push   r14
    0x22211a4: push   r12
    0x22211a6: push   rbx
    0x22211a7: push   rax
    0x22211a8: mov    rbx,rdi
    0x22211ab: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22211b0: mov    rax,QWORD PTR [rip+0x18f7651]        # 3b18808 <vtable for GameCore::Definition::AiBuildSpecialization+0xf52e0>
    0x22211b7: add    rax,0x10
    0x22211bb: mov    QWORD PTR [rbx],rax
    0x22211be: lea    r14,[rbx+0x20]
    0x22211c2: mov    rdi,r14
    0x22211c5: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22211ca: lea    r12,[rbx+0x28]
    0x22211ce: mov    rdi,r12
    0x22211d1: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22211d6: lea    rdi,[rbx+0x30]
    0x22211da: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22211df: add    rsp,0x8
    0x22211e3: pop    rbx
    0x22211e4: pop    r12
    0x22211e6: pop    r14
    0x22211e8: pop    r15
    0x22211ea: ret
    0x22211eb: mov    r15,rax
    0x22211ee: mov    rdi,r12
    0x22211f1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22211f6: jmp    22211fb
    0x22211f8: mov    r15,rax
    0x22211fb: mov    rdi,r14
    0x22211fe: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2221203: jmp    2221208
    0x2221205: mov    r15,rax
    0x2221208: mov    rdi,rbx
    0x222120b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2221210: mov    rdi,r15
    0x2221213: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22211a0";
}
// XP2 pending 0x2278390
GameCore::Definition::AiBuildSpecialization::~AiBuildSpecialization() {
    /* XP2 assembly
    0x2278390: push   rbx
    0x2278391: mov    rbx,rdi
    0x2278394: mov    rax,QWORD PTR [rip+0x18a046d]        # 3b18808 <vtable for GameCore::Definition::AiBuildSpecialization+0xf52e0>
    0x227839b: add    rax,0x10
    0x227839f: mov    QWORD PTR [rbx],rax
    0x22783a2: lea    rdi,[rbx+0x30]
    0x22783a6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22783ab: lea    rdi,[rbx+0x28]
    0x22783af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22783b4: lea    rdi,[rbx+0x20]
    0x22783b8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22783bd: mov    rdi,rbx
    0x22783c0: pop    rbx
    0x22783c1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2278390";
}
// XP2 pending 0x22783d0
GameCore::Definition::AiBuildSpecialization::~AiBuildSpecialization() {
    /* XP2 assembly
    0x22783d0: push   rbx
    0x22783d1: mov    rbx,rdi
    0x22783d4: call   1e9adf0 <GameCore::Definition::AiBuildSpecialization::~AiBuildSpecialization()@plt>
    0x22783d9: mov    rdi,rbx
    0x22783dc: pop    rbx
    0x22783dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x22783d0";
}
// XP2 pending 0x210ad60
int32 GameCore::Definition::AiBuildSpecialization::GetDatabaseRowId() const {
    /* XP2 assembly
    0x210ad60: mov    eax,DWORD PTR [rdi+0x10]
    0x210ad63: ret
    */
    throw "TODO: reconstruct 0x210ad60";
}
// XP2 pending 0x2221220
void GameCore::Definition::AiBuildSpecialization::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2221220: mov    DWORD PTR [rdi+0x10],esi
    0x2221223: ret
    */
    throw "TODO: reconstruct 0x2221220";
}
// XP2 pending 0x210ad50
uint32 GameCore::Definition::AiBuildSpecialization::GetCollectionIndex() const {
    /* XP2 assembly
    0x210ad50: mov    eax,DWORD PTR [rdi+0x14]
    0x210ad53: ret
    */
    throw "TODO: reconstruct 0x210ad50";
}
// XP2 pending 0x22a8450
void GameCore::Definition::AiBuildSpecialization::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22a8450: mov    DWORD PTR [rdi+0x14],esi
    0x22a8453: ret
    */
    throw "TODO: reconstruct 0x22a8450";
}
// XP2 pending 0x21e8510
void GameCore::Definition::AiBuildSpecialization::SetBuildingYield(const char * buildingYield) {
    /* XP2 assembly
    0x21e8510: push   r14
    0x21e8512: push   rbx
    0x21e8513: push   rax
    0x21e8514: mov    rbx,rdi
    0x21e8517: test   rsi,rsi
    0x21e851a: je     21e8546
    0x21e851c: mov    r14,rsp
    0x21e851f: mov    rdi,r14
    0x21e8522: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e8527: add    rbx,0x30
    0x21e852b: mov    rdi,rbx
    0x21e852e: mov    rsi,r14
    0x21e8531: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21e8536: mov    rdi,rsp
    0x21e8539: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e853e: add    rsp,0x8
    0x21e8542: pop    rbx
    0x21e8543: pop    r14
    0x21e8545: ret
    0x21e8546: add    rbx,0x30
    0x21e854a: mov    rdi,rbx
    0x21e854d: add    rsp,0x8
    0x21e8551: pop    rbx
    0x21e8552: pop    r14
    0x21e8554: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21e8559: mov    rbx,rax
    0x21e855c: mov    rdi,rsp
    0x21e855f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e8564: mov    rdi,rbx
    0x21e8567: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e8510";
}
// XP2 pending 0x2221230
void GameCore::Definition::AiBuildSpecialization::SetIsIncludeDefense(bool includeDefense) {
    /* XP2 assembly
    0x2221230: mov    al,BYTE PTR [rdi+0x40]
    0x2221233: and    al,0xfe
    0x2221235: or     al,sil
    0x2221238: mov    BYTE PTR [rdi+0x40],al
    0x222123b: ret
    */
    throw "TODO: reconstruct 0x2221230";
}
// XP2 pending 0x2221240
void GameCore::Definition::AiBuildSpecialization::SetIsIncludeMilitaryUnits(bool includeMilitaryUnits) {
    /* XP2 assembly
    0x2221240: mov    al,BYTE PTR [rdi+0x40]
    0x2221243: add    sil,sil
    0x2221246: and    al,0xfd
    0x2221248: or     al,sil
    0x222124b: mov    BYTE PTR [rdi+0x40],al
    0x222124e: ret
    */
    throw "TODO: reconstruct 0x2221240";
}
// XP2 pending 0x2221250
void GameCore::Definition::AiBuildSpecialization::SetIsIncludePopulation(bool includePopulation) {
    /* XP2 assembly
    0x2221250: mov    al,BYTE PTR [rdi+0x40]
    0x2221253: shl    sil,0x2
    0x2221257: and    al,0xfb
    0x2221259: or     al,sil
    0x222125c: mov    BYTE PTR [rdi+0x40],al
    0x222125f: ret
    */
    throw "TODO: reconstruct 0x2221250";
}
// XP2 pending 0x2221260
void GameCore::Definition::AiBuildSpecialization::SetIsIncludeTradeUnits(bool includeTradeUnits) {
    /* XP2 assembly
    0x2221260: mov    al,BYTE PTR [rdi+0x40]
    0x2221263: shl    sil,0x3
    0x2221267: and    al,0xf7
    0x2221269: or     al,sil
    0x222126c: mov    BYTE PTR [rdi+0x40],al
    0x222126f: ret
    */
    throw "TODO: reconstruct 0x2221260";
}
// XP2 pending 0x21e8570
void GameCore::Definition::AiBuildSpecialization::SetPrioritizationYield(const char * prioritizationYield) {
    /* XP2 assembly
    0x21e8570: add    rdi,0x20
    0x21e8574: test   rsi,rsi
    0x21e8577: je     21e857e
    0x21e8579: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e857e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21e8570";
}
// XP2 pending 0x2221270
void GameCore::Definition::AiBuildSpecialization::SetPriorityOffset(int32 priorityOffset) {
    /* XP2 assembly
    0x2221270: mov    DWORD PTR [rdi+0x18],esi
    0x2221273: ret
    */
    throw "TODO: reconstruct 0x2221270";
}
// XP2 pending 0x21e8590
void GameCore::Definition::AiBuildSpecialization::SetSpecializationType(const char * specializationType) {
    /* XP2 assembly
    0x21e8590: add    rdi,0x28
    0x21e8594: test   rsi,rsi
    0x21e8597: je     21e859e
    0x21e8599: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e859e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21e8590";
}
// XP2 pending 0x2282e70
void GameCore::Definition::AiBuildSpecialization::SetPriorityReference(const GameCore::Definition::Yield * priorityReference) {
    /* XP2 assembly
    0x2282e70: mov    QWORD PTR [rdi+0x48],rsi
    0x2282e74: ret
    */
    throw "TODO: reconstruct 0x2282e70";
}
// XP2 pending 0x2282ea0
void GameCore::Definition::AiBuildSpecialization::SetYieldReference(const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x2282ea0: mov    QWORD PTR [rdi+0x50],rsi
    0x2282ea4: ret
    */
    throw "TODO: reconstruct 0x2282ea0";
}
// XP2 pending 0x231aa50
void GameCore::Definition::AiBuildSpecialization::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231aa50: ret
    */
    throw "TODO: reconstruct 0x231aa50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AiBuildSpecializationCollectionBuilder
// XP2 pending 0x21e85b0
GameCore::Definition::AiBuildSpecialization * GameCore::Definition::AiBuildSpecializationCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21e85b0: push   r14
    0x21e85b2: push   rbx
    0x21e85b3: push   rax
    0x21e85b4: mov    rbx,rdi
    0x21e85b7: mov    edi,0x58
    0x21e85bc: call   1e72570 <operator new(unsigned long)@plt>
    0x21e85c1: mov    r14,rax
    0x21e85c4: xorps  xmm0,xmm0
    0x21e85c7: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21e85cc: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21e85d1: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21e85d6: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21e85db: movaps XMMWORD PTR [r14],xmm0
    0x21e85df: mov    QWORD PTR [r14+0x50],0x0
    0x21e85e7: mov    rdi,r14
    0x21e85ea: call   1eadd80 <GameCore::Definition::AiBuildSpecialization::AiBuildSpecialization()@plt>
    0x21e85ef: mov    rax,QWORD PTR [rbx]
    0x21e85f2: xor    esi,esi
    0x21e85f4: mov    rdi,rbx
    0x21e85f7: call   QWORD PTR [rax+0xf8]
    0x21e85fd: mov    rdi,r14
    0x21e8600: mov    esi,eax
    0x21e8602: call   1facc80 <GameCore::Definition::AiBuildSpecialization::SetDatabaseRowId(int)@plt>
    0x21e8607: mov    rax,QWORD PTR [rbx]
    0x21e860a: mov    esi,0x1
    0x21e860f: mov    rdi,rbx
    0x21e8612: call   QWORD PTR [rax+0xd0]
    0x21e8618: cmp    eax,0x5
    0x21e861b: jne    21e8624
    0x21e861d: xor    esi,esi
    0x21e861f: mov    rdi,r14
    0x21e8622: jmp    21e863b
    0x21e8624: mov    rax,QWORD PTR [rbx]
    0x21e8627: mov    esi,0x1
    0x21e862c: mov    rdi,rbx
    0x21e862f: call   QWORD PTR [rax+0xe8]
    0x21e8635: mov    rdi,r14
    0x21e8638: mov    rsi,rax
    0x21e863b: call   1ef0e90 <GameCore::Definition::AiBuildSpecialization::SetBuildingYield(char const*)@plt>
    0x21e8640: mov    rax,QWORD PTR [rbx]
    0x21e8643: mov    esi,0x2
    0x21e8648: mov    rdi,rbx
    0x21e864b: call   QWORD PTR [rax+0xf0]
    0x21e8651: movzx  esi,al
    0x21e8654: mov    rdi,r14
    0x21e8657: call   1eeef60 <GameCore::Definition::AiBuildSpecialization::SetIsIncludeDefense(bool)@plt>
    0x21e865c: mov    rax,QWORD PTR [rbx]
    0x21e865f: mov    esi,0x3
    0x21e8664: mov    rdi,rbx
    0x21e8667: call   QWORD PTR [rax+0xf0]
    0x21e866d: movzx  esi,al
    0x21e8670: mov    rdi,r14
    0x21e8673: call   1e66020 <GameCore::Definition::AiBuildSpecialization::SetIsIncludeMilitaryUnits(bool)@plt>
    0x21e8678: mov    rax,QWORD PTR [rbx]
    0x21e867b: mov    esi,0x4
    0x21e8680: mov    rdi,rbx
    0x21e8683: call   QWORD PTR [rax+0xf0]
    0x21e8689: movzx  esi,al
    0x21e868c: mov    rdi,r14
    0x21e868f: call   1f76b80 <GameCore::Definition::AiBuildSpecialization::SetIsIncludePopulation(bool)@plt>
    0x21e8694: mov    rax,QWORD PTR [rbx]
    0x21e8697: mov    esi,0x5
    0x21e869c: mov    rdi,rbx
    0x21e869f: call   QWORD PTR [rax+0xf0]
    0x21e86a5: movzx  esi,al
    0x21e86a8: mov    rdi,r14
    0x21e86ab: call   1f08b50 <GameCore::Definition::AiBuildSpecialization::SetIsIncludeTradeUnits(bool)@plt>
    0x21e86b0: mov    rax,QWORD PTR [rbx]
    0x21e86b3: mov    esi,0x6
    0x21e86b8: mov    rdi,rbx
    0x21e86bb: call   QWORD PTR [rax+0xe8]
    0x21e86c1: mov    rdi,r14
    0x21e86c4: mov    rsi,rax
    0x21e86c7: call   1e8a610 <GameCore::Definition::AiBuildSpecialization::SetPrioritizationYield(char const*)@plt>
    0x21e86cc: mov    rax,QWORD PTR [rbx]
    0x21e86cf: mov    esi,0x7
    0x21e86d4: mov    rdi,rbx
    0x21e86d7: call   QWORD PTR [rax+0xf8]
    0x21e86dd: mov    rdi,r14
    0x21e86e0: mov    esi,eax
    0x21e86e2: call   1f8c0a0 <GameCore::Definition::AiBuildSpecialization::SetPriorityOffset(int)@plt>
    0x21e86e7: mov    rax,QWORD PTR [rbx]
    0x21e86ea: mov    esi,0x8
    0x21e86ef: mov    rdi,rbx
    0x21e86f2: call   QWORD PTR [rax+0xe8]
    0x21e86f8: mov    rdi,r14
    0x21e86fb: mov    rsi,rax
    0x21e86fe: call   1e53420 <GameCore::Definition::AiBuildSpecialization::SetSpecializationType(char const*)@plt>
    0x21e8703: mov    rax,r14
    0x21e8706: add    rsp,0x8
    0x21e870a: pop    rbx
    0x21e870b: pop    r14
    0x21e870d: ret
    0x21e870e: mov    rbx,rax
    0x21e8711: mov    rdi,r14
    0x21e8714: call   1e79f60 <operator delete(void*)@plt>
    0x21e8719: mov    rdi,rbx
    0x21e871c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e85b0";
}
// XP2 pending 0x21e8730
const char * GameCore::Definition::AiBuildSpecializationCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21e8730: lea    rax,[rip+0xc4d98c]        # 2e360c3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4a3>
    0x21e8737: ret
    */
    throw "TODO: reconstruct 0x21e8730";
}
// XP2 pending 0x21e8740
const char * GameCore::Definition::AiBuildSpecializationCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21e8740: lea    rax,[rip+0xc4d9a8]        # 2e360ef <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4cf>
    0x21e8747: ret
    */
    throw "TODO: reconstruct 0x21e8740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AiBuildSpecializationPriorityReferencePropertyBuilder
// XP2 pending 0x2282e30
const char * GameCore::Definition::AiBuildSpecializationPriorityReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2282e30: lea    rax,[rip+0xbc18fb]        # 2e44732 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xeb12>
    0x2282e37: ret
    */
    throw "TODO: reconstruct 0x2282e30";
}
// XP2 pending 0x2282e60
void GameCore::Definition::AiBuildSpecializationPriorityReferencePropertyBuilder::AssignProperty(GameCore::Definition::AiBuildSpecialization * aiBuildSpecialization, const GameCore::Definition::Yield * priorityReference) {
    /* XP2 assembly
    0x2282e60: jmp    1fae1d0 <GameCore::Definition::AiBuildSpecialization::SetPriorityReference(GameCore::Definition::Yield const*)@plt>
    */
    throw "TODO: reconstruct 0x2282e60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AiBuildSpecializationYieldReferencePropertyBuilder
// XP2 pending 0x2282e80
const char * GameCore::Definition::AiBuildSpecializationYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2282e80: lea    rax,[rip+0xbc194f]        # 2e447d6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xebb6>
    0x2282e87: ret
    */
    throw "TODO: reconstruct 0x2282e80";
}
// XP2 pending 0x2282e90
void GameCore::Definition::AiBuildSpecializationYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::AiBuildSpecialization * aiBuildSpecialization, const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x2282e90: jmp    1ef0010 <GameCore::Definition::AiBuildSpecialization::SetYieldReference(GameCore::Definition::Yield const*)@plt>
    */
    throw "TODO: reconstruct 0x2282e90";
}
#endif // XP2 scaffold
