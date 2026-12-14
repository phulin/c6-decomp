#include "xp2/GameCore/Definition/TechnologyPrereqTechnologyReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x23227b0
const char * TechnologyPrereqTechnologyReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23227b0: lea    rax,[rip+0xb3446b]        # 2e56c22 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x21002>
    0x23227b7: ret
    */
    xp2::unimplemented(0x23227b0);
}

// XP2 pending 0x23227c0
void TechnologyPrereqTechnologyReferencePropertyBuilder::AssignProperty(GameCore::Definition::TechnologyPrereq * technologyPrereq, const GameCore::Definition::Technology * technologyReference) {
    /* XP2 assembly
    0x23227c0: jmp    1f81160 <GameCore::Definition::TechnologyPrereq::SetTechnologyReference(GameCore::Definition::Technology const*)@plt>
    */
    xp2::unimplemented(0x23227c0);
}

} // namespace xp2::GameCore::Definition
