#include "xp2/GameCore/Definition/CivilizationReligionCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2289e00
const char * CivilizationReligionCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2289e00: lea    rax,[rip+0xbbe42e]        # 2e48235 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x12615>
    0x2289e07: ret
    */
    xp2::unimplemented(0x2289e00);
}

// XP2 pending 0x2289e90
void CivilizationReligionCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::ReligionReferenceCollection && religionCollection) {
    /* XP2 assembly
    0x2289e90: jmp    1e61000 <GameCore::Definition::Civilization::SetReligionCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>&&)@plt>
    */
    xp2::unimplemented(0x2289e90);
}

} // namespace xp2::GameCore::Definition
