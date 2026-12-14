#include "xp2/GameEffects/Effects/AdjustPlayerFreeGreatPersonPoints.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234e770
const char * AdjustPlayerFreeGreatPersonPoints::GetTypeName() {
    /* XP2 assembly
    0x234e770: lea    rax,[rip+0xb497e5]        # 2e97f5c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x282c>
    0x234e777: ret
    */
    xp2::unimplemented(0x234e770);
}

// XP2 pending 0x234e780
void AdjustPlayerFreeGreatPersonPoints::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234e780: push   rbx
    0x234e781: mov    rbx,rdi
    0x234e784: lea    rsi,[rip+0xb497ff]        # 2e97f8a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x285a>
    0x234e78b: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x234e790: lea    rsi,[rip+0xb4a41f]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x234e797: mov    rdi,rbx
    0x234e79a: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x234e79f: lea    rsi,[rip+0xc31d46]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x234e7a6: mov    rdi,rax
    0x234e7a9: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x234e7ae: mov    rdi,rax
    0x234e7b1: pop    rbx
    0x234e7b2: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x234e780);
}

// XP2 pending 0x2432080
AdjustPlayerFreeGreatPersonPoints::~AdjustPlayerFreeGreatPersonPoints() {
    /* XP2 assembly
    0x2432080: push   rbx
    0x2432081: mov    rbx,rdi
    0x2432084: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432089: mov    rdi,rbx
    0x243208c: pop    rbx
    0x243208d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432080);
}

// XP2 pending 0x24951a0
AdjustPlayerFreeGreatPersonPoints::AdjustPlayerFreeGreatPersonPoints() {
    /* XP2 assembly
    0x24951a0: push   rbx
    0x24951a1: mov    rbx,rdi
    0x24951a4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24951a9: mov    rax,QWORD PTR [rip+0x167aa38]        # 3b0fbe8 <vtable for GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints+0xd10d0>
    0x24951b0: add    rax,0x10
    0x24951b4: mov    QWORD PTR [rbx],rax
    0x24951b7: pop    rbx
    0x24951b8: ret
    */
    xp2::unimplemented(0x24951a0);
}

} // namespace xp2::GameEffects::Effects
