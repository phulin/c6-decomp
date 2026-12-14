#include "xp2/GameEffects/Effects/AdjustPlotYield.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2352ed0
const char * AdjustPlotYield::GetTypeName() {
    /* XP2 assembly
    0x2352ed0: lea    rax,[rip+0xabff5f]        # 2e12e36 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1386>
    0x2352ed7: ret
    */
    xp2::unimplemented(0x2352ed0);
}

// XP2 pending 0x2352ee0
void AdjustPlotYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2352ee0: push   rbx
    0x2352ee1: mov    rbx,rdi
    0x2352ee4: lea    rsi,[rip+0xb45779]        # 2e98664 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2f34>
    0x2352eeb: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x2352ef0: lea    rsi,[rip+0xb4577d]        # 2e98674 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2f44>
    0x2352ef7: mov    rdi,rbx
    0x2352efa: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x2352eff: lea    rsi,[rip+0xb4420e]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x2352f06: mov    rdi,rbx
    0x2352f09: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x2352f0e: lea    rsi,[rip+0xb4579a]        # 2e986af <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2f7f>
    0x2352f15: mov    rdi,rax
    0x2352f18: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x2352f1d: lea    rsi,[rip+0xb457b9]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x2352f24: mov    rdi,rax
    0x2352f27: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x2352f2c: lea    rsi,[rip+0xb457b3]        # 2e986e6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fb6>
    0x2352f33: mov    rdi,rax
    0x2352f36: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x2352f3b: mov    rdi,rax
    0x2352f3e: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x2352f43: lea    rsi,[rip+0xb45c6c]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x2352f4a: mov    rdi,rbx
    0x2352f4d: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x2352f52: lea    rsi,[rip+0xb45798]        # 2e986f1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fc1>
    0x2352f59: mov    rdi,rax
    0x2352f5c: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x2352f61: lea    rsi,[rip+0xc2d584]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x2352f68: mov    rdi,rax
    0x2352f6b: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x2352f70: mov    rdi,rax
    0x2352f73: pop    rbx
    0x2352f74: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x2352ee0);
}

// XP2 pending 0x24327a0
// XP2 pending 0x24327d0
AdjustPlotYield::~AdjustPlotYield() {
    /* XP2 assembly
    0x24327a0: push   rbx
    0x24327a1: mov    rbx,rdi
    0x24327a4: mov    rax,QWORD PTR [rip+0x16e14e5]        # 3b13c90 <vtable for GameEffects::Effects::AdjustPlotYield+0xd3108>
    0x24327ab: add    rax,0x10
    0x24327af: mov    QWORD PTR [rbx],rax
    0x24327b2: lea    rdi,[rbx+0x20]
    0x24327b6: call   1f7c940 <std::__1::__vector_base<GameCore::YieldTypes, std::__1::allocator<GameCore::YieldTypes> >::~__vector_base()@plt>
    0x24327bb: lea    rdi,[rbx+0x8]
    0x24327bf: call   1f5db40 <std::__1::__vector_base<int, std::__1::allocator<int> >::~__vector_base()@plt>
    0x24327c4: mov    rdi,rbx
    0x24327c7: pop    rbx
    0x24327c8: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x24327d0: push   rbx
    0x24327d1: mov    rbx,rdi
    0x24327d4: call   1e35600 <GameEffects::Effects::AdjustPlotYield::~AdjustPlotYield()@plt>
    0x24327d9: mov    rdi,rbx
    0x24327dc: pop    rbx
    0x24327dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24327a0);
}

// XP2 pending 0x24a7110
AdjustPlotYield::AdjustPlotYield() {
    /* XP2 assembly
    0x24a7110: push   rbx
    0x24a7111: mov    rbx,rdi
    0x24a7114: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x24a7119: mov    rax,QWORD PTR [rip+0x166cb70]        # 3b13c90 <vtable for GameEffects::Effects::AdjustPlotYield+0xd3108>
    0x24a7120: add    rax,0x10
    0x24a7124: mov    QWORD PTR [rbx],rax
    0x24a7127: xorps  xmm0,xmm0
    0x24a712a: movups XMMWORD PTR [rbx+0x28],xmm0
    0x24a712e: movups XMMWORD PTR [rbx+0x18],xmm0
    0x24a7132: movups XMMWORD PTR [rbx+0x8],xmm0
    0x24a7136: pop    rbx
    0x24a7137: ret
    */
    xp2::unimplemented(0x24a7110);
}

} // namespace xp2::GameEffects::Effects
