#include "xp2/GameCore/Definition/DiscussionAiChangeCollectionReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228cdc0
const char * DiscussionAiChangeCollectionReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228cdc0: lea    rax,[rip+0xbbd203]        # 2e49fca <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x143aa>
    0x228cdc7: ret
    */
    xp2::unimplemented(0x228cdc0);
}

// XP2 pending 0x228ce70
void DiscussionAiChangeCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::Discussion * discussion, GameCore::Definition::CongressAiChangeReferenceCollection && aiChangeCollectionReference) {
    /* XP2 assembly
    0x228ce70: jmp    1e00070 <GameCore::Definition::Discussion::SetAiChangeCollectionReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>&&)@plt>
    */
    xp2::unimplemented(0x228ce70);
}

} // namespace xp2::GameCore::Definition
