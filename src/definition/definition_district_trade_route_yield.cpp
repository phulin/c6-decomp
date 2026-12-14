
#if 0 // XP2 scaffold
// GameCore::Definition::District_TradeRouteYield
// XP2 pending 0x2230b90
GameCore::Definition::District_TradeRouteYield::District_TradeRouteYield() {
    /* XP2 assembly
    0x2230b90: push   r15
    0x2230b92: push   r14
    0x2230b94: push   rbx
    0x2230b95: mov    rbx,rdi
    0x2230b98: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2230b9d: mov    rax,QWORD PTR [rip+0x18ddb94]        # 3b0e738 <vtable for GameCore::Definition::District_TradeRouteYield+0xe9d50>
    0x2230ba4: add    rax,0x10
    0x2230ba8: mov    QWORD PTR [rbx],rax
    0x2230bab: lea    r14,[rbx+0x28]
    0x2230baf: mov    rdi,r14
    0x2230bb2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2230bb7: lea    rdi,[rbx+0x30]
    0x2230bbb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2230bc0: pop    rbx
    0x2230bc1: pop    r14
    0x2230bc3: pop    r15
    0x2230bc5: ret
    0x2230bc6: mov    r15,rax
    0x2230bc9: mov    rdi,r14
    0x2230bcc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2230bd1: jmp    2230bd6
    0x2230bd3: mov    r15,rax
    0x2230bd6: mov    rdi,rbx
    0x2230bd9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2230bde: mov    rdi,r15
    0x2230be1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2230b90";
}
// XP2 pending 0x227b280
GameCore::Definition::District_TradeRouteYield::~District_TradeRouteYield() {
    /* XP2 assembly
    0x227b280: push   rbx
    0x227b281: mov    rbx,rdi
    0x227b284: mov    rax,QWORD PTR [rip+0x18934ad]        # 3b0e738 <vtable for GameCore::Definition::District_TradeRouteYield+0xe9d50>
    0x227b28b: add    rax,0x10
    0x227b28f: mov    QWORD PTR [rbx],rax
    0x227b292: lea    rdi,[rbx+0x30]
    0x227b296: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b29b: lea    rdi,[rbx+0x28]
    0x227b29f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b2a4: mov    rdi,rbx
    0x227b2a7: pop    rbx
    0x227b2a8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227b280";
}
// XP2 pending 0x227b2b0
GameCore::Definition::District_TradeRouteYield::~District_TradeRouteYield() {
    /* XP2 assembly
    0x227b2b0: push   rbx
    0x227b2b1: mov    rbx,rdi
    0x227b2b4: call   1f6f6b0 <GameCore::Definition::District_TradeRouteYield::~District_TradeRouteYield()@plt>
    0x227b2b9: mov    rdi,rbx
    0x227b2bc: pop    rbx
    0x227b2bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227b2b0";
}
// XP2 pending 0x228f650
int32 GameCore::Definition::District_TradeRouteYield::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228f650: mov    eax,DWORD PTR [rdi+0x10]
    0x228f653: ret
    */
    throw "TODO: reconstruct 0x228f650";
}
// XP2 pending 0x2230bf0
void GameCore::Definition::District_TradeRouteYield::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2230bf0: mov    DWORD PTR [rdi+0x10],esi
    0x2230bf3: ret
    */
    throw "TODO: reconstruct 0x2230bf0";
}
// XP2 pending 0x22c4250
void GameCore::Definition::District_TradeRouteYield::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22c4250: mov    DWORD PTR [rdi+0x14],esi
    0x22c4253: ret
    */
    throw "TODO: reconstruct 0x22c4250";
}
// XP2 pending 0x21f5a70
void GameCore::Definition::District_TradeRouteYield::SetDistrictType(const char * districtType) {
    /* XP2 assembly
    0x21f5a70: add    rdi,0x28
    0x21f5a74: test   rsi,rsi
    0x21f5a77: je     21f5a7e
    0x21f5a79: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f5a7e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f5a70";
}
// XP2 pending 0x2230c00
void GameCore::Definition::District_TradeRouteYield::SetYieldChangeAsDomesticDestination(float yieldChangeAsDomesticDestination) {
    /* XP2 assembly
    0x2230c00: movss  DWORD PTR [rdi+0x18],xmm0
    0x2230c05: ret
    */
    throw "TODO: reconstruct 0x2230c00";
}
// XP2 pending 0x2230c10
void GameCore::Definition::District_TradeRouteYield::SetYieldChangeAsInternationalDestination(float yieldChangeAsInternationalDestination) {
    /* XP2 assembly
    0x2230c10: movss  DWORD PTR [rdi+0x1c],xmm0
    0x2230c15: ret
    */
    throw "TODO: reconstruct 0x2230c10";
}
// XP2 pending 0x2230c20
void GameCore::Definition::District_TradeRouteYield::SetYieldChangeAsOrigin(float yieldChangeAsOrigin) {
    /* XP2 assembly
    0x2230c20: movss  DWORD PTR [rdi+0x20],xmm0
    0x2230c25: ret
    */
    throw "TODO: reconstruct 0x2230c20";
}
// XP2 pending 0x21f5a90
void GameCore::Definition::District_TradeRouteYield::SetYieldType(const char * yieldType) {
    /* XP2 assembly
    0x21f5a90: add    rdi,0x30
    0x21f5a94: test   rsi,rsi
    0x21f5a97: je     21f5a9e
    0x21f5a99: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f5a9e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f5a90";
}
// XP2 pending 0x228fc70
void GameCore::Definition::District_TradeRouteYield::SetDistrictReference(const GameCore::Definition::District * districtReference) {
    /* XP2 assembly
    0x228fc70: mov    QWORD PTR [rdi+0x38],rsi
    0x228fc74: ret
    */
    throw "TODO: reconstruct 0x228fc70";
}
// XP2 pending 0x228fca0
void GameCore::Definition::District_TradeRouteYield::SetYieldReference(const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x228fca0: mov    QWORD PTR [rdi+0x40],rsi
    0x228fca4: ret
    */
    throw "TODO: reconstruct 0x228fca0";
}
// XP2 pending 0x231bad0
void GameCore::Definition::District_TradeRouteYield::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231bad0: ret
    */
    throw "TODO: reconstruct 0x231bad0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::District_TradeRouteYieldCollectionBuilder
