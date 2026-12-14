#include "xp2/GameCore/Definition/AgendaPreferredLeaderLeaderReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2282ce0
const char * AgendaPreferredLeaderLeaderReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2282ce0: lea    rax,[rip+0xbc183c]        # 2e44523 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xe903>
    0x2282ce7: ret
    */
    xp2::unimplemented(0x2282ce0);
}

// XP2 pending 0x2282d70
void AgendaPreferredLeaderLeaderReferencePropertyBuilder::AssignProperty(GameCore::Definition::AgendaPreferredLeader * agendaPreferredLeader, const GameCore::Definition::Leader * leaderReference) {
    /* XP2 assembly
    0x2282d70: jmp    1f14840 <GameCore::Definition::AgendaPreferredLeader::SetLeaderReference(GameCore::Definition::Leader const*)@plt>
    */
    xp2::unimplemented(0x2282d70);
}

} // namespace xp2::GameCore::Definition
