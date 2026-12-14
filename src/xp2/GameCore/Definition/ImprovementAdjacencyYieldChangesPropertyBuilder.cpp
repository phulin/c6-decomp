#include "xp2/GameCore/Definition/ImprovementAdjacencyYieldChangesPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2296c70
const char * ImprovementAdjacencyYieldChangesPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2296c70: lea    rax,[rip+0xbb817c]        # 2e4edf3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x191d3>
    0x2296c77: ret
    */
    xp2::unimplemented(0x2296c70);
}

// XP2 pending 0x2296d20
void ImprovementAdjacencyYieldChangesPropertyBuilder::AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_AdjacencyReferenceCollection && adjacencyYieldChanges) {
    /* XP2 assembly
    0x2296d20: jmp    1f15680 <GameCore::Definition::Improvement::SetAdjacencyYieldChanges(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Adjacency>&&)@plt>
    */
    xp2::unimplemented(0x2296d20);
}

} // namespace xp2::GameCore::Definition
