
#if 0 // XP2 scaffold
// GameCore::Definition::Project_YieldConversion
// XP2 pending 0x2243df0
GameCore::Definition::Project_YieldConversion::Project_YieldConversion() {
    /* XP2 assembly
    0x2243df0: push   r15
    0x2243df2: push   r14
    0x2243df4: push   rbx
    0x2243df5: mov    rbx,rdi
    0x2243df8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2243dfd: mov    rax,QWORD PTR [rip+0x18c9c8c]        # 3b0da90 <vtable for GameCore::Definition::Project_YieldConversion+0xe70a8>
    0x2243e04: add    rax,0x10
    0x2243e08: mov    QWORD PTR [rbx],rax
    0x2243e0b: lea    r14,[rbx+0x20]
    0x2243e0f: mov    rdi,r14
    0x2243e12: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2243e17: lea    rdi,[rbx+0x28]
    0x2243e1b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2243e20: pop    rbx
    0x2243e21: pop    r14
    0x2243e23: pop    r15
    0x2243e25: ret
    0x2243e26: mov    r15,rax
    0x2243e29: mov    rdi,r14
    0x2243e2c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2243e31: jmp    2243e36
    0x2243e33: mov    r15,rax
    0x2243e36: mov    rdi,rbx
    0x2243e39: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2243e3e: mov    rdi,r15
    0x2243e41: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2243df0";
}
// XP2 pending 0x227ef00
GameCore::Definition::Project_YieldConversion::~Project_YieldConversion() {
    /* XP2 assembly
    0x227ef00: push   rbx
    0x227ef01: mov    rbx,rdi
    0x227ef04: mov    rax,QWORD PTR [rip+0x188eb85]        # 3b0da90 <vtable for GameCore::Definition::Project_YieldConversion+0xe70a8>
    0x227ef0b: add    rax,0x10
    0x227ef0f: mov    QWORD PTR [rbx],rax
    0x227ef12: lea    rdi,[rbx+0x28]
    0x227ef16: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ef1b: lea    rdi,[rbx+0x20]
    0x227ef1f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ef24: mov    rdi,rbx
    0x227ef27: pop    rbx
    0x227ef28: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227ef00";
}
// XP2 pending 0x227ef30
GameCore::Definition::Project_YieldConversion::~Project_YieldConversion() {
    /* XP2 assembly
    0x227ef30: push   rbx
    0x227ef31: mov    rbx,rdi
    0x227ef34: call   1e11db0 <GameCore::Definition::Project_YieldConversion::~Project_YieldConversion()@plt>
    0x227ef39: mov    rdi,rbx
    0x227ef3c: pop    rbx
    0x227ef3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227ef30";
}
// XP2 pending 0x229b4f0
int32 GameCore::Definition::Project_YieldConversion::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229b4f0: mov    eax,DWORD PTR [rdi+0x10]
    0x229b4f3: ret
    */
    throw "TODO: reconstruct 0x229b4f0";
}
// XP2 pending 0x2243e50
void GameCore::Definition::Project_YieldConversion::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2243e50: mov    DWORD PTR [rdi+0x10],esi
    0x2243e53: ret
    */
    throw "TODO: reconstruct 0x2243e50";
}
// XP2 pending 0x22f3ab0
void GameCore::Definition::Project_YieldConversion::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22f3ab0: mov    DWORD PTR [rdi+0x14],esi
    0x22f3ab3: ret
    */
    throw "TODO: reconstruct 0x22f3ab0";
}
// XP2 pending 0x2243e60
void GameCore::Definition::Project_YieldConversion::SetPercentOfProductionRate(int32 percentOfProductionRate) {
    /* XP2 assembly
    0x2243e60: mov    DWORD PTR [rdi+0x18],esi
    0x2243e63: ret
    */
    throw "TODO: reconstruct 0x2243e60";
}
// XP2 pending 0x2207400
void GameCore::Definition::Project_YieldConversion::SetProjectType(const char * projectType) {
    /* XP2 assembly
    0x2207400: add    rdi,0x20
    0x2207404: test   rsi,rsi
    0x2207407: je     220740e
    0x2207409: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220740e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2207400";
}
// XP2 pending 0x2207420
void GameCore::Definition::Project_YieldConversion::SetYieldType(const char * yieldType) {
    /* XP2 assembly
    0x2207420: add    rdi,0x28
    0x2207424: test   rsi,rsi
    0x2207427: je     220742e
    0x2207429: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220742e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2207420";
}
// XP2 pending 0x229be60
void GameCore::Definition::Project_YieldConversion::SetProjectReference(const GameCore::Definition::Project * projectReference) {
    /* XP2 assembly
    0x229be60: mov    QWORD PTR [rdi+0x30],rsi
    0x229be64: ret
    */
    throw "TODO: reconstruct 0x229be60";
}
// XP2 pending 0x229be90
void GameCore::Definition::Project_YieldConversion::SetYieldReference(const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x229be90: mov    QWORD PTR [rdi+0x38],rsi
    0x229be94: ret
    */
    throw "TODO: reconstruct 0x229be90";
}
// XP2 pending 0x231d6c0
void GameCore::Definition::Project_YieldConversion::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d6c0: ret
    */
    throw "TODO: reconstruct 0x231d6c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Project_YieldConversionCollectionBuilder
