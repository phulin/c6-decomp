#include "xp2/GameCore/Definition/CommemorationTypeComplimentCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228b700
const char * CommemorationTypeComplimentCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228b700: lea    rax,[rip+0xbbd0cc]        # 2e487d3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x12bb3>
    0x228b707: ret
    */
    xp2::unimplemented(0x228b700);
}

// XP2 pending 0x228b790
void CommemorationTypeComplimentCollectionPropertyBuilder::AssignProperty(GameCore::Definition::CommemorationType * commemorationType, GameCore::Definition::ComplimentModifiersReferenceCollection && complimentCollection) {
    /* XP2 assembly
    0x228b790: jmp    1ebd180 <GameCore::Definition::CommemorationType::SetComplimentCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ComplimentModifiers>&&)@plt>
    */
    xp2::unimplemented(0x228b790);
}

} // namespace xp2::GameCore::Definition
