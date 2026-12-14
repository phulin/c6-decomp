#include "GameCore/Definition/Strategy.hpp"

namespace GameCore::Definition {

// XP2 pending 0x20a0f50
const GameCore::Definition::Victory * Strategy::GetVictoryReference() const {
    /* XP2 assembly
    0x20a0f50: mov    rax,QWORD PTR [rdi+0x68]
    0x20a0f54: ret
    */
    xp2::unimplemented(0x20a0f50);
}

// XP2 pending 0x20a0f70
uint32_t Strategy::GetCollectionIndex() const {
    /* XP2 assembly
    0x20a0f70: mov    eax,DWORD PTR [rdi+0x14]
    0x20a0f73: ret
    */
    xp2::unimplemented(0x20a0f70);
}

// XP2 pending 0x2115100
int32_t Strategy::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2115100: mov    eax,DWORD PTR [rdi+0x10]
    0x2115103: ret
    */
    xp2::unimplemented(0x2115100);
}

// XP2 pending 0x21dd460
int32_t Strategy::GetNumConditionsNeeded() const {
    /* XP2 assembly
    0x21dd460: mov    eax,DWORD PTR [rdi+0x1c]
    0x21dd463: ret
    */
    xp2::unimplemented(0x21dd460);
}

// XP2 pending 0x21dd470
const GameCore::Definition::StrategyConditionReferenceCollection & Strategy::GetConditionCollection() const {
    /* XP2 assembly
    0x21dd470: lea    rax,[rdi+0x38]
    0x21dd474: ret
    */
    xp2::unimplemented(0x21dd470);
}

// XP2 pending 0x21dd540
const GameCore::Definition::Strategy_YieldPriorityReferenceCollection & Strategy::GetYieldCollection() const {
    /* XP2 assembly
    0x21dd540: lea    rax,[rdi+0x70]
    0x21dd544: ret
    */
    xp2::unimplemented(0x21dd540);
}

// XP2 pending 0x21dd5a0
const GameCore::Definition::Strategy_PriorityReferenceCollection & Strategy::GetPriorityCollection() const {
    /* XP2 assembly
    0x21dd5a0: lea    rax,[rdi+0x50]
    0x21dd5a4: ret
    */
    xp2::unimplemented(0x21dd5a0);
}

// XP2 pending 0x21ddea0
const char * Strategy::GetStrategyType() const {
    /* XP2 assembly
    0x21ddea0: add    rdi,0x20
    0x21ddea4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x21ddea0);
}

// XP2 pending 0x21de2a0
uint32_t Strategy::GetTypeHash() const {
    /* XP2 assembly
    0x21de2a0: mov    eax,DWORD PTR [rdi+0x18]
    0x21de2a3: ret
    */
    xp2::unimplemented(0x21de2a0);
}

// XP2 pending 0x2218bc0
void Strategy::SetStrategyType(const char * strategyType) {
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
    xp2::unimplemented(0x2218bc0);
}

// XP2 pending 0x2218c00
void Strategy::SetVictoryType(const char * victoryType) {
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
    xp2::unimplemented(0x2218c00);
}

// Linux XP2 RVA 0x226ff60
Strategy::Strategy() = default;

// XP2 pending 0x226ffe0
void Strategy::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226ffe0: mov    DWORD PTR [rdi+0x10],esi
    0x226ffe3: ret
    */
    xp2::unimplemented(0x226ffe0);
}

// XP2 pending 0x226fff0
void Strategy::SetNumConditionsNeeded(int32_t numConditionsNeeded) {
    /* XP2 assembly
    0x226fff0: mov    DWORD PTR [rdi+0x1c],esi
    0x226fff3: ret
    */
    xp2::unimplemented(0x226fff0);
}

// Linux XP2 RVA 0x2280800
// Linux XP2 RVA 0x2280850
Strategy::~Strategy() = default;

// XP2 pending 0x2308550
void Strategy::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2308550: mov    DWORD PTR [rdi+0x14],esi
    0x2308553: ret
    */
    xp2::unimplemented(0x2308550);
}

// XP2 pending 0x231e710
void Strategy::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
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
    xp2::unimplemented(0x231e710);
}

// XP2 pending 0x231e740
const char * Strategy::GetTypeName() const {
    /* XP2 assembly
    0x231e740: add    rdi,0x20
    0x231e744: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231e740);
}

// XP2 pending 0x2321610
void Strategy::SetConditionCollection(GameCore::Definition::StrategyConditionReferenceCollection && conditionCollection) {
    /* XP2 assembly
    0x2321610: add    rdi,0x38
    0x2321614: jmp    1ede660 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition>&&)@plt>
    */
    xp2::unimplemented(0x2321610);
}

// XP2 pending 0x2321990
void Strategy::SetPriorityCollection(GameCore::Definition::Strategy_PriorityReferenceCollection && priorityCollection) {
    /* XP2 assembly
    0x2321990: add    rdi,0x50
    0x2321994: jmp    1f51810 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority>&&)@plt>
    */
    xp2::unimplemented(0x2321990);
}

// XP2 pending 0x2321ab0
void Strategy::SetVictoryReference(const GameCore::Definition::Victory * victoryReference) {
    /* XP2 assembly
    0x2321ab0: mov    QWORD PTR [rdi+0x68],rsi
    0x2321ab4: ret
    */
    xp2::unimplemented(0x2321ab0);
}

// XP2 pending 0x2321da0
void Strategy::SetYieldCollection(GameCore::Definition::Strategy_YieldPriorityReferenceCollection && yieldCollection) {
    /* XP2 assembly
    0x2321da0: add    rdi,0x70
    0x2321da4: jmp    1e0b7b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority>&&)@plt>
    */
    xp2::unimplemented(0x2321da0);
}

} // namespace GameCore::Definition
