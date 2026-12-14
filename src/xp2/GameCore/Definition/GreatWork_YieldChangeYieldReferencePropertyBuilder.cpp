#include "xp2/GameCore/Definition/GreatWork_YieldChangeYieldReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22969f0
const char * GreatWork_YieldChangeYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22969f0: lea    rax,[rip+0xbb804e]        # 2e4ea45 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x18e25>
    0x22969f7: ret
    */
    xp2::unimplemented(0x22969f0);
}

// XP2 pending 0x2296a20
void GreatWork_YieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatWork_YieldChange * greatWork_YieldChange, const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x2296a20: jmp    1e8da70 <GameCore::Definition::GreatWork_YieldChange::SetYieldReference(GameCore::Definition::Yield const*)@plt>
    */
    xp2::unimplemented(0x2296a20);
}

} // namespace xp2::GameCore::Definition
