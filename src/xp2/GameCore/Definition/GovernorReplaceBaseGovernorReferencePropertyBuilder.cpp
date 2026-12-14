#include "xp2/GameCore/Definition/GovernorReplaceBaseGovernorReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2295ab0
const char * GovernorReplaceBaseGovernorReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2295ab0: lea    rax,[rip+0xbb7e7b]        # 2e4d932 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x17d12>
    0x2295ab7: ret
    */
    xp2::unimplemented(0x2295ab0);
}

// XP2 pending 0x2295af0
void GovernorReplaceBaseGovernorReferencePropertyBuilder::AssignProperty(GameCore::Definition::GovernorReplace * governorReplace, const GameCore::Definition::Governor * baseGovernorReference) {
    /* XP2 assembly
    0x2295af0: jmp    1ed88d0 <GameCore::Definition::GovernorReplace::SetBaseGovernorReference(GameCore::Definition::Governor const*)@plt>
    */
    xp2::unimplemented(0x2295af0);
}

} // namespace xp2::GameCore::Definition