// XP2 pending 0x21f5ab0
GameCore::Definition::District_TradeRouteYield * GameCore::Definition::District_TradeRouteYieldCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f5ab0: push   r14
    0x21f5ab2: push   rbx
    0x21f5ab3: push   rax
    0x21f5ab4: mov    r14,rdi
    0x21f5ab7: mov    edi,0x48
    0x21f5abc: call   1e72570 <operator new(unsigned long)@plt>
    0x21f5ac1: mov    rbx,rax
    0x21f5ac4: xorps  xmm0,xmm0
    0x21f5ac7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21f5acb: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f5acf: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f5ad3: movaps XMMWORD PTR [rbx],xmm0
    0x21f5ad6: mov    QWORD PTR [rbx+0x40],0x0
    0x21f5ade: mov    rdi,rbx
    0x21f5ae1: call   1f19680 <GameCore::Definition::District_TradeRouteYield::District_TradeRouteYield()@plt>
    0x21f5ae6: mov    rax,QWORD PTR [r14]
    0x21f5ae9: xor    esi,esi
    0x21f5aeb: mov    rdi,r14
    0x21f5aee: call   QWORD PTR [rax+0xf8]
    0x21f5af4: mov    rdi,rbx
    0x21f5af7: mov    esi,eax
    0x21f5af9: call   1f86960 <GameCore::Definition::District_TradeRouteYield::SetDatabaseRowId(int)@plt>
    0x21f5afe: mov    rax,QWORD PTR [r14]
    0x21f5b01: mov    esi,0x1
    0x21f5b06: mov    rdi,r14
    0x21f5b09: call   QWORD PTR [rax+0xe8]
    0x21f5b0f: mov    rdi,rbx
    0x21f5b12: mov    rsi,rax
    0x21f5b15: call   1ecf840 <GameCore::Definition::District_TradeRouteYield::SetDistrictType(char const*)@plt>
    0x21f5b1a: mov    rax,QWORD PTR [r14]
    0x21f5b1d: mov    esi,0x2
    0x21f5b22: mov    rdi,r14
    0x21f5b25: call   QWORD PTR [rax+0x118]
    0x21f5b2b: mov    rdi,rbx
    0x21f5b2e: call   1ef2c50 <GameCore::Definition::District_TradeRouteYield::SetYieldChangeAsDomesticDestination(float)@plt>
    0x21f5b33: mov    rax,QWORD PTR [r14]
    0x21f5b36: mov    esi,0x3
    0x21f5b3b: mov    rdi,r14
    0x21f5b3e: call   QWORD PTR [rax+0x118]
    0x21f5b44: mov    rdi,rbx
    0x21f5b47: call   1ebd300 <GameCore::Definition::District_TradeRouteYield::SetYieldChangeAsInternationalDestination(float)@plt>
    0x21f5b4c: mov    rax,QWORD PTR [r14]
    0x21f5b4f: mov    esi,0x4
    0x21f5b54: mov    rdi,r14
    0x21f5b57: call   QWORD PTR [rax+0x118]
    0x21f5b5d: mov    rdi,rbx
    0x21f5b60: call   1e0c660 <GameCore::Definition::District_TradeRouteYield::SetYieldChangeAsOrigin(float)@plt>
    0x21f5b65: mov    rax,QWORD PTR [r14]
    0x21f5b68: mov    esi,0x5
    0x21f5b6d: mov    rdi,r14
    0x21f5b70: call   QWORD PTR [rax+0xe8]
    0x21f5b76: mov    rdi,rbx
    0x21f5b79: mov    rsi,rax
    0x21f5b7c: call   1efb140 <GameCore::Definition::District_TradeRouteYield::SetYieldType(char const*)@plt>
    0x21f5b81: mov    rax,rbx
    0x21f5b84: add    rsp,0x8
    0x21f5b88: pop    rbx
    0x21f5b89: pop    r14
    0x21f5b8b: ret
    0x21f5b8c: mov    r14,rax
    0x21f5b8f: mov    rdi,rbx
    0x21f5b92: call   1e79f60 <operator delete(void*)@plt>
    0x21f5b97: mov    rdi,r14
    0x21f5b9a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f5ab0";
}
// XP2 pending 0x21f5ba0
const char * GameCore::Definition::District_TradeRouteYieldCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f5ba0: lea    rax,[rip+0xc4432e]        # 2e39ed5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x42b5>
    0x21f5ba7: ret
    */
    throw "TODO: reconstruct 0x21f5ba0";
}
// XP2 pending 0x21f5bb0
const char * GameCore::Definition::District_TradeRouteYieldCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f5bb0: lea    rax,[rip+0xc4434d]        # 2e39f04 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x42e4>
    0x21f5bb7: ret
    */
    throw "TODO: reconstruct 0x21f5bb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::District_TradeRouteYieldDistrictReferencePropertyBuilder
