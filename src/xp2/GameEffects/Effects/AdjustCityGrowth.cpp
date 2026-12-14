#include "xp2/GameEffects/Effects/AdjustCityGrowth.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2346bb0
const char * AdjustCityGrowth::GetTypeName() {
    /* XP2 assembly
    0x2346bb0: lea    rax,[rip+0xacb373]        # 2e11f2a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x47a>
    0x2346bb7: ret
    */
    xp2::unimplemented(0x2346bb0);
}

// XP2 pending 0x2346bc0
void AdjustCityGrowth::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2346bc0: ret
    */
    xp2::unimplemented(0x2346bc0);
}

// XP2 pending 0x24312c0
AdjustCityGrowth::~AdjustCityGrowth() {
    /* XP2 assembly
    0x24312c0: push   rbx
    0x24312c1: mov    rbx,rdi
    0x24312c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24312c9: mov    rdi,rbx
    0x24312cc: pop    rbx
    0x24312cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24312c0);
}

// XP2 pending 0x24737b0
AdjustCityGrowth::AdjustCityGrowth() {
    /* XP2 assembly
    0x24737b0: push   rbx
    0x24737b1: mov    rbx,rdi
    0x24737b4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24737b9: mov    rax,QWORD PTR [rip+0x16aa8f8]        # 3b1e0b8 <vtable for GameEffects::Effects::AdjustCityGrowth+0xe3380>
    0x24737c0: add    rax,0x10
    0x24737c4: mov    QWORD PTR [rbx],rax
    0x24737c7: pop    rbx
    0x24737c8: ret
    */
    xp2::unimplemented(0x24737b0);
}

} // namespace xp2::GameEffects::Effects
