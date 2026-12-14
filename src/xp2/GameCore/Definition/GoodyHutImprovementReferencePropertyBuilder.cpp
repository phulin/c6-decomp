#include "xp2/GameCore/Definition/GoodyHutImprovementReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22945c0
const char * GoodyHutImprovementReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22945c0: lea    rax,[rip+0xbb8905]        # 2e4cecc <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x172ac>
    0x22945c7: ret
    */
    xp2::unimplemented(0x22945c0);
}

// XP2 pending 0x2294600
void GoodyHutImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::GoodyHut * goodyHut, const GameCore::Definition::Improvement * improvementReference) {
    /* XP2 assembly
    0x2294600: jmp    1e5cc10 <GameCore::Definition::GoodyHut::SetImprovementReference(GameCore::Definition::Improvement const*)@plt>
    */
    xp2::unimplemented(0x2294600);
}

} // namespace xp2::GameCore::Definition
