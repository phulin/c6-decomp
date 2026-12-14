
#if 0 // XP2 scaffold
// GameCore::Definition::StrategyCondition
// XP2 pending 0x2270490
GameCore::Definition::StrategyCondition::StrategyCondition() {
    /* XP2 assembly
    0x2270490: push   r15
    0x2270492: push   r14
    0x2270494: push   r12
    0x2270496: push   rbx
    0x2270497: push   rax
    0x2270498: mov    rbx,rdi
    0x227049b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22704a0: mov    rax,QWORD PTR [rip+0x189c8e1]        # 3b0cd88 <vtable for GameCore::Definition::StrategyCondition+0xe5420>
    0x22704a7: add    rax,0x10
    0x22704ab: mov    QWORD PTR [rbx],rax
    0x22704ae: lea    r14,[rbx+0x20]
    0x22704b2: mov    rdi,r14
    0x22704b5: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22704ba: lea    r12,[rbx+0x30]
    0x22704be: mov    rdi,r12
    0x22704c1: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22704c6: lea    rdi,[rbx+0x40]
    0x22704ca: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22704cf: add    rsp,0x8
    0x22704d3: pop    rbx
    0x22704d4: pop    r12
    0x22704d6: pop    r14
    0x22704d8: pop    r15
    0x22704da: ret
    0x22704db: mov    r15,rax
    0x22704de: mov    rdi,r12
    0x22704e1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22704e6: jmp    22704eb
    0x22704e8: mov    r15,rax
    0x22704eb: mov    rdi,r14
    0x22704ee: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22704f3: jmp    22704f8
    0x22704f5: mov    r15,rax
    0x22704f8: mov    rdi,rbx
    0x22704fb: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2270500: mov    rdi,r15
    0x2270503: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2270490";
}
// XP2 pending 0x2280900
GameCore::Definition::StrategyCondition::~StrategyCondition() {
    /* XP2 assembly
    0x2280900: push   rbx
    0x2280901: mov    rbx,rdi
    0x2280904: mov    rax,QWORD PTR [rip+0x188c47d]        # 3b0cd88 <vtable for GameCore::Definition::StrategyCondition+0xe5420>
    0x228090b: add    rax,0x10
    0x228090f: mov    QWORD PTR [rbx],rax
    0x2280912: lea    rdi,[rbx+0x40]
    0x2280916: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228091b: lea    rdi,[rbx+0x30]
    0x228091f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2280924: lea    rdi,[rbx+0x20]
    0x2280928: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228092d: mov    rdi,rbx
    0x2280930: pop    rbx
    0x2280931: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2280900";
}
// XP2 pending 0x2280940
GameCore::Definition::StrategyCondition::~StrategyCondition() {
    /* XP2 assembly
    0x2280940: push   rbx
    0x2280941: mov    rbx,rdi
    0x2280944: call   1fb01a0 <GameCore::Definition::StrategyCondition::~StrategyCondition()@plt>
    0x2280949: mov    rdi,rbx
    0x228094c: pop    rbx
    0x228094d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2280940";
}
// XP2 pending 0x23213d0
int32 GameCore::Definition::StrategyCondition::GetDatabaseRowId() const {
    /* XP2 assembly
    0x23213d0: mov    eax,DWORD PTR [rdi+0x10]
    0x23213d3: ret
    */
    throw "TODO: reconstruct 0x23213d0";
}
// XP2 pending 0x2270510
void GameCore::Definition::StrategyCondition::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2270510: mov    DWORD PTR [rdi+0x10],esi
    0x2270513: ret
    */
    throw "TODO: reconstruct 0x2270510";
}
// XP2 pending 0x2309340
void GameCore::Definition::StrategyCondition::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x2309340: mov    DWORD PTR [rdi+0x14],esi
    0x2309343: ret
    */
    throw "TODO: reconstruct 0x2309340";
}
// XP2 pending 0x21dd4b0
uint32 GameCore::Definition::StrategyCondition::GetConditionFunctionHash() const {
    /* XP2 assembly
    0x21dd4b0: mov    eax,DWORD PTR [rdi+0x18]
    0x21dd4b3: ret
    */
    throw "TODO: reconstruct 0x21dd4b0";
}
// XP2 pending 0x2218d70
void GameCore::Definition::StrategyCondition::SetConditionFunction(const char * conditionFunction) {
    /* XP2 assembly
    0x2218d70: push   r15
    0x2218d72: push   r14
    0x2218d74: push   rbx
    0x2218d75: sub    rsp,0x10
    0x2218d79: mov    rbx,rsi
    0x2218d7c: mov    r14,rdi
    0x2218d7f: test   rbx,rbx
    0x2218d82: je     2218db4
    0x2218d84: lea    r15,[rsp+0x8]
    0x2218d89: mov    rdi,r15
    0x2218d8c: mov    rsi,rbx
    0x2218d8f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2218d94: lea    rdi,[r14+0x20]
    0x2218d98: mov    rsi,r15
    0x2218d9b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2218da0: lea    rdi,[rsp+0x8]
    0x2218da5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2218daa: mov    rdi,rbx
    0x2218dad: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2218db2: jmp    2218dbf
    0x2218db4: lea    rdi,[r14+0x20]
    0x2218db8: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2218dbd: xor    eax,eax
    0x2218dbf: mov    DWORD PTR [r14+0x18],eax
    0x2218dc3: add    rsp,0x10
    0x2218dc7: pop    rbx
    0x2218dc8: pop    r14
    0x2218dca: pop    r15
    0x2218dcc: ret
    0x2218dcd: mov    rbx,rax
    0x2218dd0: lea    rdi,[rsp+0x8]
    0x2218dd5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2218dda: mov    rdi,rbx
    0x2218ddd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2218d70";
}
// XP2 pending 0x21dd510
bool GameCore::Definition::StrategyCondition::IsDisqualifier() const {
    /* XP2 assembly
    0x21dd510: mov    al,BYTE PTR [rdi+0x50]
    0x21dd513: and    al,0x1
    0x21dd515: ret
    */
    throw "TODO: reconstruct 0x21dd510";
}
// XP2 pending 0x2270520
void GameCore::Definition::StrategyCondition::SetIsDisqualifier(bool disqualifier) {
    /* XP2 assembly
    0x2270520: mov    al,BYTE PTR [rdi+0x50]
    0x2270523: and    al,0xfe
    0x2270525: or     al,sil
    0x2270528: mov    BYTE PTR [rdi+0x50],al
    0x227052b: ret
    */
    throw "TODO: reconstruct 0x2270520";
}
// XP2 pending 0x21dd500
bool GameCore::Definition::StrategyCondition::IsExclusive() const {
    /* XP2 assembly
    0x21dd500: mov    al,BYTE PTR [rdi+0x50]
    0x21dd503: and    al,0x2
    0x21dd505: shr    al,1
    0x21dd507: ret
    */
    throw "TODO: reconstruct 0x21dd500";
}
// XP2 pending 0x2270530
void GameCore::Definition::StrategyCondition::SetIsExclusive(bool exclusive) {
    /* XP2 assembly
    0x2270530: mov    al,BYTE PTR [rdi+0x50]
    0x2270533: add    sil,sil
    0x2270536: and    al,0xfd
    0x2270538: or     al,sil
    0x227053b: mov    BYTE PTR [rdi+0x50],al
    0x227053e: ret
    */
    throw "TODO: reconstruct 0x2270530";
}
// XP2 pending 0x21dd520
bool GameCore::Definition::StrategyCondition::IsForbidden() const {
    /* XP2 assembly
    0x21dd520: mov    al,BYTE PTR [rdi+0x50]
    0x21dd523: and    al,0x4
    0x21dd525: shr    al,0x2
    0x21dd528: ret
    */
    throw "TODO: reconstruct 0x21dd520";
}
// XP2 pending 0x2270540
void GameCore::Definition::StrategyCondition::SetIsForbidden(bool forbidden) {
    /* XP2 assembly
    0x2270540: mov    al,BYTE PTR [rdi+0x50]
    0x2270543: shl    sil,0x2
    0x2270547: and    al,0xfb
    0x2270549: or     al,sil
    0x227054c: mov    BYTE PTR [rdi+0x50],al
    0x227054f: ret
    */
    throw "TODO: reconstruct 0x2270540";
}
// XP2 pending 0x2218df0
void GameCore::Definition::StrategyCondition::SetStrategyType(const char * strategyType) {
    /* XP2 assembly
    0x2218df0: push   r14
    0x2218df2: push   rbx
    0x2218df3: push   rax
    0x2218df4: mov    rbx,rdi
    0x2218df7: test   rsi,rsi
    0x2218dfa: je     2218e26
    0x2218dfc: mov    r14,rsp
    0x2218dff: mov    rdi,r14
    0x2218e02: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2218e07: add    rbx,0x30
    0x2218e0b: mov    rdi,rbx
    0x2218e0e: mov    rsi,r14
    0x2218e11: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2218e16: mov    rdi,rsp
    0x2218e19: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2218e1e: add    rsp,0x8
    0x2218e22: pop    rbx
    0x2218e23: pop    r14
    0x2218e25: ret
    0x2218e26: add    rbx,0x30
    0x2218e2a: mov    rdi,rbx
    0x2218e2d: add    rsp,0x8
    0x2218e31: pop    rbx
    0x2218e32: pop    r14
    0x2218e34: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2218e39: mov    rbx,rax
    0x2218e3c: mov    rdi,rsp
    0x2218e3f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2218e44: mov    rdi,rbx
    0x2218e47: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2218df0";
}
// XP2 pending 0x21dd4d0
const char * GameCore::Definition::StrategyCondition::GetStringValue() const {
    /* XP2 assembly
    0x21dd4d0: push   rbx
    0x21dd4d1: mov    rbx,rdi
    0x21dd4d4: add    rbx,0x40
    0x21dd4d8: mov    rdi,rbx
    0x21dd4db: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x21dd4e0: test   al,al
    0x21dd4e2: je     21dd4f5
    0x21dd4e4: mov    rdi,rbx
    0x21dd4e7: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x21dd4ec: mov    rdi,rax
    0x21dd4ef: pop    rbx
    0x21dd4f0: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21dd4f5: xor    eax,eax
    0x21dd4f7: pop    rbx
    0x21dd4f8: ret
    */
    throw "TODO: reconstruct 0x21dd4d0";
}
// XP2 pending 0x2218e50
void GameCore::Definition::StrategyCondition::SetStringValue(const char * stringValue) {
    /* XP2 assembly
    0x2218e50: push   r14
    0x2218e52: push   rbx
    0x2218e53: push   rax
    0x2218e54: mov    rbx,rdi
    0x2218e57: test   rsi,rsi
    0x2218e5a: je     2218e86
    0x2218e5c: mov    r14,rsp
    0x2218e5f: mov    rdi,r14
    0x2218e62: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2218e67: add    rbx,0x40
    0x2218e6b: mov    rdi,rbx
    0x2218e6e: mov    rsi,r14
    0x2218e71: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2218e76: mov    rdi,rsp
    0x2218e79: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2218e7e: add    rsp,0x8
    0x2218e82: pop    rbx
    0x2218e83: pop    r14
    0x2218e85: ret
    0x2218e86: add    rbx,0x40
    0x2218e8a: mov    rdi,rbx
    0x2218e8d: add    rsp,0x8
    0x2218e91: pop    rbx
    0x2218e92: pop    r14
    0x2218e94: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2218e99: mov    rbx,rax
    0x2218e9c: mov    rdi,rsp
    0x2218e9f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2218ea4: mov    rdi,rbx
    0x2218ea7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2218e50";
}
// XP2 pending 0x21dd4c0
int32 GameCore::Definition::StrategyCondition::GetThresholdValue() const {
    /* XP2 assembly
    0x21dd4c0: mov    eax,DWORD PTR [rdi+0x1c]
    0x21dd4c3: ret
    */
    throw "TODO: reconstruct 0x21dd4c0";
}
// XP2 pending 0x2270550
void GameCore::Definition::StrategyCondition::SetThresholdValue(int32 thresholdValue) {
    /* XP2 assembly
    0x2270550: mov    DWORD PTR [rdi+0x1c],esi
    0x2270553: ret
    */
    throw "TODO: reconstruct 0x2270550";
}
// XP2 pending 0x2321e60
void GameCore::Definition::StrategyCondition::SetStrategyReference(const GameCore::Definition::Strategy * strategyReference) {
    /* XP2 assembly
    0x2321e60: mov    QWORD PTR [rdi+0x58],rsi
    0x2321e64: ret
    */
    throw "TODO: reconstruct 0x2321e60";
}
// XP2 pending 0x231e7d0
void GameCore::Definition::StrategyCondition::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e7d0: ret
    */
    throw "TODO: reconstruct 0x231e7d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StrategyConditionCollectionBuilder
