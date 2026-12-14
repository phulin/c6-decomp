#include "xp2/GameEffects/Effects/AdjustUnitSight.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x235b480
const char * AdjustUnitSight::GetTypeName() {
    /* XP2 assembly
    0x235b480: lea    rax,[rip+0xab809f]        # 2e13526 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1a76>
    0x235b487: ret
    */
    xp2::unimplemented(0x235b480);
}

// XP2 pending 0x235b490
void AdjustUnitSight::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235b490: ret
    */
    xp2::unimplemented(0x235b490);
}

// XP2 pending 0x24336c0
AdjustUnitSight::~AdjustUnitSight() {
    /* XP2 assembly
    0x24336c0: push   rbx
    0x24336c1: mov    rbx,rdi
    0x24336c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24336c9: mov    rdi,rbx
    0x24336cc: pop    rbx
    0x24336cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24336c0);
}

// XP2 pending 0x24c9050
AdjustUnitSight::AdjustUnitSight() {
    /* XP2 assembly
    0x24c9050: push   rbx
    0x24c9051: mov    rbx,rdi
    0x24c9054: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c9059: mov    rax,QWORD PTR [rip+0x163f4d8]        # 3b08538 <vtable for GameEffects::Effects::AdjustUnitSight+0xc3b70>
    0x24c9060: add    rax,0x10
    0x24c9064: mov    QWORD PTR [rbx],rax
    0x24c9067: pop    rbx
    0x24c9068: ret
    */
    xp2::unimplemented(0x24c9050);
}

} // namespace xp2::GameEffects::Effects
