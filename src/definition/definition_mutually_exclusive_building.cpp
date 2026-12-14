
#if 0 // XP2 scaffold
// GameCore::Definition::MutuallyExclusiveBuilding
// XP2 pending 0x223f4f0
GameCore::Definition::MutuallyExclusiveBuilding::MutuallyExclusiveBuilding() {
    /* XP2 assembly
    0x223f4f0: push   r15
    0x223f4f2: push   r14
    0x223f4f4: push   rbx
    0x223f4f5: mov    rbx,rdi
    0x223f4f8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223f4fd: mov    rax,QWORD PTR [rip+0x18dd78c]        # 3b1cc90 <vtable for GameCore::Definition::MutuallyExclusiveBuilding+0xf6ae8>
    0x223f504: add    rax,0x10
    0x223f508: mov    QWORD PTR [rbx],rax
    0x223f50b: lea    r14,[rbx+0x18]
    0x223f50f: mov    rdi,r14
    0x223f512: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223f517: lea    rdi,[rbx+0x20]
    0x223f51b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223f520: pop    rbx
    0x223f521: pop    r14
    0x223f523: pop    r15
    0x223f525: ret
    0x223f526: mov    r15,rax
    0x223f529: mov    rdi,r14
    0x223f52c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223f531: jmp    223f536
    0x223f533: mov    r15,rax
    0x223f536: mov    rdi,rbx
    0x223f539: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223f53e: mov    rdi,r15
    0x223f541: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223f4f0";
}
// XP2 pending 0x227e180
GameCore::Definition::MutuallyExclusiveBuilding::~MutuallyExclusiveBuilding() {
    /* XP2 assembly
    0x227e180: push   rbx
    0x227e181: mov    rbx,rdi
    0x227e184: mov    rax,QWORD PTR [rip+0x189eb05]        # 3b1cc90 <vtable for GameCore::Definition::MutuallyExclusiveBuilding+0xf6ae8>
    0x227e18b: add    rax,0x10
    0x227e18f: mov    QWORD PTR [rbx],rax
    0x227e192: lea    rdi,[rbx+0x20]
    0x227e196: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e19b: lea    rdi,[rbx+0x18]
    0x227e19f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e1a4: mov    rdi,rbx
    0x227e1a7: pop    rbx
    0x227e1a8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227e180";
}
// XP2 pending 0x227e1b0
GameCore::Definition::MutuallyExclusiveBuilding::~MutuallyExclusiveBuilding() {
    /* XP2 assembly
    0x227e1b0: push   rbx
    0x227e1b1: mov    rbx,rdi
    0x227e1b4: call   1f0ad70 <GameCore::Definition::MutuallyExclusiveBuilding::~MutuallyExclusiveBuilding()@plt>
    0x227e1b9: mov    rdi,rbx
    0x227e1bc: pop    rbx
    0x227e1bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227e1b0";
}
// XP2 pending 0x22854d0
int32 GameCore::Definition::MutuallyExclusiveBuilding::GetDatabaseRowId() const {
    /* XP2 assembly
    0x22854d0: mov    eax,DWORD PTR [rdi+0x10]
    0x22854d3: ret
    */
    throw "TODO: reconstruct 0x22854d0";
}
// XP2 pending 0x223f550
void GameCore::Definition::MutuallyExclusiveBuilding::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x223f550: mov    DWORD PTR [rdi+0x10],esi
    0x223f553: ret
    */
    throw "TODO: reconstruct 0x223f550";
}
// XP2 pending 0x22e8830
void GameCore::Definition::MutuallyExclusiveBuilding::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22e8830: mov    DWORD PTR [rdi+0x14],esi
    0x22e8833: ret
    */
    throw "TODO: reconstruct 0x22e8830";
}
// XP2 pending 0x2203500
void GameCore::Definition::MutuallyExclusiveBuilding::SetBuilding(const char * building) {
    /* XP2 assembly
    0x2203500: add    rdi,0x18
    0x2203504: test   rsi,rsi
    0x2203507: je     220350e
    0x2203509: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220350e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2203500";
}
// XP2 pending 0x2203520
void GameCore::Definition::MutuallyExclusiveBuilding::SetMutuallyExclusiveBuilding(const char * mutuallyExclusiveBuilding) {
    /* XP2 assembly
    0x2203520: add    rdi,0x20
    0x2203524: test   rsi,rsi
    0x2203527: je     220352e
    0x2203529: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220352e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2203520";
}
// XP2 pending 0x2299e30
void GameCore::Definition::MutuallyExclusiveBuilding::SetBuildingReference(const GameCore::Definition::Building * buildingReference) {
    /* XP2 assembly
    0x2299e30: mov    QWORD PTR [rdi+0x28],rsi
    0x2299e34: ret
    */
    throw "TODO: reconstruct 0x2299e30";
}
// XP2 pending 0x2299e60
void GameCore::Definition::MutuallyExclusiveBuilding::SetMutuallyExclusiveBuildingReference(const GameCore::Definition::Building * mutuallyExclusiveBuildingReference) {
    /* XP2 assembly
    0x2299e60: mov    QWORD PTR [rdi+0x30],rsi
    0x2299e64: ret
    */
    throw "TODO: reconstruct 0x2299e60";
}
// XP2 pending 0x231d0d0
void GameCore::Definition::MutuallyExclusiveBuilding::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d0d0: ret
    */
    throw "TODO: reconstruct 0x231d0d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MutuallyExclusiveBuildingBuildingReferencePropertyBuilder
