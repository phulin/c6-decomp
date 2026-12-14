#include "xp2/GameCore/Definition/RandomEventDamageCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229c7c0
const char * RandomEventDamageCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229c7c0: lea    rax,[rip+0xbb7465]        # 2e53c2c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1e00c>
    0x229c7c7: ret
    */
    xp2::unimplemented(0x229c7c0);
}

// XP2 pending 0x229c880
void RandomEventDamageCollectionPropertyBuilder::AssignProperty(GameCore::Definition::RandomEvent * randomEvent, GameCore::Definition::RandomEvent_DamageReferenceCollection && damageCollection) {
    /* XP2 assembly
    0x229c880: jmp    1ebfee0 <GameCore::Definition::RandomEvent::SetDamageCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Damage>&&)@plt>
    */
    xp2::unimplemented(0x229c880);
}

} // namespace xp2::GameCore::Definition
