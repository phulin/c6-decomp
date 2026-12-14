#include "xp2/GameCore/Definition/RandomEventPillagedImprovementCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229cf20
const char * RandomEventPillagedImprovementCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229cf20: lea    rax,[rip+0xbb6ee3]        # 2e53e0a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1e1ea>
    0x229cf27: ret
    */
    xp2::unimplemented(0x229cf20);
}

// XP2 pending 0x229cfb0
void RandomEventPillagedImprovementCollectionPropertyBuilder::AssignProperty(GameCore::Definition::RandomEvent * randomEvent, GameCore::Definition::RandomEvent_PillagedImprovementReferenceCollection && pillagedImprovementCollection) {
    /* XP2 assembly
    0x229cfb0: jmp    1ee42d0 <GameCore::Definition::RandomEvent::SetPillagedImprovementCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_PillagedImprovement>&&)@plt>
    */
    xp2::unimplemented(0x229cfb0);
}

} // namespace xp2::GameCore::Definition
