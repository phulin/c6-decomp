#include "xp2/GameCore/Definition/AllianceActionCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2282fa0
const char * AllianceActionCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2282fa0: lea    rax,[rip+0xbc1a01]        # 2e449a8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xed88>
    0x2282fa7: ret
    */
    xp2::unimplemented(0x2282fa0);
}

// XP2 pending 0x2283000
void AllianceActionCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Alliance * alliance, GameCore::Definition::DiplomaticActionReferenceCollection && actionCollection) {
    /* XP2 assembly
    0x2283000: jmp    1e1b490 <GameCore::Definition::Alliance::SetActionCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>&&)@plt>
    */
    xp2::unimplemented(0x2283000);
}

} // namespace xp2::GameCore::Definition
