#include "xp2/GameEffects/Effects/AdjustSpyOperationTime.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23544c0
const char * AdjustSpyOperationTime::GetTypeName() {
    /* XP2 assembly
    0x23544c0: lea    rax,[rip+0xabee96]        # 2e1335d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x18ad>
    0x23544c7: ret
    */
    xp2::unimplemented(0x23544c0);
}

// XP2 pending 0x23544d0
void AdjustSpyOperationTime::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23544d0: ret
    */
    xp2::unimplemented(0x23544d0);
}

// XP2 pending 0x2432a00
AdjustSpyOperationTime::~AdjustSpyOperationTime() {
    /* XP2 assembly
    0x2432a00: push   rbx
    0x2432a01: mov    rbx,rdi
    0x2432a04: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432a09: mov    rdi,rbx
    0x2432a0c: pop    rbx
    0x2432a0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432a00);
}

// XP2 pending 0x24aca00
AdjustSpyOperationTime::AdjustSpyOperationTime() {
    /* XP2 assembly
    0x24aca00: push   rbx
    0x24aca01: mov    rbx,rdi
    0x24aca04: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24aca09: mov    rax,QWORD PTR [rip+0x1668668]        # 3b15078 <vtable for GameEffects::Effects::AdjustSpyOperationTime+0xd3b10>
    0x24aca10: add    rax,0x10
    0x24aca14: mov    QWORD PTR [rbx],rax
    0x24aca17: pop    rbx
    0x24aca18: ret
    */
    xp2::unimplemented(0x24aca00);
}

} // namespace xp2::GameEffects::Effects
