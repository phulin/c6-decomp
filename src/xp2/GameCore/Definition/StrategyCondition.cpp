#include "xp2/GameCore/Definition/StrategyCondition.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21dd4b0
uint32_t StrategyCondition::GetConditionFunctionHash() const {
    /* XP2 assembly
    0x21dd4b0: mov    eax,DWORD PTR [rdi+0x18]
    0x21dd4b3: ret
    */
    xp2::unimplemented(0x21dd4b0);
}

// XP2 pending 0x21dd4c0
int32_t StrategyCondition::GetThresholdValue() const {
    /* XP2 assembly
    0x21dd4c0: mov    eax,DWORD PTR [rdi+0x1c]
    0x21dd4c3: ret
    */
    xp2::unimplemented(0x21dd4c0);
}

// XP2 pending 0x21dd4d0
const char * StrategyCondition::GetStringValue() const {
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
    xp2::unimplemented(0x21dd4d0);
}

// XP2 pending 0x21dd500
bool StrategyCondition::IsExclusive() const {
    /* XP2 assembly
    0x21dd500: mov    al,BYTE PTR [rdi+0x50]
    0x21dd503: and    al,0x2
    0x21dd505: shr    al,1
    0x21dd507: ret
    */
    xp2::unimplemented(0x21dd500);
}

// XP2 pending 0x21dd510
bool StrategyCondition::IsDisqualifier() const {
    /* XP2 assembly
    0x21dd510: mov    al,BYTE PTR [rdi+0x50]
    0x21dd513: and    al,0x1
    0x21dd515: ret
    */
    xp2::unimplemented(0x21dd510);
}

// XP2 pending 0x21dd520
bool StrategyCondition::IsForbidden() const {
    /* XP2 assembly
    0x21dd520: mov    al,BYTE PTR [rdi+0x50]
    0x21dd523: and    al,0x4
    0x21dd525: shr    al,0x2
    0x21dd528: ret
    */
    xp2::unimplemented(0x21dd520);
}

// XP2 pending 0x2218d70
void StrategyCondition::SetConditionFunction(const char * conditionFunction) {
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
    xp2::unimplemented(0x2218d70);
}

// XP2 pending 0x2218df0
void StrategyCondition::SetStrategyType(const char * strategyType) {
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
    xp2::unimplemented(0x2218df0);
}

// XP2 pending 0x2218e50
void StrategyCondition::SetStringValue(const char * stringValue) {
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
    xp2::unimplemented(0x2218e50);
}

// XP2 pending 0x2270490
StrategyCondition::StrategyCondition() {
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
    xp2::unimplemented(0x2270490);
}

// XP2 pending 0x2270510
void StrategyCondition::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2270510: mov    DWORD PTR [rdi+0x10],esi
    0x2270513: ret
    */
    xp2::unimplemented(0x2270510);
}

// XP2 pending 0x2270520
void StrategyCondition::SetIsDisqualifier(bool disqualifier) {
    /* XP2 assembly
    0x2270520: mov    al,BYTE PTR [rdi+0x50]
    0x2270523: and    al,0xfe
    0x2270525: or     al,sil
    0x2270528: mov    BYTE PTR [rdi+0x50],al
    0x227052b: ret
    */
    xp2::unimplemented(0x2270520);
}

// XP2 pending 0x2270530
void StrategyCondition::SetIsExclusive(bool exclusive) {
    /* XP2 assembly
    0x2270530: mov    al,BYTE PTR [rdi+0x50]
    0x2270533: add    sil,sil
    0x2270536: and    al,0xfd
    0x2270538: or     al,sil
    0x227053b: mov    BYTE PTR [rdi+0x50],al
    0x227053e: ret
    */
    xp2::unimplemented(0x2270530);
}

// XP2 pending 0x2270540
void StrategyCondition::SetIsForbidden(bool forbidden) {
    /* XP2 assembly
    0x2270540: mov    al,BYTE PTR [rdi+0x50]
    0x2270543: shl    sil,0x2
    0x2270547: and    al,0xfb
    0x2270549: or     al,sil
    0x227054c: mov    BYTE PTR [rdi+0x50],al
    0x227054f: ret
    */
    xp2::unimplemented(0x2270540);
}

// XP2 pending 0x2270550
void StrategyCondition::SetThresholdValue(int32_t thresholdValue) {
    /* XP2 assembly
    0x2270550: mov    DWORD PTR [rdi+0x1c],esi
    0x2270553: ret
    */
    xp2::unimplemented(0x2270550);
}

// XP2 pending 0x2280900
// XP2 pending 0x2280940
StrategyCondition::~StrategyCondition() {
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
    /* XP2 assembly
    0x2280940: push   rbx
    0x2280941: mov    rbx,rdi
    0x2280944: call   1fb01a0 <GameCore::Definition::StrategyCondition::~StrategyCondition()@plt>
    0x2280949: mov    rdi,rbx
    0x228094c: pop    rbx
    0x228094d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2280900);
}

// XP2 pending 0x2309340
void StrategyCondition::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2309340: mov    DWORD PTR [rdi+0x14],esi
    0x2309343: ret
    */
    xp2::unimplemented(0x2309340);
}

// XP2 pending 0x231e7d0
void StrategyCondition::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e7d0: ret
    */
    xp2::unimplemented(0x231e7d0);
}

// XP2 pending 0x23213d0
int32_t StrategyCondition::GetDatabaseRowId() const {
    /* XP2 assembly
    0x23213d0: mov    eax,DWORD PTR [rdi+0x10]
    0x23213d3: ret
    */
    xp2::unimplemented(0x23213d0);
}

// XP2 pending 0x2321e60
void StrategyCondition::SetStrategyReference(const GameCore::Definition::Strategy * strategyReference) {
    /* XP2 assembly
    0x2321e60: mov    QWORD PTR [rdi+0x58],rsi
    0x2321e64: ret
    */
    xp2::unimplemented(0x2321e60);
}

} // namespace xp2::GameCore::Definition
