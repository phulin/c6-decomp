#include "xp2/GameEffects/Effects/AdjustRiverWonderProduction.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2353fa0
const char * AdjustRiverWonderProduction::GetTypeName() {
    /* XP2 assembly
    0x2353fa0: lea    rax,[rip+0xabefac]        # 2e12f53 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x14a3>
    0x2353fa7: ret
    */
    xp2::unimplemented(0x2353fa0);
}

// XP2 pending 0x2353fb0
void AdjustRiverWonderProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2353fb0: ret
    */
    xp2::unimplemented(0x2353fb0);
}

// XP2 pending 0x2432980
AdjustRiverWonderProduction::~AdjustRiverWonderProduction() {
    /* XP2 assembly
    0x2432980: push   rbx
    0x2432981: mov    rbx,rdi
    0x2432984: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432989: mov    rdi,rbx
    0x243298c: pop    rbx
    0x243298d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432980);
}

// XP2 pending 0x24ab480
AdjustRiverWonderProduction::AdjustRiverWonderProduction() {
    /* XP2 assembly
    0x24ab480: push   rbx
    0x24ab481: mov    rbx,rdi
    0x24ab484: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24ab489: mov    rax,QWORD PTR [rip+0x1660a48]        # 3b0bed8 <vtable for GameEffects::Effects::AdjustRiverWonderProduction+0xcabf0>
    0x24ab490: add    rax,0x10
    0x24ab494: mov    QWORD PTR [rbx],rax
    0x24ab497: pop    rbx
    0x24ab498: ret
    */
    xp2::unimplemented(0x24ab480);
}

} // namespace xp2::GameEffects::Effects
