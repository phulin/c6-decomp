#include "xp2/GameCore/Definition/Adjacency_YieldChangeObsoleteTechReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22820c0
const char * Adjacency_YieldChangeObsoleteTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22820c0: lea    rax,[rip+0xbc1db9]        # 2e43e80 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xe260>
    0x22820c7: ret
    */
    xp2::unimplemented(0x22820c0);
}

// XP2 pending 0x22820d0
void Adjacency_YieldChangeObsoleteTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Technology * obsoleteTechReference) {
    /* XP2 assembly
    0x22820d0: jmp    1f51390 <GameCore::Definition::Adjacency_YieldChange::SetObsoleteTechReference(GameCore::Definition::Technology const*)@plt>
    */
    xp2::unimplemented(0x22820d0);
}

} // namespace xp2::GameCore::Definition
