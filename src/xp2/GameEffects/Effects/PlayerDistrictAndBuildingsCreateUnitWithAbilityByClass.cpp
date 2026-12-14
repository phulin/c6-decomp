#include "xp2/GameEffects/Effects/PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23707f0
const char * PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::GetTypeName() {
    /* XP2 assembly
    0x23707f0: lea    rax,[rip+0xb2af6b]        # 2e9b762 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6032>
    0x23707f7: ret
    */
    xp2::unimplemented(0x23707f0);
}

// XP2 pending 0x2370800
void PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2370800: push   rbx
    0x2370801: mov    rbx,rdi
    0x2370804: lea    rsi,[rip+0xbc037d]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x237080b: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x2370810: mov    rdi,rax
    0x2370813: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x2370818: lea    rsi,[rip+0xa9a7b7]        # 2e0afd6 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x236>
    0x237081f: mov    rdi,rbx
    0x2370822: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x2370827: mov    rdi,rax
    0x237082a: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x237082f: lea    rsi,[rip+0xb2af7a]        # 2e9b7b0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6080>
    0x2370836: mov    rdi,rbx
    0x2370839: pop    rbx
    0x237083a: jmp    1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    */
    xp2::unimplemented(0x2370800);
}

// XP2 pending 0x2434ca0
PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::~PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass() {
    /* XP2 assembly
    0x2434ca0: push   rbx
    0x2434ca1: mov    rbx,rdi
    0x2434ca4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434ca9: mov    rdi,rbx
    0x2434cac: pop    rbx
    0x2434cad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434ca0);
}

// XP2 pending 0x24f86b0
PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass() {
    /* XP2 assembly
    0x24f86b0: push   rbx
    0x24f86b1: mov    rbx,rdi
    0x24f86b4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f86b9: mov    rax,QWORD PTR [rip+0x161d040]        # 3b15700 <vtable for GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass+0xcb2a8>
    0x24f86c0: add    rax,0x10
    0x24f86c4: mov    QWORD PTR [rbx],rax
    0x24f86c7: pop    rbx
    0x24f86c8: ret
    */
    xp2::unimplemented(0x24f86b0);
}

} // namespace xp2::GameEffects::Effects
