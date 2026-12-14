
#if 0 // XP2 scaffold
// GameCore::Definition::Feature_Remove
// XP2 pending 0x2234b40
GameCore::Definition::Feature_Remove::Feature_Remove() {
    /* XP2 assembly
    0x2234b40: push   r15
    0x2234b42: push   r14
    0x2234b44: push   rbx
    0x2234b45: mov    rbx,rdi
    0x2234b48: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2234b4d: mov    rax,QWORD PTR [rip+0x18d809c]        # 3b0cbf0 <vtable for GameCore::Definition::Feature_Remove+0xe7d08>
    0x2234b54: add    rax,0x10
    0x2234b58: mov    QWORD PTR [rbx],rax
    0x2234b5b: lea    r14,[rbx+0x20]
    0x2234b5f: mov    rdi,r14
    0x2234b62: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2234b67: lea    rdi,[rbx+0x28]
    0x2234b6b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2234b70: pop    rbx
    0x2234b71: pop    r14
    0x2234b73: pop    r15
    0x2234b75: ret
    0x2234b76: mov    r15,rax
    0x2234b79: mov    rdi,r14
    0x2234b7c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2234b81: jmp    2234b86
    0x2234b83: mov    r15,rax
    0x2234b86: mov    rdi,rbx
    0x2234b89: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2234b8e: mov    rdi,r15
    0x2234b91: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2234b40";
}
// XP2 pending 0x227bf50
GameCore::Definition::Feature_Remove::~Feature_Remove() {
    /* XP2 assembly
    0x227bf50: push   rbx
    0x227bf51: mov    rbx,rdi
    0x227bf54: mov    rax,QWORD PTR [rip+0x1890c95]        # 3b0cbf0 <vtable for GameCore::Definition::Feature_Remove+0xe7d08>
    0x227bf5b: add    rax,0x10
    0x227bf5f: mov    QWORD PTR [rbx],rax
    0x227bf62: lea    rdi,[rbx+0x28]
    0x227bf66: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227bf6b: lea    rdi,[rbx+0x20]
    0x227bf6f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227bf74: mov    rdi,rbx
    0x227bf77: pop    rbx
    0x227bf78: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227bf50";
}
// XP2 pending 0x227bf80
GameCore::Definition::Feature_Remove::~Feature_Remove() {
    /* XP2 assembly
    0x227bf80: push   rbx
    0x227bf81: mov    rbx,rdi
    0x227bf84: call   1ec4f70 <GameCore::Definition::Feature_Remove::~Feature_Remove()@plt>
    0x227bf89: mov    rdi,rbx
    0x227bf8c: pop    rbx
    0x227bf8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227bf80";
}
// XP2 pending 0x2292e60
int32 GameCore::Definition::Feature_Remove::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2292e60: mov    eax,DWORD PTR [rdi+0x10]
    0x2292e63: ret
    */
    throw "TODO: reconstruct 0x2292e60";
}
// XP2 pending 0x2234ba0
void GameCore::Definition::Feature_Remove::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2234ba0: mov    DWORD PTR [rdi+0x10],esi
    0x2234ba3: ret
    */
    throw "TODO: reconstruct 0x2234ba0";
}
// XP2 pending 0x22cbf20
void GameCore::Definition::Feature_Remove::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22cbf20: mov    DWORD PTR [rdi+0x14],esi
    0x22cbf23: ret
    */
    throw "TODO: reconstruct 0x22cbf20";
}
// XP2 pending 0x21f9430
void GameCore::Definition::Feature_Remove::SetFeatureType(const char * featureType) {
    /* XP2 assembly
    0x21f9430: add    rdi,0x20
    0x21f9434: test   rsi,rsi
    0x21f9437: je     21f943e
    0x21f9439: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f943e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f9430";
}
// XP2 pending 0x2234bb0
void GameCore::Definition::Feature_Remove::SetYield(int32 yield) {
    /* XP2 assembly
    0x2234bb0: mov    DWORD PTR [rdi+0x18],esi
    0x2234bb3: ret
    */
    throw "TODO: reconstruct 0x2234bb0";
}
// XP2 pending 0x21f9450
void GameCore::Definition::Feature_Remove::SetYieldType(const char * yieldType) {
    /* XP2 assembly
    0x21f9450: add    rdi,0x28
    0x21f9454: test   rsi,rsi
    0x21f9457: je     21f945e
    0x21f9459: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f945e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f9450";
}
// XP2 pending 0x22939c0
void GameCore::Definition::Feature_Remove::SetFeatureReference(const GameCore::Definition::Feature * featureReference) {
    /* XP2 assembly
    0x22939c0: mov    QWORD PTR [rdi+0x30],rsi
    0x22939c4: ret
    */
    throw "TODO: reconstruct 0x22939c0";
}
// XP2 pending 0x22939f0
void GameCore::Definition::Feature_Remove::SetYieldReference(const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x22939f0: mov    QWORD PTR [rdi+0x38],rsi
    0x22939f4: ret
    */
    throw "TODO: reconstruct 0x22939f0";
}
// XP2 pending 0x231bfa0
void GameCore::Definition::Feature_Remove::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231bfa0: ret
    */
    throw "TODO: reconstruct 0x231bfa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Feature_RemoveCollectionBuilder
