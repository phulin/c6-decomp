
#if 0 // XP2 scaffold
// GameCore::Definition::Strategy
// XP2 pending 0x226ff60
GameCore::Definition::Strategy::Strategy() {
    /* XP2 assembly
    0x226ff60: push   r15
    0x226ff62: push   r14
    0x226ff64: push   rbx
    0x226ff65: mov    rbx,rdi
    0x226ff68: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226ff6d: mov    rax,QWORD PTR [rip+0x18a31d4]        # 3b13148 <vtable for GameCore::Definition::Strategy+0xeb820>
    0x226ff74: add    rax,0x10
    0x226ff78: mov    QWORD PTR [rbx],rax
    0x226ff7b: lea    r14,[rbx+0x20]
    0x226ff7f: mov    rdi,r14
    0x226ff82: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226ff87: lea    rdi,[rbx+0x28]
    0x226ff8b: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226ff90: lea    rdi,[rbx+0x38]
    0x226ff94: call   1f7b280 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition>::DefinitionReferenceCollection()@plt>
    0x226ff99: lea    rdi,[rbx+0x50]
    0x226ff9d: call   1f3b530 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority>::DefinitionReferenceCollection()@plt>
    0x226ffa2: add    rbx,0x70
    0x226ffa6: mov    rdi,rbx
    0x226ffa9: pop    rbx
    0x226ffaa: pop    r14
    0x226ffac: pop    r15
    0x226ffae: jmp    1f43060 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority>::DefinitionReferenceCollection()@plt>
    0x226ffb3: mov    r15,rax
    0x226ffb6: mov    rdi,r14
    0x226ffb9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226ffbe: jmp    226ffc3
    0x226ffc0: mov    r15,rax
    0x226ffc3: mov    rdi,rbx
    0x226ffc6: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226ffcb: mov    rdi,r15
    0x226ffce: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226ff60";
}
// XP2 pending 0x2280800
GameCore::Definition::Strategy::~Strategy() {
    /* XP2 assembly
    0x2280800: push   rbx
    0x2280801: mov    rbx,rdi
    0x2280804: mov    rax,QWORD PTR [rip+0x189293d]        # 3b13148 <vtable for GameCore::Definition::Strategy+0xeb820>
    0x228080b: add    rax,0x10
    0x228080f: mov    QWORD PTR [rbx],rax
    0x2280812: lea    rdi,[rbx+0x70]
    0x2280816: call   1eca0e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority>::~DefinitionReferenceCollection()@plt>
    0x228081b: lea    rdi,[rbx+0x50]
    0x228081f: call   1eb9110 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority>::~DefinitionReferenceCollection()@plt>
    0x2280824: lea    rdi,[rbx+0x38]
    0x2280828: call   1ecd6d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition>::~DefinitionReferenceCollection()@plt>
    0x228082d: lea    rdi,[rbx+0x28]
    0x2280831: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2280836: lea    rdi,[rbx+0x20]
    0x228083a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228083f: mov    rdi,rbx
    0x2280842: pop    rbx
    0x2280843: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2280800";
}
// XP2 pending 0x2280850
GameCore::Definition::Strategy::~Strategy() {
    /* XP2 assembly
    0x2280850: push   rbx
    0x2280851: mov    rbx,rdi
    0x2280854: call   1f14290 <GameCore::Definition::Strategy::~Strategy()@plt>
    0x2280859: mov    rdi,rbx
    0x228085c: pop    rbx
    0x228085d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2280850";
}
// XP2 pending 0x2115100
int32 GameCore::Definition::Strategy::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2115100: mov    eax,DWORD PTR [rdi+0x10]
    0x2115103: ret
    */
    throw "TODO: reconstruct 0x2115100";
}
// XP2 pending 0x226ffe0
void GameCore::Definition::Strategy::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x226ffe0: mov    DWORD PTR [rdi+0x10],esi
    0x226ffe3: ret
    */
    throw "TODO: reconstruct 0x226ffe0";
}
// XP2 pending 0x20a0f70
uint32 GameCore::Definition::Strategy::GetCollectionIndex() const {
    /* XP2 assembly
    0x20a0f70: mov    eax,DWORD PTR [rdi+0x14]
    0x20a0f73: ret
    */
    throw "TODO: reconstruct 0x20a0f70";
}
// XP2 pending 0x2308550
void GameCore::Definition::Strategy::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x2308550: mov    DWORD PTR [rdi+0x14],esi
    0x2308553: ret
    */
    throw "TODO: reconstruct 0x2308550";
}
// XP2 pending 0x21de2a0
uint32 GameCore::Definition::Strategy::GetTypeHash() const {
    /* XP2 assembly
    0x21de2a0: mov    eax,DWORD PTR [rdi+0x18]
    0x21de2a3: ret
    */
    throw "TODO: reconstruct 0x21de2a0";
}
// XP2 pending 0x231e740
const char * GameCore::Definition::Strategy::GetTypeName() const {
    /* XP2 assembly
    0x231e740: add    rdi,0x20
    0x231e744: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231e740";
}
// XP2 pending 0x21dd460
int32 GameCore::Definition::Strategy::GetNumConditionsNeeded() const {
    /* XP2 assembly
    0x21dd460: mov    eax,DWORD PTR [rdi+0x1c]
    0x21dd463: ret
    */
    throw "TODO: reconstruct 0x21dd460";
}
// XP2 pending 0x226fff0
void GameCore::Definition::Strategy::SetNumConditionsNeeded(int32 numConditionsNeeded) {
    /* XP2 assembly
    0x226fff0: mov    DWORD PTR [rdi+0x1c],esi
    0x226fff3: ret
    */
    throw "TODO: reconstruct 0x226fff0";
}
// XP2 pending 0x21ddea0
const char * GameCore::Definition::Strategy::GetStrategyType() const {
    /* XP2 assembly
    0x21ddea0: add    rdi,0x20
    0x21ddea4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x21ddea0";
}
// XP2 pending 0x2218bc0
void GameCore::Definition::Strategy::SetStrategyType(const char * strategyType) {
    /* XP2 assembly
    0x2218bc0: push   r14
    0x2218bc2: push   rbx
    0x2218bc3: push   rax
    0x2218bc4: mov    rbx,rsi
    0x2218bc7: mov    r14,rdi
    0x2218bca: lea    rdi,[r14+0x20]
    0x2218bce: test   rbx,rbx
    0x2218bd1: je     2218be5
    0x2218bd3: mov    rsi,rbx
    0x2218bd6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2218bdb: mov    rdi,rbx
    0x2218bde: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2218be3: jmp    2218bec
    0x2218be5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2218bea: xor    eax,eax
    0x2218bec: mov    DWORD PTR [r14+0x18],eax
    0x2218bf0: add    rsp,0x8
    0x2218bf4: pop    rbx
    0x2218bf5: pop    r14
    0x2218bf7: ret
    */
    throw "TODO: reconstruct 0x2218bc0";
}
// XP2 pending 0x2218c00
void GameCore::Definition::Strategy::SetVictoryType(const char * victoryType) {
    /* XP2 assembly
    0x2218c00: push   r14
    0x2218c02: push   rbx
    0x2218c03: push   rax
    0x2218c04: mov    rbx,rdi
    0x2218c07: test   rsi,rsi
    0x2218c0a: je     2218c36
    0x2218c0c: mov    r14,rsp
    0x2218c0f: mov    rdi,r14
    0x2218c12: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2218c17: add    rbx,0x28
    0x2218c1b: mov    rdi,rbx
    0x2218c1e: mov    rsi,r14
    0x2218c21: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2218c26: mov    rdi,rsp
    0x2218c29: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2218c2e: add    rsp,0x8
    0x2218c32: pop    rbx
    0x2218c33: pop    r14
    0x2218c35: ret
    0x2218c36: add    rbx,0x28
    0x2218c3a: mov    rdi,rbx
    0x2218c3d: add    rsp,0x8
    0x2218c41: pop    rbx
    0x2218c42: pop    r14
    0x2218c44: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2218c49: mov    rbx,rax
    0x2218c4c: mov    rdi,rsp
    0x2218c4f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2218c54: mov    rdi,rbx
    0x2218c57: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2218c00";
}
// XP2 pending 0x21dd470
const GameCore::Definition::StrategyConditionReferenceCollection & GameCore::Definition::Strategy::GetConditionCollection() const {
    /* XP2 assembly
    0x21dd470: lea    rax,[rdi+0x38]
    0x21dd474: ret
    */
    throw "TODO: reconstruct 0x21dd470";
}
// XP2 pending 0x2321610
void GameCore::Definition::Strategy::SetConditionCollection(GameCore::Definition::StrategyConditionReferenceCollection && conditionCollection) {
    /* XP2 assembly
    0x2321610: add    rdi,0x38
    0x2321614: jmp    1ede660 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition>&&)@plt>
    */
    throw "TODO: reconstruct 0x2321610";
}
// XP2 pending 0x21dd5a0
const GameCore::Definition::Strategy_PriorityReferenceCollection & GameCore::Definition::Strategy::GetPriorityCollection() const {
    /* XP2 assembly
    0x21dd5a0: lea    rax,[rdi+0x50]
    0x21dd5a4: ret
    */
    throw "TODO: reconstruct 0x21dd5a0";
}
// XP2 pending 0x2321990
void GameCore::Definition::Strategy::SetPriorityCollection(GameCore::Definition::Strategy_PriorityReferenceCollection && priorityCollection) {
    /* XP2 assembly
    0x2321990: add    rdi,0x50
    0x2321994: jmp    1f51810 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority>&&)@plt>
    */
    throw "TODO: reconstruct 0x2321990";
}
// XP2 pending 0x20a0f50
const GameCore::Definition::Victory * GameCore::Definition::Strategy::GetVictoryReference() const {
    /* XP2 assembly
    0x20a0f50: mov    rax,QWORD PTR [rdi+0x68]
    0x20a0f54: ret
    */
    throw "TODO: reconstruct 0x20a0f50";
}
// XP2 pending 0x2321ab0
void GameCore::Definition::Strategy::SetVictoryReference(const GameCore::Definition::Victory * victoryReference) {
    /* XP2 assembly
    0x2321ab0: mov    QWORD PTR [rdi+0x68],rsi
    0x2321ab4: ret
    */
    throw "TODO: reconstruct 0x2321ab0";
}
// XP2 pending 0x21dd540
const GameCore::Definition::Strategy_YieldPriorityReferenceCollection & GameCore::Definition::Strategy::GetYieldCollection() const {
    /* XP2 assembly
    0x21dd540: lea    rax,[rdi+0x70]
    0x21dd544: ret
    */
    throw "TODO: reconstruct 0x21dd540";
}
// XP2 pending 0x2321da0
void GameCore::Definition::Strategy::SetYieldCollection(GameCore::Definition::Strategy_YieldPriorityReferenceCollection && yieldCollection) {
    /* XP2 assembly
    0x2321da0: add    rdi,0x70
    0x2321da4: jmp    1e0b7b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority>&&)@plt>
    */
    throw "TODO: reconstruct 0x2321da0";
}
// XP2 pending 0x231e710
void GameCore::Definition::Strategy::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231e710: push   r14
    0x231e712: push   rbx
    0x231e713: push   rax
    0x231e714: mov    r14,rsi
    0x231e717: mov    rbx,rdi
    0x231e71a: call   1f6db10 <GameCore::Definition::Strategy::GetTypeName() const@plt>
    0x231e71f: mov    rdi,rbx
    0x231e722: mov    rsi,r14
    0x231e725: mov    rdx,rax
    0x231e728: add    rsp,0x8
    0x231e72c: pop    rbx
    0x231e72d: pop    r14
    0x231e72f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231e710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StrategyCollectionBuilder
