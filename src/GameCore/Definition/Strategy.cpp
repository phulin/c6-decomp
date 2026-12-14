#include "GameCore/Definition/Strategy.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21ddea0
const char * Strategy::GetStrategyType() const {
    /* XP2 assembly
    0x21ddea0: add    rdi,0x20
    0x21ddea4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x21ddea0);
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

// Linux XP2 RVA 0x2280800
// Linux XP2 RVA 0x2280850
Strategy::~Strategy() = default;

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

} // namespace GameCore::Definition