// XP2 pending 0x2299df0
const char * GameCore::Definition::MutuallyExclusiveBuildingBuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2299df0: lea    rax,[rip+0xbb74b9]        # 2e512b0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1b690>
    0x2299df7: ret
    */
    throw "TODO: reconstruct 0x2299df0";
}
// XP2 pending 0x2299e20
void GameCore::Definition::MutuallyExclusiveBuildingBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::MutuallyExclusiveBuilding * mutuallyExclusiveBuilding, const GameCore::Definition::Building * buildingReference) {
    /* XP2 assembly
    0x2299e20: jmp    1e6e520 <GameCore::Definition::MutuallyExclusiveBuilding::SetBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    throw "TODO: reconstruct 0x2299e20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MutuallyExclusiveBuildingCollectionBuilder
// XP2 pending 0x2203540
GameCore::Definition::MutuallyExclusiveBuilding * GameCore::Definition::MutuallyExclusiveBuildingCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2203540: push   r14
    0x2203542: push   rbx
    0x2203543: push   rax
    0x2203544: mov    r14,rdi
    0x2203547: mov    edi,0x38
    0x220354c: call   1e72570 <operator new(unsigned long)@plt>
    0x2203551: mov    rbx,rax
    0x2203554: xorps  xmm0,xmm0
    0x2203557: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x220355b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x220355f: movaps XMMWORD PTR [rbx],xmm0
    0x2203562: mov    QWORD PTR [rbx+0x30],0x0
    0x220356a: mov    rdi,rbx
    0x220356d: call   1e41b10 <GameCore::Definition::MutuallyExclusiveBuilding::MutuallyExclusiveBuilding()@plt>
    0x2203572: mov    rax,QWORD PTR [r14]
    0x2203575: xor    esi,esi
    0x2203577: mov    rdi,r14
    0x220357a: call   QWORD PTR [rax+0xf8]
    0x2203580: mov    rdi,rbx
    0x2203583: mov    esi,eax
    0x2203585: call   1e64960 <GameCore::Definition::MutuallyExclusiveBuilding::SetDatabaseRowId(int)@plt>
    0x220358a: mov    rax,QWORD PTR [r14]
    0x220358d: mov    esi,0x1
    0x2203592: mov    rdi,r14
    0x2203595: call   QWORD PTR [rax+0xe8]
    0x220359b: mov    rdi,rbx
    0x220359e: mov    rsi,rax
    0x22035a1: call   1e443e0 <GameCore::Definition::MutuallyExclusiveBuilding::SetBuilding(char const*)@plt>
    0x22035a6: mov    rax,QWORD PTR [r14]
    0x22035a9: mov    esi,0x2
    0x22035ae: mov    rdi,r14
    0x22035b1: call   QWORD PTR [rax+0xe8]
    0x22035b7: mov    rdi,rbx
    0x22035ba: mov    rsi,rax
    0x22035bd: call   1e1bce0 <GameCore::Definition::MutuallyExclusiveBuilding::SetMutuallyExclusiveBuilding(char const*)@plt>
    0x22035c2: mov    rax,rbx
    0x22035c5: add    rsp,0x8
    0x22035c9: pop    rbx
    0x22035ca: pop    r14
    0x22035cc: ret
    0x22035cd: mov    r14,rax
    0x22035d0: mov    rdi,rbx
    0x22035d3: call   1e79f60 <operator delete(void*)@plt>
    0x22035d8: mov    rdi,r14
    0x22035db: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2203540";
}
// XP2 pending 0x22035e0
const char * GameCore::Definition::MutuallyExclusiveBuildingCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22035e0: lea    rax,[rip+0xc3adc9]        # 2e3e3b0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8790>
    0x22035e7: ret
    */
    throw "TODO: reconstruct 0x22035e0";
}
// XP2 pending 0x22035f0
const char * GameCore::Definition::MutuallyExclusiveBuildingCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22035f0: lea    rax,[rip+0xc3ade9]        # 2e3e3e0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x87c0>
    0x22035f7: ret
    */
    throw "TODO: reconstruct 0x22035f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder
// XP2 pending 0x2299e40
const char * GameCore::Definition::MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2299e40: lea    rax,[rip+0xbb750c]        # 2e51353 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1b733>
    0x2299e47: ret
    */
    throw "TODO: reconstruct 0x2299e40";
}
// XP2 pending 0x2299e50
void GameCore::Definition::MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::MutuallyExclusiveBuilding * mutuallyExclusiveBuilding, const GameCore::Definition::Building * mutuallyExclusiveBuildingReference) {
    /* XP2 assembly
    0x2299e50: jmp    1f09610 <GameCore::Definition::MutuallyExclusiveBuilding::SetMutuallyExclusiveBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    throw "TODO: reconstruct 0x2299e50";
}
#endif // XP2 scaffold
