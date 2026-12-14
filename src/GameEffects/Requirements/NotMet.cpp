#include "GameEffects/Requirements/NotMet.hpp"
#include "GameEffects/type_info.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x233aaa0
const char* NotMet::GetTypeName() { return "REQUIREMENT_NOT_MET"; }

// Linux XP2 RVA 0x233aab0
void NotMet::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("Not Met");
    info.Description("This requirement is always going to be marked as 'not met'.  It's useful for debugging.");
}

// XP2 pending 0x233aad0
bool NotMet::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x233aad0: push   rax
    0x233aad1: mov    esi,0x1
    0x233aad6: call   1e0c670 <GameEffects::Requirements::ConstRequirement::SetState(GameEffects::RequirementState)@plt>
    0x233aadb: mov    al,0x1
    0x233aadd: pop    rcx
    0x233aade: ret
    */
    xp2::unimplemented(0x233aad0);
}

// XP2 pending 0x2430c00
NotMet::~NotMet() {
    /* XP2 assembly
    0x2430c00: push   rbx
    0x2430c01: mov    rbx,rdi
    0x2430c04: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2430c09: mov    rdi,rbx
    0x2430c0c: pop    rbx
    0x2430c0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2430c00);
}

// XP2 pending 0x24554a0
NotMet::NotMet() {
    /* XP2 assembly
    0x24554a0: push   rbx
    0x24554a1: mov    rbx,rdi
    0x24554a4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x24554a9: mov    rax,QWORD PTR [rip+0x16c4380]        # 3b19830 <vtable for GameEffects::Requirements::NotMet+0xe0688>
    0x24554b0: add    rax,0x10
    0x24554b4: mov    QWORD PTR [rbx],rax
    0x24554b7: pop    rbx
    0x24554b8: ret
    */
    xp2::unimplemented(0x24554a0);
}

} // namespace GameEffects::Requirements
