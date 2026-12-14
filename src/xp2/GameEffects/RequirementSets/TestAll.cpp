#include "xp2/GameEffects/RequirementSets/TestAll.hpp"

namespace xp2::GameEffects::RequirementSets {

// XP2 pending 0x23376c0
const char * TestAll::GetTypeName() {
    /* XP2 assembly
    0x23376c0: lea    rax,[rip+0xada43b]        # 2e11b02 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x52>
    0x23376c7: ret
    */
    xp2::unimplemented(0x23376c0);
}

// XP2 pending 0x23376d0
void TestAll::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23376d0: push   rbx
    0x23376d1: mov    rbx,rdi
    0x23376d4: lea    rsi,[rip+0xb5ec3e]        # 2e96319 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbe9>
    0x23376db: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x23376e0: lea    rsi,[rip+0xb5ec3b]        # 2e96322 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbf2>
    0x23376e7: mov    rdi,rbx
    0x23376ea: pop    rbx
    0x23376eb: jmp    1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    */
    xp2::unimplemented(0x23376d0);
}

// XP2 pending 0x2430aa0
TestAll::~TestAll() {
    /* XP2 assembly
    0x2430aa0: push   rbx
    0x2430aa1: mov    rbx,rdi
    0x2430aa4: call   1e27930 <GameEffects::RequirementSets::SimpleRequirementSet::~SimpleRequirementSet()@plt>
    0x2430aa9: mov    rdi,rbx
    0x2430aac: pop    rbx
    0x2430aad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2430aa0);
}

// XP2 pending 0x244d4a0
TestAll::TestAll() {
    /* XP2 assembly
    0x244d4a0: push   rbx
    0x244d4a1: mov    rbx,rdi
    0x244d4a4: call   1f41f50 <GameEffects::RequirementSets::SimpleRequirementSet::SimpleRequirementSet()@plt>
    0x244d4a9: mov    rax,QWORD PTR [rip+0x16c3618]        # 3b10ac8 <vtable for GameEffects::RequirementSets::TestAll+0xd8290>
    0x244d4b0: add    rax,0x10
    0x244d4b4: mov    QWORD PTR [rbx],rax
    0x244d4b7: pop    rbx
    0x244d4b8: ret
    */
    xp2::unimplemented(0x244d4a0);
}

} // namespace xp2::GameEffects::RequirementSets
