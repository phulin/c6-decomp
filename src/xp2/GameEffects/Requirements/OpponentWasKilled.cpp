#include "xp2/GameEffects/Requirements/OpponentWasKilled.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b6cf0
void OpponentWasKilled::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b6cf0: push   rbx
    0x23b6cf1: mov    rbx,rdi
    0x23b6cf4: lea    rsi,[rip+0xae90bb]        # 2e9fdb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa686>
    0x23b6cfb: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x23b6d00: lea    rsi,[rip+0xae90c2]        # 2e9fdc9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa699>
    0x23b6d07: mov    rdi,rbx
    0x23b6d0a: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23b6d0f: mov    rdi,rbx
    0x23b6d12: call   1e67030 <GameEffects::TypeInfo& GameEffects::TypeInfo::ContextInterface<GameEffects::IPlayerInterface>()@plt>
    0x23b6d17: mov    rdi,rbx
    0x23b6d1a: pop    rbx
    0x23b6d1b: jmp    1f63770 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::ICombatResultsInterface>()@plt>
    */
    xp2::unimplemented(0x23b6cf0);
}

// XP2 pending 0x2437130
OpponentWasKilled::~OpponentWasKilled() {
    /* XP2 assembly
    0x2437130: push   rbx
    0x2437131: mov    rbx,rdi
    0x2437134: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2437139: mov    rdi,rbx
    0x243713c: pop    rbx
    0x243713d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437130);
}

// XP2 pending 0x25b7ed0
OpponentWasKilled::OpponentWasKilled() {
    /* XP2 assembly
    0x25b7ed0: push   rbx
    0x25b7ed1: mov    rbx,rdi
    0x25b7ed4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25b7ed9: mov    rax,QWORD PTR [rip+0x1553340]        # 3b0b220 <vtable for GameEffects::Requirements::OpponentWasKilled+0xb48c8>
    0x25b7ee0: add    rax,0x10
    0x25b7ee4: mov    QWORD PTR [rbx],rax
    0x25b7ee7: pop    rbx
    0x25b7ee8: ret
    */
    xp2::unimplemented(0x25b7ed0);
}

} // namespace xp2::GameEffects::Requirements
