#include "xp2/GameCore/Definition/SecretSocietyGovernorReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2320f40
const char * SecretSocietyGovernorReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2320f40: lea    rax,[rip+0xb343d4]        # 2e5531b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1f6fb>
    0x2320f47: ret
    */
    xp2::unimplemented(0x2320f40);
}

// XP2 pending 0x2320f50
void SecretSocietyGovernorReferencePropertyBuilder::AssignProperty(GameCore::Definition::SecretSociety * secretSociety, const GameCore::Definition::Governor * governorReference) {
    /* XP2 assembly
    0x2320f50: jmp    1e92a40 <GameCore::Definition::SecretSociety::SetGovernorReference(GameCore::Definition::Governor const*)@plt>
    */
    xp2::unimplemented(0x2320f50);
}

} // namespace xp2::GameCore::Definition
