
#if 0 // XP2 scaffold
// GameCore::Definition::AppealHousingChange
// XP2 pending 0x2221b30
GameCore::Definition::AppealHousingChange::AppealHousingChange() {
    /* XP2 assembly
    0x2221b30: push   r15
    0x2221b32: push   r14
    0x2221b34: push   rbx
    0x2221b35: mov    rbx,rdi
    0x2221b38: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2221b3d: mov    rax,QWORD PTR [rip+0x18e81c4]        # 3b09d08 <vtable for GameCore::Definition::AppealHousingChange+0xe65e0>
    0x2221b44: add    rax,0x10
    0x2221b48: mov    QWORD PTR [rbx],rax
    0x2221b4b: lea    r14,[rbx+0x20]
    0x2221b4f: mov    rdi,r14
    0x2221b52: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221b57: lea    rdi,[rbx+0x28]
    0x2221b5b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221b60: pop    rbx
    0x2221b61: pop    r14
    0x2221b63: pop    r15
    0x2221b65: ret
    0x2221b66: mov    r15,rax
    0x2221b69: mov    rdi,r14
    0x2221b6c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2221b71: jmp    2221b76
    0x2221b73: mov    r15,rax
    0x2221b76: mov    rdi,rbx
    0x2221b79: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2221b7e: mov    rdi,r15
    0x2221b81: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2221b30";
}
// XP2 pending 0x22786a0
GameCore::Definition::AppealHousingChange::~AppealHousingChange() {
    /* XP2 assembly
    0x22786a0: push   rbx
    0x22786a1: mov    rbx,rdi
    0x22786a4: mov    rax,QWORD PTR [rip+0x189165d]        # 3b09d08 <vtable for GameCore::Definition::AppealHousingChange+0xe65e0>
    0x22786ab: add    rax,0x10
    0x22786af: mov    QWORD PTR [rbx],rax
    0x22786b2: lea    rdi,[rbx+0x28]
    0x22786b6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22786bb: lea    rdi,[rbx+0x20]
    0x22786bf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22786c4: mov    rdi,rbx
    0x22786c7: pop    rbx
    0x22786c8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x22786a0";
}
// XP2 pending 0x22786d0
GameCore::Definition::AppealHousingChange::~AppealHousingChange() {
    /* XP2 assembly
    0x22786d0: push   rbx
    0x22786d1: mov    rbx,rdi
    0x22786d4: call   1ead890 <GameCore::Definition::AppealHousingChange::~AppealHousingChange()@plt>
    0x22786d9: mov    rdi,rbx
    0x22786dc: pop    rbx
    0x22786dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x22786d0";
}
// XP2 pending 0x228d990
int32 GameCore::Definition::AppealHousingChange::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228d990: mov    eax,DWORD PTR [rdi+0x10]
    0x228d993: ret
    */
    throw "TODO: reconstruct 0x228d990";
}
// XP2 pending 0x2221b90
void GameCore::Definition::AppealHousingChange::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2221b90: mov    DWORD PTR [rdi+0x10],esi
    0x2221b93: ret
    */
    throw "TODO: reconstruct 0x2221b90";
}
// XP2 pending 0x22ab5a0
void GameCore::Definition::AppealHousingChange::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22ab5a0: mov    DWORD PTR [rdi+0x14],esi
    0x22ab5a3: ret
    */
    throw "TODO: reconstruct 0x22ab5a0";
}
// XP2 pending 0x2221ba0
void GameCore::Definition::AppealHousingChange::SetAppealChange(int32 appealChange) {
    /* XP2 assembly
    0x2221ba0: mov    DWORD PTR [rdi+0x18],esi
    0x2221ba3: ret
    */
    throw "TODO: reconstruct 0x2221ba0";
}
// XP2 pending 0x21e92d0
void GameCore::Definition::AppealHousingChange::SetDescription(const char * description) {
    /* XP2 assembly
    0x21e92d0: add    rdi,0x20
    0x21e92d4: test   rsi,rsi
    0x21e92d7: je     21e92de
    0x21e92d9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e92de: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21e92d0";
}
// XP2 pending 0x21e92f0
void GameCore::Definition::AppealHousingChange::SetDistrictType(const char * districtType) {
    /* XP2 assembly
    0x21e92f0: add    rdi,0x28
    0x21e92f4: test   rsi,rsi
    0x21e92f7: je     21e92fe
    0x21e92f9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e92fe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21e92f0";
}
// XP2 pending 0x2221bb0
void GameCore::Definition::AppealHousingChange::SetMinimumValue(int32 minimumValue) {
    /* XP2 assembly
    0x2221bb0: mov    DWORD PTR [rdi+0x1c],esi
    0x2221bb3: ret
    */
    throw "TODO: reconstruct 0x2221bb0";
}
// XP2 pending 0x231acb0
void GameCore::Definition::AppealHousingChange::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231acb0: ret
    */
    throw "TODO: reconstruct 0x231acb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AppealHousingChangeCollectionBuilder
