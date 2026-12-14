
#if 0 // XP2 scaffold
// GameCore::Definition::GovernorReplace
// XP2 pending 0x22373d0
GameCore::Definition::GovernorReplace::GovernorReplace() {
    /* XP2 assembly
    0x22373d0: push   r15
    0x22373d2: push   r14
    0x22373d4: push   rbx
    0x22373d5: mov    rbx,rdi
    0x22373d8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22373dd: mov    rax,QWORD PTR [rip+0x18d16a4]        # 3b08a88 <vtable for GameCore::Definition::GovernorReplace+0xe34e0>
    0x22373e4: add    rax,0x10
    0x22373e8: mov    QWORD PTR [rbx],rax
    0x22373eb: lea    r14,[rbx+0x18]
    0x22373ef: mov    rdi,r14
    0x22373f2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22373f7: lea    rdi,[rbx+0x20]
    0x22373fb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2237400: pop    rbx
    0x2237401: pop    r14
    0x2237403: pop    r15
    0x2237405: ret
    0x2237406: mov    r15,rax
    0x2237409: mov    rdi,r14
    0x223740c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2237411: jmp    2237416
    0x2237413: mov    r15,rax
    0x2237416: mov    rdi,rbx
    0x2237419: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223741e: mov    rdi,r15
    0x2237421: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22373d0";
}
// XP2 pending 0x227cae0
GameCore::Definition::GovernorReplace::~GovernorReplace() {
    /* XP2 assembly
    0x227cae0: push   rbx
    0x227cae1: mov    rbx,rdi
    0x227cae4: mov    rax,QWORD PTR [rip+0x188bf9d]        # 3b08a88 <vtable for GameCore::Definition::GovernorReplace+0xe34e0>
    0x227caeb: add    rax,0x10
    0x227caef: mov    QWORD PTR [rbx],rax
    0x227caf2: lea    rdi,[rbx+0x20]
    0x227caf6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cafb: lea    rdi,[rbx+0x18]
    0x227caff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cb04: mov    rdi,rbx
    0x227cb07: pop    rbx
    0x227cb08: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227cae0";
}
// XP2 pending 0x227cb10
GameCore::Definition::GovernorReplace::~GovernorReplace() {
    /* XP2 assembly
    0x227cb10: push   rbx
    0x227cb11: mov    rbx,rdi
    0x227cb14: call   1e429d0 <GameCore::Definition::GovernorReplace::~GovernorReplace()@plt>
    0x227cb19: mov    rdi,rbx
    0x227cb1c: pop    rbx
    0x227cb1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227cb10";
}
// XP2 pending 0x2295ae0
int32 GameCore::Definition::GovernorReplace::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2295ae0: mov    eax,DWORD PTR [rdi+0x10]
    0x2295ae3: ret
    */
    throw "TODO: reconstruct 0x2295ae0";
}
// XP2 pending 0x2237430
void GameCore::Definition::GovernorReplace::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2237430: mov    DWORD PTR [rdi+0x10],esi
    0x2237433: ret
    */
    throw "TODO: reconstruct 0x2237430";
}
// XP2 pending 0x22d74f0
void GameCore::Definition::GovernorReplace::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22d74f0: mov    DWORD PTR [rdi+0x14],esi
    0x22d74f3: ret
    */
    throw "TODO: reconstruct 0x22d74f0";
}
// XP2 pending 0x21fbfe0
void GameCore::Definition::GovernorReplace::SetReplacesGovernorType(const char * replacesGovernorType) {
    /* XP2 assembly
    0x21fbfe0: add    rdi,0x18
    0x21fbfe4: test   rsi,rsi
    0x21fbfe7: je     21fbfee
    0x21fbfe9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fbfee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fbfe0";
}
// XP2 pending 0x21fc000
void GameCore::Definition::GovernorReplace::SetUniqueGovernorType(const char * uniqueGovernorType) {
    /* XP2 assembly
    0x21fc000: add    rdi,0x20
    0x21fc004: test   rsi,rsi
    0x21fc007: je     21fc00e
    0x21fc009: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fc00e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fc000";
}
// XP2 pending 0x2295b00
void GameCore::Definition::GovernorReplace::SetBaseGovernorReference(const GameCore::Definition::Governor * baseGovernorReference) {
    /* XP2 assembly
    0x2295b00: mov    QWORD PTR [rdi+0x28],rsi
    0x2295b04: ret
    */
    throw "TODO: reconstruct 0x2295b00";
}
// XP2 pending 0x2295b30
void GameCore::Definition::GovernorReplace::SetReplacementGovernorReference(const GameCore::Definition::Governor * replacementGovernorReference) {
    /* XP2 assembly
    0x2295b30: mov    QWORD PTR [rdi+0x30],rsi
    0x2295b34: ret
    */
    throw "TODO: reconstruct 0x2295b30";
}
// XP2 pending 0x231c6c0
void GameCore::Definition::GovernorReplace::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231c6c0: ret
    */
    throw "TODO: reconstruct 0x231c6c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorReplaceBaseGovernorReferencePropertyBuilder
