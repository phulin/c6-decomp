#include "xp2/GameCore/Definition/DiplomaticTriggerRequiredStateCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228ca40
const char * DiplomaticTriggerRequiredStateCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228ca40: lea    rax,[rip+0xbbce2d]        # 2e49874 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x13c54>
    0x228ca47: ret
    */
    xp2::unimplemented(0x228ca40);
}

// XP2 pending 0x228ca80
void DiplomaticTriggerRequiredStateCollectionPropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticTrigger * diplomaticTrigger, GameCore::Definition::DiplomaticStateReferenceCollection && requiredStateCollection) {
    /* XP2 assembly
    0x228ca80: jmp    1e381d0 <GameCore::Definition::DiplomaticTrigger::SetRequiredStateCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>&&)@plt>
    */
    xp2::unimplemented(0x228ca80);
}

} // namespace xp2::GameCore::Definition
