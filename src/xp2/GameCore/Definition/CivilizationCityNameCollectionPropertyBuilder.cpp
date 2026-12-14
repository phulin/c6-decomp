#include "xp2/GameCore/Definition/CivilizationCityNameCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2289a80
const char * CivilizationCityNameCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2289a80: lea    rax,[rip+0xbbe714]        # 2e4819b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1257b>
    0x2289a87: ret
    */
    xp2::unimplemented(0x2289a80);
}

// XP2 pending 0x2289b10
void CivilizationCityNameCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::CityNameReferenceCollection && cityNameCollection) {
    /* XP2 assembly
    0x2289b10: jmp    1f311c0 <GameCore::Definition::Civilization::SetCityNameCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CityName>&&)@plt>
    */
    xp2::unimplemented(0x2289b10);
}

} // namespace xp2::GameCore::Definition