// XP2 pending 0x2295ab0
const char * GameCore::Definition::GovernorReplaceBaseGovernorReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2295ab0: lea    rax,[rip+0xbb7e7b]        # 2e4d932 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x17d12>
    0x2295ab7: ret
    */
    throw "TODO: reconstruct 0x2295ab0";
}
// XP2 pending 0x2295af0
void GameCore::Definition::GovernorReplaceBaseGovernorReferencePropertyBuilder::AssignProperty(GameCore::Definition::GovernorReplace * governorReplace, const GameCore::Definition::Governor * baseGovernorReference) {
    /* XP2 assembly
    0x2295af0: jmp    1ed88d0 <GameCore::Definition::GovernorReplace::SetBaseGovernorReference(GameCore::Definition::Governor const*)@plt>
    */
    throw "TODO: reconstruct 0x2295af0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorReplaceCollectionBuilder
// XP2 pending 0x21fc020
GameCore::Definition::GovernorReplace * GameCore::Definition::GovernorReplaceCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fc020: push   r14
    0x21fc022: push   rbx
    0x21fc023: push   rax
    0x21fc024: mov    r14,rdi
    0x21fc027: mov    edi,0x38
    0x21fc02c: call   1e72570 <operator new(unsigned long)@plt>
    0x21fc031: mov    rbx,rax
    0x21fc034: xorps  xmm0,xmm0
    0x21fc037: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21fc03b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fc03f: movaps XMMWORD PTR [rbx],xmm0
    0x21fc042: mov    QWORD PTR [rbx+0x30],0x0
    0x21fc04a: mov    rdi,rbx
    0x21fc04d: call   1e20690 <GameCore::Definition::GovernorReplace::GovernorReplace()@plt>
    0x21fc052: mov    rax,QWORD PTR [r14]
    0x21fc055: xor    esi,esi
    0x21fc057: mov    rdi,r14
    0x21fc05a: call   QWORD PTR [rax+0xf8]
    0x21fc060: mov    rdi,rbx
    0x21fc063: mov    esi,eax
    0x21fc065: call   1fb51a0 <GameCore::Definition::GovernorReplace::SetDatabaseRowId(int)@plt>
    0x21fc06a: mov    rax,QWORD PTR [r14]
    0x21fc06d: mov    esi,0x1
    0x21fc072: mov    rdi,r14
    0x21fc075: call   QWORD PTR [rax+0xe8]
    0x21fc07b: mov    rdi,rbx
    0x21fc07e: mov    rsi,rax
    0x21fc081: call   1e28200 <GameCore::Definition::GovernorReplace::SetReplacesGovernorType(char const*)@plt>
    0x21fc086: mov    rax,QWORD PTR [r14]
    0x21fc089: mov    esi,0x2
    0x21fc08e: mov    rdi,r14
    0x21fc091: call   QWORD PTR [rax+0xe8]
    0x21fc097: mov    rdi,rbx
    0x21fc09a: mov    rsi,rax
    0x21fc09d: call   1f52de0 <GameCore::Definition::GovernorReplace::SetUniqueGovernorType(char const*)@plt>
    0x21fc0a2: mov    rax,rbx
    0x21fc0a5: add    rsp,0x8
    0x21fc0a9: pop    rbx
    0x21fc0aa: pop    r14
    0x21fc0ac: ret
    0x21fc0ad: mov    r14,rax
    0x21fc0b0: mov    rdi,rbx
    0x21fc0b3: call   1e79f60 <operator delete(void*)@plt>
    0x21fc0b8: mov    rdi,r14
    0x21fc0bb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fc020";
}
// XP2 pending 0x21fc0c0
const char * GameCore::Definition::GovernorReplaceCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fc0c0: lea    rax,[rip+0xc3fe11]        # 2e3bed8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x62b8>
    0x21fc0c7: ret
    */
    throw "TODO: reconstruct 0x21fc0c0";
}
// XP2 pending 0x21fc0d0
const char * GameCore::Definition::GovernorReplaceCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fc0d0: lea    rax,[rip+0xc3fe27]        # 2e3befe <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x62de>
    0x21fc0d7: ret
    */
    throw "TODO: reconstruct 0x21fc0d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorReplaceReplacementGovernorReferencePropertyBuilder
// XP2 pending 0x2295b10
const char * GameCore::Definition::GovernorReplaceReplacementGovernorReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2295b10: lea    rax,[rip+0xbb7ec0]        # 2e4d9d7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x17db7>
    0x2295b17: ret
    */
    throw "TODO: reconstruct 0x2295b10";
}
// XP2 pending 0x2295b20
void GameCore::Definition::GovernorReplaceReplacementGovernorReferencePropertyBuilder::AssignProperty(GameCore::Definition::GovernorReplace * governorReplace, const GameCore::Definition::Governor * replacementGovernorReference) {
    /* XP2 assembly
    0x2295b20: jmp    1f695d0 <GameCore::Definition::GovernorReplace::SetReplacementGovernorReference(GameCore::Definition::Governor const*)@plt>
    */
    throw "TODO: reconstruct 0x2295b20";
}
#endif // XP2 scaffold
