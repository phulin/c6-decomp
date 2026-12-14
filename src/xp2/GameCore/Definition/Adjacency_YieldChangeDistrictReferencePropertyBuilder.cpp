#include "xp2/GameCore/Definition/Adjacency_YieldChangeDistrictReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2281f10
const char * Adjacency_YieldChangeDistrictReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2281f10: lea    rax,[rip+0xbc1cd0]        # 2e43be7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xdfc7>
    0x2281f17: ret
    */
    xp2::unimplemented(0x2281f10);
}

// XP2 pending 0x2281f50
void Adjacency_YieldChangeDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::District * districtReference) {
    /* XP2 assembly
    0x2281f50: jmp    1e8ace0 <GameCore::Definition::Adjacency_YieldChange::SetDistrictReference(GameCore::Definition::District const*)@plt>
    */
    xp2::unimplemented(0x2281f50);
}

} // namespace xp2::GameCore::Definition