// XP2 pending 0x228fc30
const char * GameCore::Definition::District_TradeRouteYieldDistrictReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228fc30: lea    rax,[rip+0xbbb70a]        # 2e4b341 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x15721>
    0x228fc37: ret
    */
    throw "TODO: reconstruct 0x228fc30";
}
// XP2 pending 0x228fc60
void GameCore::Definition::District_TradeRouteYieldDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::District_TradeRouteYield * district_TradeRouteYield, const GameCore::Definition::District * districtReference) {
    /* XP2 assembly
    0x228fc60: jmp    1f4cc20 <GameCore::Definition::District_TradeRouteYield::SetDistrictReference(GameCore::Definition::District const*)@plt>
    */
    throw "TODO: reconstruct 0x228fc60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::District_TradeRouteYieldYieldReferencePropertyBuilder
// XP2 pending 0x228fc80
const char * GameCore::Definition::District_TradeRouteYieldYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228fc80: lea    rax,[rip+0xbbb760]        # 2e4b3e7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x157c7>
    0x228fc87: ret
    */
    throw "TODO: reconstruct 0x228fc80";
}
// XP2 pending 0x228fc90
void GameCore::Definition::District_TradeRouteYieldYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::District_TradeRouteYield * district_TradeRouteYield, const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x228fc90: jmp    1e178b0 <GameCore::Definition::District_TradeRouteYield::SetYieldReference(GameCore::Definition::Yield const*)@plt>
    */
    throw "TODO: reconstruct 0x228fc90";
}
#endif // XP2 scaffold
