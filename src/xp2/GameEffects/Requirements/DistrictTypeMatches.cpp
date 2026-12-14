#include "xp2/GameEffects/Requirements/DistrictTypeMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2379600
void DistrictTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2379600: ret
    */
    xp2::unimplemented(0x2379600);
}

// XP2 pending 0x24350a0
DistrictTypeMatches::~DistrictTypeMatches() {
    /* XP2 assembly
    0x24350a0: push   rbx
    0x24350a1: mov    rbx,rdi
    0x24350a4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x24350a9: mov    rdi,rbx
    0x24350ac: pop    rbx
    0x24350ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24350a0);
}

// XP2 pending 0x250c3a0
DistrictTypeMatches::DistrictTypeMatches() {
    /* XP2 assembly
    0x250c3a0: push   rbx
    0x250c3a1: mov    rbx,rdi
    0x250c3a4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x250c3a9: mov    rax,QWORD PTR [rip+0x1607da0]        # 3b14150 <vtable for GameEffects::Requirements::DistrictTypeMatches+0xc8898>
    0x250c3b0: add    rax,0x10
    0x250c3b4: mov    QWORD PTR [rbx],rax
    0x250c3b7: pop    rbx
    0x250c3b8: ret
    */
    xp2::unimplemented(0x250c3a0);
}

} // namespace xp2::GameEffects::Requirements
