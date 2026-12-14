
#if 0 // XP2 scaffold
// GameCore::Definition::Building_YieldPerEra
// XP2 pending 0x2228330
GameCore::Definition::Building_YieldPerEra::Building_YieldPerEra() {
    /* XP2 assembly
    0x2228330: push   r15
    0x2228332: push   r14
    0x2228334: push   rbx
    0x2228335: mov    rbx,rdi
    0x2228338: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222833d: mov    rax,QWORD PTR [rip+0x18f3d2c]        # 3b1c070 <vtable for GameCore::Definition::Building_YieldPerEra+0xf81c8>
    0x2228344: add    rax,0x10
    0x2228348: mov    QWORD PTR [rbx],rax
    0x222834b: lea    r14,[rbx+0x28]
    0x222834f: mov    rdi,r14
    0x2228352: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2228357: lea    rdi,[rbx+0x30]
    0x222835b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2228360: pop    rbx
    0x2228361: pop    r14
    0x2228363: pop    r15
    0x2228365: ret
    0x2228366: mov    r15,rax
    0x2228369: mov    rdi,r14
    0x222836c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2228371: jmp    2228376
    0x2228373: mov    r15,rax
    0x2228376: mov    rdi,rbx
    0x2228379: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222837e: mov    rdi,r15
    0x2228381: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2228330";
}
// XP2 pending 0x2279820
GameCore::Definition::Building_YieldPerEra::~Building_YieldPerEra() {
    /* XP2 assembly
    0x2279820: push   rbx
    0x2279821: mov    rbx,rdi
    0x2279824: mov    rax,QWORD PTR [rip+0x18a2845]        # 3b1c070 <vtable for GameCore::Definition::Building_YieldPerEra+0xf81c8>
    0x227982b: add    rax,0x10
    0x227982f: mov    QWORD PTR [rbx],rax
    0x2279832: lea    rdi,[rbx+0x30]
    0x2279836: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227983b: lea    rdi,[rbx+0x28]
    0x227983f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279844: mov    rdi,rbx
    0x2279847: pop    rbx
    0x2279848: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2279820";
}
// XP2 pending 0x2279850
GameCore::Definition::Building_YieldPerEra::~Building_YieldPerEra() {
    /* XP2 assembly
    0x2279850: push   rbx
    0x2279851: mov    rbx,rdi
    0x2279854: call   1e9e750 <GameCore::Definition::Building_YieldPerEra::~Building_YieldPerEra()@plt>
    0x2279859: mov    rdi,rbx
    0x227985c: pop    rbx
    0x227985d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2279850";
}
// XP2 pending 0x2287130
int32 GameCore::Definition::Building_YieldPerEra::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2287130: mov    eax,DWORD PTR [rdi+0x10]
    0x2287133: ret
    */
    throw "TODO: reconstruct 0x2287130";
}
// XP2 pending 0x2228390
void GameCore::Definition::Building_YieldPerEra::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2228390: mov    DWORD PTR [rdi+0x10],esi
    0x2228393: ret
    */
    throw "TODO: reconstruct 0x2228390";
}
// XP2 pending 0x22b3a20
void GameCore::Definition::Building_YieldPerEra::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22b3a20: mov    DWORD PTR [rdi+0x14],esi
    0x22b3a23: ret
    */
    throw "TODO: reconstruct 0x22b3a20";
}
// XP2 pending 0x21eea60
void GameCore::Definition::Building_YieldPerEra::SetBuildingType(const char * buildingType) {
    /* XP2 assembly
    0x21eea60: push   r14
    0x21eea62: push   rbx
    0x21eea63: push   rax
    0x21eea64: mov    rbx,rsi
    0x21eea67: mov    r14,rdi
    0x21eea6a: lea    rdi,[r14+0x28]
    0x21eea6e: test   rbx,rbx
    0x21eea71: je     21eea85
    0x21eea73: mov    rsi,rbx
    0x21eea76: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21eea7b: mov    rdi,rbx
    0x21eea7e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21eea83: jmp    21eea8c
    0x21eea85: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21eea8a: xor    eax,eax
    0x21eea8c: mov    DWORD PTR [r14+0x18],eax
    0x21eea90: add    rsp,0x8
    0x21eea94: pop    rbx
    0x21eea95: pop    r14
    0x21eea97: ret
    */
    throw "TODO: reconstruct 0x21eea60";
}
// XP2 pending 0x22283a0
void GameCore::Definition::Building_YieldPerEra::SetYieldChange(int32 yieldChange) {
    /* XP2 assembly
    0x22283a0: mov    DWORD PTR [rdi+0x20],esi
    0x22283a3: ret
    */
    throw "TODO: reconstruct 0x22283a0";
}
// XP2 pending 0x21eeaa0
void GameCore::Definition::Building_YieldPerEra::SetYieldType(const char * yieldType) {
    /* XP2 assembly
    0x21eeaa0: push   r14
    0x21eeaa2: push   rbx
    0x21eeaa3: push   rax
    0x21eeaa4: mov    rbx,rsi
    0x21eeaa7: mov    r14,rdi
    0x21eeaaa: lea    rdi,[r14+0x30]
    0x21eeaae: test   rbx,rbx
    0x21eeab1: je     21eeac5
    0x21eeab3: mov    rsi,rbx
    0x21eeab6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21eeabb: mov    rdi,rbx
    0x21eeabe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21eeac3: jmp    21eeacc
    0x21eeac5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21eeaca: xor    eax,eax
    0x21eeacc: mov    DWORD PTR [r14+0x1c],eax
    0x21eead0: add    rsp,0x8
    0x21eead4: pop    rbx
    0x21eead5: pop    r14
    0x21eead7: ret
    */
    throw "TODO: reconstruct 0x21eeaa0";
}
// XP2 pending 0x231b110
void GameCore::Definition::Building_YieldPerEra::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b110: ret
    */
    throw "TODO: reconstruct 0x231b110";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_YieldPerEraCollectionBuilder
