#include "xp2/GameCore/Definition/NamedSeaSeaCivilizationsPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229a440
const char * NamedSeaSeaCivilizationsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229a440: lea    rax,[rip+0xbb7927]        # 2e51d6e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1c14e>
    0x229a447: ret
    */
    xp2::unimplemented(0x229a440);
}

// XP2 pending 0x229a480
void NamedSeaSeaCivilizationsPropertyBuilder::AssignProperty(GameCore::Definition::NamedSea * namedSea, GameCore::Definition::CivilizationReferenceCollection && seaCivilizations) {
    /* XP2 assembly
    0x229a480: jmp    1f59970 <GameCore::Definition::NamedSea::SetSeaCivilizations(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>&&)@plt>
    */
    xp2::unimplemented(0x229a480);
}

} // namespace xp2::GameCore::Definition
