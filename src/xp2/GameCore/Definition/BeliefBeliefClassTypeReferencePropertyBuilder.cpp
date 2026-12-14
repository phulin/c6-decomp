#include "xp2/GameCore/Definition/BeliefBeliefClassTypeReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2284050
const char * BeliefBeliefClassTypeReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2284050: lea    rax,[rip+0xbc116d]        # 2e451c4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xf5a4>
    0x2284057: ret
    */
    xp2::unimplemented(0x2284050);
}

// XP2 pending 0x22840e0
void BeliefBeliefClassTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::Belief * belief, const GameCore::Definition::BeliefClass * beliefClassTypeReference) {
    /* XP2 assembly
    0x22840e0: jmp    1eb1290 <GameCore::Definition::Belief::SetBeliefClassTypeReference(GameCore::Definition::BeliefClass const*)@plt>
    */
    xp2::unimplemented(0x22840e0);
}

} // namespace xp2::GameCore::Definition
