#include "xp2/GameCore/Definition/LeaderInheritLeaderReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22993d0
const char * LeaderInheritLeaderReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22993d0: lea    rax,[rip+0xbb7630]        # 2e50a07 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ade7>
    0x22993d7: ret
    */
    xp2::unimplemented(0x22993d0);
}

// XP2 pending 0x22993e0
void LeaderInheritLeaderReferencePropertyBuilder::AssignProperty(GameCore::Definition::Leader * leader, const GameCore::Definition::Leader * inheritLeaderReference) {
    /* XP2 assembly
    0x22993e0: jmp    1f972e0 <GameCore::Definition::Leader::SetInheritLeaderReference(GameCore::Definition::Leader const*)@plt>
    */
    xp2::unimplemented(0x22993e0);
}

} // namespace xp2::GameCore::Definition
