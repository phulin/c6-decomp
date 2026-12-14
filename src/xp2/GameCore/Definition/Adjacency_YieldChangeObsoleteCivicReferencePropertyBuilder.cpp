#include "xp2/GameCore/Definition/Adjacency_YieldChangeObsoleteCivicReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2282090
const char * Adjacency_YieldChangeObsoleteCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2282090: lea    rax,[rip+0xbc1d4b]        # 2e43de2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xe1c2>
    0x2282097: ret
    */
    xp2::unimplemented(0x2282090);
}

// XP2 pending 0x22820a0
void Adjacency_YieldChangeObsoleteCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Civic * obsoleteCivicReference) {
    /* XP2 assembly
    0x22820a0: jmp    1e40e20 <GameCore::Definition::Adjacency_YieldChange::SetObsoleteCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    xp2::unimplemented(0x22820a0);
}

} // namespace xp2::GameCore::Definition
