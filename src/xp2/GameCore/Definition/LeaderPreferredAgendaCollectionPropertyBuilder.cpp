#include "xp2/GameCore/Definition/LeaderPreferredAgendaCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2299400
const char * LeaderPreferredAgendaCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2299400: lea    rax,[rip+0xbb768f]        # 2e50a96 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ae76>
    0x2299407: ret
    */
    xp2::unimplemented(0x2299400);
}

// XP2 pending 0x2299490
void LeaderPreferredAgendaCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Leader * leader, GameCore::Definition::AgendaPreferredLeaderReferenceCollection && preferredAgendaCollection) {
    /* XP2 assembly
    0x2299490: jmp    1f4a830 <GameCore::Definition::Leader::SetPreferredAgendaCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaPreferredLeader>&&)@plt>
    */
    xp2::unimplemented(0x2299490);
}

} // namespace xp2::GameCore::Definition