// XP2 pending 0x21eeae0
GameCore::Definition::Building_YieldPerEra * GameCore::Definition::Building_YieldPerEraCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21eeae0: push   r14
    0x21eeae2: push   rbx
    0x21eeae3: push   rax
    0x21eeae4: mov    r14,rdi
    0x21eeae7: mov    edi,0x38
    0x21eeaec: call   1e72570 <operator new(unsigned long)@plt>
    0x21eeaf1: mov    rbx,rax
    0x21eeaf4: xorps  xmm0,xmm0
    0x21eeaf7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21eeafb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21eeaff: movaps XMMWORD PTR [rbx],xmm0
    0x21eeb02: mov    QWORD PTR [rbx+0x30],0x0
    0x21eeb0a: mov    rdi,rbx
    0x21eeb0d: call   1eb29a0 <GameCore::Definition::Building_YieldPerEra::Building_YieldPerEra()@plt>
    0x21eeb12: mov    rax,QWORD PTR [r14]
    0x21eeb15: xor    esi,esi
    0x21eeb17: mov    rdi,r14
    0x21eeb1a: call   QWORD PTR [rax+0xf8]
    0x21eeb20: mov    rdi,rbx
    0x21eeb23: mov    esi,eax
    0x21eeb25: call   1f8c930 <GameCore::Definition::Building_YieldPerEra::SetDatabaseRowId(int)@plt>
    0x21eeb2a: mov    rax,QWORD PTR [r14]
    0x21eeb2d: mov    esi,0x1
    0x21eeb32: mov    rdi,r14
    0x21eeb35: call   QWORD PTR [rax+0xe8]
    0x21eeb3b: mov    rdi,rbx
    0x21eeb3e: mov    rsi,rax
    0x21eeb41: call   1f1f480 <GameCore::Definition::Building_YieldPerEra::SetBuildingType(char const*)@plt>
    0x21eeb46: mov    rax,QWORD PTR [r14]
    0x21eeb49: mov    esi,0x2
    0x21eeb4e: mov    rdi,r14
    0x21eeb51: call   QWORD PTR [rax+0xf8]
    0x21eeb57: mov    rdi,rbx
    0x21eeb5a: mov    esi,eax
    0x21eeb5c: call   1f14d20 <GameCore::Definition::Building_YieldPerEra::SetYieldChange(int)@plt>
    0x21eeb61: mov    rax,QWORD PTR [r14]
    0x21eeb64: mov    esi,0x3
    0x21eeb69: mov    rdi,r14
    0x21eeb6c: call   QWORD PTR [rax+0xe8]
    0x21eeb72: mov    rdi,rbx
    0x21eeb75: mov    rsi,rax
    0x21eeb78: call   1f2c2a0 <GameCore::Definition::Building_YieldPerEra::SetYieldType(char const*)@plt>
    0x21eeb7d: mov    rax,rbx
    0x21eeb80: add    rsp,0x8
    0x21eeb84: pop    rbx
    0x21eeb85: pop    r14
    0x21eeb87: ret
    0x21eeb88: mov    r14,rax
    0x21eeb8b: mov    rdi,rbx
    0x21eeb8e: call   1e79f60 <operator delete(void*)@plt>
    0x21eeb93: mov    rdi,r14
    0x21eeb96: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21eeae0";
}
// XP2 pending 0x21eeba0
const char * GameCore::Definition::Building_YieldPerEraCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21eeba0: lea    rax,[rip+0xc49106]        # 2e37cad <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x208d>
    0x21eeba7: ret
    */
    throw "TODO: reconstruct 0x21eeba0";
}
// XP2 pending 0x21eebb0
const char * GameCore::Definition::Building_YieldPerEraCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21eebb0: lea    rax,[rip+0xc49121]        # 2e37cd8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x20b8>
    0x21eebb7: ret
    */
    throw "TODO: reconstruct 0x21eebb0";
}
#endif // XP2 scaffold