// XP2 pending 0x2207440
GameCore::Definition::Project_YieldConversion * GameCore::Definition::Project_YieldConversionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2207440: push   r14
    0x2207442: push   rbx
    0x2207443: push   rax
    0x2207444: mov    r14,rdi
    0x2207447: mov    edi,0x40
    0x220744c: call   1e72570 <operator new(unsigned long)@plt>
    0x2207451: mov    rbx,rax
    0x2207454: xorps  xmm0,xmm0
    0x2207457: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x220745b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x220745f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2207463: movaps XMMWORD PTR [rbx],xmm0
    0x2207466: mov    rdi,rbx
    0x2207469: call   1e5bbf0 <GameCore::Definition::Project_YieldConversion::Project_YieldConversion()@plt>
    0x220746e: mov    rax,QWORD PTR [r14]
    0x2207471: xor    esi,esi
    0x2207473: mov    rdi,r14
    0x2207476: call   QWORD PTR [rax+0xf8]
    0x220747c: mov    rdi,rbx
    0x220747f: mov    esi,eax
    0x2207481: call   1ea4270 <GameCore::Definition::Project_YieldConversion::SetDatabaseRowId(int)@plt>
    0x2207486: mov    rax,QWORD PTR [r14]
    0x2207489: mov    esi,0x1
    0x220748e: mov    rdi,r14
    0x2207491: call   QWORD PTR [rax+0xf8]
    0x2207497: mov    rdi,rbx
    0x220749a: mov    esi,eax
    0x220749c: call   1e187b0 <GameCore::Definition::Project_YieldConversion::SetPercentOfProductionRate(int)@plt>
    0x22074a1: mov    rax,QWORD PTR [r14]
    0x22074a4: mov    esi,0x2
    0x22074a9: mov    rdi,r14
    0x22074ac: call   QWORD PTR [rax+0xe8]
    0x22074b2: mov    rdi,rbx
    0x22074b5: mov    rsi,rax
    0x22074b8: call   1e28c60 <GameCore::Definition::Project_YieldConversion::SetProjectType(char const*)@plt>
    0x22074bd: mov    rax,QWORD PTR [r14]
    0x22074c0: mov    esi,0x3
    0x22074c5: mov    rdi,r14
    0x22074c8: call   QWORD PTR [rax+0xe8]
    0x22074ce: mov    rdi,rbx
    0x22074d1: mov    rsi,rax
    0x22074d4: call   1e52a90 <GameCore::Definition::Project_YieldConversion::SetYieldType(char const*)@plt>
    0x22074d9: mov    rax,rbx
    0x22074dc: add    rsp,0x8
    0x22074e0: pop    rbx
    0x22074e1: pop    r14
    0x22074e3: ret
    0x22074e4: mov    r14,rax
    0x22074e7: mov    rdi,rbx
    0x22074ea: call   1e79f60 <operator delete(void*)@plt>
    0x22074ef: mov    rdi,r14
    0x22074f2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2207440";
}
// XP2 pending 0x2207500
const char * GameCore::Definition::Project_YieldConversionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2207500: lea    rax,[rip+0xc381ef]        # 2e3f6f6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9ad6>
    0x2207507: ret
    */
    throw "TODO: reconstruct 0x2207500";
}
// XP2 pending 0x2207510
const char * GameCore::Definition::Project_YieldConversionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2207510: lea    rax,[rip+0xc3820d]        # 2e3f724 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9b04>
    0x2207517: ret
    */
    throw "TODO: reconstruct 0x2207510";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Project_YieldConversionProjectReferencePropertyBuilder
// XP2 pending 0x229be20
const char * GameCore::Definition::Project_YieldConversionProjectReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229be20: lea    rax,[rip+0xbb7561]        # 2e53388 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1d768>
    0x229be27: ret
    */
    throw "TODO: reconstruct 0x229be20";
}
// XP2 pending 0x229be50
void GameCore::Definition::Project_YieldConversionProjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_YieldConversion * project_YieldConversion, const GameCore::Definition::Project * projectReference) {
    /* XP2 assembly
    0x229be50: jmp    1e438a0 <GameCore::Definition::Project_YieldConversion::SetProjectReference(GameCore::Definition::Project const*)@plt>
    */
    throw "TODO: reconstruct 0x229be50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Project_YieldConversionYieldReferencePropertyBuilder
// XP2 pending 0x229be70
const char * GameCore::Definition::Project_YieldConversionYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229be70: lea    rax,[rip+0xbb75b3]        # 2e5342a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1d80a>
    0x229be77: ret
    */
    throw "TODO: reconstruct 0x229be70";
}
// XP2 pending 0x229be80
void GameCore::Definition::Project_YieldConversionYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_YieldConversion * project_YieldConversion, const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x229be80: jmp    1ea66f0 <GameCore::Definition::Project_YieldConversion::SetYieldReference(GameCore::Definition::Yield const*)@plt>
    */
    throw "TODO: reconstruct 0x229be80";
}
#endif // XP2 scaffold
