#include "xp2/GameEffects/Effects/AttachModifierIfPromotionClassMatches.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d8c10
void AttachModifierIfPromotionClassMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d8c10: push   rbx
    0x23d8c11: mov    rbx,rdi
    0x23d8c14: lea    rsi,[rip+0xacb37f]        # 2ea3f9a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe86a>
    0x23d8c1b: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x23d8c20: lea    rsi,[rip+0xacb3b1]        # 2ea3fd8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe8a8>
    0x23d8c27: mov    rdi,rbx
    0x23d8c2a: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23d8c2f: mov    rdi,rbx
    0x23d8c32: call   1e7c640 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IUnitInterface>()@plt>
    0x23d8c37: lea    rsi,[rip+0xac8704]        # 2ea1342 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbc12>
    0x23d8c3e: mov    rdi,rbx
    0x23d8c41: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23d8c46: lea    rsi,[rip+0xba6e10]        # 2f7fa5d <typeinfo name for GameCore::Lua::IGameEffects+0x37d>
    0x23d8c4d: mov    rdi,rax
    0x23d8c50: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23d8c55: mov    rdi,rax
    0x23d8c58: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23d8c5d: lea    rsi,[rip+0xac2303]        # 2e9af67 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5837>
    0x23d8c64: mov    rdi,rbx
    0x23d8c67: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23d8c6c: lea    rsi,[rip+0xba7879]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23d8c73: mov    rdi,rax
    0x23d8c76: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23d8c7b: mov    rdi,rax
    0x23d8c7e: pop    rbx
    0x23d8c7f: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x23d8c10);
}

// XP2 pending 0x2438740
// XP2 pending 0x2438770
AttachModifierIfPromotionClassMatches::~AttachModifierIfPromotionClassMatches() {
    /* XP2 assembly
    0x2438740: push   rbx
    0x2438741: mov    rbx,rdi
    0x2438744: mov    rax,QWORD PTR [rip+0x16d2a9d]        # 3b0b1e8 <vtable for GameEffects::Effects::AttachModifierIfPromotionClassMatches+0xad4f0>
    0x243874b: add    rax,0x10
    0x243874f: mov    QWORD PTR [rbx],rax
    0x2438752: lea    rdi,[rbx+0x18]
    0x2438756: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x243875b: mov    rdi,rbx
    0x243875e: pop    rbx
    0x243875f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2438770: push   rbx
    0x2438771: mov    rbx,rdi
    0x2438774: call   1f90360 <GameEffects::Effects::AttachModifierIfPromotionClassMatches::~AttachModifierIfPromotionClassMatches()@plt>
    0x2438779: mov    rdi,rbx
    0x243877c: pop    rbx
    0x243877d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438740);
}

// XP2 pending 0x2616e80
AttachModifierIfPromotionClassMatches::AttachModifierIfPromotionClassMatches() {
    /* XP2 assembly
    0x2616e80: push   rbx
    0x2616e81: mov    rbx,rdi
    0x2616e84: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2616e89: mov    rax,QWORD PTR [rip+0x14f4358]        # 3b0b1e8 <vtable for GameEffects::Effects::AttachModifierIfPromotionClassMatches+0xad4f0>
    0x2616e90: add    rax,0x10
    0x2616e94: mov    QWORD PTR [rbx],rax
    0x2616e97: xorps  xmm0,xmm0
    0x2616e9a: movups XMMWORD PTR [rbx+0x18],xmm0
    0x2616e9e: mov    QWORD PTR [rbx+0x28],0x0
    0x2616ea6: pop    rbx
    0x2616ea7: ret
    */
    xp2::unimplemented(0x2616e80);
}

} // namespace xp2::GameEffects::Effects
