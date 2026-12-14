#include "xp2/GameEffects/Requirements/UnitOnCoast.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2397fc0
void UnitOnCoast::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2397fc0: ret
    */
    xp2::unimplemented(0x2397fc0);
}

// XP2 pending 0x2398100
// XP2 pending 0x2398160
UnitOnCoast::~UnitOnCoast() {
    /* XP2 assembly
    0x2398100: push   r15
    0x2398102: push   r14
    0x2398104: push   rbx
    0x2398105: mov    rbx,rdi
    0x2398108: mov    rax,QWORD PTR [rip+0x1781eb9]        # 3b19fc8 <vtable for GameEffects::Requirements::UnitOnCoast+0xe9b08>
    0x239810f: add    rax,0x10
    0x2398113: mov    QWORD PTR [rbx],rax
    0x2398116: lea    r14,[rbx+0x90]
    0x239811d: mov    rdi,r14
    0x2398120: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2398125: mov    rdi,r14
    0x2398128: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239812d: mov    rdi,rbx
    0x2398130: pop    rbx
    0x2398131: pop    r14
    0x2398133: pop    r15
    0x2398135: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x239813a: mov    r15,rax
    0x239813d: mov    rdi,r14
    0x2398140: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2398145: mov    rdi,rbx
    0x2398148: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x239814d: mov    rdi,r15
    0x2398150: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2398160: push   rbx
    0x2398161: mov    rbx,rdi
    0x2398164: call   1e86b80 <GameEffects::Requirements::UnitOnCoast::~UnitOnCoast()@plt>
    0x2398169: mov    rdi,rbx
    0x239816c: pop    rbx
    0x239816d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2398100);
}

} // namespace xp2::GameEffects::Requirements
