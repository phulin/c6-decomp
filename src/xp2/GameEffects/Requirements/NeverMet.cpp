#include "xp2/GameEffects/Requirements/NeverMet.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x233aa70
void NeverMet::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x233aa70: push   rbx
    0x233aa71: mov    rbx,rdi
    0x233aa74: lea    rsi,[rip+0xb5bac6]        # 2e96541 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe11>
    0x233aa7b: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x233aa80: lea    rsi,[rip+0xb5bac4]        # 2e9654b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe1b>
    0x233aa87: mov    rdi,rbx
    0x233aa8a: pop    rbx
    0x233aa8b: jmp    1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    */
    xp2::unimplemented(0x233aa70);
}

// XP2 pending 0x2430be0
NeverMet::~NeverMet() {
    /* XP2 assembly
    0x2430be0: push   rbx
    0x2430be1: mov    rbx,rdi
    0x2430be4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2430be9: mov    rdi,rbx
    0x2430bec: pop    rbx
    0x2430bed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2430be0);
}

// XP2 pending 0x2454cb0
NeverMet::NeverMet() {
    /* XP2 assembly
    0x2454cb0: push   rbx
    0x2454cb1: mov    rbx,rdi
    0x2454cb4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2454cb9: mov    rax,QWORD PTR [rip+0x16bee98]        # 3b13b58 <vtable for GameEffects::Requirements::NeverMet+0xdaa90>
    0x2454cc0: add    rax,0x10
    0x2454cc4: mov    QWORD PTR [rbx],rax
    0x2454cc7: pop    rbx
    0x2454cc8: ret
    */
    xp2::unimplemented(0x2454cb0);
}

} // namespace xp2::GameEffects::Requirements
