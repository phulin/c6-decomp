#include "xp2/GameCore/Definition/Adjacency_YieldChangePrereqTechReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2282120
const char * Adjacency_YieldChangePrereqTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2282120: lea    rax,[rip+0xbc1e9d]        # 2e43fc4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xe3a4>
    0x2282127: ret
    */
    xp2::unimplemented(0x2282120);
}

// XP2 pending 0x2282130
void Adjacency_YieldChangePrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x2282130: jmp    1ebf780 <GameCore::Definition::Adjacency_YieldChange::SetPrereqTechReference(GameCore::Definition::Technology const*)@plt>
    */
    xp2::unimplemented(0x2282130);
}

} // namespace xp2::GameCore::Definition
