#include "xp2/GameCore/Definition/NamedLakeLakeCivilizationsPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229a000
const char * NamedLakeLakeCivilizationsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229a000: lea    rax,[rip+0xbb76f7]        # 2e516fe <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1bade>
    0x229a007: ret
    */
    xp2::unimplemented(0x229a000);
}

// XP2 pending 0x229a040
void NamedLakeLakeCivilizationsPropertyBuilder::AssignProperty(GameCore::Definition::NamedLake * namedLake, GameCore::Definition::CivilizationReferenceCollection && lakeCivilizations) {
    /* XP2 assembly
    0x229a040: jmp    1eceb60 <GameCore::Definition::NamedLake::SetLakeCivilizations(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>&&)@plt>
    */
    xp2::unimplemented(0x229a040);
}

} // namespace xp2::GameCore::Definition
