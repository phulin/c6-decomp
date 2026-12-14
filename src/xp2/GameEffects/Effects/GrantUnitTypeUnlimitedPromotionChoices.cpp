#include "xp2/GameEffects/Effects/GrantUnitTypeUnlimitedPromotionChoices.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236e7b0
const char * GrantUnitTypeUnlimitedPromotionChoices::GetTypeName() {
    /* XP2 assembly
    0x236e7b0: lea    rax,[rip+0xb2cbf4]        # 2e9b3ab <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5c7b>
    0x236e7b7: ret
    */
    xp2::unimplemented(0x236e7b0);
}

// XP2 pending 0x236e7c0
void GrantUnitTypeUnlimitedPromotionChoices::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236e7c0: push   rax
    0x236e7c1: lea    rsi,[rip+0xb9b2b2]        # 2f09a7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x21a>
    0x236e7c8: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236e7cd: lea    rsi,[rip+0xb29f09]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x236e7d4: mov    rdi,rax
    0x236e7d7: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236e7dc: lea    rsi,[rip+0xb2cb36]        # 2e9b319 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5be9>
    0x236e7e3: mov    rdi,rax
    0x236e7e6: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x236e7eb: mov    rdi,rax
    0x236e7ee: pop    rax
    0x236e7ef: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x236e7c0);
}

// XP2 pending 0x24349f0
GrantUnitTypeUnlimitedPromotionChoices::~GrantUnitTypeUnlimitedPromotionChoices() {
    /* XP2 assembly
    0x24349f0: push   rbx
    0x24349f1: mov    rbx,rdi
    0x24349f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24349f9: mov    rdi,rbx
    0x24349fc: pop    rbx
    0x24349fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24349f0);
}

// XP2 pending 0x24f1a90
GrantUnitTypeUnlimitedPromotionChoices::GrantUnitTypeUnlimitedPromotionChoices() {
    /* XP2 assembly
    0x24f1a90: push   rbx
    0x24f1a91: mov    rbx,rdi
    0x24f1a94: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f1a99: mov    rax,QWORD PTR [rip+0x162dce0]        # 3b1f780 <vtable for GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices+0xd5f98>
    0x24f1aa0: add    rax,0x10
    0x24f1aa4: mov    QWORD PTR [rbx],rax
    0x24f1aa7: pop    rbx
    0x24f1aa8: ret
    */
    xp2::unimplemented(0x24f1a90);
}

} // namespace xp2::GameEffects::Effects
