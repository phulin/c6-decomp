#include "xp2/GameEffects/Requirements/GameHasCivilizationOrLeaderTrait.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b5560
void GameHasCivilizationOrLeaderTrait::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b5560: ret
    */
    xp2::unimplemented(0x23b5560);
}

// XP2 pending 0x23b5570
void GameHasCivilizationOrLeaderTrait::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x23b5570: ret
    */
    xp2::unimplemented(0x23b5570);
}

// XP2 pending 0x23b5610
GameHasCivilizationOrLeaderTrait::~GameHasCivilizationOrLeaderTrait() {
    /* XP2 assembly
    0x23b5610: push   rbx
    0x23b5611: mov    rbx,rdi
    0x23b5614: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b5619: mov    rdi,rbx
    0x23b561c: pop    rbx
    0x23b561d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23b5610);
}

// XP2 pending 0x25b3d50
GameHasCivilizationOrLeaderTrait::GameHasCivilizationOrLeaderTrait() {
    /* XP2 assembly
    0x25b3d50: push   rbx
    0x25b3d51: mov    rbx,rdi
    0x25b3d54: call   1ec2360 <GameEffects::Requirements::SimpleRequirement::SimpleRequirement()@plt>
    0x25b3d59: mov    rax,QWORD PTR [rip+0x1560ec0]        # 3b14c20 <vtable for GameEffects::Requirements::GameHasCivilizationOrLeaderTrait+0xbe858>
    0x25b3d60: add    rax,0x10
    0x25b3d64: mov    QWORD PTR [rbx],rax
    0x25b3d67: pop    rbx
    0x25b3d68: ret
    */
    xp2::unimplemented(0x25b3d50);
}

} // namespace xp2::GameEffects::Requirements
