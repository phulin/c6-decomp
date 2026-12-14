#include "xp2/GameEffects/Effects/AdjustTradeRouteYieldChange.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a88e0
const char * AdjustTradeRouteYieldChange::GetTypeName() {
    /* XP2 assembly
    0x23a88e0: lea    rax,[rip+0xa6a732]        # 2e13019 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1569>
    0x23a88e7: ret
    */
    xp2::unimplemented(0x23a88e0);
}

// XP2 pending 0x23a88f0
void AdjustTradeRouteYieldChange::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a88f0: push   r15
    0x23a88f2: push   r14
    0x23a88f4: push   rbx
    0x23a88f5: mov    rbx,rdi
    0x23a88f8: lea    rsi,[rip+0xaf02b7]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23a88ff: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23a8904: lea    rsi,[rip+0xbd7be1]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23a890b: mov    rdi,rax
    0x23a890e: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23a8913: mov    rdi,rax
    0x23a8916: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23a891b: lea    rsi,[rip+0xa62600]        # 2e0af22 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x182>
    0x23a8922: mov    rdi,rbx
    0x23a8925: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23a892a: lea    r14,[rip+0xaef6b2]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x23a8931: mov    rdi,rax
    0x23a8934: mov    rsi,r14
    0x23a8937: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23a893c: lea    r15,[rip+0xaf07ad]        # 2e990f0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x39c0>
    0x23a8943: mov    rdi,rax
    0x23a8946: mov    rsi,r15
    0x23a8949: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x23a894e: lea    rsi,[rip+0xa625c0]        # 2e0af15 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x175>
    0x23a8955: mov    rdi,rbx
    0x23a8958: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23a895d: mov    rdi,rax
    0x23a8960: mov    rsi,r14
    0x23a8963: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23a8968: mov    rdi,rax
    0x23a896b: mov    rsi,r15
    0x23a896e: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x23a8973: lea    rsi,[rip+0xaee79a]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x23a897a: mov    rdi,rbx
    0x23a897d: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23a8982: lea    rsi,[rip+0xaefd54]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x23a8989: mov    rdi,rax
    0x23a898c: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23a8991: lea    rsi,[rip+0xaefd4e]        # 2e986e6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fb6>
    0x23a8998: mov    rdi,rax
    0x23a899b: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x23a89a0: mov    rdi,rax
    0x23a89a3: pop    rbx
    0x23a89a4: pop    r14
    0x23a89a6: pop    r15
    0x23a89a8: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x23a88f0);
}

// XP2 pending 0x2436430
AdjustTradeRouteYieldChange::~AdjustTradeRouteYieldChange() {
    /* XP2 assembly
    0x2436430: push   rbx
    0x2436431: mov    rbx,rdi
    0x2436434: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436439: mov    rdi,rbx
    0x243643c: pop    rbx
    0x243643d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436430);
}

// XP2 pending 0x2592770
AdjustTradeRouteYieldChange::AdjustTradeRouteYieldChange() {
    /* XP2 assembly
    0x2592770: push   rbx
    0x2592771: mov    rbx,rdi
    0x2592774: call   1fb6310 <GameEffects::Effects::TradeRouteEffect::TradeRouteEffect()@plt>
    0x2592779: mov    rax,QWORD PTR [rip+0x15790b0]        # 3b0b830 <vtable for GameEffects::Effects::AdjustTradeRouteYieldChange+0xb80f8>
    0x2592780: add    rax,0x10
    0x2592784: mov    QWORD PTR [rbx],rax
    0x2592787: pop    rbx
    0x2592788: ret
    */
    xp2::unimplemented(0x2592770);
}

} // namespace xp2::GameEffects::Effects
