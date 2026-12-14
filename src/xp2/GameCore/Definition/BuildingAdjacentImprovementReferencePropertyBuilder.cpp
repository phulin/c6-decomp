#include "xp2/GameCore/Definition/BuildingAdjacentImprovementReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2284600
const char * BuildingAdjacentImprovementReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2284600: lea    rax,[rip+0xbc163e]        # 2e45c45 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x10025>
    0x2284607: ret
    */
    xp2::unimplemented(0x2284600);
}

// XP2 pending 0x2284610
void BuildingAdjacentImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Improvement * adjacentImprovementReference) {
    /* XP2 assembly
    0x2284610: jmp    1f7c430 <GameCore::Definition::Building::SetAdjacentImprovementReference(GameCore::Definition::Improvement const*)@plt>
    */
    xp2::unimplemented(0x2284610);
}

} // namespace xp2::GameCore::Definition
