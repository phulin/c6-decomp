#include "xp2/GameEffects/Requirements/AlwaysMet.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2338ca0
void AlwaysMet::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2338ca0: push   rbx
    0x2338ca1: mov    rbx,rdi
    0x2338ca4: lea    rsi,[rip+0xb5d710]        # 2e963bb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc8b>
    0x2338cab: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x2338cb0: lea    rsi,[rip+0xb5d70f]        # 2e963c6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc96>
    0x2338cb7: mov    rdi,rbx
    0x2338cba: pop    rbx
    0x2338cbb: jmp    1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    */
    xp2::unimplemented(0x2338ca0);
}

// XP2 pending 0x2430ae0
AlwaysMet::~AlwaysMet() {
    /* XP2 assembly
    0x2430ae0: push   rbx
    0x2430ae1: mov    rbx,rdi
    0x2430ae4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2430ae9: mov    rdi,rbx
    0x2430aec: pop    rbx
    0x2430aed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2430ae0);
}

// XP2 pending 0x2450830
AlwaysMet::AlwaysMet() {
    /* XP2 assembly
    0x2450830: push   rbx
    0x2450831: mov    rbx,rdi
    0x2450834: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2450839: mov    rax,QWORD PTR [rip+0x16bfd00]        # 3b10540 <vtable for GameEffects::Requirements::AlwaysMet+0xd7b48>
    0x2450840: add    rax,0x10
    0x2450844: mov    QWORD PTR [rbx],rax
    0x2450847: pop    rbx
    0x2450848: ret
    */
    xp2::unimplemented(0x2450830);
}

} // namespace xp2::GameEffects::Requirements
