#include "xp2/GameCore/Definition/BoostGovernmentTierReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22843e0
const char * BoostGovernmentTierReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22843e0: lea    rax,[rip+0xbc13b7]        # 2e4579e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xfb7e>
    0x22843e7: ret
    */
    xp2::unimplemented(0x22843e0);
}

// XP2 pending 0x2284440
void BoostGovernmentTierReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::GovernmentTier * governmentTierReference) {
    /* XP2 assembly
    0x2284440: jmp    1eb12c0 <GameCore::Definition::Boost::SetGovernmentTierReference(GameCore::Definition::GovernmentTier const*)@plt>
    */
    xp2::unimplemented(0x2284440);
}

} // namespace xp2::GameCore::Definition
