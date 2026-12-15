#include "GameEffects/Requirements/PlayerTypeMatches.hpp"

namespace GameEffects::Requirements {

PlayerTypeMatches::PlayerTypeMatches(Simulation::Requirements::PlayerQueries queries) : queries_(std::move(queries)) {}

// Linux XP2 RVA 0x2389470
const char* PlayerTypeMatches::GetTypeName() { return "REQUIREMENT_PLAYER_TYPE_MATCHES"; }

// Linux XP2 RVA 0x2389480
void PlayerTypeMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2538220
void PlayerTypeMatches::Construct() {
    /* XP2 assembly
    0x2538220: push   rbx
    0x2538221: mov    rbx,rdi
    0x2538224: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2538229: mov    rax,QWORD PTR [rip+0x15e3570]        # 3b1b7a0 <vtable for GameEffects::Requirements::PlayerTypeMatches+0xce2c8>
    0x2538230: add    rax,0x10
    0x2538234: mov    QWORD PTR [rbx],rax
    0x2538237: pop    rbx
    0x2538238: ret
    */
    ::xp2::unimplemented(0x2538220);
}

} // namespace GameEffects::Requirements
