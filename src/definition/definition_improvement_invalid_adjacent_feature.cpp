
#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_InvalidAdjacentFeature
// XP2 pending 0x223bde0
GameCore::Definition::Improvement_InvalidAdjacentFeature::Improvement_InvalidAdjacentFeature() {
    /* XP2 assembly
    0x223bde0: push   r15
    0x223bde2: push   r14
    0x223bde4: push   rbx
    0x223bde5: mov    rbx,rdi
    0x223bde8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223bded: mov    rax,QWORD PTR [rip+0x18e102c]        # 3b1ce20 <vtable for GameCore::Definition::Improvement_InvalidAdjacentFeature+0xf7378>
    0x223bdf4: add    rax,0x10
    0x223bdf8: mov    QWORD PTR [rbx],rax
    0x223bdfb: lea    r14,[rbx+0x18]
    0x223bdff: mov    rdi,r14
    0x223be02: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223be07: lea    rdi,[rbx+0x20]
    0x223be0b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223be10: pop    rbx
    0x223be11: pop    r14
    0x223be13: pop    r15
    0x223be15: ret
    0x223be16: mov    r15,rax
    0x223be19: mov    rdi,r14
    0x223be1c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223be21: jmp    223be26
    0x223be23: mov    r15,rax
    0x223be26: mov    rdi,rbx
    0x223be29: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223be2e: mov    rdi,r15
    0x223be31: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223bde0";
}
// XP2 pending 0x227d6d0
GameCore::Definition::Improvement_InvalidAdjacentFeature::~Improvement_InvalidAdjacentFeature() {
    /* XP2 assembly
    0x227d6d0: push   rbx
    0x227d6d1: mov    rbx,rdi
    0x227d6d4: mov    rax,QWORD PTR [rip+0x189f745]        # 3b1ce20 <vtable for GameCore::Definition::Improvement_InvalidAdjacentFeature+0xf7378>
    0x227d6db: add    rax,0x10
    0x227d6df: mov    QWORD PTR [rbx],rax
    0x227d6e2: lea    rdi,[rbx+0x20]
    0x227d6e6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d6eb: lea    rdi,[rbx+0x18]
    0x227d6ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d6f4: mov    rdi,rbx
    0x227d6f7: pop    rbx
    0x227d6f8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227d6d0";
}
// XP2 pending 0x227d700
GameCore::Definition::Improvement_InvalidAdjacentFeature::~Improvement_InvalidAdjacentFeature() {
    /* XP2 assembly
    0x227d700: push   rbx
    0x227d701: mov    rbx,rdi
    0x227d704: call   1ec5030 <GameCore::Definition::Improvement_InvalidAdjacentFeature::~Improvement_InvalidAdjacentFeature()@plt>
    0x227d709: mov    rdi,rbx
    0x227d70c: pop    rbx
    0x227d70d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227d700";
}
// XP2 pending 0x2297430
int32 GameCore::Definition::Improvement_InvalidAdjacentFeature::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2297430: mov    eax,DWORD PTR [rdi+0x10]
    0x2297433: ret
    */
    throw "TODO: reconstruct 0x2297430";
}
// XP2 pending 0x223be40
void GameCore::Definition::Improvement_InvalidAdjacentFeature::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x223be40: mov    DWORD PTR [rdi+0x10],esi
    0x223be43: ret
    */
    throw "TODO: reconstruct 0x223be40";
}
// XP2 pending 0x22de690
void GameCore::Definition::Improvement_InvalidAdjacentFeature::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22de690: mov    DWORD PTR [rdi+0x14],esi
    0x22de693: ret
    */
    throw "TODO: reconstruct 0x22de690";
}
// XP2 pending 0x2200030
void GameCore::Definition::Improvement_InvalidAdjacentFeature::SetFeatureType(const char * featureType) {
    /* XP2 assembly
    0x2200030: add    rdi,0x18
    0x2200034: test   rsi,rsi
    0x2200037: je     220003e
    0x2200039: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220003e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2200030";
}
// XP2 pending 0x2200050
void GameCore::Definition::Improvement_InvalidAdjacentFeature::SetImprovementType(const char * improvementType) {
    /* XP2 assembly
    0x2200050: add    rdi,0x20
    0x2200054: test   rsi,rsi
    0x2200057: je     220005e
    0x2200059: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220005e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2200050";
}
// XP2 pending 0x2298b50
void GameCore::Definition::Improvement_InvalidAdjacentFeature::SetFeatureReference(const GameCore::Definition::Feature * featureReference) {
    /* XP2 assembly
    0x2298b50: mov    QWORD PTR [rdi+0x28],rsi
    0x2298b54: ret
    */
    throw "TODO: reconstruct 0x2298b50";
}
// XP2 pending 0x2298b80
void GameCore::Definition::Improvement_InvalidAdjacentFeature::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) {
    /* XP2 assembly
    0x2298b80: mov    QWORD PTR [rdi+0x30],rsi
    0x2298b84: ret
    */
    throw "TODO: reconstruct 0x2298b80";
}
// XP2 pending 0x231ca80
void GameCore::Definition::Improvement_InvalidAdjacentFeature::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ca80: ret
    */
    throw "TODO: reconstruct 0x231ca80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_InvalidAdjacentFeatureCollectionBuilder
