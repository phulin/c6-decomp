#include "xp2/GameCore/Definition/CommemorationTypeCommemorationCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228b360
const char * CommemorationTypeCommemorationCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228b360: lea    rax,[rip+0xbbd3be]        # 2e48725 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x12b05>
    0x228b367: ret
    */
    xp2::unimplemented(0x228b360);
}

// XP2 pending 0x228b410
void CommemorationTypeCommemorationCollectionPropertyBuilder::AssignProperty(GameCore::Definition::CommemorationType * commemorationType, GameCore::Definition::CommemorationModifiersReferenceCollection && commemorationCollection) {
    /* XP2 assembly
    0x228b410: jmp    1f73290 <GameCore::Definition::CommemorationType::SetCommemorationCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CommemorationModifiers>&&)@plt>
    */
    xp2::unimplemented(0x228b410);
}

} // namespace xp2::GameCore::Definition