// XP2 pending 0x2218c60
GameCore::Definition::Strategy * GameCore::Definition::StrategyCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2218c60: push   r14
    0x2218c62: push   rbx
    0x2218c63: push   rax
    0x2218c64: mov    r14,rdi
    0x2218c67: mov    edi,0x88
    0x2218c6c: call   1e72570 <operator new(unsigned long)@plt>
    0x2218c71: mov    rbx,rax
    0x2218c74: xorps  xmm0,xmm0
    0x2218c77: movaps XMMWORD PTR [rbx+0x70],xmm0
    0x2218c7b: movaps XMMWORD PTR [rbx+0x60],xmm0
    0x2218c7f: movaps XMMWORD PTR [rbx+0x50],xmm0
    0x2218c83: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x2218c87: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x2218c8b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2218c8f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2218c93: movaps XMMWORD PTR [rbx],xmm0
    0x2218c96: mov    QWORD PTR [rbx+0x80],0x0
    0x2218ca1: mov    rdi,rbx
    0x2218ca4: call   1e05af0 <GameCore::Definition::Strategy::Strategy()@plt>
    0x2218ca9: mov    rax,QWORD PTR [r14]
    0x2218cac: xor    esi,esi
    0x2218cae: mov    rdi,r14
    0x2218cb1: call   QWORD PTR [rax+0xf8]
    0x2218cb7: mov    rdi,rbx
    0x2218cba: mov    esi,eax
    0x2218cbc: call   1ec71a0 <GameCore::Definition::Strategy::SetDatabaseRowId(int)@plt>
    0x2218cc1: mov    rax,QWORD PTR [r14]
    0x2218cc4: mov    esi,0x1
    0x2218cc9: mov    rdi,r14
    0x2218ccc: call   QWORD PTR [rax+0xf8]
    0x2218cd2: mov    rdi,rbx
    0x2218cd5: mov    esi,eax
    0x2218cd7: call   1f1e430 <GameCore::Definition::Strategy::SetNumConditionsNeeded(int)@plt>
    0x2218cdc: mov    rax,QWORD PTR [r14]
    0x2218cdf: mov    esi,0x2
    0x2218ce4: mov    rdi,r14
    0x2218ce7: call   QWORD PTR [rax+0xe8]
    0x2218ced: mov    rdi,rbx
    0x2218cf0: mov    rsi,rax
    0x2218cf3: call   1e538f0 <GameCore::Definition::Strategy::SetStrategyType(char const*)@plt>
    0x2218cf8: mov    rax,QWORD PTR [r14]
    0x2218cfb: mov    esi,0x3
    0x2218d00: mov    rdi,r14
    0x2218d03: call   QWORD PTR [rax+0xd0]
    0x2218d09: cmp    eax,0x5
    0x2218d0c: jne    2218d15
    0x2218d0e: xor    esi,esi
    0x2218d10: mov    rdi,rbx
    0x2218d13: jmp    2218d2c
    0x2218d15: mov    rax,QWORD PTR [r14]
    0x2218d18: mov    esi,0x3
    0x2218d1d: mov    rdi,r14
    0x2218d20: call   QWORD PTR [rax+0xe8]
    0x2218d26: mov    rdi,rbx
    0x2218d29: mov    rsi,rax
    0x2218d2c: call   1e667b0 <GameCore::Definition::Strategy::SetVictoryType(char const*)@plt>
    0x2218d31: mov    rax,rbx
    0x2218d34: add    rsp,0x8
    0x2218d38: pop    rbx
    0x2218d39: pop    r14
    0x2218d3b: ret
    0x2218d3c: mov    r14,rax
    0x2218d3f: mov    rdi,rbx
    0x2218d42: call   1e79f60 <operator delete(void*)@plt>
    0x2218d47: mov    rdi,r14
    0x2218d4a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2218c60";
}
// XP2 pending 0x2218d50
const char * GameCore::Definition::StrategyCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2218d50: lea    rax,[rip+0xc28fdb]        # 2e41d32 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc112>
    0x2218d57: ret
    */
    throw "TODO: reconstruct 0x2218d50";
}
// XP2 pending 0x2218d60
const char * GameCore::Definition::StrategyCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2218d60: lea    rax,[rip+0xc28feb]        # 2e41d52 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc132>
    0x2218d67: ret
    */
    throw "TODO: reconstruct 0x2218d60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StrategyConditionCollectionPropertyBuilder
