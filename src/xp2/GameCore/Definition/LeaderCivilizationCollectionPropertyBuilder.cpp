#include "xp2/GameCore/Definition/LeaderCivilizationCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2299040
const char * LeaderCivilizationCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2299040: lea    rax,[rip+0xbb78e2]        # 2e50929 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ad09>
    0x2299047: ret
    */
    xp2::unimplemented(0x2299040);
}

// XP2 pending 0x22990f0
void LeaderCivilizationCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Leader * leader, GameCore::Definition::CivilizationReferenceCollection && civilizationCollection) {
    /* XP2 assembly
    0x22990f0: jmp    1e45ec0 <GameCore::Definition::Leader::SetCivilizationCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>&&)@plt>
    */
    xp2::unimplemented(0x22990f0);
}

} // namespace xp2::GameCore::Definition