// XP2 pending 0x2200070
GameCore::Definition::Improvement_InvalidAdjacentFeature * GameCore::Definition::Improvement_InvalidAdjacentFeatureCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2200070: push   r14
    0x2200072: push   rbx
    0x2200073: push   rax
    0x2200074: mov    r14,rdi
    0x2200077: mov    edi,0x38
    0x220007c: call   1e72570 <operator new(unsigned long)@plt>
    0x2200081: mov    rbx,rax
    0x2200084: xorps  xmm0,xmm0
    0x2200087: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x220008b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x220008f: movaps XMMWORD PTR [rbx],xmm0
    0x2200092: mov    QWORD PTR [rbx+0x30],0x0
    0x220009a: mov    rdi,rbx
    0x220009d: call   1faeb90 <GameCore::Definition::Improvement_InvalidAdjacentFeature::Improvement_InvalidAdjacentFeature()@plt>
    0x22000a2: mov    rax,QWORD PTR [r14]
    0x22000a5: xor    esi,esi
    0x22000a7: mov    rdi,r14
    0x22000aa: call   QWORD PTR [rax+0xf8]
    0x22000b0: mov    rdi,rbx
    0x22000b3: mov    esi,eax
    0x22000b5: call   1eb8b80 <GameCore::Definition::Improvement_InvalidAdjacentFeature::SetDatabaseRowId(int)@plt>
    0x22000ba: mov    rax,QWORD PTR [r14]
    0x22000bd: mov    esi,0x1
    0x22000c2: mov    rdi,r14
    0x22000c5: call   QWORD PTR [rax+0xe8]
    0x22000cb: mov    rdi,rbx
    0x22000ce: mov    rsi,rax
    0x22000d1: call   1f03b10 <GameCore::Definition::Improvement_InvalidAdjacentFeature::SetFeatureType(char const*)@plt>
    0x22000d6: mov    rax,QWORD PTR [r14]
    0x22000d9: mov    esi,0x2
    0x22000de: mov    rdi,r14
    0x22000e1: call   QWORD PTR [rax+0xe8]
    0x22000e7: mov    rdi,rbx
    0x22000ea: mov    rsi,rax
    0x22000ed: call   1f3a500 <GameCore::Definition::Improvement_InvalidAdjacentFeature::SetImprovementType(char const*)@plt>
    0x22000f2: mov    rax,rbx
    0x22000f5: add    rsp,0x8
    0x22000f9: pop    rbx
    0x22000fa: pop    r14
    0x22000fc: ret
    0x22000fd: mov    r14,rax
    0x2200100: mov    rdi,rbx
    0x2200103: call   1e79f60 <operator delete(void*)@plt>
    0x2200108: mov    rdi,r14
    0x220010b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2200070";
}
// XP2 pending 0x2200110
const char * GameCore::Definition::Improvement_InvalidAdjacentFeatureCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2200110: lea    rax,[rip+0xc3d0d4]        # 2e3d1eb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x75cb>
    0x2200117: ret
    */
    throw "TODO: reconstruct 0x2200110";
}
// XP2 pending 0x2200120
const char * GameCore::Definition::Improvement_InvalidAdjacentFeatureCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2200120: lea    rax,[rip+0xc3d0fd]        # 2e3d224 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7604>
    0x2200127: ret
    */
    throw "TODO: reconstruct 0x2200120";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_InvalidAdjacentFeatureFeatureReferencePropertyBuilder
// XP2 pending 0x2298b10
const char * GameCore::Definition::Improvement_InvalidAdjacentFeatureFeatureReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2298b10: lea    rax,[rip+0xbb703c]        # 2e4fb53 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x19f33>
    0x2298b17: ret
    */
    throw "TODO: reconstruct 0x2298b10";
}
// XP2 pending 0x2298b40
void GameCore::Definition::Improvement_InvalidAdjacentFeatureFeatureReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_InvalidAdjacentFeature * improvement_InvalidAdjacentFeature, const GameCore::Definition::Feature * featureReference) {
    /* XP2 assembly
    0x2298b40: jmp    1f44f80 <GameCore::Definition::Improvement_InvalidAdjacentFeature::SetFeatureReference(GameCore::Definition::Feature const*)@plt>
    */
    throw "TODO: reconstruct 0x2298b40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_InvalidAdjacentFeatureImprovementReferencePropertyBuilder
// XP2 pending 0x2298b60
const char * GameCore::Definition::Improvement_InvalidAdjacentFeatureImprovementReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2298b60: lea    rax,[rip+0xbb7099]        # 2e4fc00 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x19fe0>
    0x2298b67: ret
    */
    throw "TODO: reconstruct 0x2298b60";
}
// XP2 pending 0x2298b70
void GameCore::Definition::Improvement_InvalidAdjacentFeatureImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_InvalidAdjacentFeature * improvement_InvalidAdjacentFeature, const GameCore::Definition::Improvement * improvementReference) {
    /* XP2 assembly
    0x2298b70: jmp    1e6e6e0 <GameCore::Definition::Improvement_InvalidAdjacentFeature::SetImprovementReference(GameCore::Definition::Improvement const*)@plt>
    */
    throw "TODO: reconstruct 0x2298b70";
}
#endif // XP2 scaffold
