#include "xp2/GameEffects/Effects/ReplaceGovernmentSlotType.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23aeda0
const char * ReplaceGovernmentSlotType::GetTypeName() {
    /* XP2 assembly
    0x23aeda0: lea    rax,[rip+0xaf07e6]        # 2e9f58d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9e5d>
    0x23aeda7: ret
    */
    xp2::unimplemented(0x23aeda0);
}

// XP2 pending 0x23aedb0
void ReplaceGovernmentSlotType::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23aedb0: push   r14
    0x23aedb2: push   rbx
    0x23aedb3: push   rax
    0x23aedb4: mov    rbx,rdi
    0x23aedb7: lea    rsi,[rip+0xaf07fa]        # 2e9f5b8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9e88>
    0x23aedbe: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23aedc3: lea    r14,[rip+0xae9913]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x23aedca: mov    rdi,rax
    0x23aedcd: mov    rsi,r14
    0x23aedd0: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23aedd5: mov    rdi,rax
    0x23aedd8: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23aeddd: lea    rsi,[rip+0xaf07ec]        # 2e9f5d0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9ea0>
    0x23aede4: mov    rdi,rbx
    0x23aede7: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23aedec: mov    rdi,rax
    0x23aedef: mov    rsi,r14
    0x23aedf2: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23aedf7: mov    rdi,rax
    0x23aedfa: add    rsp,0x8
    0x23aedfe: pop    rbx
    0x23aedff: pop    r14
    0x23aee01: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x23aedb0);
}

// XP2 pending 0x2436e30
ReplaceGovernmentSlotType::~ReplaceGovernmentSlotType() {
    /* XP2 assembly
    0x2436e30: push   rbx
    0x2436e31: mov    rbx,rdi
    0x2436e34: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436e39: mov    rdi,rbx
    0x2436e3c: pop    rbx
    0x2436e3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436e30);
}

// XP2 pending 0x25a2a30
ReplaceGovernmentSlotType::ReplaceGovernmentSlotType() {
    /* XP2 assembly
    0x25a2a30: push   rbx
    0x25a2a31: mov    rbx,rdi
    0x25a2a34: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25a2a39: mov    rax,QWORD PTR [rip+0x1568e78]        # 3b0b8b8 <vtable for GameEffects::Effects::ReplaceGovernmentSlotType+0xb6240>
    0x25a2a40: add    rax,0x10
    0x25a2a44: mov    QWORD PTR [rbx],rax
    0x25a2a47: pop    rbx
    0x25a2a48: ret
    */
    xp2::unimplemented(0x25a2a30);
}

} // namespace xp2::GameEffects::Effects
