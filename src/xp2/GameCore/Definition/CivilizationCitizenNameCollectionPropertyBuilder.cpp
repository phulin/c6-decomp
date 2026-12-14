#include "xp2/GameCore/Definition/CivilizationCitizenNameCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22896d0
const char * CivilizationCitizenNameCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22896d0: lea    rax,[rip+0xbbea1b]        # 2e480f2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x124d2>
    0x22896d7: ret
    */
    xp2::unimplemented(0x22896d0);
}

// XP2 pending 0x2289790
void CivilizationCitizenNameCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::CivilizationCitizenNameReferenceCollection && citizenNameCollection) {
    /* XP2 assembly
    0x2289790: jmp    1ea3bc0 <GameCore::Definition::Civilization::SetCitizenNameCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivilizationCitizenName>&&)@plt>
    */
    xp2::unimplemented(0x2289790);
}

} // namespace xp2::GameCore::Definition
