#include "xp2/GameEffects/Effects/AdjustPlayerResourceAccumulationModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d42f0
const char * AdjustPlayerResourceAccumulationModifier::GetTypeName() {
    /* XP2 assembly
    0x23d42f0: lea    rax,[rip+0xa3e7e2]        # 2e12ad9 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1029>
    0x23d42f7: ret
    */
    xp2::unimplemented(0x23d42f0);
}

// XP2 pending 0x23d4300
void AdjustPlayerResourceAccumulationModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d4300: push   rbx
    0x23d4301: mov    rbx,rdi
    0x23d4304: lea    rsi,[rip+0xacefbf]        # 2ea32ca <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdb9a>
    0x23d430b: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x23d4310: mov    rdi,rbx
    0x23d4313: call   1efed40 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IPlayerInterface>()@plt>
    0x23d4318: lea    rsi,[rip+0xacefd4]        # 2ea32f3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdbc3>
    0x23d431f: mov    rdi,rbx
    0x23d4322: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23d4327: lea    rsi,[rip+0xbac9c5]        # 2f80cf3 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x533>
    0x23d432e: mov    rdi,rbx
    0x23d4331: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23d4336: lea    rsi,[rip+0xace53e]        # 2ea287b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd14b>
    0x23d433d: mov    rdi,rax
    0x23d4340: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23d4345: lea    rsi,[rip+0xbab711]        # 2f7fa5d <typeinfo name for GameCore::Lua::IGameEffects+0x37d>
    0x23d434c: mov    rdi,rax
    0x23d434f: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23d4354: lea    rsi,[rip+0xacf047]        # 2ea33a2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdc72>
    0x23d435b: mov    rdi,rax
    0x23d435e: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x23d4363: lea    rsi,[rip+0xac484c]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23d436a: mov    rdi,rbx
    0x23d436d: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23d4372: lea    rsi,[rip+0xacf02c]        # 2ea33a5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdc75>
    0x23d4379: mov    rdi,rax
    0x23d437c: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23d4381: lea    rsi,[rip+0xbac164]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23d4388: mov    rdi,rax
    0x23d438b: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23d4390: xor    esi,esi
    0x23d4392: mov    rdi,rax
    0x23d4395: pop    rbx
    0x23d4396: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    xp2::unimplemented(0x23d4300);
}

// XP2 pending 0x2437f60
AdjustPlayerResourceAccumulationModifier::~AdjustPlayerResourceAccumulationModifier() {
    /* XP2 assembly
    0x2437f60: push   rbx
    0x2437f61: mov    rbx,rdi
    0x2437f64: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437f69: mov    rdi,rbx
    0x2437f6c: pop    rbx
    0x2437f6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437f60);
}

// XP2 pending 0x2602b60
AdjustPlayerResourceAccumulationModifier::AdjustPlayerResourceAccumulationModifier() {
    /* XP2 assembly
    0x2602b60: push   rbx
    0x2602b61: mov    rbx,rdi
    0x2602b64: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2602b69: mov    rax,QWORD PTR [rip+0x1514348]        # 3b16eb8 <vtable for GameEffects::Effects::AdjustPlayerResourceAccumulationModifier+0xbb730>
    0x2602b70: add    rax,0x10
    0x2602b74: mov    QWORD PTR [rbx],rax
    0x2602b77: pop    rbx
    0x2602b78: ret
    */
    xp2::unimplemented(0x2602b60);
}

} // namespace xp2::GameEffects::Effects