// XP2 pending 0x2218eb0
GameCore::Definition::StrategyCondition * GameCore::Definition::StrategyConditionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2218eb0: push   r14
    0x2218eb2: push   rbx
    0x2218eb3: push   rax
    0x2218eb4: mov    rbx,rdi
    0x2218eb7: mov    edi,0x60
    0x2218ebc: call   1e72570 <operator new(unsigned long)@plt>
    0x2218ec1: mov    r14,rax
    0x2218ec4: xorps  xmm0,xmm0
    0x2218ec7: movaps XMMWORD PTR [r14+0x50],xmm0
    0x2218ecc: movaps XMMWORD PTR [r14+0x40],xmm0
    0x2218ed1: movaps XMMWORD PTR [r14+0x30],xmm0
    0x2218ed6: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2218edb: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2218ee0: movaps XMMWORD PTR [r14],xmm0
    0x2218ee4: mov    rdi,r14
    0x2218ee7: call   1f5c8b0 <GameCore::Definition::StrategyCondition::StrategyCondition()@plt>
    0x2218eec: mov    rax,QWORD PTR [rbx]
    0x2218eef: xor    esi,esi
    0x2218ef1: mov    rdi,rbx
    0x2218ef4: call   QWORD PTR [rax+0xf8]
    0x2218efa: mov    rdi,r14
    0x2218efd: mov    esi,eax
    0x2218eff: call   1f345f0 <GameCore::Definition::StrategyCondition::SetDatabaseRowId(int)@plt>
    0x2218f04: mov    rax,QWORD PTR [rbx]
    0x2218f07: mov    esi,0x1
    0x2218f0c: mov    rdi,rbx
    0x2218f0f: call   QWORD PTR [rax+0xd0]
    0x2218f15: cmp    eax,0x5
    0x2218f18: jne    2218f21
    0x2218f1a: xor    esi,esi
    0x2218f1c: mov    rdi,r14
    0x2218f1f: jmp    2218f38
    0x2218f21: mov    rax,QWORD PTR [rbx]
    0x2218f24: mov    esi,0x1
    0x2218f29: mov    rdi,rbx
    0x2218f2c: call   QWORD PTR [rax+0xe8]
    0x2218f32: mov    rdi,r14
    0x2218f35: mov    rsi,rax
    0x2218f38: call   1e0b960 <GameCore::Definition::StrategyCondition::SetConditionFunction(char const*)@plt>
    0x2218f3d: mov    rax,QWORD PTR [rbx]
    0x2218f40: mov    esi,0x2
    0x2218f45: mov    rdi,rbx
    0x2218f48: call   QWORD PTR [rax+0xf0]
    0x2218f4e: movzx  esi,al
    0x2218f51: mov    rdi,r14
    0x2218f54: call   1ec7890 <GameCore::Definition::StrategyCondition::SetIsDisqualifier(bool)@plt>
    0x2218f59: mov    rax,QWORD PTR [rbx]
    0x2218f5c: mov    esi,0x3
    0x2218f61: mov    rdi,rbx
    0x2218f64: call   QWORD PTR [rax+0xf0]
    0x2218f6a: movzx  esi,al
    0x2218f6d: mov    rdi,r14
    0x2218f70: call   1e9b3a0 <GameCore::Definition::StrategyCondition::SetIsExclusive(bool)@plt>
    0x2218f75: mov    rax,QWORD PTR [rbx]
    0x2218f78: mov    esi,0x4
    0x2218f7d: mov    rdi,rbx
    0x2218f80: call   QWORD PTR [rax+0xf0]
    0x2218f86: movzx  esi,al
    0x2218f89: mov    rdi,r14
    0x2218f8c: call   1e1de90 <GameCore::Definition::StrategyCondition::SetIsForbidden(bool)@plt>
    0x2218f91: mov    rax,QWORD PTR [rbx]
    0x2218f94: mov    esi,0x5
    0x2218f99: mov    rdi,rbx
    0x2218f9c: call   QWORD PTR [rax+0xd0]
    0x2218fa2: cmp    eax,0x5
    0x2218fa5: jne    2218fae
    0x2218fa7: xor    esi,esi
    0x2218fa9: mov    rdi,r14
    0x2218fac: jmp    2218fc5
    0x2218fae: mov    rax,QWORD PTR [rbx]
    0x2218fb1: mov    esi,0x5
    0x2218fb6: mov    rdi,rbx
    0x2218fb9: call   QWORD PTR [rax+0xe8]
    0x2218fbf: mov    rdi,r14
    0x2218fc2: mov    rsi,rax
    0x2218fc5: call   1f29580 <GameCore::Definition::StrategyCondition::SetStrategyType(char const*)@plt>
    0x2218fca: mov    rax,QWORD PTR [rbx]
    0x2218fcd: mov    esi,0x6
    0x2218fd2: mov    rdi,rbx
    0x2218fd5: call   QWORD PTR [rax+0xd0]
    0x2218fdb: cmp    eax,0x5
    0x2218fde: jne    2218fe7
    0x2218fe0: xor    esi,esi
    0x2218fe2: mov    rdi,r14
    0x2218fe5: jmp    2218ffe
    0x2218fe7: mov    rax,QWORD PTR [rbx]
    0x2218fea: mov    esi,0x6
    0x2218fef: mov    rdi,rbx
    0x2218ff2: call   QWORD PTR [rax+0xe8]
    0x2218ff8: mov    rdi,r14
    0x2218ffb: mov    rsi,rax
    0x2218ffe: call   1e94f40 <GameCore::Definition::StrategyCondition::SetStringValue(char const*)@plt>
    0x2219003: mov    rax,QWORD PTR [rbx]
    0x2219006: mov    esi,0x7
    0x221900b: mov    rdi,rbx
    0x221900e: call   QWORD PTR [rax+0xf8]
    0x2219014: mov    rdi,r14
    0x2219017: mov    esi,eax
    0x2219019: call   1f98a50 <GameCore::Definition::StrategyCondition::SetThresholdValue(int)@plt>
    0x221901e: mov    rax,r14
    0x2219021: add    rsp,0x8
    0x2219025: pop    rbx
    0x2219026: pop    r14
    0x2219028: ret
    0x2219029: mov    rbx,rax
    0x221902c: mov    rdi,r14
    0x221902f: call   1e79f60 <operator delete(void*)@plt>
    0x2219034: mov    rdi,rbx
    0x2219037: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2218eb0";
}
// XP2 pending 0x2219040
const char * GameCore::Definition::StrategyConditionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2219040: lea    rax,[rip+0xc28d67]        # 2e41dae <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc18e>
    0x2219047: ret
    */
    throw "TODO: reconstruct 0x2219040";
}
// XP2 pending 0x2219050
const char * GameCore::Definition::StrategyConditionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2219050: lea    rax,[rip+0xc28d7f]        # 2e41dd6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc1b6>
    0x2219057: ret
    */
    throw "TODO: reconstruct 0x2219050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StrategyConditionStrategyReferencePropertyBuilder
// XP2 pending 0x2321e40
const char * GameCore::Definition::StrategyConditionStrategyReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2321e40: lea    rax,[rip+0xb343e3]        # 2e5622a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2060a>
    0x2321e47: ret
    */
    throw "TODO: reconstruct 0x2321e40";
}
// XP2 pending 0x2321e50
void GameCore::Definition::StrategyConditionStrategyReferencePropertyBuilder::AssignProperty(GameCore::Definition::StrategyCondition * strategyCondition, const GameCore::Definition::Strategy * strategyReference) {
    /* XP2 assembly
    0x2321e50: jmp    1e225d0 <GameCore::Definition::StrategyCondition::SetStrategyReference(GameCore::Definition::Strategy const*)@plt>
    */
    throw "TODO: reconstruct 0x2321e50";
}
#endif // XP2 scaffold
