#include "xp2/GameEffects/Effects/GoldenAgeTradeRouteCapacity.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23dc930
const char * GoldenAgeTradeRouteCapacity::GetTypeName() {
    /* XP2 assembly
    0x23dc930: lea    rax,[rip+0xac7b87]        # 2ea44be <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xed8e>
    0x23dc937: ret
    */
    xp2::unimplemented(0x23dc930);
}

// XP2 pending 0x23dc940
void GoldenAgeTradeRouteCapacity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23dc940: push   rax
    0x23dc941: lea    rsi,[rip+0xabc26e]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23dc948: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23dc94d: lea    rsi,[rip+0xba3b98]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23dc954: mov    rdi,rax
    0x23dc957: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23dc95c: mov    rdi,rax
    0x23dc95f: pop    rax
    0x23dc960: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x23dc940);
}

// XP2 pending 0x2438b20
GoldenAgeTradeRouteCapacity::~GoldenAgeTradeRouteCapacity() {
    /* XP2 assembly
    0x2438b20: push   rbx
    0x2438b21: mov    rbx,rdi
    0x2438b24: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438b29: mov    rdi,rbx
    0x2438b2c: pop    rbx
    0x2438b2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438b20);
}

// XP2 pending 0x261dfc0
GoldenAgeTradeRouteCapacity::GoldenAgeTradeRouteCapacity() {
    /* XP2 assembly
    0x261dfc0: push   rbx
    0x261dfc1: mov    rbx,rdi
    0x261dfc4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x261dfc9: mov    rax,QWORD PTR [rip+0x14e88f0]        # 3b068c0 <vtable for GameEffects::Effects::GoldenAgeTradeRouteCapacity+0xa7dc8>
    0x261dfd0: add    rax,0x10
    0x261dfd4: mov    QWORD PTR [rbx],rax
    0x261dfd7: pop    rbx
    0x261dfd8: ret
    */
    xp2::unimplemented(0x261dfc0);
}

} // namespace xp2::GameEffects::Effects
