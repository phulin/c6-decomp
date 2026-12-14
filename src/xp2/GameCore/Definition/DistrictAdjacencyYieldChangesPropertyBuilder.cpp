#include "xp2/GameCore/Definition/DistrictAdjacencyYieldChangesPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228d570
const char * DistrictAdjacencyYieldChangesPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228d570: lea    rax,[rip+0xbbcc7a]        # 2e4a1f1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x145d1>
    0x228d577: ret
    */
    xp2::unimplemented(0x228d570);
}

// XP2 pending 0x228d600
void DistrictAdjacencyYieldChangesPropertyBuilder::AssignProperty(GameCore::Definition::District * district, GameCore::Definition::District_AdjacencyReferenceCollection && adjacencyYieldChanges) {
    /* XP2 assembly
    0x228d600: jmp    1eefa60 <GameCore::Definition::District::SetAdjacencyYieldChanges(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_Adjacency>&&)@plt>
    */
    xp2::unimplemented(0x228d600);
}

} // namespace xp2::GameCore::Definition
