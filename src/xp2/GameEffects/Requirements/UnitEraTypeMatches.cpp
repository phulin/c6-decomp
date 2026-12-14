#include "xp2/GameEffects/Requirements/UnitEraTypeMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2396a50
void UnitEraTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2396a50: ret
    */
    xp2::unimplemented(0x2396a50);
}

// XP2 pending 0x2435650
UnitEraTypeMatches::~UnitEraTypeMatches() {
    /* XP2 assembly
    0x2435650: push   rbx
    0x2435651: mov    rbx,rdi
    0x2435654: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435659: mov    rdi,rbx
    0x243565c: pop    rbx
    0x243565d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435650);
}

// XP2 pending 0x2558c40
UnitEraTypeMatches::UnitEraTypeMatches() {
    /* XP2 assembly
    0x2558c40: push   rbx
    0x2558c41: mov    rbx,rdi
    0x2558c44: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2558c49: mov    rax,QWORD PTR [rip+0x15b9630]        # 3b12280 <vtable for GameEffects::Requirements::UnitEraTypeMatches+0xc3368>
    0x2558c50: add    rax,0x10
    0x2558c54: mov    QWORD PTR [rbx],rax
    0x2558c57: pop    rbx
    0x2558c58: ret
    */
    xp2::unimplemented(0x2558c40);
}

} // namespace xp2::GameEffects::Requirements
