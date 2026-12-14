#include "xp2/GameEffects/Effects/CityGrantRandomResourceProduct.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x235edb0
void CityGrantRandomResourceProduct::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235edb0: push   rax
    0x235edb1: lea    rsi,[rip+0xc21f3b]        # 2f80cf3 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x533>
    0x235edb8: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x235edbd: lea    rsi,[rip+0xb3aaf4]        # 2e998b8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4188>
    0x235edc4: mov    rdi,rax
    0x235edc7: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x235edcc: lea    rsi,[rip+0xc20c8a]        # 2f7fa5d <typeinfo name for GameCore::Lua::IGameEffects+0x37d>
    0x235edd3: mov    rdi,rax
    0x235edd6: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x235eddb: mov    rdi,rax
    0x235edde: pop    rax
    0x235eddf: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x235edb0);
}

// XP2 pending 0x2433bc0
CityGrantRandomResourceProduct::~CityGrantRandomResourceProduct() {
    /* XP2 assembly
    0x2433bc0: push   rbx
    0x2433bc1: mov    rbx,rdi
    0x2433bc4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433bc9: mov    rdi,rbx
    0x2433bcc: pop    rbx
    0x2433bcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433bc0);
}

// XP2 pending 0x24d2510
CityGrantRandomResourceProduct::CityGrantRandomResourceProduct() {
    /* XP2 assembly
    0x24d2510: push   rbx
    0x24d2511: mov    rbx,rdi
    0x24d2514: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24d2519: mov    rax,QWORD PTR [rip+0x1635850]        # 3b07d70 <vtable for GameEffects::Effects::CityGrantRandomResourceProduct+0xc21b8>
    0x24d2520: add    rax,0x10
    0x24d2524: mov    QWORD PTR [rbx],rax
    0x24d2527: pop    rbx
    0x24d2528: ret
    */
    xp2::unimplemented(0x24d2510);
}

} // namespace xp2::GameEffects::Effects
