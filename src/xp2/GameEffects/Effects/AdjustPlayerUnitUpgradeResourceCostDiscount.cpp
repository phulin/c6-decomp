#include "xp2/GameEffects/Effects/AdjustPlayerUnitUpgradeResourceCostDiscount.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d5ea0
const char * AdjustPlayerUnitUpgradeResourceCostDiscount::GetTypeName() {
    /* XP2 assembly
    0x23d5ea0: lea    rax,[rip+0xacd804]        # 2ea36ab <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdf7b>
    0x23d5ea7: ret
    */
    xp2::unimplemented(0x23d5ea0);
}

// XP2 pending 0x23d5eb0
void AdjustPlayerUnitUpgradeResourceCostDiscount::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d5eb0: push   rbx
    0x23d5eb1: mov    rbx,rdi
    0x23d5eb4: lea    rsi,[rip+0xacd829]        # 2ea36e4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdfb4>
    0x23d5ebb: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x23d5ec0: mov    rdi,rbx
    0x23d5ec3: call   1e7c640 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IUnitInterface>()@plt>
    0x23d5ec8: lea    rsi,[rip+0xacd841]        # 2ea3710 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdfe0>
    0x23d5ecf: mov    rdi,rbx
    0x23d5ed2: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23d5ed7: lea    rsi,[rip+0xac2cd8]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23d5ede: mov    rdi,rbx
    0x23d5ee1: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23d5ee6: lea    rsi,[rip+0xacd86b]        # 2ea3758 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe028>
    0x23d5eed: mov    rdi,rax
    0x23d5ef0: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23d5ef5: lea    rsi,[rip+0xbaa5f0]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23d5efc: mov    rdi,rax
    0x23d5eff: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23d5f04: xor    esi,esi
    0x23d5f06: mov    rdi,rax
    0x23d5f09: pop    rbx
    0x23d5f0a: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    xp2::unimplemented(0x23d5eb0);
}

// XP2 pending 0x2438180
AdjustPlayerUnitUpgradeResourceCostDiscount::~AdjustPlayerUnitUpgradeResourceCostDiscount() {
    /* XP2 assembly
    0x2438180: push   rbx
    0x2438181: mov    rbx,rdi
    0x2438184: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438189: mov    rdi,rbx
    0x243818c: pop    rbx
    0x243818d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438180);
}

// XP2 pending 0x2608740
AdjustPlayerUnitUpgradeResourceCostDiscount::AdjustPlayerUnitUpgradeResourceCostDiscount() {
    /* XP2 assembly
    0x2608740: push   rbx
    0x2608741: mov    rbx,rdi
    0x2608744: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2608749: mov    rax,QWORD PTR [rip+0x14ff0c8]        # 3b07818 <vtable for GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount+0xab5f0>
    0x2608750: add    rax,0x10
    0x2608754: mov    QWORD PTR [rbx],rax
    0x2608757: pop    rbx
    0x2608758: ret
    */
    xp2::unimplemented(0x2608740);
}

} // namespace xp2::GameEffects::Effects
