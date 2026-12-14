#include "xp2/GameCore/Definition/CivilizationTraitCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228af80
const char * CivilizationTraitCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228af80: lea    rax,[rip+0xbbd616]        # 2e4859d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1297d>
    0x228af87: ret
    */
    xp2::unimplemented(0x228af80);
}

// XP2 pending 0x228af90
void CivilizationTraitCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::TraitReferenceCollection && traitCollection) {
    /* XP2 assembly
    0x228af90: jmp    1e9ba30 <GameCore::Definition::Civilization::SetTraitCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>&&)@plt>
    */
    xp2::unimplemented(0x228af90);
}

} // namespace xp2::GameCore::Definition
