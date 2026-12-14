#include "xp2/GameEffects/Requirements/PlotFeatureTypeMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x238cfa0
void PlotFeatureTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238cfa0: push   rax
    0x238cfa1: lea    rsi,[rip+0xbf3d99]        # 2f80d41 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x581>
    0x238cfa8: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x238cfad: lea    rsi,[rip+0xb0b729]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x238cfb4: mov    rdi,rax
    0x238cfb7: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x238cfbc: lea    rsi,[rip+0xb0c83f]        # 2e99802 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x40d2>
    0x238cfc3: mov    rdi,rax
    0x238cfc6: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x238cfcb: mov    rdi,rax
    0x238cfce: pop    rax
    0x238cfcf: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x238cfa0);
}

// XP2 pending 0x238d190
// XP2 pending 0x238d210
PlotFeatureTypeMatches::~PlotFeatureTypeMatches() {
    /* XP2 assembly
    0x238d190: push   r15
    0x238d192: push   r14
    0x238d194: push   rbx
    0x238d195: mov    r15,rdi
    0x238d198: mov    rax,QWORD PTR [rip+0x17857f9]        # 3b12998 <vtable for GameEffects::Requirements::PlotFeatureTypeMatches+0xe4058>
    0x238d19f: add    rax,0x10
    0x238d1a3: mov    QWORD PTR [r15],rax
    0x238d1a6: lea    r14,[r15+0xa0]
    0x238d1ad: mov    rdi,r14
    0x238d1b0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238d1b5: lea    rbx,[r15+0xb0]
    0x238d1bc: mov    rdi,rbx
    0x238d1bf: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238d1c4: mov    rdi,rbx
    0x238d1c7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238d1cc: mov    rdi,r14
    0x238d1cf: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238d1d4: mov    rdi,r15
    0x238d1d7: pop    rbx
    0x238d1d8: pop    r14
    0x238d1da: pop    r15
    0x238d1dc: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238d1e1: mov    rbx,rax
    0x238d1e4: lea    rdi,[r15+0xb0]
    0x238d1eb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238d1f0: mov    rdi,r14
    0x238d1f3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238d1f8: mov    rdi,r15
    0x238d1fb: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238d200: mov    rdi,rbx
    0x238d203: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x238d210: push   rbx
    0x238d211: mov    rbx,rdi
    0x238d214: call   1f08660 <GameEffects::Requirements::PlotFeatureTypeMatches::~PlotFeatureTypeMatches()@plt>
    0x238d219: mov    rdi,rbx
    0x238d21c: pop    rbx
    0x238d21d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x238d190);
}

} // namespace xp2::GameEffects::Requirements
