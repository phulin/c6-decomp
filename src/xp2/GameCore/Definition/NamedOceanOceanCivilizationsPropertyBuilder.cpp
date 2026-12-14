#include "xp2/GameCore/Definition/NamedOceanOceanCivilizationsPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229a220
const char * NamedOceanOceanCivilizationsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229a220: lea    rax,[rip+0xbb7817]        # 2e51a3e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1be1e>
    0x229a227: ret
    */
    xp2::unimplemented(0x229a220);
}

// XP2 pending 0x229a260
void NamedOceanOceanCivilizationsPropertyBuilder::AssignProperty(GameCore::Definition::NamedOcean * namedOcean, GameCore::Definition::CivilizationReferenceCollection && oceanCivilizations) {
    /* XP2 assembly
    0x229a260: jmp    1e4daf0 <GameCore::Definition::NamedOcean::SetOceanCivilizations(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>&&)@plt>
    */
    xp2::unimplemented(0x229a260);
}

} // namespace xp2::GameCore::Definition
