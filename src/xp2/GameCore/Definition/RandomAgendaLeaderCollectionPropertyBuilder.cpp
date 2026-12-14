#include "xp2/GameCore/Definition/RandomAgendaLeaderCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229bef0
const char * RandomAgendaLeaderCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229bef0: lea    rax,[rip+0xbb7663]        # 2e5355a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1d93a>
    0x229bef7: ret
    */
    xp2::unimplemented(0x229bef0);
}

// XP2 pending 0x229bf30
void RandomAgendaLeaderCollectionPropertyBuilder::AssignProperty(GameCore::Definition::RandomAgenda * randomAgenda, GameCore::Definition::LeaderReferenceCollection && leaderCollection) {
    /* XP2 assembly
    0x229bf30: jmp    1e4f8a0 <GameCore::Definition::RandomAgenda::SetLeaderCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Leader>&&)@plt>
    */
    xp2::unimplemented(0x229bf30);
}

} // namespace xp2::GameCore::Definition