// XP2 pending 0x21f9470
GameCore::Definition::Feature_Remove * GameCore::Definition::Feature_RemoveCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f9470: push   r14
    0x21f9472: push   rbx
    0x21f9473: push   rax
    0x21f9474: mov    r14,rdi
    0x21f9477: mov    edi,0x40
    0x21f947c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f9481: mov    rbx,rax
    0x21f9484: xorps  xmm0,xmm0
    0x21f9487: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21f948b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f948f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f9493: movaps XMMWORD PTR [rbx],xmm0
    0x21f9496: mov    rdi,rbx
    0x21f9499: call   1e25aa0 <GameCore::Definition::Feature_Remove::Feature_Remove()@plt>
    0x21f949e: mov    rax,QWORD PTR [r14]
    0x21f94a1: xor    esi,esi
    0x21f94a3: mov    rdi,r14
    0x21f94a6: call   QWORD PTR [rax+0xf8]
    0x21f94ac: mov    rdi,rbx
    0x21f94af: mov    esi,eax
    0x21f94b1: call   1e38360 <GameCore::Definition::Feature_Remove::SetDatabaseRowId(int)@plt>
    0x21f94b6: mov    rax,QWORD PTR [r14]
    0x21f94b9: mov    esi,0x1
    0x21f94be: mov    rdi,r14
    0x21f94c1: call   QWORD PTR [rax+0xe8]
    0x21f94c7: mov    rdi,rbx
    0x21f94ca: mov    rsi,rax
    0x21f94cd: call   1e910a0 <GameCore::Definition::Feature_Remove::SetFeatureType(char const*)@plt>
    0x21f94d2: mov    rax,QWORD PTR [r14]
    0x21f94d5: mov    esi,0x2
    0x21f94da: mov    rdi,r14
    0x21f94dd: call   QWORD PTR [rax+0xf8]
    0x21f94e3: mov    rdi,rbx
    0x21f94e6: mov    esi,eax
    0x21f94e8: call   1f35e20 <GameCore::Definition::Feature_Remove::SetYield(int)@plt>
    0x21f94ed: mov    rax,QWORD PTR [r14]
    0x21f94f0: mov    esi,0x3
    0x21f94f5: mov    rdi,r14
    0x21f94f8: call   QWORD PTR [rax+0xe8]
    0x21f94fe: mov    rdi,rbx
    0x21f9501: mov    rsi,rax
    0x21f9504: call   1eebac0 <GameCore::Definition::Feature_Remove::SetYieldType(char const*)@plt>
    0x21f9509: mov    rax,rbx
    0x21f950c: add    rsp,0x8
    0x21f9510: pop    rbx
    0x21f9511: pop    r14
    0x21f9513: ret
    0x21f9514: mov    r14,rax
    0x21f9517: mov    rdi,rbx
    0x21f951a: call   1e79f60 <operator delete(void*)@plt>
    0x21f951f: mov    rdi,r14
    0x21f9522: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f9470";
}
// XP2 pending 0x21f9530
const char * GameCore::Definition::Feature_RemoveCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f9530: lea    rax,[rip+0xc41996]        # 2e3aecd <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x52ad>
    0x21f9537: ret
    */
    throw "TODO: reconstruct 0x21f9530";
}
// XP2 pending 0x21f9540
const char * GameCore::Definition::Feature_RemoveCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f9540: lea    rax,[rip+0xc419ab]        # 2e3aef2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x52d2>
    0x21f9547: ret
    */
    throw "TODO: reconstruct 0x21f9540";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Feature_RemoveFeatureReferencePropertyBuilder
// XP2 pending 0x2293980
const char * GameCore::Definition::Feature_RemoveFeatureReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2293980: lea    rax,[rip+0xbb9100]        # 2e4ca87 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x16e67>
    0x2293987: ret
    */
    throw "TODO: reconstruct 0x2293980";
}
// XP2 pending 0x22939b0
void GameCore::Definition::Feature_RemoveFeatureReferencePropertyBuilder::AssignProperty(GameCore::Definition::Feature_Remove * feature_Remove, const GameCore::Definition::Feature * featureReference) {
    /* XP2 assembly
    0x22939b0: jmp    1e5e510 <GameCore::Definition::Feature_Remove::SetFeatureReference(GameCore::Definition::Feature const*)@plt>
    */
    throw "TODO: reconstruct 0x22939b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Feature_RemoveYieldReferencePropertyBuilder
// XP2 pending 0x22939d0
const char * GameCore::Definition::Feature_RemoveYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22939d0: lea    rax,[rip+0xbb9149]        # 2e4cb20 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x16f00>
    0x22939d7: ret
    */
    throw "TODO: reconstruct 0x22939d0";
}
// XP2 pending 0x22939e0
void GameCore::Definition::Feature_RemoveYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Feature_Remove * feature_Remove, const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x22939e0: jmp    1f650a0 <GameCore::Definition::Feature_Remove::SetYieldReference(GameCore::Definition::Yield const*)@plt>
    */
    throw "TODO: reconstruct 0x22939e0";
}
#endif // XP2 scaffold
