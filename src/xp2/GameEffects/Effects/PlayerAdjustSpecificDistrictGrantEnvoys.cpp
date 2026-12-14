#include "xp2/GameEffects/Effects/PlayerAdjustSpecificDistrictGrantEnvoys.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2370220
const char * PlayerAdjustSpecificDistrictGrantEnvoys::GetTypeName() {
    /* XP2 assembly
    0x2370220: lea    rax,[rip+0xb2b448]        # 2e9b66f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5f3f>
    0x2370227: ret
    */
    xp2::unimplemented(0x2370220);
}

// XP2 pending 0x2370230
void PlayerAdjustSpecificDistrictGrantEnvoys::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2370230: ret
    */
    xp2::unimplemented(0x2370230);
}

// XP2 pending 0x2434c20
PlayerAdjustSpecificDistrictGrantEnvoys::~PlayerAdjustSpecificDistrictGrantEnvoys() {
    /* XP2 assembly
    0x2434c20: push   rbx
    0x2434c21: mov    rbx,rdi
    0x2434c24: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434c29: mov    rdi,rbx
    0x2434c2c: pop    rbx
    0x2434c2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434c20);
}

// XP2 pending 0x24f7130
PlayerAdjustSpecificDistrictGrantEnvoys::PlayerAdjustSpecificDistrictGrantEnvoys() {
    /* XP2 assembly
    0x24f7130: push   rbx
    0x24f7131: mov    rbx,rdi
    0x24f7134: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f7139: mov    rax,QWORD PTR [rip+0x16171e0]        # 3b0e320 <vtable for GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys+0xc4148>
    0x24f7140: add    rax,0x10
    0x24f7144: mov    QWORD PTR [rbx],rax
    0x24f7147: pop    rbx
    0x24f7148: ret
    */
    xp2::unimplemented(0x24f7130);
}

} // namespace xp2::GameEffects::Effects
