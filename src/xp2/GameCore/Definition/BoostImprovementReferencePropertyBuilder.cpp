#include "xp2/GameCore/Definition/BoostImprovementReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2284470
const char * BoostImprovementReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2284470: lea    rax,[rip+0xbc13c2]        # 2e45839 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xfc19>
    0x2284477: ret
    */
    xp2::unimplemented(0x2284470);
}

// XP2 pending 0x2284480
void BoostImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Improvement * improvementReference) {
    /* XP2 assembly
    0x2284480: jmp    1e9ce40 <GameCore::Definition::Boost::SetImprovementReference(GameCore::Definition::Improvement const*)@plt>
    */
    xp2::unimplemented(0x2284480);
}

} // namespace xp2::GameCore::Definition
