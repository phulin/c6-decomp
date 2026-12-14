#include "xp2/GameCore/Definition/RandomEventYieldCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229d620
const char * RandomEventYieldCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229d620: lea    rax,[rip+0xbb6933]        # 2e53f5a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1e33a>
    0x229d627: ret
    */
    xp2::unimplemented(0x229d620);
}

// XP2 pending 0x229d6b0
void RandomEventYieldCollectionPropertyBuilder::AssignProperty(GameCore::Definition::RandomEvent * randomEvent, GameCore::Definition::RandomEvent_YieldReferenceCollection && yieldCollection) {
    /* XP2 assembly
    0x229d6b0: jmp    1f9d780 <GameCore::Definition::RandomEvent::SetYieldCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Yield>&&)@plt>
    */
    xp2::unimplemented(0x229d6b0);
}

} // namespace xp2::GameCore::Definition
