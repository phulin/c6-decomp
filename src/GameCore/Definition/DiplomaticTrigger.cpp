#include "GameCore/Definition/DiplomaticTrigger.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21f3c00
void DiplomaticTrigger::SetTriggerType(const char * triggerType) {
    /* XP2 assembly
    0x21f3c00: push   r14
    0x21f3c02: push   rbx
    0x21f3c03: push   rax
    0x21f3c04: mov    rbx,rsi
    0x21f3c07: mov    r14,rdi
    0x21f3c0a: lea    rdi,[r14+0x20]
    0x21f3c0e: test   rbx,rbx
    0x21f3c11: je     21f3c25
    0x21f3c13: mov    rsi,rbx
    0x21f3c16: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f3c1b: mov    rdi,rbx
    0x21f3c1e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f3c23: jmp    21f3c2c
    0x21f3c25: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f3c2a: xor    eax,eax
    0x21f3c2c: mov    DWORD PTR [r14+0x18],eax
    0x21f3c30: add    rsp,0x8
    0x21f3c34: pop    rbx
    0x21f3c35: pop    r14
    0x21f3c37: ret
    */
    xp2::unimplemented(0x21f3c00);
}

// Linux XP2 RVA 0x222d3f0
DiplomaticTrigger::DiplomaticTrigger() = default;

// Linux XP2 RVA 0x227a9e0
// Linux XP2 RVA 0x227aa10
DiplomaticTrigger::~DiplomaticTrigger() = default;

// XP2 pending 0x231b910
void DiplomaticTrigger::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b910: push   r14
    0x231b912: push   rbx
    0x231b913: push   rax
    0x231b914: mov    r14,rsi
    0x231b917: mov    rbx,rdi
    0x231b91a: call   1e19950 <GameCore::Definition::DiplomaticTrigger::GetTypeName() const@plt>
    0x231b91f: mov    rdi,rbx
    0x231b922: mov    rsi,r14
    0x231b925: mov    rdx,rax
    0x231b928: add    rsp,0x8
    0x231b92c: pop    rbx
    0x231b92d: pop    r14
    0x231b92f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231b910);
}

// XP2 pending 0x231b940
const char * DiplomaticTrigger::GetTypeName() const {
    /* XP2 assembly
    0x231b940: add    rdi,0x20
    0x231b944: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231b940);
}

} // namespace GameCore::Definition
