#include "xp2/GameCore/Definition/TraitModifierCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2323300
const char * TraitModifierCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2323300: lea    rax,[rip+0xb33f6e]        # 2e57275 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x21655>
    0x2323307: ret
    */
    xp2::unimplemented(0x2323300);
}

// XP2 pending 0x2323390
void TraitModifierCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Trait * trait, GameCore::Definition::TraitModifierReferenceCollection && modifierCollection) {
    /* XP2 assembly
    0x2323390: jmp    1efb360 <GameCore::Definition::Trait::SetModifierCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier>&&)@plt>
    */
    xp2::unimplemented(0x2323390);
}

} // namespace xp2::GameCore::Definition
