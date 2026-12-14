#include "xp2/GameEffects/Requirements/PlotAdjacentBuildingTypeMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2389e70
void PlotAdjacentBuildingTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2389e70: push   rbx
    0x2389e71: mov    rbx,rdi
    0x2389e74: lea    rsi,[rip+0xb12f96]        # 2e9ce11 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x76e1>
    0x2389e7b: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x2389e80: lea    rsi,[rip+0xb849a1]        # 2f0e828 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>+0x118>
    0x2389e87: mov    rdi,rbx
    0x2389e8a: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x2389e8f: lea    rsi,[rip+0xb0e847]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x2389e96: mov    rdi,rax
    0x2389e99: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x2389e9e: lea    rsi,[rip+0xb0f9db]        # 2e99880 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4150>
    0x2389ea5: mov    rdi,rax
    0x2389ea8: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x2389ead: mov    rdi,rax
    0x2389eb0: pop    rbx
    0x2389eb1: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x2389e70);
}

// XP2 pending 0x238a0d0
// XP2 pending 0x238a180
PlotAdjacentBuildingTypeMatches::~PlotAdjacentBuildingTypeMatches() {
    /* XP2 assembly
    0x238a0d0: push   r15
    0x238a0d2: push   r14
    0x238a0d4: push   r12
    0x238a0d6: push   rbx
    0x238a0d7: push   rax
    0x238a0d8: mov    r12,rdi
    0x238a0db: mov    rax,QWORD PTR [rip+0x178a0ee]        # 3b141d0 <vtable for GameEffects::Requirements::PlotAdjacentBuildingTypeMatches+0xe6160>
    0x238a0e2: add    rax,0x10
    0x238a0e6: mov    QWORD PTR [r12],rax
    0x238a0ea: lea    r14,[r12+0xa8]
    0x238a0f2: mov    rdi,r14
    0x238a0f5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238a0fa: lea    r15,[r12+0xb8]
    0x238a102: mov    rdi,r15
    0x238a105: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238a10a: lea    rbx,[r12+0xc8]
    0x238a112: mov    rdi,rbx
    0x238a115: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238a11a: mov    rdi,rbx
    0x238a11d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238a122: mov    rdi,r15
    0x238a125: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238a12a: mov    rdi,r14
    0x238a12d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238a132: mov    rdi,r12
    0x238a135: add    rsp,0x8
    0x238a139: pop    rbx
    0x238a13a: pop    r12
    0x238a13c: pop    r14
    0x238a13e: pop    r15
    0x238a140: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238a145: mov    rbx,rax
    0x238a148: lea    rdi,[r12+0xc8]
    0x238a150: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238a155: lea    rdi,[r12+0xb8]
    0x238a15d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238a162: mov    rdi,r14
    0x238a165: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238a16a: mov    rdi,r12
    0x238a16d: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238a172: mov    rdi,rbx
    0x238a175: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x238a180: push   rbx
    0x238a181: mov    rbx,rdi
    0x238a184: call   1f8e6c0 <GameEffects::Requirements::PlotAdjacentBuildingTypeMatches::~PlotAdjacentBuildingTypeMatches()@plt>
    0x238a189: mov    rdi,rbx
    0x238a18c: pop    rbx
    0x238a18d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x238a0d0);
}

} // namespace xp2::GameEffects::Requirements
