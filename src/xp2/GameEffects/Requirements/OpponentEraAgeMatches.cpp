#include "xp2/GameEffects/Requirements/OpponentEraAgeMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b6230
void OpponentEraAgeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b6230: push   rbx
    0x23b6231: mov    rbx,rdi
    0x23b6234: lea    rsi,[rip+0xae9a12]        # 2e9fc4d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa51d>
    0x23b623b: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x23b6240: lea    rsi,[rip+0xae9a1c]        # 2e9fc63 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa533>
    0x23b6247: mov    rdi,rbx
    0x23b624a: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23b624f: lea    rsi,[rip+0xbaafc8]        # 2f6121e <Serialization::CurrentVersion+0x4e>
    0x23b6256: mov    rdi,rbx
    0x23b6259: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23b625e: lea    rsi,[rip+0xae9a42]        # 2e9fca7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa577>
    0x23b6265: mov    rdi,rax
    0x23b6268: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23b626d: lea    rsi,[rip+0xbc97e9]        # 2f7fa5d <typeinfo name for GameCore::Lua::IGameEffects+0x37d>
    0x23b6274: mov    rdi,rax
    0x23b6277: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23b627c: lea    rsi,[rip+0xae9a3f]        # 2e9fcc2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa592>
    0x23b6283: mov    rdi,rax
    0x23b6286: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x23b628b: mov    rdi,rax
    0x23b628e: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23b6293: mov    rdi,rbx
    0x23b6296: call   1e67030 <GameEffects::TypeInfo& GameEffects::TypeInfo::ContextInterface<GameEffects::IPlayerInterface>()@plt>
    0x23b629b: mov    rdi,rbx
    0x23b629e: call   1f39c80 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IProposedCombatInterface>()@plt>
    0x23b62a3: mov    rdi,rbx
    0x23b62a6: pop    rbx
    0x23b62a7: jmp    1ee5580 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IGameInterface>()@plt>
    */
    xp2::unimplemented(0x23b6230);
}

// XP2 pending 0x2437090
OpponentEraAgeMatches::~OpponentEraAgeMatches() {
    /* XP2 assembly
    0x2437090: push   rbx
    0x2437091: mov    rbx,rdi
    0x2437094: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2437099: mov    rdi,rbx
    0x243709c: pop    rbx
    0x243709d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437090);
}

// XP2 pending 0x25b5760
OpponentEraAgeMatches::OpponentEraAgeMatches() {
    /* XP2 assembly
    0x25b5760: push   rbx
    0x25b5761: mov    rbx,rdi
    0x25b5764: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25b5769: mov    rax,QWORD PTR [rip+0x1558318]        # 3b0da88 <vtable for GameEffects::Requirements::OpponentEraAgeMatches+0xb7590>
    0x25b5770: add    rax,0x10
    0x25b5774: mov    QWORD PTR [rbx],rax
    0x25b5777: pop    rbx
    0x25b5778: ret
    */
    xp2::unimplemented(0x25b5760);
}

} // namespace xp2::GameEffects::Requirements
