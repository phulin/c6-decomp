#include "xp2/GameCore/Definition/DiplomaticStateTransitionActionCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228c1f0
const char * DiplomaticStateTransitionActionCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228c1f0: lea    rax,[rip+0xbbd1e0]        # 2e493d7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x137b7>
    0x228c1f7: ret
    */
    xp2::unimplemented(0x228c1f0);
}

// XP2 pending 0x228c2a0
void DiplomaticStateTransitionActionCollectionPropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticState * diplomaticState, GameCore::Definition::DiplomaticStateActionReferenceCollection && transitionActionCollection) {
    /* XP2 assembly
    0x228c2a0: jmp    1f2f420 <GameCore::Definition::DiplomaticState::SetTransitionActionCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>&&)@plt>
    */
    xp2::unimplemented(0x228c2a0);
}

} // namespace xp2::GameCore::Definition
