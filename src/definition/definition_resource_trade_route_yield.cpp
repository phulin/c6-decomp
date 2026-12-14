
#if 0 // XP2 scaffold
// GameCore::Definition::Resource_TradeRouteYield
// XP2 pending 0x226cda0
GameCore::Definition::Resource_TradeRouteYield::Resource_TradeRouteYield() {
    /* XP2 assembly
    0x226cda0: push   r15
    0x226cda2: push   r14
    0x226cda4: push   rbx
    0x226cda5: mov    rbx,rdi
    0x226cda8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226cdad: mov    rax,QWORD PTR [rip+0x18abb74]        # 3b18928 <vtable for GameCore::Definition::Resource_TradeRouteYield+0xf1640>
    0x226cdb4: add    rax,0x10
    0x226cdb8: mov    QWORD PTR [rbx],rax
    0x226cdbb: lea    r14,[rbx+0x20]
    0x226cdbf: mov    rdi,r14
    0x226cdc2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226cdc7: lea    rdi,[rbx+0x28]
    0x226cdcb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226cdd0: pop    rbx
    0x226cdd1: pop    r14
    0x226cdd3: pop    r15
    0x226cdd5: ret
    0x226cdd6: mov    r15,rax
    0x226cdd9: mov    rdi,r14
    0x226cddc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226cde1: jmp    226cde6
    0x226cde3: mov    r15,rax
    0x226cde6: mov    rdi,rbx
    0x226cde9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226cdee: mov    rdi,r15
    0x226cdf1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226cda0";
}
// XP2 pending 0x227fee0
GameCore::Definition::Resource_TradeRouteYield::~Resource_TradeRouteYield() {
    /* XP2 assembly
    0x227fee0: push   rbx
    0x227fee1: mov    rbx,rdi
    0x227fee4: mov    rax,QWORD PTR [rip+0x1898a3d]        # 3b18928 <vtable for GameCore::Definition::Resource_TradeRouteYield+0xf1640>
    0x227feeb: add    rax,0x10
    0x227feef: mov    QWORD PTR [rbx],rax
    0x227fef2: lea    rdi,[rbx+0x28]
    0x227fef6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227fefb: lea    rdi,[rbx+0x20]
    0x227feff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ff04: mov    rdi,rbx
    0x227ff07: pop    rbx
    0x227ff08: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227fee0";
}
// XP2 pending 0x227ff10
GameCore::Definition::Resource_TradeRouteYield::~Resource_TradeRouteYield() {
    /* XP2 assembly
    0x227ff10: push   rbx
    0x227ff11: mov    rbx,rdi
    0x227ff14: call   1e169e0 <GameCore::Definition::Resource_TradeRouteYield::~Resource_TradeRouteYield()@plt>
    0x227ff19: mov    rdi,rbx
    0x227ff1c: pop    rbx
    0x227ff1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227ff10";
}
// XP2 pending 0x231fde0
int32 GameCore::Definition::Resource_TradeRouteYield::GetDatabaseRowId() const {
    /* XP2 assembly
    0x231fde0: mov    eax,DWORD PTR [rdi+0x10]
    0x231fde3: ret
    */
    throw "TODO: reconstruct 0x231fde0";
}
// XP2 pending 0x226ce00
void GameCore::Definition::Resource_TradeRouteYield::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x226ce00: mov    DWORD PTR [rdi+0x10],esi
    0x226ce03: ret
    */
    throw "TODO: reconstruct 0x226ce00";
}
// XP2 pending 0x22ff0f0
void GameCore::Definition::Resource_TradeRouteYield::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22ff0f0: mov    DWORD PTR [rdi+0x14],esi
    0x22ff0f3: ret
    */
    throw "TODO: reconstruct 0x22ff0f0";
}
// XP2 pending 0x2216500
void GameCore::Definition::Resource_TradeRouteYield::SetResourceType(const char * resourceType) {
    /* XP2 assembly
    0x2216500: add    rdi,0x20
    0x2216504: test   rsi,rsi
    0x2216507: je     221650e
    0x2216509: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221650e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2216500";
}
// XP2 pending 0x226ce10
void GameCore::Definition::Resource_TradeRouteYield::SetYieldChange(int32 yieldChange) {
    /* XP2 assembly
    0x226ce10: mov    DWORD PTR [rdi+0x18],esi
    0x226ce13: ret
    */
    throw "TODO: reconstruct 0x226ce10";
}
// XP2 pending 0x2216520
void GameCore::Definition::Resource_TradeRouteYield::SetYieldType(const char * yieldType) {
    /* XP2 assembly
    0x2216520: add    rdi,0x28
    0x2216524: test   rsi,rsi
    0x2216527: je     221652e
    0x2216529: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221652e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2216520";
}
// XP2 pending 0x23205a0
void GameCore::Definition::Resource_TradeRouteYield::SetYieldReference(const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x23205a0: mov    QWORD PTR [rdi+0x30],rsi
    0x23205a4: ret
    */
    throw "TODO: reconstruct 0x23205a0";
}
// XP2 pending 0x231df50
void GameCore::Definition::Resource_TradeRouteYield::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231df50: ret
    */
    throw "TODO: reconstruct 0x231df50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Resource_TradeRouteYieldCollectionBuilder
