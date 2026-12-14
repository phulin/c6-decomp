#include "GameCore/Definition/StrategyCondition.hpp"

namespace GameCore::Definition {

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

// Linux XP2 RVA 0x2270490
StrategyCondition::StrategyCondition() = default;

// Linux XP2 RVA 0x2280900
// Linux XP2 RVA 0x2280940
StrategyCondition::~StrategyCondition() = default;

// XP2 pending 0x231e7d0
void StrategyCondition::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e7d0: ret
    */
    xp2::unimplemented(0x231e7d0);
}

} // namespace GameCore::Definition
