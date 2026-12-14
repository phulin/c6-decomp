
#if 0 // XP2 scaffold
// GameCore::Definition::District_CitizenYieldChange
// XP2 pending 0x2230690
GameCore::Definition::District_CitizenYieldChange::District_CitizenYieldChange() {
    /* XP2 assembly
    0x2230690: push   r15
    0x2230692: push   r14
    0x2230694: push   rbx
    0x2230695: mov    rbx,rdi
    0x2230698: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223069d: mov    rax,QWORD PTR [rip+0x18e902c]        # 3b196d0 <vtable for GameCore::Definition::District_CitizenYieldChange+0xf4d68>
    0x22306a4: add    rax,0x10
    0x22306a8: mov    QWORD PTR [rbx],rax
    0x22306ab: lea    r14,[rbx+0x20]
    0x22306af: mov    rdi,r14
    0x22306b2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22306b7: lea    rdi,[rbx+0x28]
    0x22306bb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22306c0: pop    rbx
    0x22306c1: pop    r14
    0x22306c3: pop    r15
    0x22306c5: ret
    0x22306c6: mov    r15,rax
    0x22306c9: mov    rdi,r14
    0x22306cc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22306d1: jmp    22306d6
    0x22306d3: mov    r15,rax
    0x22306d6: mov    rdi,rbx
    0x22306d9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22306de: mov    rdi,r15
    0x22306e1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2230690";
}
// XP2 pending 0x227b1e0
GameCore::Definition::District_CitizenYieldChange::~District_CitizenYieldChange() {
    /* XP2 assembly
    0x227b1e0: push   rbx
    0x227b1e1: mov    rbx,rdi
    0x227b1e4: mov    rax,QWORD PTR [rip+0x189e4e5]        # 3b196d0 <vtable for GameCore::Definition::District_CitizenYieldChange+0xf4d68>
    0x227b1eb: add    rax,0x10
    0x227b1ef: mov    QWORD PTR [rbx],rax
    0x227b1f2: lea    rdi,[rbx+0x28]
    0x227b1f6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b1fb: lea    rdi,[rbx+0x20]
    0x227b1ff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b204: mov    rdi,rbx
    0x227b207: pop    rbx
    0x227b208: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227b1e0";
}
// XP2 pending 0x227b210
GameCore::Definition::District_CitizenYieldChange::~District_CitizenYieldChange() {
    /* XP2 assembly
    0x227b210: push   rbx
    0x227b211: mov    rbx,rdi
    0x227b214: call   1e586b0 <GameCore::Definition::District_CitizenYieldChange::~District_CitizenYieldChange()@plt>
    0x227b219: mov    rdi,rbx
    0x227b21c: pop    rbx
    0x227b21d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227b210";
}
// XP2 pending 0x228e0c0
int32 GameCore::Definition::District_CitizenYieldChange::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228e0c0: mov    eax,DWORD PTR [rdi+0x10]
    0x228e0c3: ret
    */
    throw "TODO: reconstruct 0x228e0c0";
}
// XP2 pending 0x22306f0
void GameCore::Definition::District_CitizenYieldChange::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22306f0: mov    DWORD PTR [rdi+0x10],esi
    0x22306f3: ret
    */
    throw "TODO: reconstruct 0x22306f0";
}
// XP2 pending 0x22c3c50
void GameCore::Definition::District_CitizenYieldChange::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22c3c50: mov    DWORD PTR [rdi+0x14],esi
    0x22c3c53: ret
    */
    throw "TODO: reconstruct 0x22c3c50";
}
// XP2 pending 0x21f57d0
void GameCore::Definition::District_CitizenYieldChange::SetDistrictType(const char * districtType) {
    /* XP2 assembly
    0x21f57d0: add    rdi,0x20
    0x21f57d4: test   rsi,rsi
    0x21f57d7: je     21f57de
    0x21f57d9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f57de: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f57d0";
}
// XP2 pending 0x2230700
void GameCore::Definition::District_CitizenYieldChange::SetYieldChange(int32 yieldChange) {
    /* XP2 assembly
    0x2230700: mov    DWORD PTR [rdi+0x1c],esi
    0x2230703: ret
    */
    throw "TODO: reconstruct 0x2230700";
}
// XP2 pending 0x21f57f0
void GameCore::Definition::District_CitizenYieldChange::SetYieldType(const char * yieldType) {
    /* XP2 assembly
    0x21f57f0: push   r14
    0x21f57f2: push   rbx
    0x21f57f3: push   rax
    0x21f57f4: mov    rbx,rsi
    0x21f57f7: mov    r14,rdi
    0x21f57fa: lea    rdi,[r14+0x28]
    0x21f57fe: test   rbx,rbx
    0x21f5801: je     21f5815
    0x21f5803: mov    rsi,rbx
    0x21f5806: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f580b: mov    rdi,rbx
    0x21f580e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f5813: jmp    21f581c
    0x21f5815: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f581a: xor    eax,eax
    0x21f581c: mov    DWORD PTR [r14+0x18],eax
    0x21f5820: add    rsp,0x8
    0x21f5824: pop    rbx
    0x21f5825: pop    r14
    0x21f5827: ret
    */
    throw "TODO: reconstruct 0x21f57f0";
}
// XP2 pending 0x228fb70
void GameCore::Definition::District_CitizenYieldChange::SetDistrictReference(const GameCore::Definition::District * districtReference) {
    /* XP2 assembly
    0x228fb70: mov    QWORD PTR [rdi+0x30],rsi
    0x228fb74: ret
    */
    throw "TODO: reconstruct 0x228fb70";
}
// XP2 pending 0x228fba0
void GameCore::Definition::District_CitizenYieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x228fba0: mov    QWORD PTR [rdi+0x38],rsi
    0x228fba4: ret
    */
    throw "TODO: reconstruct 0x228fba0";
}
// XP2 pending 0x231bab0
void GameCore::Definition::District_CitizenYieldChange::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231bab0: ret
    */
    throw "TODO: reconstruct 0x231bab0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::District_CitizenYieldChangeCollectionBuilder
