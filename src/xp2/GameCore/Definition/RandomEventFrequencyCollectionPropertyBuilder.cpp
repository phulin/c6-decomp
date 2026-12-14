#include "xp2/GameCore/Definition/RandomEventFrequencyCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229cb70
const char * RandomEventFrequencyCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229cb70: lea    rax,[rip+0xbb7156]        # 2e53ccd <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1e0ad>
    0x229cb77: ret
    */
    xp2::unimplemented(0x229cb70);
}

// XP2 pending 0x229cc00
void RandomEventFrequencyCollectionPropertyBuilder::AssignProperty(GameCore::Definition::RandomEvent * randomEvent, GameCore::Definition::RandomEvent_FrequencyReferenceCollection && frequencyCollection) {
    /* XP2 assembly
    0x229cc00: jmp    1fb6360 <GameCore::Definition::RandomEvent::SetFrequencyCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Frequency>&&)@plt>
    */
    xp2::unimplemented(0x229cc00);
}

} // namespace xp2::GameCore::Definition
