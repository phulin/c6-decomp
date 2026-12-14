#include "xp2/GameEffects/RequirementSets/TestAny.hpp"

namespace xp2::GameEffects::RequirementSets {

// XP2 pending 0x23379f0
const char * TestAny::GetTypeName() {
    /* XP2 assembly
    0x23379f0: lea    rax,[rip+0xada123]        # 2e11b1a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x6a>
    0x23379f7: ret
    */
    xp2::unimplemented(0x23379f0);
}

// XP2 pending 0x2337a00
void TestAny::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2337a00: push   rbx
    0x2337a01: mov    rbx,rdi
    0x2337a04: lea    rsi,[rip+0xb5e95f]        # 2e9636a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc3a>
    0x2337a0b: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x2337a10: lea    rsi,[rip+0xb5e95c]        # 2e96373 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc43>
    0x2337a17: mov    rdi,rbx
    0x2337a1a: pop    rbx
    0x2337a1b: jmp    1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    */
    xp2::unimplemented(0x2337a00);
}

// XP2 pending 0x2430ac0
TestAny::~TestAny() {
    /* XP2 assembly
    0x2430ac0: push   rbx
    0x2430ac1: mov    rbx,rdi
    0x2430ac4: call   1e27930 <GameEffects::RequirementSets::SimpleRequirementSet::~SimpleRequirementSet()@plt>
    0x2430ac9: mov    rdi,rbx
    0x2430acc: pop    rbx
    0x2430acd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2430ac0);
}

// XP2 pending 0x244dab0
TestAny::TestAny() {
    /* XP2 assembly
    0x244dab0: push   rbx
    0x244dab1: mov    rbx,rdi
    0x244dab4: call   1f41f50 <GameEffects::RequirementSets::SimpleRequirementSet::SimpleRequirementSet()@plt>
    0x244dab9: mov    rax,QWORD PTR [rip+0x16c0410]        # 3b0ded0 <vtable for GameEffects::RequirementSets::TestAny+0xd55b8>
    0x244dac0: add    rax,0x10
    0x244dac4: mov    QWORD PTR [rbx],rax
    0x244dac7: pop    rbx
    0x244dac8: ret
    */
    xp2::unimplemented(0x244dab0);
}

} // namespace xp2::GameEffects::RequirementSets
