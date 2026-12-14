#include "xp2/GameEffects/Effects/FoundForeignContinentCityTradeRouteCapacity.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23dc820
const char * FoundForeignContinentCityTradeRouteCapacity::GetTypeName() {
    /* XP2 assembly
    0x23dc820: lea    rax,[rip+0xac7c62]        # 2ea4489 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xed59>
    0x23dc827: ret
    */
    xp2::unimplemented(0x23dc820);
}

// XP2 pending 0x23dc830
void FoundForeignContinentCityTradeRouteCapacity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23dc830: push   rax
    0x23dc831: lea    rsi,[rip+0xabc37e]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23dc838: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23dc83d: lea    rsi,[rip+0xba3ca8]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23dc844: mov    rdi,rax
    0x23dc847: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23dc84c: mov    rdi,rax
    0x23dc84f: pop    rax
    0x23dc850: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x23dc830);
}

// XP2 pending 0x2438b00
FoundForeignContinentCityTradeRouteCapacity::~FoundForeignContinentCityTradeRouteCapacity() {
    /* XP2 assembly
    0x2438b00: push   rbx
    0x2438b01: mov    rbx,rdi
    0x2438b04: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438b09: mov    rdi,rbx
    0x2438b0c: pop    rbx
    0x2438b0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438b00);
}

// XP2 pending 0x261da60
FoundForeignContinentCityTradeRouteCapacity::FoundForeignContinentCityTradeRouteCapacity() {
    /* XP2 assembly
    0x261da60: push   rbx
    0x261da61: mov    rbx,rdi
    0x261da64: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x261da69: mov    rax,QWORD PTR [rip+0x14edca8]        # 3b0b718 <vtable for GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity+0xaccc0>
    0x261da70: add    rax,0x10
    0x261da74: mov    QWORD PTR [rbx],rax
    0x261da77: pop    rbx
    0x261da78: ret
    */
    xp2::unimplemented(0x261da60);
}

} // namespace xp2::GameEffects::Effects
