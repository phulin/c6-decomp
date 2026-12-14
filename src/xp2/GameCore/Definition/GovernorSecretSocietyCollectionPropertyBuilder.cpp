#include "xp2/GameCore/Definition/GovernorSecretSocietyCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22952b0
const char * GovernorSecretSocietyCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22952b0: lea    rax,[rip+0xbb827e]        # 2e4d535 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x17915>
    0x22952b7: ret
    */
    xp2::unimplemented(0x22952b0);
}

// XP2 pending 0x2295340
void GovernorSecretSocietyCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Governor * governor, GameCore::Definition::SecretSocietyReferenceCollection && secretSocietyCollection) {
    /* XP2 assembly
    0x2295340: jmp    1fb2010 <GameCore::Definition::Governor::SetSecretSocietyCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::SecretSociety>&&)@plt>
    */
    xp2::unimplemented(0x2295340);
}

} // namespace xp2::GameCore::Definition
