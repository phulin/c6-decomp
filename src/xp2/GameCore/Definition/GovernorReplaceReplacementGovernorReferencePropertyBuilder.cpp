#include "xp2/GameCore/Definition/GovernorReplaceReplacementGovernorReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2295b10
const char * GovernorReplaceReplacementGovernorReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2295b10: lea    rax,[rip+0xbb7ec0]        # 2e4d9d7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x17db7>
    0x2295b17: ret
    */
    xp2::unimplemented(0x2295b10);
}

// XP2 pending 0x2295b20
void GovernorReplaceReplacementGovernorReferencePropertyBuilder::AssignProperty(GameCore::Definition::GovernorReplace * governorReplace, const GameCore::Definition::Governor * replacementGovernorReference) {
    /* XP2 assembly
    0x2295b20: jmp    1f695d0 <GameCore::Definition::GovernorReplace::SetReplacementGovernorReference(GameCore::Definition::Governor const*)@plt>
    */
    xp2::unimplemented(0x2295b20);
}

} // namespace xp2::GameCore::Definition
