#include "xp2/GameCore/Definition/MomentObsoleteEraReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2299dc0
const char * MomentObsoleteEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2299dc0: lea    rax,[rip+0xbb7460]        # 2e51227 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1b607>
    0x2299dc7: ret
    */
    xp2::unimplemented(0x2299dc0);
}

// XP2 pending 0x2299dd0
void MomentObsoleteEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::Moment * moment, const GameCore::Definition::Era * obsoleteEraReference) {
    /* XP2 assembly
    0x2299dd0: jmp    1e9d1e0 <GameCore::Definition::Moment::SetObsoleteEraReference(GameCore::Definition::Era const*)@plt>
    */
    xp2::unimplemented(0x2299dd0);
}

} // namespace xp2::GameCore::Definition