// XP2 pending 0x2216540
GameCore::Definition::Resource_TradeRouteYield * GameCore::Definition::Resource_TradeRouteYieldCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2216540: push   r14
    0x2216542: push   rbx
    0x2216543: push   rax
    0x2216544: mov    r14,rdi
    0x2216547: mov    edi,0x38
    0x221654c: call   1e72570 <operator new(unsigned long)@plt>
    0x2216551: mov    rbx,rax
    0x2216554: xorps  xmm0,xmm0
    0x2216557: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221655b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221655f: movaps XMMWORD PTR [rbx],xmm0
    0x2216562: mov    QWORD PTR [rbx+0x30],0x0
    0x221656a: mov    rdi,rbx
    0x221656d: call   1f465f0 <GameCore::Definition::Resource_TradeRouteYield::Resource_TradeRouteYield()@plt>
    0x2216572: mov    rax,QWORD PTR [r14]
    0x2216575: xor    esi,esi
    0x2216577: mov    rdi,r14
    0x221657a: call   QWORD PTR [rax+0xf8]
    0x2216580: mov    rdi,rbx
    0x2216583: mov    esi,eax
    0x2216585: call   1eed5b0 <GameCore::Definition::Resource_TradeRouteYield::SetDatabaseRowId(int)@plt>
    0x221658a: mov    rax,QWORD PTR [r14]
    0x221658d: mov    esi,0x1
    0x2216592: mov    rdi,r14
    0x2216595: call   QWORD PTR [rax+0xe8]
    0x221659b: mov    rdi,rbx
    0x221659e: mov    rsi,rax
    0x22165a1: call   1e85770 <GameCore::Definition::Resource_TradeRouteYield::SetResourceType(char const*)@plt>
    0x22165a6: mov    rax,QWORD PTR [r14]
    0x22165a9: mov    esi,0x2
    0x22165ae: mov    rdi,r14
    0x22165b1: call   QWORD PTR [rax+0xf8]
    0x22165b7: mov    rdi,rbx
    0x22165ba: mov    esi,eax
    0x22165bc: call   1ed33a0 <GameCore::Definition::Resource_TradeRouteYield::SetYieldChange(int)@plt>
    0x22165c1: mov    rax,QWORD PTR [r14]
    0x22165c4: mov    esi,0x3
    0x22165c9: mov    rdi,r14
    0x22165cc: call   QWORD PTR [rax+0xe8]
    0x22165d2: mov    rdi,rbx
    0x22165d5: mov    rsi,rax
    0x22165d8: call   1ec9ac0 <GameCore::Definition::Resource_TradeRouteYield::SetYieldType(char const*)@plt>
    0x22165dd: mov    rax,rbx
    0x22165e0: add    rsp,0x8
    0x22165e4: pop    rbx
    0x22165e5: pop    r14
    0x22165e7: ret
    0x22165e8: mov    r14,rax
    0x22165eb: mov    rdi,rbx
    0x22165ee: call   1e79f60 <operator delete(void*)@plt>
    0x22165f3: mov    rdi,r14
    0x22165f6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2216540";
}
// XP2 pending 0x2216600
const char * GameCore::Definition::Resource_TradeRouteYieldCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2216600: lea    rax,[rip+0xc2a7ba]        # 2e40dc1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb1a1>
    0x2216607: ret
    */
    throw "TODO: reconstruct 0x2216600";
}
// XP2 pending 0x2216610
const char * GameCore::Definition::Resource_TradeRouteYieldCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2216610: lea    rax,[rip+0xc2a7d9]        # 2e40df0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb1d0>
    0x2216617: ret
    */
    throw "TODO: reconstruct 0x2216610";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Resource_TradeRouteYieldYieldReferencePropertyBuilder
// XP2 pending 0x2320580
const char * GameCore::Definition::Resource_TradeRouteYieldYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2320580: lea    rax,[rip+0xb3467f]        # 2e54c06 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1efe6>
    0x2320587: ret
    */
    throw "TODO: reconstruct 0x2320580";
}
// XP2 pending 0x2320590
void GameCore::Definition::Resource_TradeRouteYieldYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_TradeRouteYield * resource_TradeRouteYield, const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x2320590: jmp    1e8c2e0 <GameCore::Definition::Resource_TradeRouteYield::SetYieldReference(GameCore::Definition::Yield const*)@plt>
    */
    throw "TODO: reconstruct 0x2320590";
}
#endif // XP2 scaffold
