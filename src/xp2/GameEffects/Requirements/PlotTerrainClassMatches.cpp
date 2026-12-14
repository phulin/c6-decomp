#include "xp2/GameEffects/Requirements/PlotTerrainClassMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x238fe20
void PlotTerrainClassMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238fe20: push   rbx
    0x238fe21: mov    rbx,rdi
    0x238fe24: lea    rsi,[rip+0xb0d3f3]        # 2e9d21e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7aee>
    0x238fe2b: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x238fe30: lea    rsi,[rip+0xb0d3ff]        # 2e9d236 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7b06>
    0x238fe37: mov    rdi,rbx
    0x238fe3a: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x238fe3f: lea    rsi,[rip+0xbf16f6]        # 2f8153c <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xd7c>
    0x238fe46: mov    rdi,rbx
    0x238fe49: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x238fe4e: lea    rsi,[rip+0xb0d43f]        # 2e9d294 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7b64>
    0x238fe55: mov    rdi,rax
    0x238fe58: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x238fe5d: lea    rsi,[rip+0xb08879]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x238fe64: mov    rdi,rax
    0x238fe67: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x238fe6c: lea    rsi,[rip+0xb0d43d]        # 2e9d2b0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7b80>
    0x238fe73: mov    rdi,rax
    0x238fe76: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x238fe7b: mov    rdi,rax
    0x238fe7e: pop    rbx
    0x238fe7f: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x238fe20);
}

// XP2 pending 0x2435550
PlotTerrainClassMatches::~PlotTerrainClassMatches() {
    /* XP2 assembly
    0x2435550: push   rbx
    0x2435551: mov    rbx,rdi
    0x2435554: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x2435559: mov    rdi,rbx
    0x243555c: pop    rbx
    0x243555d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435550);
}

// XP2 pending 0x254bdf0
PlotTerrainClassMatches::PlotTerrainClassMatches() {
    /* XP2 assembly
    0x254bdf0: push   rbx
    0x254bdf1: mov    rbx,rdi
    0x254bdf4: call   1e05bb0 <GameEffects::Requirements::PlotRequirement::PlotRequirement()@plt>
    0x254bdf9: mov    rax,QWORD PTR [rip+0x15d09f0]        # 3b1c7f0 <vtable for GameEffects::Requirements::PlotTerrainClassMatches+0xce218>
    0x254be00: add    rax,0x10
    0x254be04: mov    QWORD PTR [rbx],rax
    0x254be07: pop    rbx
    0x254be08: ret
    */
    xp2::unimplemented(0x254bdf0);
}

} // namespace xp2::GameEffects::Requirements
