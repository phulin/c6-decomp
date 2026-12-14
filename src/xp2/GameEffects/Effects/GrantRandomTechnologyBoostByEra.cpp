#include "xp2/GameEffects/Effects/GrantRandomTechnologyBoostByEra.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236cc20
const char * GrantRandomTechnologyBoostByEra::GetTypeName() {
    /* XP2 assembly
    0x236cc20: lea    rax,[rip+0xaa6e65]        # 2e13a8c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1fdc>
    0x236cc27: ret
    */
    xp2::unimplemented(0x236cc20);
}

// XP2 pending 0x236cc30
void GrantRandomTechnologyBoostByEra::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236cc30: push   r15
    0x236cc32: push   r14
    0x236cc34: push   rbx
    0x236cc35: mov    rbx,rdi
    0x236cc38: lea    rsi,[rip+0xb2bf77]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x236cc3f: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236cc44: lea    rsi,[rip+0xc138a1]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x236cc4b: mov    rdi,rax
    0x236cc4e: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236cc53: mov    rdi,rax
    0x236cc56: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x236cc5b: lea    rsi,[rip+0xa9e303]        # 2e0af65 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x1c5>
    0x236cc62: mov    rdi,rbx
    0x236cc65: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236cc6a: lea    r14,[rip+0xb2ba6c]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x236cc71: mov    rdi,rax
    0x236cc74: mov    rsi,r14
    0x236cc77: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236cc7c: lea    r15,[rip+0xb2e51c]        # 2e9b19f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5a6f>
    0x236cc83: mov    rdi,rax
    0x236cc86: mov    rsi,r15
    0x236cc89: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x236cc8e: mov    rdi,rax
    0x236cc91: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x236cc96: lea    rsi,[rip+0xa9e2d5]        # 2e0af72 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x1d2>
    0x236cc9d: mov    rdi,rbx
    0x236cca0: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236cca5: mov    rdi,rax
    0x236cca8: mov    rsi,r14
    0x236ccab: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236ccb0: mov    rdi,rax
    0x236ccb3: mov    rsi,r15
    0x236ccb6: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x236ccbb: mov    rdi,rax
    0x236ccbe: pop    rbx
    0x236ccbf: pop    r14
    0x236ccc1: pop    r15
    0x236ccc3: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x236cc30);
}

// XP2 pending 0x2434820
GrantRandomTechnologyBoostByEra::~GrantRandomTechnologyBoostByEra() {
    /* XP2 assembly
    0x2434820: push   rbx
    0x2434821: mov    rbx,rdi
    0x2434824: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434829: mov    rdi,rbx
    0x243482c: pop    rbx
    0x243482d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434820);
}

// XP2 pending 0x24edf20
GrantRandomTechnologyBoostByEra::GrantRandomTechnologyBoostByEra() {
    /* XP2 assembly
    0x24edf20: push   rbx
    0x24edf21: mov    rbx,rdi
    0x24edf24: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24edf29: mov    rax,QWORD PTR [rip+0x162a230]        # 3b18160 <vtable for GameEffects::Effects::GrantRandomTechnologyBoostByEra+0xcf038>
    0x24edf30: add    rax,0x10
    0x24edf34: mov    QWORD PTR [rbx],rax
    0x24edf37: pop    rbx
    0x24edf38: ret
    */
    xp2::unimplemented(0x24edf20);
}

} // namespace xp2::GameEffects::Effects