// XP2 pending 0x21e9310
GameCore::Definition::AppealHousingChange * GameCore::Definition::AppealHousingChangeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21e9310: push   r14
    0x21e9312: push   rbx
    0x21e9313: push   rax
    0x21e9314: mov    rbx,rdi
    0x21e9317: mov    edi,0x30
    0x21e931c: call   1e72570 <operator new(unsigned long)@plt>
    0x21e9321: mov    r14,rax
    0x21e9324: xorps  xmm0,xmm0
    0x21e9327: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21e932c: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21e9331: movaps XMMWORD PTR [r14],xmm0
    0x21e9335: mov    rdi,r14
    0x21e9338: call   1f306e0 <GameCore::Definition::AppealHousingChange::AppealHousingChange()@plt>
    0x21e933d: mov    rax,QWORD PTR [rbx]
    0x21e9340: xor    esi,esi
    0x21e9342: mov    rdi,rbx
    0x21e9345: call   QWORD PTR [rax+0xf8]
    0x21e934b: mov    rdi,r14
    0x21e934e: mov    esi,eax
    0x21e9350: call   1edbf70 <GameCore::Definition::AppealHousingChange::SetDatabaseRowId(int)@plt>
    0x21e9355: mov    rax,QWORD PTR [rbx]
    0x21e9358: mov    esi,0x1
    0x21e935d: mov    rdi,rbx
    0x21e9360: call   QWORD PTR [rax+0xf8]
    0x21e9366: mov    rdi,r14
    0x21e9369: mov    esi,eax
    0x21e936b: call   1e90f70 <GameCore::Definition::AppealHousingChange::SetAppealChange(int)@plt>
    0x21e9370: mov    rax,QWORD PTR [rbx]
    0x21e9373: mov    esi,0x2
    0x21e9378: mov    rdi,rbx
    0x21e937b: call   QWORD PTR [rax+0xe8]
    0x21e9381: mov    rdi,r14
    0x21e9384: mov    rsi,rax
    0x21e9387: call   1e11130 <GameCore::Definition::AppealHousingChange::SetDescription(char const*)@plt>
    0x21e938c: mov    rax,QWORD PTR [rbx]
    0x21e938f: mov    esi,0x3
    0x21e9394: mov    rdi,rbx
    0x21e9397: call   QWORD PTR [rax+0xe8]
    0x21e939d: mov    rdi,r14
    0x21e93a0: mov    rsi,rax
    0x21e93a3: call   1facb90 <GameCore::Definition::AppealHousingChange::SetDistrictType(char const*)@plt>
    0x21e93a8: mov    rax,QWORD PTR [rbx]
    0x21e93ab: mov    esi,0x4
    0x21e93b0: mov    rdi,rbx
    0x21e93b3: call   QWORD PTR [rax+0xf8]
    0x21e93b9: mov    rdi,r14
    0x21e93bc: mov    esi,eax
    0x21e93be: call   1fad4d0 <GameCore::Definition::AppealHousingChange::SetMinimumValue(int)@plt>
    0x21e93c3: mov    rax,r14
    0x21e93c6: add    rsp,0x8
    0x21e93ca: pop    rbx
    0x21e93cb: pop    r14
    0x21e93cd: ret
    0x21e93ce: mov    rbx,rax
    0x21e93d1: mov    rdi,r14
    0x21e93d4: call   1e79f60 <operator delete(void*)@plt>
    0x21e93d9: mov    rdi,rbx
    0x21e93dc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e9310";
}
// XP2 pending 0x21e93f0
const char * GameCore::Definition::AppealHousingChangeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21e93f0: lea    rax,[rip+0xc4d0dc]        # 2e364d3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8b3>
    0x21e93f7: ret
    */
    throw "TODO: reconstruct 0x21e93f0";
}
// XP2 pending 0x21e9400
const char * GameCore::Definition::AppealHousingChangeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21e9400: lea    rax,[rip+0xc4d0f6]        # 2e364fd <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8dd>
    0x21e9407: ret
    */
    throw "TODO: reconstruct 0x21e9400";
}
#endif // XP2 scaffold
