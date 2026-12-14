#include "xp2/GameCore/Definition/TechnologyRandomCostTechnologyReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x23227e0
const char * TechnologyRandomCostTechnologyReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23227e0: lea    rax,[rip+0xb344dc]        # 2e56cc3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x210a3>
    0x23227e7: ret
    */
    xp2::unimplemented(0x23227e0);
}

// XP2 pending 0x2322800
void TechnologyRandomCostTechnologyReferencePropertyBuilder::AssignProperty(GameCore::Definition::TechnologyRandomCost * technologyRandomCost, const GameCore::Definition::Technology * technologyReference) {
    /* XP2 assembly
    0x2322800: jmp    1f0c1a0 <GameCore::Definition::TechnologyRandomCost::SetTechnologyReference(GameCore::Definition::Technology const*)@plt>
    */
    xp2::unimplemented(0x2322800);
}

} // namespace xp2::GameCore::Definition
