#include "xp2/GameEffects/Effects/AdjustBlockEntryUnitType.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23ce080
const char * AdjustBlockEntryUnitType::GetTypeName() {
    /* XP2 assembly
    0x23ce080: lea    rax,[rip+0xa4480a]        # 2e12891 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xde1>
    0x23ce087: ret
    */
    xp2::unimplemented(0x23ce080);
}

// XP2 pending 0x23ce090
void AdjustBlockEntryUnitType::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ce090: push   rax
    0x23ce091: lea    rsi,[rip+0xb3b9e2]        # 2f09a7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x21a>
    0x23ce098: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23ce09d: lea    rsi,[rip+0xaca639]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x23ce0a4: mov    rdi,rax
    0x23ce0a7: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23ce0ac: lea    rsi,[rip+0xacd266]        # 2e9b319 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5be9>
    0x23ce0b3: mov    rdi,rax
    0x23ce0b6: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x23ce0bb: mov    rdi,rax
    0x23ce0be: pop    rax
    0x23ce0bf: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x23ce090);
}

// XP2 pending 0x24374f0
AdjustBlockEntryUnitType::~AdjustBlockEntryUnitType() {
    /* XP2 assembly
    0x24374f0: push   rbx
    0x24374f1: mov    rbx,rdi
    0x24374f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24374f9: mov    rdi,rbx
    0x24374fc: pop    rbx
    0x24374fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24374f0);
}

// XP2 pending 0x25e7480
AdjustBlockEntryUnitType::AdjustBlockEntryUnitType() {
    /* XP2 assembly
    0x25e7480: push   rbx
    0x25e7481: mov    rbx,rdi
    0x25e7484: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25e7489: mov    rax,QWORD PTR [rip+0x1528418]        # 3b0f8a8 <vtable for GameEffects::Effects::AdjustBlockEntryUnitType+0xb73c0>
    0x25e7490: add    rax,0x10
    0x25e7494: mov    QWORD PTR [rbx],rax
    0x25e7497: pop    rbx
    0x25e7498: ret
    */
    xp2::unimplemented(0x25e7480);
}

} // namespace xp2::GameEffects::Effects
