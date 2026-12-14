#include "xp2/GameCore/Definition/NamedVolcanoVolcanoCivilizationsPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229a550
const char * NamedVolcanoVolcanoCivilizationsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229a550: lea    rax,[rip+0xbb799f]        # 2e51ef6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1c2d6>
    0x229a557: ret
    */
    xp2::unimplemented(0x229a550);
}

// XP2 pending 0x229a590
void NamedVolcanoVolcanoCivilizationsPropertyBuilder::AssignProperty(GameCore::Definition::NamedVolcano * namedVolcano, GameCore::Definition::CivilizationReferenceCollection && volcanoCivilizations) {
    /* XP2 assembly
    0x229a590: jmp    1e07a80 <GameCore::Definition::NamedVolcano::SetVolcanoCivilizations(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>&&)@plt>
    */
    xp2::unimplemented(0x229a590);
}

} // namespace xp2::GameCore::Definition