// XP2 pending 0x21f5830
GameCore::Definition::District_CitizenYieldChange * GameCore::Definition::District_CitizenYieldChangeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f5830: push   r14
    0x21f5832: push   rbx
    0x21f5833: push   rax
    0x21f5834: mov    r14,rdi
    0x21f5837: mov    edi,0x40
    0x21f583c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f5841: mov    rbx,rax
    0x21f5844: xorps  xmm0,xmm0
    0x21f5847: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21f584b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f584f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f5853: movaps XMMWORD PTR [rbx],xmm0
    0x21f5856: mov    rdi,rbx
    0x21f5859: call   1f96830 <GameCore::Definition::District_CitizenYieldChange::District_CitizenYieldChange()@plt>
    0x21f585e: mov    rax,QWORD PTR [r14]
    0x21f5861: xor    esi,esi
    0x21f5863: mov    rdi,r14
    0x21f5866: call   QWORD PTR [rax+0xf8]
    0x21f586c: mov    rdi,rbx
    0x21f586f: mov    esi,eax
    0x21f5871: call   1f72bc0 <GameCore::Definition::District_CitizenYieldChange::SetDatabaseRowId(int)@plt>
    0x21f5876: mov    rax,QWORD PTR [r14]
    0x21f5879: mov    esi,0x1
    0x21f587e: mov    rdi,r14
    0x21f5881: call   QWORD PTR [rax+0xe8]
    0x21f5887: mov    rdi,rbx
    0x21f588a: mov    rsi,rax
    0x21f588d: call   1e9eef0 <GameCore::Definition::District_CitizenYieldChange::SetDistrictType(char const*)@plt>
    0x21f5892: mov    rax,QWORD PTR [r14]
    0x21f5895: mov    esi,0x2
    0x21f589a: mov    rdi,r14
    0x21f589d: call   QWORD PTR [rax+0xf8]
    0x21f58a3: mov    rdi,rbx
    0x21f58a6: mov    esi,eax
    0x21f58a8: call   1f39260 <GameCore::Definition::District_CitizenYieldChange::SetYieldChange(int)@plt>
    0x21f58ad: mov    rax,QWORD PTR [r14]
    0x21f58b0: mov    esi,0x3
    0x21f58b5: mov    rdi,r14
    0x21f58b8: call   QWORD PTR [rax+0xe8]
    0x21f58be: mov    rdi,rbx
    0x21f58c1: mov    rsi,rax
    0x21f58c4: call   1ee8050 <GameCore::Definition::District_CitizenYieldChange::SetYieldType(char const*)@plt>
    0x21f58c9: mov    rax,rbx
    0x21f58cc: add    rsp,0x8
    0x21f58d0: pop    rbx
    0x21f58d1: pop    r14
    0x21f58d3: ret
    0x21f58d4: mov    r14,rax
    0x21f58d7: mov    rdi,rbx
    0x21f58da: call   1e79f60 <operator delete(void*)@plt>
    0x21f58df: mov    rdi,r14
    0x21f58e2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f5830";
}
// XP2 pending 0x21f58f0
const char * GameCore::Definition::District_CitizenYieldChangeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f58f0: lea    rax,[rip+0xc444a9]        # 2e39da0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4180>
    0x21f58f7: ret
    */
    throw "TODO: reconstruct 0x21f58f0";
}
// XP2 pending 0x21f5900
const char * GameCore::Definition::District_CitizenYieldChangeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f5900: lea    rax,[rip+0xc444cb]        # 2e39dd2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x41b2>
    0x21f5907: ret
    */
    throw "TODO: reconstruct 0x21f5900";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::District_CitizenYieldChangeDistrictReferencePropertyBuilder
// XP2 pending 0x228fb30
const char * GameCore::Definition::District_CitizenYieldChangeDistrictReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228fb30: lea    rax,[rip+0xbbb55a]        # 2e4b091 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x15471>
    0x228fb37: ret
    */
    throw "TODO: reconstruct 0x228fb30";
}
// XP2 pending 0x228fb60
void GameCore::Definition::District_CitizenYieldChangeDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::District_CitizenYieldChange * district_CitizenYieldChange, const GameCore::Definition::District * districtReference) {
    /* XP2 assembly
    0x228fb60: jmp    1ef5440 <GameCore::Definition::District_CitizenYieldChange::SetDistrictReference(GameCore::Definition::District const*)@plt>
    */
    throw "TODO: reconstruct 0x228fb60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::District_CitizenYieldChangeYieldReferencePropertyBuilder
// XP2 pending 0x228fb80
const char * GameCore::Definition::District_CitizenYieldChangeYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228fb80: lea    rax,[rip+0xbbb5b3]        # 2e4b13a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1551a>
    0x228fb87: ret
    */
    throw "TODO: reconstruct 0x228fb80";
}
// XP2 pending 0x228fb90
void GameCore::Definition::District_CitizenYieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::District_CitizenYieldChange * district_CitizenYieldChange, const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x228fb90: jmp    1ed1330 <GameCore::Definition::District_CitizenYieldChange::SetYieldReference(GameCore::Definition::Yield const*)@plt>
    */
    throw "TODO: reconstruct 0x228fb90";
}
#endif // XP2 scaffold
