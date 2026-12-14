#include "xp2/GameEffects/Requirements/EspionageIntrusionDetected.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23799e0
void EspionageIntrusionDetected::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23799e0: ret
    */
    xp2::unimplemented(0x23799e0);
}

// XP2 pending 0x2379aa0
// XP2 pending 0x2379b00
EspionageIntrusionDetected::~EspionageIntrusionDetected() {
    /* XP2 assembly
    0x2379aa0: push   r15
    0x2379aa2: push   r14
    0x2379aa4: push   rbx
    0x2379aa5: mov    rbx,rdi
    0x2379aa8: mov    rax,QWORD PTR [rip+0x1793b89]        # 3b0d638 <vtable for GameEffects::Requirements::EspionageIntrusionDetected+0xe2348>
    0x2379aaf: add    rax,0x10
    0x2379ab3: mov    QWORD PTR [rbx],rax
    0x2379ab6: lea    r14,[rbx+0x88]
    0x2379abd: mov    rdi,r14
    0x2379ac0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2379ac5: mov    rdi,r14
    0x2379ac8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2379acd: mov    rdi,rbx
    0x2379ad0: pop    rbx
    0x2379ad1: pop    r14
    0x2379ad3: pop    r15
    0x2379ad5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2379ada: mov    r15,rax
    0x2379add: mov    rdi,r14
    0x2379ae0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2379ae5: mov    rdi,rbx
    0x2379ae8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2379aed: mov    rdi,r15
    0x2379af0: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2379b00: push   rbx
    0x2379b01: mov    rbx,rdi
    0x2379b04: call   1e62c30 <GameEffects::Requirements::EspionageIntrusionDetected::~EspionageIntrusionDetected()@plt>
    0x2379b09: mov    rdi,rbx
    0x2379b0c: pop    rbx
    0x2379b0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2379aa0);
}

} // namespace xp2::GameEffects::Requirements
