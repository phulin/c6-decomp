
#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribeForce
// XP2 pending 0x22224e0
GameCore::Definition::BarbarianTribeForce::BarbarianTribeForce() {
    /* XP2 assembly
    0x22224e0: push   r15
    0x22224e2: push   r14
    0x22224e4: push   r12
    0x22224e6: push   rbx
    0x22224e7: push   rax
    0x22224e8: mov    rbx,rdi
    0x22224eb: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22224f0: mov    rax,QWORD PTR [rip+0x18f6819]        # 3b18d10 <vtable for GameCore::Definition::BarbarianTribeForce+0xf5528>
    0x22224f7: add    rax,0x10
    0x22224fb: mov    QWORD PTR [rbx],rax
    0x22224fe: lea    r14,[rbx+0x18]
    0x2222502: mov    rdi,r14
    0x2222505: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222250a: lea    r12,[rbx+0x20]
    0x222250e: mov    rdi,r12
    0x2222511: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2222516: lea    rdi,[rbx+0x30]
    0x222251a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222251f: add    rsp,0x8
    0x2222523: pop    rbx
    0x2222524: pop    r12
    0x2222526: pop    r14
    0x2222528: pop    r15
    0x222252a: ret
    0x222252b: mov    r15,rax
    0x222252e: mov    rdi,r12
    0x2222531: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2222536: jmp    222253b
    0x2222538: mov    r15,rax
    0x222253b: mov    rdi,r14
    0x222253e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2222543: jmp    2222548
    0x2222545: mov    r15,rax
    0x2222548: mov    rdi,rbx
    0x222254b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2222550: mov    rdi,r15
    0x2222553: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22224e0";
}
// XP2 pending 0x22788c0
GameCore::Definition::BarbarianTribeForce::~BarbarianTribeForce() {
    /* XP2 assembly
    0x22788c0: push   rbx
    0x22788c1: mov    rbx,rdi
    0x22788c4: mov    rax,QWORD PTR [rip+0x18a0445]        # 3b18d10 <vtable for GameCore::Definition::BarbarianTribeForce+0xf5528>
    0x22788cb: add    rax,0x10
    0x22788cf: mov    QWORD PTR [rbx],rax
    0x22788d2: lea    rdi,[rbx+0x30]
    0x22788d6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22788db: lea    rdi,[rbx+0x20]
    0x22788df: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22788e4: lea    rdi,[rbx+0x18]
    0x22788e8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22788ed: mov    rdi,rbx
    0x22788f0: pop    rbx
    0x22788f1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x22788c0";
}
// XP2 pending 0x2278900
GameCore::Definition::BarbarianTribeForce::~BarbarianTribeForce() {
    /* XP2 assembly
    0x2278900: push   rbx
    0x2278901: mov    rbx,rdi
    0x2278904: call   1e739a0 <GameCore::Definition::BarbarianTribeForce::~BarbarianTribeForce()@plt>
    0x2278909: mov    rdi,rbx
    0x227890c: pop    rbx
    0x227890d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2278900";
}
// XP2 pending 0x2222560
void GameCore::Definition::BarbarianTribeForce::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2222560: mov    DWORD PTR [rdi+0x10],esi
    0x2222563: ret
    */
    throw "TODO: reconstruct 0x2222560";
}
// XP2 pending 0x22ada30
void GameCore::Definition::BarbarianTribeForce::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22ada30: mov    DWORD PTR [rdi+0x14],esi
    0x22ada33: ret
    */
    throw "TODO: reconstruct 0x22ada30";
}
// XP2 pending 0x21e9f70
void GameCore::Definition::BarbarianTribeForce::SetAttackForceType(const char * attackForceType) {
    /* XP2 assembly
    0x21e9f70: add    rdi,0x18
    0x21e9f74: test   rsi,rsi
    0x21e9f77: je     21e9f7e
    0x21e9f79: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e9f7e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21e9f70";
}
// XP2 pending 0x21e9f90
void GameCore::Definition::BarbarianTribeForce::SetSpecificTribeType(const char * specificTribeType) {
    /* XP2 assembly
    0x21e9f90: push   r14
    0x21e9f92: push   rbx
    0x21e9f93: push   rax
    0x21e9f94: mov    rbx,rdi
    0x21e9f97: test   rsi,rsi
    0x21e9f9a: je     21e9fc6
    0x21e9f9c: mov    r14,rsp
    0x21e9f9f: mov    rdi,r14
    0x21e9fa2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e9fa7: add    rbx,0x20
    0x21e9fab: mov    rdi,rbx
    0x21e9fae: mov    rsi,r14
    0x21e9fb1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21e9fb6: mov    rdi,rsp
    0x21e9fb9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e9fbe: add    rsp,0x8
    0x21e9fc2: pop    rbx
    0x21e9fc3: pop    r14
    0x21e9fc5: ret
    0x21e9fc6: add    rbx,0x20
    0x21e9fca: mov    rdi,rbx
    0x21e9fcd: add    rsp,0x8
    0x21e9fd1: pop    rbx
    0x21e9fd2: pop    r14
    0x21e9fd4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21e9fd9: mov    rbx,rax
    0x21e9fdc: mov    rdi,rsp
    0x21e9fdf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e9fe4: mov    rdi,rbx
    0x21e9fe7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e9f90";
}
// XP2 pending 0x21e9ff0
void GameCore::Definition::BarbarianTribeForce::SetTribeType(const char * tribeType) {
    /* XP2 assembly
    0x21e9ff0: push   r14
    0x21e9ff2: push   rbx
    0x21e9ff3: push   rax
    0x21e9ff4: mov    rbx,rdi
    0x21e9ff7: test   rsi,rsi
    0x21e9ffa: je     21ea026
    0x21e9ffc: mov    r14,rsp
    0x21e9fff: mov    rdi,r14
    0x21ea002: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ea007: add    rbx,0x30
    0x21ea00b: mov    rdi,rbx
    0x21ea00e: mov    rsi,r14
    0x21ea011: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ea016: mov    rdi,rsp
    0x21ea019: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ea01e: add    rsp,0x8
    0x21ea022: pop    rbx
    0x21ea023: pop    r14
    0x21ea025: ret
    0x21ea026: add    rbx,0x30
    0x21ea02a: mov    rdi,rbx
    0x21ea02d: add    rsp,0x8
    0x21ea031: pop    rbx
    0x21ea032: pop    r14
    0x21ea034: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ea039: mov    rbx,rax
    0x21ea03c: mov    rdi,rsp
    0x21ea03f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ea044: mov    rdi,rbx
    0x21ea047: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e9ff0";
}
// XP2 pending 0x231ae10
void GameCore::Definition::BarbarianTribeForce::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ae10: ret
    */
    throw "TODO: reconstruct 0x231ae10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribeForceCollectionBuilder
// XP2 pending 0x21ea050
GameCore::Definition::BarbarianTribeForce * GameCore::Definition::BarbarianTribeForceCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21ea050: push   r14
    0x21ea052: push   rbx
    0x21ea053: push   rax
    0x21ea054: mov    rbx,rdi
    0x21ea057: mov    edi,0x40
    0x21ea05c: call   1e72570 <operator new(unsigned long)@plt>
    0x21ea061: mov    r14,rax
    0x21ea064: xorps  xmm0,xmm0
    0x21ea067: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21ea06c: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21ea071: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21ea076: movaps XMMWORD PTR [r14],xmm0
    0x21ea07a: mov    rdi,r14
    0x21ea07d: call   1f83f40 <GameCore::Definition::BarbarianTribeForce::BarbarianTribeForce()@plt>
    0x21ea082: mov    rax,QWORD PTR [rbx]
    0x21ea085: xor    esi,esi
    0x21ea087: mov    rdi,rbx
    0x21ea08a: call   QWORD PTR [rax+0xf8]
    0x21ea090: mov    rdi,r14
    0x21ea093: mov    esi,eax
    0x21ea095: call   1f14920 <GameCore::Definition::BarbarianTribeForce::SetDatabaseRowId(int)@plt>
    0x21ea09a: mov    rax,QWORD PTR [rbx]
    0x21ea09d: mov    esi,0x1
    0x21ea0a2: mov    rdi,rbx
    0x21ea0a5: call   QWORD PTR [rax+0xe8]
    0x21ea0ab: mov    rdi,r14
    0x21ea0ae: mov    rsi,rax
    0x21ea0b1: call   1ef5350 <GameCore::Definition::BarbarianTribeForce::SetAttackForceType(char const*)@plt>
    0x21ea0b6: mov    rax,QWORD PTR [rbx]
    0x21ea0b9: mov    esi,0x2
    0x21ea0be: mov    rdi,rbx
    0x21ea0c1: call   QWORD PTR [rax+0xd0]
    0x21ea0c7: cmp    eax,0x5
    0x21ea0ca: jne    21ea0d3
    0x21ea0cc: xor    esi,esi
    0x21ea0ce: mov    rdi,r14
    0x21ea0d1: jmp    21ea0ea
    0x21ea0d3: mov    rax,QWORD PTR [rbx]
    0x21ea0d6: mov    esi,0x2
    0x21ea0db: mov    rdi,rbx
    0x21ea0de: call   QWORD PTR [rax+0xe8]
    0x21ea0e4: mov    rdi,r14
    0x21ea0e7: mov    rsi,rax
    0x21ea0ea: call   1e7e1a0 <GameCore::Definition::BarbarianTribeForce::SetSpecificTribeType(char const*)@plt>
    0x21ea0ef: mov    rax,QWORD PTR [rbx]
    0x21ea0f2: mov    esi,0x3
    0x21ea0f7: mov    rdi,rbx
    0x21ea0fa: call   QWORD PTR [rax+0xd0]
    0x21ea100: cmp    eax,0x5
    0x21ea103: jne    21ea10c
    0x21ea105: xor    esi,esi
    0x21ea107: mov    rdi,r14
    0x21ea10a: jmp    21ea123
    0x21ea10c: mov    rax,QWORD PTR [rbx]
    0x21ea10f: mov    esi,0x3
    0x21ea114: mov    rdi,rbx
    0x21ea117: call   QWORD PTR [rax+0xe8]
    0x21ea11d: mov    rdi,r14
    0x21ea120: mov    rsi,rax
    0x21ea123: call   1ed40b0 <GameCore::Definition::BarbarianTribeForce::SetTribeType(char const*)@plt>
    0x21ea128: mov    rax,r14
    0x21ea12b: add    rsp,0x8
    0x21ea12f: pop    rbx
    0x21ea130: pop    r14
    0x21ea132: ret
    0x21ea133: mov    rbx,rax
    0x21ea136: mov    rdi,r14
    0x21ea139: call   1e79f60 <operator delete(void*)@plt>
    0x21ea13e: mov    rdi,rbx
    0x21ea141: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ea050";
}
// XP2 pending 0x21ea150
const char * GameCore::Definition::BarbarianTribeForceCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21ea150: lea    rax,[rip+0xc4c694]        # 2e367eb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xbcb>
    0x21ea157: ret
    */
    throw "TODO: reconstruct 0x21ea150";
}
// XP2 pending 0x21ea160
const char * GameCore::Definition::BarbarianTribeForceCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ea160: lea    rax,[rip+0xc4c6ae]        # 2e36815 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xbf5>
    0x21ea167: ret
    */
    throw "TODO: reconstruct 0x21ea160";
}
#endif // XP2 scaffold
