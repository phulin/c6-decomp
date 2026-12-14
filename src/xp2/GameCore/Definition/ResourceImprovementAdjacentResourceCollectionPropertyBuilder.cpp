#include "xp2/GameCore/Definition/ResourceImprovementAdjacentResourceCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x231fbf0
const char * ResourceImprovementAdjacentResourceCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x231fbf0: lea    rax,[rip+0xb346bf]        # 2e542b6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1e696>
    0x231fbf7: ret
    */
    xp2::unimplemented(0x231fbf0);
}

// XP2 pending 0x231fc00
void ResourceImprovementAdjacentResourceCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection && improvementAdjacentResourceCollection) {
    /* XP2 assembly
    0x231fc00: jmp    1ed0130 <GameCore::Definition::Resource::SetImprovementAdjacentResourceCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource>&&)@plt>
    */
    xp2::unimplemented(0x231fc00);
}

} // namespace xp2::GameCore::Definition
