#include "xp2/GameCore/Definition/NamedRiverRiverCivilizationsPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229a330
const char * NamedRiverRiverCivilizationsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229a330: lea    rax,[rip+0xbb789f]        # 2e51bd6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1bfb6>
    0x229a337: ret
    */
    xp2::unimplemented(0x229a330);
}

// XP2 pending 0x229a370
void NamedRiverRiverCivilizationsPropertyBuilder::AssignProperty(GameCore::Definition::NamedRiver * namedRiver, GameCore::Definition::CivilizationReferenceCollection && riverCivilizations) {
    /* XP2 assembly
    0x229a370: jmp    1eb5a30 <GameCore::Definition::NamedRiver::SetRiverCivilizations(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>&&)@plt>
    */
    xp2::unimplemented(0x229a370);
}

} // namespace xp2::GameCore::Definition