// XP2 pending 0x2321330
const char * GameCore::Definition::StrategyConditionCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2321330: lea    rax,[rip+0xb34c8f]        # 2e55fc6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x203a6>
    0x2321337: ret
    */
    throw "TODO: reconstruct 0x2321330";
}
// XP2 pending 0x23213c0
void GameCore::Definition::StrategyConditionCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Strategy * strategy, GameCore::Definition::StrategyConditionReferenceCollection && conditionCollection) {
    /* XP2 assembly
    0x23213c0: jmp    1f74d70 <GameCore::Definition::Strategy::SetConditionCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition>&&)@plt>
    */
    throw "TODO: reconstruct 0x23213c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StrategyPriorityCollectionPropertyBuilder
// XP2 pending 0x23216b0
const char * GameCore::Definition::StrategyPriorityCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23216b0: lea    rax,[rip+0xb349a7]        # 2e5605e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2043e>
    0x23216b7: ret
    */
    throw "TODO: reconstruct 0x23216b0";
}
// XP2 pending 0x2321740
void GameCore::Definition::StrategyPriorityCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Strategy * strategy, GameCore::Definition::Strategy_PriorityReferenceCollection && priorityCollection) {
    /* XP2 assembly
    0x2321740: jmp    1e810f0 <GameCore::Definition::Strategy::SetPriorityCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority>&&)@plt>
    */
    throw "TODO: reconstruct 0x2321740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StrategyVictoryReferencePropertyBuilder
// XP2 pending 0x2321a30
const char * GameCore::Definition::StrategyVictoryReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2321a30: lea    rax,[rip+0xb346c0]        # 2e560f7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x204d7>
    0x2321a37: ret
    */
    throw "TODO: reconstruct 0x2321a30";
}
// XP2 pending 0x2321a90
void GameCore::Definition::StrategyVictoryReferencePropertyBuilder::AssignProperty(GameCore::Definition::Strategy * strategy, const GameCore::Definition::Victory * victoryReference) {
    /* XP2 assembly
    0x2321a90: jmp    1e71d40 <GameCore::Definition::Strategy::SetVictoryReference(GameCore::Definition::Victory const*)@plt>
    */
    throw "TODO: reconstruct 0x2321a90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StrategyYieldCollectionPropertyBuilder
// XP2 pending 0x2321ac0
const char * GameCore::Definition::StrategyYieldCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2321ac0: lea    rax,[rip+0xb346c5]        # 2e5618c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2056c>
    0x2321ac7: ret
    */
    throw "TODO: reconstruct 0x2321ac0";
}
// XP2 pending 0x2321b50
void GameCore::Definition::StrategyYieldCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Strategy * strategy, GameCore::Definition::Strategy_YieldPriorityReferenceCollection && yieldCollection) {
    /* XP2 assembly
    0x2321b50: jmp    1e7f660 <GameCore::Definition::Strategy::SetYieldCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority>&&)@plt>
    */
    throw "TODO: reconstruct 0x2321b50";
}
#endif // XP2 scaffold
