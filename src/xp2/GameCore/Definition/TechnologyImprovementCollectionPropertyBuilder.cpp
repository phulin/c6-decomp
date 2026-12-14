#include "xp2/GameCore/Definition/TechnologyImprovementCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2321fc0
const char * TechnologyImprovementCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2321fc0: lea    rax,[rip+0xb3471e]        # 2e566e5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x20ac5>
    0x2321fc7: ret
    */
    xp2::unimplemented(0x2321fc0);
}

// XP2 pending 0x2322000
void TechnologyImprovementCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::ImprovementReferenceCollection && improvementCollection) {
    /* XP2 assembly
    0x2322000: jmp    1f580d0 <GameCore::Definition::Technology::SetImprovementCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement>&&)@plt>
    */
    xp2::unimplemented(0x2322000);
}

} // namespace xp2::GameCore::Definition
