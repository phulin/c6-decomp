#include "xp2/GameCore/Definition/AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2282da0
const char * AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2282da0: lea    rax,[rip+0xbc1819]        # 2e445c0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xe9a0>
    0x2282da7: ret
    */
    xp2::unimplemented(0x2282da0);
}

// XP2 pending 0x2282db0
void AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder::AssignProperty(GameCore::Definition::AgendaPreferredLeader * agendaPreferredLeader, const GameCore::Definition::RandomAgenda * randomAgendaReference) {
    /* XP2 assembly
    0x2282db0: jmp    1ed27c0 <GameCore::Definition::AgendaPreferredLeader::SetRandomAgendaReference(GameCore::Definition::RandomAgenda const*)@plt>
    */
    xp2::unimplemented(0x2282db0);
}

} // namespace xp2::GameCore::Definition
