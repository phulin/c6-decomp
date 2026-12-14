#include "xp2/GameEffects/Effects/AdjustPlayerCityTiles.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234e280
const char * AdjustPlayerCityTiles::GetTypeName() {
    /* XP2 assembly
    0x234e280: lea    rax,[rip+0xb49c28]        # 2e97eaf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x277f>
    0x234e287: ret
    */
    xp2::unimplemented(0x234e280);
}

// XP2 pending 0x234e290
void AdjustPlayerCityTiles::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234e290: ret
    */
    xp2::unimplemented(0x234e290);
}

// XP2 pending 0x2431fe0
AdjustPlayerCityTiles::~AdjustPlayerCityTiles() {
    /* XP2 assembly
    0x2431fe0: push   rbx
    0x2431fe1: mov    rbx,rdi
    0x2431fe4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431fe9: mov    rdi,rbx
    0x2431fec: pop    rbx
    0x2431fed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431fe0);
}

// XP2 pending 0x24936c0
AdjustPlayerCityTiles::AdjustPlayerCityTiles() {
    /* XP2 assembly
    0x24936c0: push   rbx
    0x24936c1: mov    rbx,rdi
    0x24936c4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24936c9: mov    rax,QWORD PTR [rip+0x167dae8]        # 3b111b8 <vtable for GameEffects::Effects::AdjustPlayerCityTiles+0xd29c0>
    0x24936d0: add    rax,0x10
    0x24936d4: mov    QWORD PTR [rbx],rax
    0x24936d7: pop    rbx
    0x24936d8: ret
    */
    xp2::unimplemented(0x24936c0);
}

} // namespace xp2::GameEffects::Effects
