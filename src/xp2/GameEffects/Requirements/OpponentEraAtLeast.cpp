#include "xp2/GameEffects/Requirements/OpponentEraAtLeast.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b65d0
void OpponentEraAtLeast::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b65d0: push   rbx
    0x23b65d1: mov    rbx,rdi
    0x23b65d4: lea    rsi,[rip+0xae971a]        # 2e9fcf5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa5c5>
    0x23b65db: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x23b65e0: lea    rsi,[rip+0xae9721]        # 2e9fd08 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa5d8>
    0x23b65e7: mov    rdi,rbx
    0x23b65ea: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23b65ef: lea    rsi,[rip+0xa54883]        # 2e0ae79 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0xd9>
    0x23b65f6: mov    rdi,rbx
    0x23b65f9: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23b65fe: lea    rsi,[rip+0xae20d8]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x23b6605: mov    rdi,rax
    0x23b6608: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23b660d: lea    rsi,[rip+0xae4b8b]        # 2e9b19f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5a6f>
    0x23b6614: mov    rdi,rax
    0x23b6617: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x23b661c: mov    rdi,rax
    0x23b661f: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23b6624: mov    rdi,rbx
    0x23b6627: call   1e67030 <GameEffects::TypeInfo& GameEffects::TypeInfo::ContextInterface<GameEffects::IPlayerInterface>()@plt>
    0x23b662c: mov    rdi,rbx
    0x23b662f: call   1f39c80 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IProposedCombatInterface>()@plt>
    0x23b6634: mov    rdi,rbx
    0x23b6637: pop    rbx
    0x23b6638: jmp    1ee5580 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IGameInterface>()@plt>
    */
    xp2::unimplemented(0x23b65d0);
}

// XP2 pending 0x24370b0
OpponentEraAtLeast::~OpponentEraAtLeast() {
    /* XP2 assembly
    0x24370b0: push   rbx
    0x24370b1: mov    rbx,rdi
    0x24370b4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x24370b9: mov    rdi,rbx
    0x24370bc: pop    rbx
    0x24370bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24370b0);
}

// XP2 pending 0x25b5f40
OpponentEraAtLeast::OpponentEraAtLeast() {
    /* XP2 assembly
    0x25b5f40: push   rbx
    0x25b5f41: mov    rbx,rdi
    0x25b5f44: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25b5f49: mov    rax,QWORD PTR [rip+0x1550050]        # 3b05fa0 <vtable for GameEffects::Requirements::OpponentEraAtLeast+0xaf9c8>
    0x25b5f50: add    rax,0x10
    0x25b5f54: mov    QWORD PTR [rbx],rax
    0x25b5f57: pop    rbx
    0x25b5f58: ret
    */
    xp2::unimplemented(0x25b5f40);
}

} // namespace xp2::GameEffects::Requirements
