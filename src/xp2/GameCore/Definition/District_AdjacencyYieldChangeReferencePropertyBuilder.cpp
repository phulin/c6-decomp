#include "xp2/GameCore/Definition/District_AdjacencyYieldChangeReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228fa10
const char * District_AdjacencyYieldChangeReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228fa10: lea    rax,[rip+0xbbb460]        # 2e4ae77 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x15257>
    0x228fa17: ret
    */
    xp2::unimplemented(0x228fa10);
}

// XP2 pending 0x228fa90
void District_AdjacencyYieldChangeReferencePropertyBuilder::AssignProperty(GameCore::Definition::District_Adjacency * district_Adjacency, const GameCore::Definition::Adjacency_YieldChange * yieldChangeReference) {
    /* XP2 assembly
    0x228fa90: jmp    1e1c660 <GameCore::Definition::District_Adjacency::SetYieldChangeReference(GameCore::Definition::Adjacency_YieldChange const*)@plt>
    */
    xp2::unimplemented(0x228fa90);
}

} // namespace xp2::GameCore::Definition
