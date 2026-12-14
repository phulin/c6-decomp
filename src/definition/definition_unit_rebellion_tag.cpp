
#if 0 // XP2 scaffold
// GameCore::Definition::Unit_RebellionTag
// XP2 pending 0x2277290
GameCore::Definition::Unit_RebellionTag::Unit_RebellionTag() {
    /* XP2 assembly
    0x2277290: push   r15
    0x2277292: push   r14
    0x2277294: push   rbx
    0x2277295: mov    rbx,rdi
    0x2277298: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x227729d: mov    rax,QWORD PTR [rip+0x189bef4]        # 3b13198 <vtable for GameCore::Definition::Unit_RebellionTag+0xeaf70>
    0x22772a4: add    rax,0x10
    0x22772a8: mov    QWORD PTR [rbx],rax
    0x22772ab: lea    r14,[rbx+0x20]
    0x22772af: mov    rdi,r14
    0x22772b2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22772b7: lea    rdi,[rbx+0x28]
    0x22772bb: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22772c0: pop    rbx
    0x22772c1: pop    r14
    0x22772c3: pop    r15
    0x22772c5: ret
    0x22772c6: mov    r15,rax
    0x22772c9: mov    rdi,r14
    0x22772cc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22772d1: jmp    22772d6
    0x22772d3: mov    r15,rax
    0x22772d6: mov    rdi,rbx
    0x22772d9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22772de: mov    rdi,r15
    0x22772e1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2277290";
}
// XP2 pending 0x2281b30
GameCore::Definition::Unit_RebellionTag::~Unit_RebellionTag() {
    /* XP2 assembly
    0x2281b30: push   rbx
    0x2281b31: mov    rbx,rdi
    0x2281b34: mov    rax,QWORD PTR [rip+0x189165d]        # 3b13198 <vtable for GameCore::Definition::Unit_RebellionTag+0xeaf70>
    0x2281b3b: add    rax,0x10
    0x2281b3f: mov    QWORD PTR [rbx],rax
    0x2281b42: lea    rdi,[rbx+0x28]
    0x2281b46: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281b4b: lea    rdi,[rbx+0x20]
    0x2281b4f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281b54: mov    rdi,rbx
    0x2281b57: pop    rbx
    0x2281b58: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2281b30";
}
// XP2 pending 0x2281b60
GameCore::Definition::Unit_RebellionTag::~Unit_RebellionTag() {
    /* XP2 assembly
    0x2281b60: push   rbx
    0x2281b61: mov    rbx,rdi
    0x2281b64: call   1ea3ec0 <GameCore::Definition::Unit_RebellionTag::~Unit_RebellionTag()@plt>
    0x2281b69: mov    rdi,rbx
    0x2281b6c: pop    rbx
    0x2281b6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2281b60";
}
// XP2 pending 0x22772f0
void GameCore::Definition::Unit_RebellionTag::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22772f0: mov    DWORD PTR [rdi+0x10],esi
    0x22772f3: ret
    */
    throw "TODO: reconstruct 0x22772f0";
}
// XP2 pending 0x23109f0
void GameCore::Definition::Unit_RebellionTag::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x23109f0: mov    DWORD PTR [rdi+0x14],esi
    0x23109f3: ret
    */
    throw "TODO: reconstruct 0x23109f0";
}
// XP2 pending 0x221e590
void GameCore::Definition::Unit_RebellionTag::SetForbiddenTag(const char * forbiddenTag) {
    /* XP2 assembly
    0x221e590: push   r14
    0x221e592: push   rbx
    0x221e593: push   rax
    0x221e594: mov    rbx,rdi
    0x221e597: test   rsi,rsi
    0x221e59a: je     221e5c6
    0x221e59c: mov    r14,rsp
    0x221e59f: mov    rdi,r14
    0x221e5a2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221e5a7: add    rbx,0x28
    0x221e5ab: mov    rdi,rbx
    0x221e5ae: mov    rsi,r14
    0x221e5b1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221e5b6: mov    rdi,rsp
    0x221e5b9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221e5be: add    rsp,0x8
    0x221e5c2: pop    rbx
    0x221e5c3: pop    r14
    0x221e5c5: ret
    0x221e5c6: add    rbx,0x28
    0x221e5ca: mov    rdi,rbx
    0x221e5cd: add    rsp,0x8
    0x221e5d1: pop    rbx
    0x221e5d2: pop    r14
    0x221e5d4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221e5d9: mov    rbx,rax
    0x221e5dc: mov    rdi,rsp
    0x221e5df: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221e5e4: mov    rdi,rbx
    0x221e5e7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221e590";
}
// XP2 pending 0x2277300
void GameCore::Definition::Unit_RebellionTag::SetNumCreated(int32 numCreated) {
    /* XP2 assembly
    0x2277300: mov    DWORD PTR [rdi+0x18],esi
    0x2277303: ret
    */
    throw "TODO: reconstruct 0x2277300";
}
// XP2 pending 0x2277310
void GameCore::Definition::Unit_RebellionTag::SetRebellionLevel(int32 rebellionLevel) {
    /* XP2 assembly
    0x2277310: mov    DWORD PTR [rdi+0x1c],esi
    0x2277313: ret
    */
    throw "TODO: reconstruct 0x2277310";
}
// XP2 pending 0x221e5f0
void GameCore::Definition::Unit_RebellionTag::SetTag(const char * tag) {
    /* XP2 assembly
    0x221e5f0: add    rdi,0x20
    0x221e5f4: test   rsi,rsi
    0x221e5f7: je     221e5fe
    0x221e5f9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221e5fe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x221e5f0";
}
// XP2 pending 0x231ed80
void GameCore::Definition::Unit_RebellionTag::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ed80: ret
    */
    throw "TODO: reconstruct 0x231ed80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Unit_RebellionTagCollectionBuilder
// XP2 pending 0x221e610
GameCore::Definition::Unit_RebellionTag * GameCore::Definition::Unit_RebellionTagCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221e610: push   r14
    0x221e612: push   rbx
    0x221e613: push   rax
    0x221e614: mov    rbx,rdi
    0x221e617: mov    edi,0x38
    0x221e61c: call   1e72570 <operator new(unsigned long)@plt>
    0x221e621: mov    r14,rax
    0x221e624: xorps  xmm0,xmm0
    0x221e627: movaps XMMWORD PTR [r14+0x20],xmm0
    0x221e62c: movaps XMMWORD PTR [r14+0x10],xmm0
    0x221e631: movaps XMMWORD PTR [r14],xmm0
    0x221e635: mov    QWORD PTR [r14+0x30],0x0
    0x221e63d: mov    rdi,r14
    0x221e640: call   1ec68f0 <GameCore::Definition::Unit_RebellionTag::Unit_RebellionTag()@plt>
    0x221e645: mov    rax,QWORD PTR [rbx]
    0x221e648: xor    esi,esi
    0x221e64a: mov    rdi,rbx
    0x221e64d: call   QWORD PTR [rax+0xf8]
    0x221e653: mov    rdi,r14
    0x221e656: mov    esi,eax
    0x221e658: call   1efa2b0 <GameCore::Definition::Unit_RebellionTag::SetDatabaseRowId(int)@plt>
    0x221e65d: mov    rax,QWORD PTR [rbx]
    0x221e660: mov    esi,0x1
    0x221e665: mov    rdi,rbx
    0x221e668: call   QWORD PTR [rax+0xd0]
    0x221e66e: cmp    eax,0x5
    0x221e671: jne    221e67a
    0x221e673: xor    esi,esi
    0x221e675: mov    rdi,r14
    0x221e678: jmp    221e691
    0x221e67a: mov    rax,QWORD PTR [rbx]
    0x221e67d: mov    esi,0x1
    0x221e682: mov    rdi,rbx
    0x221e685: call   QWORD PTR [rax+0xe8]
    0x221e68b: mov    rdi,r14
    0x221e68e: mov    rsi,rax
    0x221e691: call   1f4f290 <GameCore::Definition::Unit_RebellionTag::SetForbiddenTag(char const*)@plt>
    0x221e696: mov    rax,QWORD PTR [rbx]
    0x221e699: mov    esi,0x2
    0x221e69e: mov    rdi,rbx
    0x221e6a1: call   QWORD PTR [rax+0xf8]
    0x221e6a7: mov    rdi,r14
    0x221e6aa: mov    esi,eax
    0x221e6ac: call   1f15850 <GameCore::Definition::Unit_RebellionTag::SetNumCreated(int)@plt>
    0x221e6b1: mov    rax,QWORD PTR [rbx]
    0x221e6b4: mov    esi,0x3
    0x221e6b9: mov    rdi,rbx
    0x221e6bc: call   QWORD PTR [rax+0xf8]
    0x221e6c2: mov    rdi,r14
    0x221e6c5: mov    esi,eax
    0x221e6c7: call   1e849c0 <GameCore::Definition::Unit_RebellionTag::SetRebellionLevel(int)@plt>
    0x221e6cc: mov    rax,QWORD PTR [rbx]
    0x221e6cf: mov    esi,0x4
    0x221e6d4: mov    rdi,rbx
    0x221e6d7: call   QWORD PTR [rax+0xe8]
    0x221e6dd: mov    rdi,r14
    0x221e6e0: mov    rsi,rax
    0x221e6e3: call   1e2a020 <GameCore::Definition::Unit_RebellionTag::SetTag(char const*)@plt>
    0x221e6e8: mov    rax,r14
    0x221e6eb: add    rsp,0x8
    0x221e6ef: pop    rbx
    0x221e6f0: pop    r14
    0x221e6f2: ret
    0x221e6f3: mov    rbx,rax
    0x221e6f6: mov    rdi,r14
    0x221e6f9: call   1e79f60 <operator delete(void*)@plt>
    0x221e6fe: mov    rdi,rbx
    0x221e701: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221e610";
}
// XP2 pending 0x221e710
const char * GameCore::Definition::Unit_RebellionTagCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221e710: lea    rax,[rip+0xc24e15]        # 2e4352c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd90c>
    0x221e717: ret
    */
    throw "TODO: reconstruct 0x221e710";
}
// XP2 pending 0x221e720
const char * GameCore::Definition::Unit_RebellionTagCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221e720: lea    rax,[rip+0xc24e2d]        # 2e43554 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd934>
    0x221e727: ret
    */
    throw "TODO: reconstruct 0x221e720";
}
#endif // XP2 scaffold
